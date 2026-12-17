#ifndef DEBUG_H
#define DEBUG_H

#include "stdarg.h"

// EA's C debug output library (realcore printstr). Values are unknown.
enum PRINTCHANNEL {};

// One print channel (PSP type; the table is PRINTchannellist, 64 of them).
struct PRINTCHANNELINFO {
    /* 0x0 */ const char* name;
    /* 0x4 */ unsigned int enabled : 1;
    /* 0x4 */ unsigned int real : 1; // PRINT_movechannel(1, ...) switches only the channels with this set
    /* 0x4 */ unsigned int pad : 30;
};

// The print devices (PSP names and values).
enum PRINTDEVICE {
    PRINT_NULL = 0,
    PRINT_CONSOLE = 1,
    PRINT_DEBUGGER = 2,
    PRINT_LOGFILE = 3,
    PRINT_USER_DEVICE = 4,
};

// One print device (PSP layout). Size 0xC.
struct PRINTDEVICEINFO {
    /* 0x0 */ const char* name;
    /* 0x4 */ void (*func)(PRINTCHANNEL channel, const char* text); // PSP PRINTFUNCTION; PRINT_vstring calls it
    /* 0x8 */ unsigned int enabled : 1;
    /* 0x8 */ unsigned int pad : 31;
};

// The device table, 8 entries (PSP name).
extern PRINTDEVICEINFO PRINTdevicelist[];
// The channel table, 64 entries (PSP name).
extern PRINTCHANNELINFO PRINTchannellist[];

// The C++ helpers in _UnknownLib that switch a channel or device on or off (PSP names).
void PRINT_movedevice(PRINTDEVICE device, int enable);
void PRINT_movechannel(PRINTCHANNEL channel, int enable);
// C++ linkage too (no PSP map names to say otherwise).
int PRINT_getchannelstate(PRINTCHANNEL channel);
void PRINT_setchannelname(PRINTCHANNEL channel, const char* name);
void PRINT_todevice(PRINTDEVICE device, PRINTCHANNEL channel, const char* string);
void PRINT_restore();
int PRINT_getdevicestate(PRINTDEVICE device);
void PRINT_setdevicename(PRINTDEVICE device, const char* name, void (*func)(PRINTCHANNEL channel, const char* text));
// printf to print channel 2.
void PRINT_string(const char* format, ...);

extern "C" {
void PRINT_init();
void PRINT_vstring(PRINTCHANNEL channel, const char* format, va_list args);
// printf to one of the print channels.
void PRINT_string(int channel, const char* format, ...);
void PRINT_setdevicestate(PRINTDEVICE device, int state);
void PRINT_setchannelstate(PRINTCHANNEL channel, int state);
// printf to print channel 2.
void DEBUG_trace(const char* format, ...);
// bx library log output; compiled out in retail.
void bxLogPrint(const char* format, ...);
}

#endif /* DEBUG_H */
