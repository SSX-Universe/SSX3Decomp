// Out-of-line copies of the inlines in speechsys.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_002BACE8.
#include "common.h"
#include "sound/speechsys.h"

INCLUDE_ASM("inline/speechsys_2BACF0", GetSpeechVolumeIdentifier__10cSpeechSysiPc);
#ifdef SKIP_ASM
// The retail build has no per-bank speech volume: there is no identifier.
int cSpeechSys::GetSpeechVolumeIdentifier(int channel, char* name)
{
    return -1;
}
#endif

INCLUDE_ASM("inline/speechsys_2BACF0", UpdateSpeechVolume__10cSpeechSysiii);
#ifdef SKIP_ASM
float* cSpeechSys::UpdateSpeechVolume(int channel, int identifier, int unknown2)
{
    return 0;
}
#endif
