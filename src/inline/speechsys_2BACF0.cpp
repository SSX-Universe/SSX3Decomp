// Out-of-line copies of the inlines in speechsys.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow inline/musicsys_2BAC30.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "speechsys.h"
#endif
#include "sound/speechsys.h"

INCLUDE_ASM("inline/speechsys_2BACF0", GetSpeechVolumeIdentifier__10cSpeechSysiPc);

INCLUDE_ASM("inline/speechsys_2BACF0", UpdateSpeechVolume__10cSpeechSysiii);

INCLUDE_ASM("inline/speechsys_2BACF0", func_002BAD00__FPci);
#ifdef SKIP_ASM
// Returns the address of the 0x14-byte element at +0x158.
char* func_002BAD00(char* self, int index)
{
    return self + 0x158 + index * 0x14;
}
#endif
