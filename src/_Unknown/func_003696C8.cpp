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
// 90.84%: same behaviour (see docs/problematic_functions.md).
// Looks the first 4 characters of name up in the texture refs; a new name gets a ref, and its texture is added from
// the first texture file that has a shape of that name (-1 if none does).
int cGraphicsMan::GetTextureID(char* name)
{
    char shortName[0x10];
    char* src = name;
    char* dest = shortName;
    if (*src != 0) {
        do {
            *dest++ = *src++;
        } while (*src != 0 && src - name < 4);
    }
    shortName[src - name] = 0;

    tTextureRef* refs = reinterpret_cast<tTextureRef*>(mTexRefs);
    int i;
    for (i = 0; i < mNumTexRefs; i++) {
        if (strcmp(shortName, mTexRefs + i * 0xC + 4) == 0) {
            return refs[i].TextureID;
        }
    }
    strcpy(mTexRefs + mNumTexRefs * 0xC + 4, shortName);
    for (int file = 0; file < mNumTextureFiles; file++) {
        SHAPE* shape = SHAPE_locatez(const_cast<char*>(mTextureFiles[file]), mTexRefs + mNumTexRefs * 0xC + 4);
        if (shape) {
            refs[mNumTexRefs].TextureID = AddTexture(shape, "charshp", static_cast<eGMTexLockType>(0), true, -1);
            return refs[mNumTexRefs++].TextureID;
        }
    }
    refs[mNumTexRefs].TextureID = -1;
    return refs[mNumTexRefs++].TextureID;
}
#endif
