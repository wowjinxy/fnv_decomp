#include "havok/hkpSerializedAgentNnEntry.h"

// DFC400 probes the loaded vptr without rebuilding the stride. DFC3E0
// and DFC380 finish and clean the same storage, without freeing it.
void* __cdecl getVtablehkpSerializedAgentNnEntry()
{
    return systemTable<hkpSerializedAgentNnEntry>();
}
Agg6 g_0126b510 = systemInfo<hkpSerializedAgentNnEntry>(
    "hkpSerializedAgentNnEntry", getVtablehkpSerializedAgentNnEntry());
