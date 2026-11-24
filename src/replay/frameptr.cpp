#include "common.h"
#include "replay/frameptr.h"

INCLUDE_ASM("replay/frameptr", initBlock__15cReplayFramePtri);

INCLUDE_ASM("replay/frameptr", func_0026E950);

INCLUDE_ASM("replay/frameptr", purgeBlock__15cReplayFramePtr);

INCLUDE_ASM("replay/frameptr", readRewind__15cReplayFramePtr);
#ifdef SKIP_ASM
// Restarts reading from the beginning of the block.
void cReplayFramePtr::readRewind()
{
    ReadData = Block;
}
#endif

INCLUDE_ASM("replay/frameptr", func_0026E9C0);

INCLUDE_ASM("replay/frameptr", func_0026E9D0);

INCLUDE_ASM("replay/frameptr", func_0026EA20);

INCLUDE_ASM("replay/frameptr", peekObjNodeType__15cReplayFramePtr);

INCLUDE_ASM("replay/frameptr", loadBlock__15cReplayFramePtrPPcP13tFramePtrSave);

INCLUDE_ASM("replay/frameptr", func_0026EB48);

INCLUDE_ASM("replay/frameptr", func_0026EC08);

INCLUDE_ASM("replay/frameptr", func_0026ECD8);

INCLUDE_ASM("replay/frameptr", func_0026ED28);

INCLUDE_ASM("replay/frameptr", putFrameBlock__15cReplayFramePtrb);
#ifdef SKIP_ASM
void cReplayFramePtr::putFrameBlock(bool) {}
#endif

INCLUDE_ASM("replay/frameptr", cReplayFramePtr_getFrameBlock__Fv);
#ifdef SKIP_ASM
void cReplayFramePtr_getFrameBlock() {}
#endif

INCLUDE_RODATA("replay/frameptr", D_00481730);

