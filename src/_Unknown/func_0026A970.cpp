#include "common.h"

struct tUnknown0026A970Entry {
    int Unknown00;
    int Unknown04;
    int Unknown08;
    int Unknown0C;
};

struct tUnknown0026A970List {
    int count;
    tUnknown0026A970Entry* entries;
};

INCLUDE_ASM("_Unknown/func_0026A970", func_0026A970);
#ifdef SKIP_ASM
// Finds the entry whose first word equals key (a list of 16-byte entries: count, then the array), or 0.
extern "C" tUnknown0026A970Entry* func_0026A970(tUnknown0026A970List* list, int key)
{
    tUnknown0026A970Entry* e = list->entries;
    for (int i = 0; i < list->count; i++, e++) {
        if (e->Unknown00 == key)
            return e;
    }
    return 0;
}
#endif
