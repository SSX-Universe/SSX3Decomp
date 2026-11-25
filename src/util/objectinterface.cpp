#include "common.h"
#include "util/objectinterface.h"
#include "ai/ai.h"
#include "main/game.h"
#include "main/ssxapp.h"

INCLUDE_ASM("util/objectinterface", getNash__16cObjectInterface);
#ifdef SKIP_ASM
cBXNash* cObjectInterface::getNash()
{
    return SSXApp->getGame()->getNash();
}
#endif

INCLUDE_ASM("util/objectinterface", func_002D1BF0);

INCLUDE_ASM("util/objectinterface", func_002D1C20);

INCLUDE_ASM("util/objectinterface", func_002D1C40);

INCLUDE_ASM("util/objectinterface", func_002D1C58);

INCLUDE_ASM("util/objectinterface", func_002D1C70);

INCLUDE_ASM("util/objectinterface", func_002D1C80);

INCLUDE_ASM("util/objectinterface", getAITick__16cObjectInterface);
#ifdef SKIP_ASM
int cObjectInterface::getAITick()
{
    return SSXApp->getGame()->getAI()->getAITick();
}
#endif

INCLUDE_ASM("util/objectinterface", func_002D1CB0);

INCLUDE_ASM("util/objectinterface", func_002D1CC0);

INCLUDE_ASM("util/objectinterface", getInstanceMan__16cObjectInterface);
#ifdef SKIP_ASM
cInstanceMan* cObjectInterface::getInstanceMan()
{
    return SSXApp->getGame()->getInstanceMan();
}
#endif

