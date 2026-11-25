#include "common.h"
#include "util/consoleconfig.h"
#include "bx/memman.h"

INCLUDE_ASM("util/consoleconfig", cConsoleConfig_setTimeString);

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

