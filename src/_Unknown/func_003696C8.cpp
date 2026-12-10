#include "common.h"
#include "render/ps2graphicsman.h"
#include "ai/rideranim.h"
#include "shape.h"
#include "string.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A41A0[] = "charshp";
#endif

INCLUDE_ASM("_Unknown/func_003696C8", GetTextureID__12cGraphicsManPc);
#ifdef SKIP_ASM
// Looks the first 4 characters of name up in the texture refs; a new name gets a ref, and its texture is added from
// the first texture file that has a shape of that name (-1 if none does).
int cGraphicsMan::GetTextureID(char* name)
{
    char shortName[0x10];
    char* src = name;
    if (*src != 0) {
        char* dest = shortName;
        do {
            *dest++ = *src++;
        } while (*src != 0 && src - name < 4);
    }
    shortName[src - name] = 0;
    for (int i = 0; i < mNumTexRefs; i++) {
        if (strcmp(shortName, mTexRefs[i].Name) == 0) {
            return mTexRefs[i].TextureID;
        }
    }
    strcpy(mTexRefs[mNumTexRefs].Name, shortName);
    for (int file = 0; file < mNumTextureFiles; file++) {
        SHAPE* shape = SHAPE_locatez(const_cast<char*>(mTextureFiles[file]), mTexRefs[mNumTexRefs].Name);
        if (shape) {
            mTexRefs[mNumTexRefs].TextureID = AddTexture(shape, "charshp", GM_TEXTYPE_DYNAMIC, true, -1);
            return mTexRefs[mNumTexRefs++].TextureID;
        }
    }
    mTexRefs[mNumTexRefs].TextureID = -1;
    return mTexRefs[mNumTexRefs++].TextureID;
}
#endif
