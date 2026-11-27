#include "common.h"
#include "util/consoleconfig.h"
#include "bx/memman.h"
#include "util/bxustr.h"

INCLUDE_ASM("util/consoleconfig", setTimeString__14cConsoleConfigPUsiiii18eConsoleTimeFormat);
#ifdef SKIP_ASM
void cConsoleConfig::setTimeString(unsigned short* dest, int size, int hour, int minute, int second,
                                   eConsoleTimeFormat format)
{
    unsigned short buffer[32];
    switch (format) {
    case kConsoleTime24Hour:
        sprintf(buffer, "%02d:%02d:%02d", hour, minute, second);
        break;
    case kConsoleTime12Hour:
        if (hour < 12) {
            sprintf(buffer, "%02d:%02d:%02d AM", hour, minute, second);
        } else {
            // Retail bug: 12 prints as 0 and later hours print as negative numbers.
            sprintf(buffer, "%02d:%02d:%02d PM", hour % 13 - 12, minute, second);
        }
        break;
    }
    func_002C25B8(dest, buffer, size);
}
#endif

INCLUDE_ASM("util/consoleconfig", func_002C7038);

INCLUDE_ASM("util/consoleconfig", func_002C7100);

INCLUDE_ASM("util/consoleconfig", func_002C7160);

INCLUDE_ASM("util/consoleconfig", func_002C71C0);

INCLUDE_ASM("util/consoleconfig", func_002C7208);

INCLUDE_ASM("util/consoleconfig", func_002C7260);

INCLUDE_ASM("util/consoleconfig", func_002C7328);

INCLUDE_ASM("util/consoleconfig", func_002C73C0);

INCLUDE_ASM("util/consoleconfig", construct__14cConsoleConfig);
#ifdef SKIP_ASM
cConsoleConfig* cConsoleConfig::construct()
{
    return new ("cPS2ConsoleConfig", 0, 0) cPS2ConsoleConfig;
}
#endif

INCLUDE_RODATA("util/consoleconfig", D_00486500);

INCLUDE_RODATA("util/consoleconfig", D_00486510);

INCLUDE_RODATA("util/consoleconfig", D_00486528);

INCLUDE_RODATA("util/consoleconfig", D_00486540);

INCLUDE_RODATA("util/consoleconfig", D_00486550);

INCLUDE_RODATA("util/consoleconfig", D_00486560);

INCLUDE_ASM("util/consoleconfig", __17cPS2ConsoleConfig);

