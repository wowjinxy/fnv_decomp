// PC diagnostic data. These are direct character arrays, not pointer slots.
#include "fnv_program_flow.h"

namespace SaveMessages {
const char SizeWithForm[] = "GetSaveSize(): %-5i for form %08X %s with flags %08X ending at line %i in file %s";
const char Size[] = "GetSaveSize(): %-5i ending at line %i in file %s";
const char WriteWithForm[] = "SaveGame(): %-5i for form %08X %s with flags %08X ending at line %i in file %s";
const char Write[] = "SaveGame(): %-5i ending at line %i in file %s";
}
