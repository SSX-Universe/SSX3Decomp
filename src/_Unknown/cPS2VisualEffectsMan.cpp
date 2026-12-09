#include "common.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3B88[] = "Plants";
char D_004A3B90[] = "Shadow";
char D_004A3B98[] = "Flags";
char D_004A3BA0[] = "Tube";
#endif

INCLUDE_ASM("_Unknown/cPS2VisualEffectsMan", __20cPS2VisualEffectsMan);

INCLUDE_ASM("_Unknown/cPS2VisualEffectsMan", _$_20cPS2VisualEffectsMan);

INCLUDE_ASM("_Unknown/cPS2VisualEffectsMan", update__20cPS2VisualEffectsMan);

INCLUDE_ASM("_Unknown/cPS2VisualEffectsMan", render__20cPS2VisualEffectsMan);
