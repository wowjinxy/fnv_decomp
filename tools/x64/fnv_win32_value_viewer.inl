#include "fnv_win32_value_node.h"
#include "NiViewerStrings.h"

void BSValueNode::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiNode::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title("BSValueNode"));
    AppendViewerString(*strings, NiGetViewerString_00a7d4d0("Value", value));
    if (flags & 1)
        AppendViewerString(*strings, NiGetViewerString_00a7d5e0("Billboard", "true"));
}
