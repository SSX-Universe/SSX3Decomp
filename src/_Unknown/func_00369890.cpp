#include "common.h"
#include "render/ps2graphicsman.h"

INCLUDE_ASM("_Unknown/func_00369890", InitTextureFiles__12cGraphicsManiPPCc);
#ifdef SKIP_ASM
void cGraphicsMan::InitTextureFiles(int numFiles, const char** files)
{
    mTextureFiles = files;
    mNumTextureFiles = numFiles;
    mNumTexRefs = 0;
}
#endif
