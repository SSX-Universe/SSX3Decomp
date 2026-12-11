#include "common.h"
#include "abortmsg.h"
#include "debug.h"
#include "realexit.h"
#include "stdarg.h"
#include "stdio.h"

extern void (*REALabortmessage)(const char* format, ...); // the abort message handler
extern const char* REALabortfilename;                     // the source file SYSTEM_abortmessage reports, or NULL
extern int REALabortlinenum;                             // and its line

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
    REALabortmessage("%s", message);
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
    if (REALabortfilename != 0) {
        PRINT_string(2, "FILE %s LINE %d\n", REALabortfilename, REALabortlinenum);
    }
    REAL_exit();
}
#endif

INCLUDE_RODATA("realcore/system/cmn/abortmsg", D_00495EE8);

INCLUDE_RODATA("realcore/system/cmn/abortmsg", D_00495EF0);

INCLUDE_RODATA("realcore/system/cmn/abortmsg", D_00495F00);

INCLUDE_RODATA("realcore/system/cmn/abortmsg", D_00495F18);

INCLUDE_RODATA("realcore/system/cmn/abortmsg", D_00495F20);

INCLUDE_RODATA("realcore/system/cmn/abortmsg", D_00495F30);

INCLUDE_RODATA("realcore/system/cmn/abortmsg", D_00495F48);

INCLUDE_RODATA("realcore/system/cmn/abortmsg", D_00495F68);

INCLUDE_RODATA("realcore/system/cmn/abortmsg", D_00495F78);

INCLUDE_RODATA("realcore/system/cmn/abortmsg", D_00495F88);

INCLUDE_RODATA("realcore/system/cmn/abortmsg", D_00495F98);

INCLUDE_RODATA("realcore/system/cmn/abortmsg", D_00495FB0);

