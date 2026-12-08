// Out-of-line copies of the inlines in musicsys.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/cMusicSys.
#include "common.h"
#include "sound/musicsys.h"

INCLUDE_ASM("inline/musicsys_2BACD8", MUSIC_GetDefaultActiveMap__9cMusicSys);
#ifdef SKIP_ASM
unsigned long cMusicSys::MUSIC_GetDefaultActiveMap()
{
    return Unknown400;
}
#endif
