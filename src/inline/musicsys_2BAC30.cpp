// Out-of-line copies of the inlines in musicsys.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_002BA920.
#include "common.h"
#include "sound/musicsys.h"

INCLUDE_ASM("inline/musicsys_2BAC30", MUSIC_Current__9cMusicSys);
#ifdef SKIP_ASM
tUnknownMusicStream* cMusicSys::MUSIC_Current()
{
    return Unknown408;
}
#endif
