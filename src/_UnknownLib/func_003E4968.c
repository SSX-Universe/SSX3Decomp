#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E4968", CDVD_findentry);
#ifdef SKIP_ASM
extern int cdnamesize[];
extern char* cdnamebuffer[];
int CDVD_findfile(const char* name, unsigned int mode, int* index);

// Looks the name up and gives its entry (name length cdnamesize bytes plus 12 of header; see CDVD_getentry), 0 if
// it isn't there.
char* CDVD_findentry(const char* name)
{
    int index;
    if (CDVD_findfile(name, 0, &index)) {
        return cdnamebuffer[0] + (index - 1) * (cdnamesize[0] + 0xC);
    }
    return 0;
}
#endif
