#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003E5FF0", PRINT_todevice);
#ifdef SKIP_ASM
typedef struct {
    const char* name;
    void (*func)(int channel, const char* text);
    int Unknown8;
} PRINTDEVICEINFO;

extern PRINTDEVICEINFO PRINTdevicelist[];
extern int PRINTinitialized[];
void PRINT_init(void);

// Passes text to a print device's function.
void PRINT_todevice(int device, int channel, const char* text)
{
    if (!PRINTinitialized[0]) {
        PRINT_init();
    }
    if (PRINTdevicelist[device].func) {
        (device + PRINTdevicelist)->func(channel, text);
    }
}
#endif
