// D138A0: __cdecl, sweep passed on the stack; only the second handle
// is checked for a marker. Input lists end in a 0xffff X sentinel.
void __cdecl hkp3AxisSweep::collide1Axis(const hkp3AxisSweep*, const Node* a, int count,
                                        hkArray<BroadPhaseCastCollector>& pairs) {
    for (; count > 1; --count, ++a) {
        for (auto* b = a + 1; b->m_usValue08 < a->m_usValue0A; ++b) {
            if (!sweepOverlapsYZ(*a, *b) || (b->unk0C & 1)) continue;
            appendSweepPair(pairs, reinterpret_cast<hkpBroadPhaseHandle*>(a->unk0C),
                            reinterpret_cast<hkpBroadPhaseHandle*>(b->unk0C));
        }
    }
}

// D13620: __thiscall. Equal starts select A; in either branch the first
// output handle belongs to list A. Markers are possible only in list B.
void hkp3AxisSweep::collide1Axis(const Node* a, int na, const Node* b, int nb, int mode,
                                hkArray<BroadPhaseCastCollector>& pairs) {
    auto emit = [&](const Node& x, const Node& y) {
        if (!sweepOverlapsYZ(x, y)) return;
        auto* first = reinterpret_cast<hkpBroadPhaseHandle*>(x.unk0C);
        if (!(y.unk0C & 1)) {
            appendSweepPair(pairs, first, reinterpret_cast<hkpBroadPhaseHandle*>(y.unk0C));
        } else if (mode != 1) {
            auto& list = reinterpret_cast<FnvSweepMarker*>(m_markerBase + (y.unk0C & ~1u))->overlaps;
            updateSweepMarker(list, static_cast<unsigned short>(first->m_id), mode == 0);
        }
    };
    for (;;) {
        if (a->m_usValue08 <= b->m_usValue08) {
            for (auto* other = b; other->m_usValue08 < a->m_usValue0A; ++other)
                emit(*a, *other);
            ++a;
            if (--na <= 0) break;
        } else {
            for (auto* other = a; other->m_usValue08 < b->m_usValue0A; ++other)
                emit(*other, *b);
            ++b;
            if (--nb <= 0) break;
        }
    }
}
