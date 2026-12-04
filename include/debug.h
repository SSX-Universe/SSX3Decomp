#ifndef DEBUG_H
#define DEBUG_H

#include "stdarg.h"

// EA's C debug output library (realcore printstr). Values are unknown.
enum PRINTCHANNEL {};
enum PRINTDEVICE {};

// The C++ helpers in _UnknownLib that switch a channel or device on or off (PSP names).
void PRINT_movedevice(PRINTDEVICE device, int state);
void PRINT_movechannel(PRINTCHANNEL channel, int state);
// printf to print channel 2.
void PRINT_string(const char* format, ...);

extern "C" {
void PRINT_init();
void func_003E5C60();
void PRINT_vstring(PRINTCHANNEL channel, const char* format, va_list args);
// printf to one of the print channels.
void PRINT_string(int channel, const char* format, ...);
void PRINT_setdevicestate(PRINTDEVICE device, int state);
int func_003E5E38(PRINTDEVICE device);
void func_003E5E88(PRINTDEVICE device, int unknown, void (*func)(PRINTCHANNEL channel, const char* text));
void PRINT_setchannelstate(PRINTCHANNEL channel, int state);
// printf to print channel 2.
void DEBUG_trace(const char* format, ...);
// bx library log output; compiled out in retail.
void bxLogPrint(const char* format, ...);
}

#endif /* DEBUG_H */
