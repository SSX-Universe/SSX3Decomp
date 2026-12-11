#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003C5538", SNDSYS_getoutputmodename);
#ifdef SKIP_ASM
extern char D_004958C8[];
extern char D_004958D0[];
extern char D_004958D8[];
extern char D_004958E0[];
extern char D_004958E8[];
extern char D_004958F0[];
extern char D_004958F8[];
extern char D_00495910[];
extern char D_00495920[];

int SNDSYS_getoutputmodename(unsigned int id, char** name)
{
    switch (id) {
    case 0:
        *name = D_004958C8;
        break;
    case 1:
        *name = D_004958D0;
        break;
    case 2:
        *name = D_004958D8;
        break;
    case 3:
        *name = D_004958E0;
        break;
    case 4:
        *name = D_004958E8;
        break;
    case 5:
        *name = D_004958F0;
        break;
    case 6:
        *name = D_004958F8;
        break;
    case 7:
        *name = D_00495910;
        break;
    case 8:
        *name = D_00495920;
        break;
    default:
        return -5;
    }
    return 0;
}
#endif
