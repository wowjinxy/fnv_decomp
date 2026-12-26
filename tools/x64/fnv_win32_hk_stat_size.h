#pragma once
// D06F80 forwards the pointer and requested byte count to allocator slot +2c.
extern "C" int __cdecl hkStatisticsCollector_getAllocatedSize(const void* p, int size);
