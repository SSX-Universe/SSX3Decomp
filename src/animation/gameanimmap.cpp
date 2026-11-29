#include "common.h"
#include "animation/gameanimmap.h"
#include "ai/rideranim.h"
#include "animation/animdatabase.h"

INCLUDE_ASM("animation/gameanimmap", func_00314DD8);

INCLUDE_ASM("animation/gameanimmap", lookupGAD__12cGameAnimMapUi);
#ifdef SKIP_ASM
int cGameAnimMap::lookupGAD(unsigned int hash)
{
    int low = 0;
    int high = 518;
    while (low < high) {
        int middle = (low + high) / 2;
        int slot = GameAnimSort[middle];
        unsigned int slotHash = GameAnimHashes[slot];
        if (hash == slotHash) {
            return slot;
        }
        if (hash < slotHash) {
            high = middle;
        } else {
            low = middle + 1;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("animation/gameanimmap", setMap__12cGameAnimMapUiG7tAnimID);
#ifdef SKIP_ASM
void cGameAnimMap::setMap(unsigned int hash, tAnimID anim)
{
    int slot = lookupGAD(hash);
    if (slot >= 0) {
        GameAnimMap[slot] = anim;
    }
}
#endif

INCLUDE_ASM("animation/gameanimmap", func_00314F30__12cGameAnimMapiP14cAdfDataSource);

INCLUDE_ASM("animation/gameanimmap", remSource__12cGameAnimMapP14cAdfDataSource);
#ifdef SKIP_ASM
void cGameAnimMap::remSource(cAdfDataSource* source)
{
    for (int i = 0; i < source->getNumAnims(); i++) {
        setMap(source->getHashName(i), D_004A5950);
    }
}
#endif

INCLUDE_ASM("animation/gameanimmap", func_00315070__12cGameAnimMapG7tAnimID);
#ifdef SKIP_ASM
const char* cGameAnimMap::func_00315070(tAnimID anim)
{
    for (int i = 0; i < 518; i++) {
        if (anim == GameAnimMap[i]) {
            return D_0048CFC0[i];
        }
    }
    return D_0048A4C0;
}
#endif

INCLUDE_ASM("animation/gameanimmap", func_003150B0__12cGameAnimMap);
#ifdef SKIP_ASM
// No PSP counterpart; DevvyDont calls it cGameAnimMap::testResolve (see docs/unnamed_symbols.md).
void cGameAnimMap::func_003150B0() {}
#endif

INCLUDE_ASM("animation/gameanimmap", func_003150B8);

INCLUDE_ASM("animation/gameanimmap", func_003150F8);

INCLUDE_ASM("animation/gameanimmap", func_003158B8);

INCLUDE_ASM("animation/gameanimmap", func_003158C0);

INCLUDE_ASM("animation/gameanimmap", func_003158C8);

INCLUDE_ASM("animation/gameanimmap", func_003158D0);

INCLUDE_ASM("animation/gameanimmap", func_003158D8);

INCLUDE_ASM("animation/gameanimmap", func_003158E0);

INCLUDE_ASM("animation/gameanimmap", func_003158E8);

INCLUDE_ASM("animation/gameanimmap", setOrientationOffset__14cRiderAnimBaseRC5tPose);
#ifdef SKIP_ASM
void cRiderAnimBase::setOrientationOffset(const tPose& offset)
{
    OrientationOffset = offset;
}
#endif

INCLUDE_ASM("animation/gameanimmap", func_003159A0);

INCLUDE_ASM("animation/gameanimmap", func_003159A8);

INCLUDE_ASM("animation/gameanimmap", func_003159B8__17tUnknownAnimFlagsi);
#ifdef SKIP_ASM
void tUnknownAnimFlags::func_003159B8(int bit)
{
    unsigned long mask = 1ul << bit;
    unsigned long moved = mask & Unknown0;
    Unknown0 &= ~mask;
    Unknown8 |= moved;
}
#endif

INCLUDE_ASM("animation/gameanimmap", func_003159E8__C17tUnknownAnimFlagsi);
#ifdef SKIP_ASM
bool tUnknownAnimFlags::func_003159E8(int bit) const
{
    unsigned long mask = 1ul << bit;
    return (Unknown0 & mask) != 0;
}
#endif

INCLUDE_ASM("animation/gameanimmap", func_00315A00);
