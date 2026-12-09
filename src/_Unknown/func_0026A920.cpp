#include "common.h"

struct tUnknown0026A920Entry {
    int Unknown00;
    int Unknown04;
    int Unknown08;
    int Unknown0C;
};

struct tUnknown0026A920List {
    int count;
    tUnknown0026A920Entry* entries;
};

INCLUDE_ASM("_Unknown/func_0026A920", func_0026A920);
#ifdef SKIP_ASM
// Finds the entry whose first two words equal key0 and key1 (see func_0026A970), or 0.
extern "C" tUnknown0026A920Entry* func_0026A920(tUnknown0026A920List* list, int key0, int key1)
{
    tUnknown0026A920Entry* e = list->entries;
    for (int i = 0; i < list->count; i++, e++) {
        if (e->Unknown00 == key0 && e->Unknown04 == key1)
            return e;
    }
    return 0;
}
#endif
