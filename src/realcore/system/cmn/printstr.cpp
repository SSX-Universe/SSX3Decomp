#include "common.h"
#include "debug.h"
#include "stdio.h"

// A print channel. Size 0x8.
struct tUnknownPrintChannel {
    /* 0x0 */ int Unknown00;
    /* 0x4 */ unsigned int enabled : 1;
    /* 0x4 */ unsigned int Unknown04_1 : 1; // PRINT_movechannel(1, ...) switches only the channels with this set
};

// An output device. Size 0xC.
struct tUnknownPrintDevice {
    /* 0x0 */ int Unknown00;
    /* 0x4 */ void (*func)(PRINTCHANNEL channel, const char* text);
    /* 0x8 */ unsigned int enabled : 1;
};

extern tUnknownPrintChannel D_00450E08[64];
extern int D_00451008; // nonzero once PRINT_init has run
extern tUnknownPrintDevice D_00451250[8];

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_init);
#ifdef SKIP_ASM
// Sets up the tables once: every channel and device off, devices 4-7 and channels 14-63 cleared, then channel
// 2 and device 2 on.
void PRINT_init()
{
    int i;

    if (D_00451008 == 0) {
        D_00451008 = 1;
        for (i = 0; i < 8; i++) {
            D_00451250[i].enabled = 0;
        }
        for (i = 0; i < 64; i++) {
            D_00450E08[i].enabled = 0;
        }
        for (i = 4; i < 8; i++) {
            D_00451250[i].Unknown00 = 0;
            D_00451250[i].func = 0;
        }
        for (i = 14; i < 64; i++) {
            D_00450E08[i].Unknown00 = 0;
            D_00450E08[i].Unknown04_1 = 0;
        }
        PRINT_setchannelstate((PRINTCHANNEL)2, 1);
        PRINT_setdevicestate((PRINTDEVICE)2, 1);
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", func_003E5C60);
#ifdef SKIP_ASM
// Marks the tables as not set up, so the next print sets them up again.
void func_003E5C60()
{
    if (D_00451008 != 0) {
        D_00451008 = 0;
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_vstring);
#ifdef SKIP_ASM
// Formats the text and hands it to every enabled device, if the channel is on.
void PRINT_vstring(PRINTCHANNEL channel, const char* format, va_list args)
{
    char text[0x2000];
    int i;

    if (D_00451008 == 0) {
        PRINT_init();
    }
    if (D_00450E08[channel].enabled) {
        vsprintf(text, format, args);
        for (i = 0; i < 8; i++) {
            if (D_00451250[i].enabled && D_00451250[i].func != 0) {
                D_00451250[i].func(channel, text);
            }
        }
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_string);
#ifdef SKIP_ASM
void PRINT_string(int channel, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    PRINT_vstring((PRINTCHANNEL)channel, format, args);
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_string__FPCce);
#ifdef SKIP_ASM
void PRINT_string(const char* format, ...)
{
    va_list args;
    va_start(args, format);
    PRINT_vstring((PRINTCHANNEL)2, format, args);
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_setdevicestate);
#ifdef SKIP_ASM
void PRINT_setdevicestate(PRINTDEVICE device, int state)
{
    if (D_00451250[device].func != 0) {
        if (D_00451008 == 0) {
            PRINT_init();
        }
        PRINT_movedevice(device, state);
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", func_003E5E38);
#ifdef SKIP_ASM
// Whether a device is on.
int func_003E5E38(PRINTDEVICE device)
{
    if (D_00451008 == 0) {
        PRINT_init();
    }
    return D_00451250[device].enabled;
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", func_003E5E88);
#ifdef SKIP_ASM
// Installs a device's output function.
void func_003E5E88(PRINTDEVICE device, int unknown, void (*func)(PRINTCHANNEL channel, const char* text))
{
    if (D_00451008 == 0) {
        PRINT_init();
    }
    D_00451250[device].Unknown00 = unknown;
    D_00451250[device].func = func;
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_setchannelstate);
#ifdef SKIP_ASM
void PRINT_setchannelstate(PRINTCHANNEL channel, int state)
{
    if (D_00451008 == 0) {
        PRINT_init();
    }
    PRINT_movechannel(channel, state);
}
#endif
