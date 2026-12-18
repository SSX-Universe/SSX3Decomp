// Out-of-line copy of cConsoleConfig's inline destructor (see src/inline/README.md), after inline/menu_2D39F8's
// copies, which hold the cPS2ConsoleConfig one. util/consoleconfig.h through #pragma implementation; retail's util
// unity object emitted them (the PSP map has both destructors among all_in_one_util.obj's inline copies). The
// .rodata entry is the vtable, then the header-inline literal block (REVISIT, see docs/notes/unit_link.md).
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "consoleconfig.h"
#endif
#include "util/consoleconfig.h"

INCLUDE_ASM("inline/consoleconfig_2D4030", _$_14cConsoleConfig);

INCLUDE_RODATA("inline/consoleconfig_2D4030", _vt$14cConsoleConfig);
