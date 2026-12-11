#include "common.h"
#include "_Unknown/keyedrecord.h"

INCLUDE_ASM("_Unknown/func_0026A970", func_0026A970);
#ifdef SKIP_ASM
// Finds the entry whose first word equals key (a list of 16-byte entries: count, then the array), or 0.
extern "C" tKeyedRecord* func_0026A970(tKeyedRecordList* list, int key)
{
    tKeyedRecord* e = list->Records;
    for (int i = 0; i < list->Count; i++, e++) {
        if (e->Key0 == key)
            return e;
    }
    return 0;
}
#endif
