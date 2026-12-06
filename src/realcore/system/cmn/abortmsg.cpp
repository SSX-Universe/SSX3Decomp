#include "common.h"
#include "abortmsg.h"
#include "debug.h"
#include "realexit.h"
#include "stdarg.h"
#include "stdio.h"

extern void (*D_00450DD8)(const char* format, ...); // the abort message handler
extern const char* D_0045100C;                     // the source file SYSTEM_abortmessage reports, or NULL
extern int D_00451010;                             // and its line

INCLUDE_ASM("realcore/system/cmn/abortmsg", REAL_abortmessage);
#ifdef SKIP_ASM
void REAL_abortmessage(const char* format, ...)
{
    char message[0x200];
    va_list args;

    if (format != 0) {
        va_start(args, format);
        vsprintf(message, format, args);
        va_end(args);
    } else {
        message[0] = 0;
    }
    D_00450DD8("%s", message);
}
#endif

INCLUDE_ASM("realcore/system/cmn/abortmsg", SYSTEM_abortmessage);
#ifdef SKIP_ASM
void SYSTEM_abortmessage(const char* format, ...)
{
    char message[0x200];
    va_list args;

    if (format != 0) {
        va_start(args, format);
        vsprintf(message, format, args);
        va_end(args);
    } else {
        message[0] = 0;
    }
    PRINT_string(2, "ERROR: %s", message);
    if (D_0045100C != 0) {
        PRINT_string(2, "FILE %s LINE %d\n", D_0045100C, D_00451010);
    }
    REAL_exit();
}
#endif

INCLUDE_RODATA("realcore/system/cmn/abortmsg", D_00495EE8);

INCLUDE_RODATA("realcore/system/cmn/abortmsg", D_00495EF0);

INCLUDE_RODATA("realcore/system/cmn/abortmsg", D_00495F00);

