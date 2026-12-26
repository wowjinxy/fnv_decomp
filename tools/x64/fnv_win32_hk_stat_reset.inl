#include "fnv_win32_hk_stats.h"

// DDF030 and DDF040 reset visited objects, not the command buffer.
// @fnv 0x00ddf030
void FnvHkStats::Collector::beginWalk(int) { seen.clear(); }

// @fnv 0x00ddf040
void FnvHkStats::Collector::endWalk() { seen.clear(); }

// @fnv 0x00ddf050
void FnvHkStats::Collector::clearStream() {
    seen.clear();
    m14.m_iElementCount = 0;
}
