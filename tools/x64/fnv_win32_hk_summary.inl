#include "fnv_win32_hk_summary.h"
#include "fnv_win32_hk_monitor_indent.h"
#include <new>

namespace FnvHkStats {
// @fnv 0x00e0c690
// E0D1E0 supplies the destination in EDI, not a global owner.
static bool findChildWithHint(Node* owner, const char* name, int& hint) {
    if (hint < owner->children.getSize() &&
        !hkString_strCmp(owner->children.m_data[hint]->name, name))
        return true;
    for (int i = 0; i < owner->children.getSize(); ++i) {
        if (!hkString_strCmp(owner->children.m_data[i]->name, name)) {
            hint = i;
            return true;
        }
    }
    return false;
}

// @fnv 0x00e0c700
static void reduceTree(Node* node, int dest, float smoothing) {
    node->values[dest] *= smoothing;
    node->counts[dest] = 0;
    for (int i = 0; i < node->children.getSize(); ++i)
        reduceTree(node->children.m_data[i], dest, smoothing);
}

// @fnv 0x00e0d180
static void mergeChildren(Node* main, const Node* sub, int dest, int source, float smoothing) {
    if (dest > 6)
        dest = 6;
    int hint = 0;
    const double weight = 1.0 - smoothing;
    for (int i = 0; i < sub->children.getSize(); ++i) {
        const Node* child = sub->children.m_data[i];
        Node* dst = nullptr;
        if (findChildWithHint(main, child->name, hint)) {
            dst = main->children.m_data[hint];
        } else {
            void* mem = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Node));
            if (mem)
                dst = ::new (mem) Node(main, child->name, child->type);
        }
        dst->values[dest] = float(child->values[source] * weight + dst->values[dest]);
        dst->counts[dest] = child->counts[source];
        mergeChildren(dst, child, dest, source, smoothing);
        if (hint < sub->children.getSize() - 1)
            ++hint;
    }
}

// @fnv 0x00e0d280
void __cdecl mergeTrees(Node* main, const Node* sub, int dest, int source, float smoothing) {
    // Only the second pass clamps the destination, not reduction.
    reduceTree(main, dest, smoothing);
    mergeChildren(main, sub, dest, source, smoothing);
}

// @fnv 0x00e0d880
void __cdecl sumChildren(Node* sum, const Node* tree) {
    for (int i = 0; i < tree->children.getSize(); ++i) {
        const Node* item = tree->children.m_data[i];
        Node* dst = nullptr;
        // E0CB80 with searchAnyChild off. Compare text, not name pointers.
        for (int j = 0; j < sum->children.getSize(); ++j) {
            Node* candidate = sum->children.m_data[j];
            if (!hkString_strCmp(item->name, candidate->name)) {
                dst = candidate;
                break;
            }
        }
        if (!dst) {
            void* mem = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Node));
            if (mem)
                dst = ::new (mem) Node(sum, item->name, item->type);
        }
        // As in E0D8DC the PC assumes allocation succeeded.
        for (int k = 0; k < 8; ++k) {
            dst->values[k] += item->values[k];
            dst->counts[k] += item->counts[k];
        }
        sumChildren(dst, item);
    }
}

// @fnv 0x00e0c8e0
void __cdecl writeTree(hkOstream* stream, const Node* node, int depth, float factor) {
    if (depth) {
        for (int i = 1; i < depth; ++i)
            ::hkOstream_printf(stream, "\t");
        int active = 0, maximum = 0;
        for (unsigned short count : node->counts) {
            if (count)
                ++active;
            if (count > maximum)
                maximum = count;
        }
        char buf[200];
        hkString_snprintf(buf, 200, "%s(%i)", node->name, maximum);
        if (maximum <= 1)
            hkString_snprintf(buf, 200, "%s", node->name);
        else if (factor == 1.0f)
            hkString_snprintf(buf, 200, "%s (%i)", node->name, maximum);
        else
            hkString_snprintf(buf, 200, "%s (%4.1f)", node->name, double(factor) * maximum);
        ::hkOstream_printf(stream, "%-32s", buf);
        for (int i = 0; i < 3; ++i)
            ::hkOstream_printf(stream, "\t");
        if (!active)
            ::hkOstream_printf(stream, "% 12.3f\n", 0.0);
        for (int i = 0; i < 8; ++i) {
            if (int count = node->counts[i]) {
                float scaled = node->values[i] * factor;
                if (count < maximum)
                    scaled = float((double(maximum) / count) * scaled);
                ::hkOstream_printf(stream, --active ? "% 12.3f: " : "% 12.3f\n", double(scaled));
            }
        }
    }
    for (int i = 0; i < node->children.getSize(); ++i)
        writeTree(stream, node->children.m_data[i], depth + 1, factor);
}

// @fnv 0x00cc01a0
static hkOstream& put(hkOstream& os, char c) {
    os.m_writer->write(&c, 1);
    return os;
}

// @fnv 0x00e0c860
static int nameWidth(Node* node, int depth, int spacing, bool partial) {
    int width = hkString_strLen(node->name) + depth * spacing + 8;
    if (!partial || (node->flags & 1)) {
        for (int i = 0; i < node->children.getSize(); ++i) {
            const int child = nameWidth(node->children.m_data[i], depth + 1, spacing, partial);
            if (child > width)
                width = child;
        }
    }
    return width;
}

static void padColumn(hkOstream& line, int used, int depth, int col, const SummaryOptions& opt) {
    if (opt.tabs) {
        put(line, '\t');
    } else {
        const int n = depth * opt.depthStep + opt.column * col - used + opt.width;
        for (int i = 0; i < n; ++i)
            put(line, ' ');
    }
}

// @fnv 0x00e0d2c0
static void showTree(hkOstream* os, Node* node, int depth, int cpus, int spus, SummaryOptions* opt) {
    hkArray<char> text;
    hkOstream line(text);
    const int fields = cpus + spus;
    if (depth) {
        if (opt->partial)
            put(line, opt->selected == node ? opt->closed : ' ');
        for (int i = 0; i < opt->indent * (depth - 1); ++i)
            put(line, ' ');
        if (opt->partial)
            put(line, node->children.getSize() > 0 ? ((node->flags & 1) ? opt->expanded : opt->closed) : ' ');
        int count = 0;
        for (int i = 0; i < fields; ++i)
            count += node->counts[i];
        ::hkOstream_printf(&line, "%s (%i) ", node->name, count);
        float cpuSum = 0, spuSum = 0;
        int cpuCount = 0, spuCount = 0;
        for (int i = 0; i < fields; ++i) {
            padColumn(line, text.getSize(), depth - 1, i, *opt);
            ::hkOstream_printf(&line, "%-6.3f (%i)", double(node->values[i]), node->counts[i]);
            if (i < cpus) {
                cpuSum += node->values[i];
                cpuCount += node->counts[i];
            } else {
                spuSum += node->values[i];
                spuCount += node->counts[i];
            }
        }
        int col = fields;
        if (cpus > 1) {
            padColumn(line, text.getSize(), depth - 1, col++, *opt);
            ::hkOstream_printf(&line, "%-6.3f (%i)", double(cpuSum) / cpus, cpuCount);
        }
        if (spus > 1) {
            padColumn(line, text.getSize(), depth - 1, col, *opt);
            ::hkOstream_printf(&line, "%-6.3f (%i)", double(spuSum) / spus, spuCount);
        }
        os->ProcessAndReturnValue_00cc01c0(text.m_data);
        put(*os, '\n');
    }
    if (!opt->partial || (node->flags & 1))
        for (int i = 0; i < node->children.getSize(); ++i)
            showTree(os, node->children.m_data[i], depth + 1, cpus, spus, opt);
}

// @fnv 0x00e0d640
void __cdecl showFrame(Node* node, int cpus, int spus, hkOstream* os, SummaryOptions* opt) {
    opt->width = nameWidth(node, 0, opt->indent, opt->partial);
    hkArray<char> text;
    hkOstream line(text);
    ::hkOstream_printf(&line, "Timer Name");
    if (cpus > 1 || spus > 0) {
        int col = 0;
        for (int i = 0; i < cpus; ++i) {
            padColumn(line, text.getSize(), 0, col++, *opt);
            ::hkOstream_printf(&line, "Thread %d", i);
        }
        for (int i = 0; i < spus; ++i) {
            padColumn(line, text.getSize(), 0, col++, *opt);
            ::hkOstream_printf(&line, "Spu %d", i);
        }
        if (cpus > 1) {
            padColumn(line, text.getSize(), 0, col++, *opt);
            ::hkOstream_printf(&line, "Average Cpu");
        }
        if (spus > 1) {
            padColumn(line, text.getSize(), 0, col, *opt);
            ::hkOstream_printf(&line, "Average Spu");
        }
    }
    os->ProcessAndReturnValue_00cc01c0(text.m_data);
    ::hkOstream_printf(os, "\n\n");
    showTree(os, node, 0, cpus, spus, opt);
}
}
