#include "common.h"
#include "sound/speechsys.h"

INCLUDE_ASM("_Unknown/func_002BACF0", GetSpeechVolumeIdentifier__10cSpeechSysiPc);
#ifdef SKIP_ASM
// The retail build has no per-bank speech volume: there is no identifier.
int cSpeechSys::GetSpeechVolumeIdentifier(int channel, char* name)
{
    return -1;
}
#endif
