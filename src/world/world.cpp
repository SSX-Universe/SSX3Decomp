#include "common.h"
#include "world/world.h"
#include "world/worldcache.h"
#include "world/wscriptcache.h"
#include "wscript/wscriptman.h"

INCLUDE_ASM("world/world", cWorld_cWorld);

INCLUDE_ASM("world/world", _$_6cWorld);

INCLUDE_ASM("world/world", init__6cWorld);
#ifdef SKIP_ASM
void cWorld::init()
{
    resetMap();
}
#endif

INCLUDE_ASM("world/world", resetMap__6cWorld);

INCLUDE_ASM("world/world", update__6cWorld);
#ifdef SKIP_ASM
// The PSP build also times this with a cScopeTimer and updates the stream statistics.
void cWorld::update()
{
    m_pWorldCache->update();
}
#endif

INCLUDE_ASM("world/world", func_003A6948);

INCLUDE_ASM("world/world", load__6cWorldPCcPQ24nash4Nash);

INCLUDE_ASM("world/world", func_003A6B78);

INCLUDE_ASM("world/world", func_003A6BA8);

INCLUDE_ASM("world/world", func_003A6BD8);

INCLUDE_ASM("world/world", getNumProcessScripts__C6cWorldUi);
#ifdef SKIP_ASM
int cWorld::getNumProcessScripts(unsigned int section) const
{
    return m_pWScriptCache->mpCache[section].getNumProcessScripts();
}
#endif

INCLUDE_ASM("world/world", getProcessScripts__C6cWorldUi);
#ifdef SKIP_ASM
const tWScriptProcessData* cWorld::getProcessScripts(unsigned int section) const
{
    return m_pWScriptCache->mpCache[section].getProcessScripts();
}
#endif

INCLUDE_RODATA("world/world", D_00494D58);

INCLUDE_RODATA("world/world", D_00494D68);

INCLUDE_RODATA("world/world", D_00494D78);

INCLUDE_ASM("world/world", func_003A6C68);

INCLUDE_ASM("world/world", func_003A6C98);

INCLUDE_ASM("world/world", func_003A6CC8);

INCLUDE_ASM("world/world", func_003A6CD8);

INCLUDE_ASM("world/world", func_003A6CE8);

INCLUDE_ASM("world/world", func_003A6D00);

INCLUDE_ASM("world/world", getWScriptScript__6cWorldRC11tResourceID);
#ifdef SKIP_ASM
// A resource id holds the section in its low byte and the script index above it.
const char* cWorld::getWScriptScript(const tResourceID& scriptId)
{
    return m_pWScriptCache->mpCache[scriptId.m_ID & 0xFF].getWScriptScript(scriptId.m_ID >> 8);
}
#endif

