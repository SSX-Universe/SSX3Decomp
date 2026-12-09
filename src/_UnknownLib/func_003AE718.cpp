#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003AE718", func_003AE718);
#ifdef SKIP_ASM
// From func_003AF258.cpp: a table of records sorted by their key word.
struct tUnknownKeyRecord;
struct tUnknownKeyTable;
tUnknownKeyRecord* func_003AF258(tUnknownKeyTable* table, unsigned int key);

// An RCMP object that looks a record up in its key table (name unknown).
struct tUnknownKeyHolder {
    char Unknown00[0x44];
    unsigned int Unknown44; // the key, when Unknown74 is set
    float Unknown48;        // the key as a float otherwise
    char Unknown4C[0x24];
    tUnknownKeyTable* Unknown70;
    int Unknown74;
};

// Finds the record in the key table (0 when there is no table) for the key at 0x44, or for the float at 0x48.
extern "C" tUnknownKeyRecord* func_003AE718(tUnknownKeyHolder* self)
{
    if (self->Unknown70 != 0) {
        if (self->Unknown74 != 0) {
            return func_003AF258(self->Unknown70, self->Unknown44);
        } else {
            return func_003AF258(self->Unknown70, (unsigned int)self->Unknown48);
        }
    }
    return 0;
}
#endif
