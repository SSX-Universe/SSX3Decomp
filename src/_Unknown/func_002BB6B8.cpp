#include "common.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "world/world.h"
#include "worldpainter/worldpainterman.h"

INCLUDE_ASM("_Unknown/func_002BB6B8", cWorldPainterManRender__Fv);
#ifdef SKIP_ASM
void cWorldPainterManRender()
{
    SSXApp->getGame()->getWorld()->m_pWorldPainterMan->func_002BB6E0();
}
#endif
