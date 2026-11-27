#include "common.h"
#include "ai/dangerman.h"

INCLUDE_ASM("ai/dangerman", __10cDangerManP3cAI);
#ifdef SKIP_ASM
cDangerMan::cDangerMan(cAI* ai)
{
    mpAI = ai;
    Reset();
}
#endif

INCLUDE_ASM("ai/dangerman", Update__10cDangerMan);

INCLUDE_ASM("ai/dangerman", Reset__10cDangerMan);

