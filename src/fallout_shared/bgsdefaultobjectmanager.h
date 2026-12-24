// Names of nested/template specializations use the canonical generator identifier mapping.
#ifndef FNV_BGSDEFAULTOBJECTMANAGER_H
#define FNV_BGSDEFAULTOBJECTMANAGER_H

#include "layout_support.h"
#include "../../include/TESForm.h"
#include "../../include/DEFAULT_OBJECT.h"
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 8
FNV_STATIC_ASSERT(sizeof(BGSDefaultObjectManager) == 160);
#endif
#line 9
FNV_STATIC_ASSERT(offsetof(BGSDefaultObjectManager, m_apDefaultObjects) == 24);
#endif
