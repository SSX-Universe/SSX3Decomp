#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "rideranim.h"
#endif
#include "animation/gameanimmap.h"
#include "bx/hashname.h"
#include <stdlib.h>
#include <string.h>
#include "ai/rideranim.h"
#include "animation/animdatabase.h"
#include "worldpainter/worldpainterlayer.h"

#ifdef SKIP_ASM
// The unit's own file static: a region type with every bit set (layer 0xFF, id 0xFFFFFF), the same as
// online/lobbyman's, but written with a layer of -1 (retail loads -1 and masks it). No source name; a
// descriptive placeholder (docs/unnamed_symbols.md).
static tWorldPainterRegionType UnknownInvalidRegionType(-1, 0xFFFFFF);
#endif

#include "cfm_sav.h"

INCLUDE_ASM("animation/gameanimmap", __12cGameAnimMap);
#ifdef SKIP_ASM
cGameAnimMap::cGameAnimMap()
{
    TheGameAnimMap = this;
}
#endif

INCLUDE_ASM("animation/gameanimmap", _$_12cGameAnimMap);
#ifdef SKIP_ASM
cGameAnimMap::~cGameAnimMap()
{
    TheGameAnimMap = 0;
}
#endif

INCLUDE_ASM("animation/gameanimmap", initMap__12cGameAnimMap);
#ifdef SKIP_ASM
void cGameAnimMap::initMap()
{
    for (int i = 0; i < kGAD_Num; i++) {
        GameAnimHashes[i] = GetHashValue32(GameAnimNames[i]);
        GameAnimSort[i] = i;
    }
    gameanimcmphack = GameAnimHashes;
    qsort(GameAnimSort, kGAD_Num, sizeof(GameAnimSort[0]), func_00314D60);
    gameanimcmphack = 0;
    memset(GameAnimMap, -1, sizeof(GameAnimMap));
}
#endif

INCLUDE_ASM("animation/gameanimmap", lookupGAD__12cGameAnimMapUi);
#ifdef SKIP_ASM
int cGameAnimMap::lookupGAD(unsigned int hash)
{
    int low = 0;
    int high = kGAD_Num;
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

INCLUDE_ASM("animation/gameanimmap", addSource__12cGameAnimMapiP14cAdfDataSource);
#ifdef SKIP_ASM
// Filling the ID through a reference gives retail's read-modify-write of both bit-fields.
static inline void setAnimID(tAnimID& id, int sourceID, int animID)
{
    id.SourceID = sourceID;
    id.AnimID = animID;
}

void cGameAnimMap::addSource(int sourceID, cAdfDataSource* source)
{
    for (int i = 0; i < source->getNumAnims(); i++) {
        tAnimID anim;
        setAnimID(anim, sourceID, i);
        setMap(source->getHashName(i), anim);
    }
}
#endif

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
    for (int i = 0; i < kGAD_Num; i++) {
        if (anim == GameAnimMap[i]) {
            return GameAnimNames[i];
        }
    }
    return D_0048A4C0;
}
#endif

INCLUDE_ASM("animation/gameanimmap", testResolve__12cGameAnimMap);
#ifdef SKIP_ASM
// PSP name: the PSP class has a void testResolve() after remSource; it is empty on the PS2.
void cGameAnimMap::testResolve() {}
#endif

INCLUDE_ASM("animation/gameanimmap", func_003150B8__FPce);
#ifdef SKIP_ASM
char* func_003150B8(char* buffer, ...)
{
    return buffer;
}
#endif

INCLUDE_ASM("animation/gameanimmap", func_003150F8);
#ifdef SKIP_ASM
// The static initialiser, which GCC builds from the region type above and cfm_sav.h's colours. Its symbol
// and its $I stub (func_00315A00) get these names through config/static_inits.txt.
#endif

INCLUDE_ASM("animation/gameanimmap", getFrameRateFactor__C14cRiderAnimBase);
#ifdef SKIP_ASM
float cRiderAnimBase::getFrameRateFactor() const
{
    return FrameRateFactor;
}
#endif

INCLUDE_ASM("animation/gameanimmap", getGraftingMask__C14cRiderAnimBase);
#ifdef SKIP_ASM
unsigned long cRiderAnimBase::getGraftingMask() const
{
    return GraftingMask;
}
#endif

INCLUDE_ASM("animation/gameanimmap", getOrientationOffset__C14cRiderAnimBase);
#ifdef SKIP_ASM
const tPose& cRiderAnimBase::getOrientationOffset() const
{
    return OrientationOffset;
}
#endif

INCLUDE_ASM("animation/gameanimmap", isFlipped__C14cRiderAnimBase);
#ifdef SKIP_ASM
bool cRiderAnimBase::isFlipped() const
{
    return IsFlipped;
}
#endif

INCLUDE_ASM("animation/gameanimmap", setIsFlipped__14cRiderAnimBaseb);
#ifdef SKIP_ASM
// Out-of-line copy of cRiderAnimBase::setIsFlipped (ai/rideranim.h).
#endif

INCLUDE_ASM("animation/gameanimmap", setFrameRateFactor__14cRiderAnimBasef);
#ifdef SKIP_ASM
// Out-of-line copy of cRiderAnimBase::setFrameRateFactor (ai/rideranim.h).
#endif

INCLUDE_ASM("animation/gameanimmap", setHeadingOffset__14cRiderAnimBasef);
#ifdef SKIP_ASM
// Out-of-line copy of cRiderAnimBase::setHeadingOffset (ai/rideranim.h).
#endif

INCLUDE_ASM("animation/gameanimmap", setOrientationOffset__14cRiderAnimBaseRC5tPose);
#ifdef SKIP_ASM
void cRiderAnimBase::setOrientationOffset(const tPose& offset)
{
    OrientationOffset = offset;
}
#endif

INCLUDE_ASM("animation/gameanimmap", setGraftingMask__14cRiderAnimBaseUl);
#ifdef SKIP_ASM
void cRiderAnimBase::setGraftingMask(unsigned long mask)
{
    GraftingMask = mask;
}
#endif

INCLUDE_ASM("animation/gameanimmap", clearGraftingMask__14cRiderAnimBase);
#ifdef SKIP_ASM
// Out-of-line copy of cRiderAnimBase::clearGraftingMask (ai/rideranim.h).
#endif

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
#ifdef SKIP_ASM
// GCC's _GLOBAL_$I$ stub for the static initialiser (named through config/static_inits.txt).
#endif

INCLUDE_RODATA("animation/gameanimmap", _12cGameAnimMap$GameAnimNames);

