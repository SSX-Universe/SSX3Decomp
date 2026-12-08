#include "common.h"

class cSpeechSys;

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A37A8[] = "%.*s";
#endif

// The speech system's config file ("data/config/speech.inf", at D_00483288 + 0x10 in an unplaced .rodata piece)
// and the speech system instance (no source names).
extern char D_00483288[];
const char* D_004A37B0 = D_00483288 + 0x10;
cSpeechSys* D_004A37B4 = 0;

INCLUDE_ASM("_Unknown/func_002AE4C0", func_002AE4C0);
