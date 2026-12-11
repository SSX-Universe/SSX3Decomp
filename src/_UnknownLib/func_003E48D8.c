#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E48D8", CDVD_getentry);
#ifdef SKIP_ASM
typedef struct {
    int Unknown0;
    int Unknown4;
    int Unknown8;
    char UnknownC[4]; // the name, cdnamesize bytes
} tUnknown00519C78;

extern int cdnamesize[];
extern char* cdnamebuffer[];
char* strncpy(char* dest, const char* src, unsigned int count);

// Copies out one entry's name and values; index is from 1.
int CDVD_getentry(int index, char* name, int* first, int* second)
{
    int size = cdnamesize[0];
    tUnknown00519C78* entry = (tUnknown00519C78*)(cdnamebuffer[0] + (index - 1) * (size + 0xC));
    if (name) {
        strncpy(name, entry->UnknownC, size);
    }
    if (first) {
        *first = entry->Unknown8;
    }
    if (second) {
        *second = entry->Unknown4;
    }
    return entry->Unknown8;
}
#endif
