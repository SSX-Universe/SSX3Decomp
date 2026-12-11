#include "common.h"
#include "_Unknown/keyedrecord.h"

INCLUDE_ASM("_Unknown/func_0026A920", func_0026A920);
#ifdef SKIP_ASM
// Finds the entry whose first two words equal key0 and key1 (see func_0026A970), or 0.
extern "C" tKeyedRecord* func_0026A920(tKeyedRecordList* list, int key0, int key1)
{
    tKeyedRecord* e = list->Records;
    for (int i = 0; i < list->Count; i++, e++) {
        if (e->Key0 == key0 && e->Key1 == key1)
            return e;
    }
    return 0;
}
#endif
