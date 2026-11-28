#include "common.h"
#include "animation/gameanimmap.h"
#include "ai/rideranim.h"

INCLUDE_ASM("animation/gameanimmap", func_00314DD8);

INCLUDE_ASM("animation/gameanimmap", func_00314E88);

INCLUDE_ASM("animation/gameanimmap", func_00314EF0);

INCLUDE_ASM("animation/gameanimmap", func_00314F30__12cGameAnimMapiP14cAdfDataSource);

INCLUDE_ASM("animation/gameanimmap", func_00314FE8);

INCLUDE_ASM("animation/gameanimmap", func_00315070);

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

INCLUDE_ASM("animation/gameanimmap", func_003159B8);

INCLUDE_ASM("animation/gameanimmap", func_003159E8);

INCLUDE_ASM("animation/gameanimmap", func_00315A00);
