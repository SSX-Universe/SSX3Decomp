#include "common.h"
#include "realmem.h"
#include "ai/trickname.h"

extern tUnknownMonsterTrickReq D_0043D608[24];

INCLUDE_ASM("_Unknown/gGenMonsterTrickReqName", gGenMonsterTrickReqName__FPcii);

#ifdef SKIP_ASM
void gGenMonsterTrickReqName(char* name, int id, int size)
{
    for (int i = 0; i < 24; i++) {
        if (D_0043D608[i].Id == id) {
            tTrickNameDef trick;
            MEM_fill(&trick, 0, sizeof(trick));
            trick.orient = D_0043D608[i].orient;
            trick.spin = D_0043D608[i].spin;
            trick.reps = D_0043D608[i].reps;
            trick.flip = D_0043D608[i].flip;
            trick.postSpin = D_0043D608[i].postSpin;
            trick.grab = D_0043D608[i].grab;
            trick.lateGrab = D_0043D608[i].lateGrab;
            if (trick.lateGrab != 0) {
                trick.toLate = 1;
            }
            gGenTrickName(name, &trick, size);
            return;
        }
    }
    name[0] = 0;
}
#endif
