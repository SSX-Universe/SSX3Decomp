#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E5F98", PRINT_setchannelname);
#ifdef SKIP_ASM
// One print channel (PSP type; debug.h has it, but that header is C++ only).
typedef struct {
    const char* name;
    unsigned int enabled : 1;
    unsigned int real : 1;
    unsigned int pad : 30;
} PRINTCHANNELINFO;

extern PRINTCHANNELINFO PRINTchannellist[];
extern int PRINTinitialized[];
void PRINT_init();

void PRINT_setchannelname(int channel, const char* name)
{
    if (PRINTinitialized[0] == 0) {
        PRINT_init();
    }
    PRINTchannellist[channel].name = name;
}
#endif
