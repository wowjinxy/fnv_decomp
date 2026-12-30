#pragma once
#include "fnv_x86_bool_settings.h"

namespace FnvSubtitle {
// 008C1BC0 receives the actor in ECX. Some callers use partial local
// actor views; keep them opaque until the check in the real actor unit.
bool __fastcall ActorOverride(const void* actor);
}
