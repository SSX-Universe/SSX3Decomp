#include "common.h"
#include "debug.h"
#include "stdio.h"

#ifdef SKIP_ASM
// The channel table (PSP name): the named channels, then free ones.
PRINTCHANNELINFO PRINTchannellist[64] = {
    { "all", 1, 1 },
    { "real", 0, 1 },
    { "alert", 1, 1 },
    { "general", 0, 1 },
    { "memory", 0, 1 },
    { "connection", 0, 1 },
    { "graphics", 0, 1 },
    { "file", 0, 1 },
    { "input", 0, 1 },
    { "system", 0, 1 },
    { "3d", 0, 1 },
    { "font", 0, 1 },
    { "codec", 0, 1 },
    { "math", 0, 1 },
    { "eagl", 0, 1 },
    { "capture", 0, 1 },
};
#else
// The asm build takes the names from INCLUDE_RODATA lines in realcore/system/ps2/threads (retail's piece there
// holds them); literals here would put them in .rodata a second time.
extern char D_00495E58[];
extern char D_00495E60[];
extern char D_00495E68[];
extern char D_00495E70[];
extern char D_00495E78[];
extern char D_00495E80[];
extern char D_00495E90[];
extern char D_00495EA0[];
extern char D_00495EA8[];
extern char D_00495EB0[];
extern char D_00495EB8[];
extern char D_00495EC0[];
extern char D_00495EC8[];
extern char D_00495ED0[];
extern char D_00495ED8[];
extern char D_00495EE0[];

// The channel table (PSP name): the named channels, then free ones.
PRINTCHANNELINFO PRINTchannellist[64] = {
    { D_00495E58, 1, 1 },
    { D_00495E60, 0, 1 },
    { D_00495E68, 1, 1 },
    { D_00495E70, 0, 1 },
    { D_00495E78, 0, 1 },
    { D_00495E80, 0, 1 },
    { D_00495E90, 0, 1 },
    { D_00495EA0, 0, 1 },
    { D_00495EA8, 0, 1 },
    { D_00495EB0, 0, 1 },
    { D_00495EB8, 0, 1 },
    { D_00495EC0, 0, 1 },
    { D_00495EC8, 0, 1 },
    { D_00495ED0, 0, 1 },
    { D_00495ED8, 0, 1 },
    { D_00495EE0, 0, 1 },
};
#endif
int PRINTinitialized = 0; // nonzero once PRINT_init has run

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_movedevice__F11PRINTDEVICEi);
#ifdef SKIP_ASM
void PRINT_movedevice(PRINTDEVICE device, int enable)
{
    PRINTdevicelist[device].enabled = enable;
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_movechannel__F12PRINTCHANNELi);
#ifdef SKIP_ASM
// Switches a channel on or off. Channel 0 means every channel; channel 1 means every channel with real set.
void PRINT_movechannel(PRINTCHANNEL channel, int enable)
{
    int i;

    if (channel == 0) {
        for (i = 0; i < 64; i++) {
            PRINTchannellist[i].enabled = enable != 0;
        }
    } else if (channel == 1) {
        for (i = 0; i < 64; i++) {
            if (PRINTchannellist[i].real) {
                PRINTchannellist[i].enabled = enable != 0;
            }
        }
    } else {
        PRINTchannellist[channel].enabled = enable != 0;
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_init);
#ifdef SKIP_ASM
// Sets up the tables once: every channel and device off, devices 4-7 and channels 14-63 cleared, then channel
// 2 and device 2 on.
void PRINT_init()
{
    int i;

    if (PRINTinitialized == 0) {
        PRINTinitialized = 1;
        for (i = 0; i < 8; i++) {
            PRINTdevicelist[i].enabled = 0;
        }
        for (i = 0; i < 64; i++) {
            PRINTchannellist[i].enabled = 0;
        }
        for (i = 4; i < 8; i++) {
            PRINTdevicelist[i].name = 0;
            PRINTdevicelist[i].func = 0;
        }
        for (i = 14; i < 64; i++) {
            PRINTchannellist[i].name = 0;
            PRINTchannellist[i].real = 0;
        }
        PRINT_setchannelstate((PRINTCHANNEL)2, 1);
        PRINT_setdevicestate((PRINTDEVICE)2, 1);
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_restore__Fv);
#ifdef SKIP_ASM
// Marks the tables as not set up, so the next print sets them up again.
void PRINT_restore()
{
    if (PRINTinitialized != 0) {
        PRINTinitialized = 0;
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

    if (PRINTinitialized == 0) {
        PRINT_init();
    }
    if (PRINTchannellist[channel].enabled) {
        vsprintf(text, format, args);
        for (i = 0; i < 8; i++) {
            if (PRINTdevicelist[i].enabled && PRINTdevicelist[i].func != 0) {
                PRINTdevicelist[i].func(channel, text);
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
    if (PRINTdevicelist[device].func != 0) {
        if (PRINTinitialized == 0) {
            PRINT_init();
        }
        PRINT_movedevice(device, state);
    }
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_getdevicestate__F11PRINTDEVICE);
#ifdef SKIP_ASM
// Whether a device is on.
int PRINT_getdevicestate(PRINTDEVICE device)
{
    if (PRINTinitialized == 0) {
        PRINT_init();
    }
    return PRINTdevicelist[device].enabled;
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_setdevicename__F11PRINTDEVICEPCcPF12PRINTCHANNELPCc_v);
#ifdef SKIP_ASM
// Installs a device's output function.
void PRINT_setdevicename(PRINTDEVICE device, const char* name, void (*func)(PRINTCHANNEL channel, const char* text))
{
    if (PRINTinitialized == 0) {
        PRINT_init();
    }
    PRINTdevicelist[device].name = name;
    PRINTdevicelist[device].func = func;
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_setchannelstate);
#ifdef SKIP_ASM
void PRINT_setchannelstate(PRINTCHANNEL channel, int state)
{
    if (PRINTinitialized == 0) {
        PRINT_init();
    }
    PRINT_movechannel(channel, state);
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_getchannelstate__F12PRINTCHANNEL);
#ifdef SKIP_ASM
// Whether a channel is on.
int PRINT_getchannelstate(PRINTCHANNEL channel)
{
    if (PRINTinitialized == 0) {
        PRINT_init();
    }
    return PRINTchannellist[channel].enabled;
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_setchannelname__F12PRINTCHANNELPCc);
#ifdef SKIP_ASM
void PRINT_setchannelname(PRINTCHANNEL channel, const char* name)
{
    if (PRINTinitialized == 0) {
        PRINT_init();
    }
    PRINTchannellist[channel].name = name;
}
#endif

INCLUDE_ASM("realcore/system/cmn/printstr", PRINT_todevice__F11PRINTDEVICE12PRINTCHANNELPCc);
#ifdef SKIP_ASM
// Passes a string to a print device's function.
void PRINT_todevice(PRINTDEVICE device, PRINTCHANNEL channel, const char* string)
{
    if (!PRINTinitialized) {
        PRINT_init();
    }
    if (PRINTdevicelist[device].func) {
        (device + PRINTdevicelist)->func(channel, string);
    }
}
#endif
