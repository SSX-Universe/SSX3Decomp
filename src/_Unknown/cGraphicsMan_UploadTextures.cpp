#include "common.h"
#include "render/graphicsman.h"

INCLUDE_ASM("_Unknown/cGraphicsMan_UploadTextures", UploadTextures__12cGraphicsMan);
#ifdef SKIP_ASM
void cGraphicsMan::UploadTextures()
{
    PlatformUploadTextures();
}
#endif
