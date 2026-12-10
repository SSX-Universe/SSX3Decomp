#include "common.h"
#include "input/inputmap.h"

INCLUDE_ASM("_Unknown/func_00321188", func_00321188__9cInputMapP9cInputPadi16eButtonModifiersffffffff);
#ifdef SKIP_ASM
// Whether the map's expression for the state is nonzero, with a button modifier and eight config values (Config[1-8])
// (devvy: cInputMap::getState1; func_00321010 compared with 0.0).
bool cInputMap::func_00321188(cInputPad* pad, int state, eButtonModifiers modifier, float c1, float c2, float c3,
                              float c4, float c5, float c6, float c7, float c8)
{
    cInputExec exec;
    exec.DefaultButtonModifier = modifier;
    exec.Config[1] = c1;
    exec.Config[2] = c2;
    exec.Config[3] = c3;
    exec.Config[4] = c4;
    exec.Config[5] = c5;
    exec.Config[6] = c6;
    exec.Config[7] = c7;
    exec.Config[8] = c8;
    return exec.execute(pad, &OpCodeBuf[MapOffset[state]]) != 0.0f;
}
#endif
