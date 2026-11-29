#include "common.h"
#include "render/ps2bezierman.h"

INCLUDE_ASM("render/ps2bezierman", Init__13cPS2BezierMan);

INCLUDE_ASM("render/ps2bezierman", Purge__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::Purge()
{
    func_0038D660();
    if (Unknown440) {
        delete[] Unknown440;
    }
    if (Unknown444) {
        delete[] Unknown444;
    }
    if (Unknown448) {
        delete[] Unknown448;
    }
}
#endif

INCLUDE_ASM("render/ps2bezierman", Reset__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::Reset()
{
    mCache.func_003739D0();
}
#endif

INCLUDE_ASM("render/ps2bezierman", ClearPatches__13cPS2BezierMan);
#ifdef SKIP_ASM
void cPS2BezierMan::ClearPatches()
{
    Unknown458 = 0;
    Unknown3C9C = 0;
    Unknown4A60 = 0;
    Unknown4D84 = 0;
}
#endif

INCLUDE_ASM("render/ps2bezierman", func_0038B190);

INCLUDE_ASM("render/ps2bezierman", func_0038B338);

INCLUDE_ASM("render/ps2bezierman", func_0038B370);

INCLUDE_ASM("render/ps2bezierman", func_0038C590);

INCLUDE_ASM("render/ps2bezierman", func_0038C788);

INCLUDE_ASM("render/ps2bezierman", func_0038CA08);

INCLUDE_ASM("render/ps2bezierman", func_0038CA70);

INCLUDE_ASM("render/ps2bezierman", func_0038CE20);

INCLUDE_ASM("render/ps2bezierman", func_0038D168);

INCLUDE_ASM("render/ps2bezierman", func_0038D448);

INCLUDE_ASM("render/ps2bezierman", func_0038D638);

INCLUDE_ASM("render/ps2bezierman", func_0038D660__Fv);
#ifdef SKIP_ASM
void func_0038D660() {}
#endif

INCLUDE_ASM("render/ps2bezierman", func_0038D668);

INCLUDE_ASM("render/ps2bezierman", func_0038D690);

INCLUDE_ASM("render/ps2bezierman", func_0038D968);

