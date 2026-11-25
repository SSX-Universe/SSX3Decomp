#include "common.h"
#include "bx/memman.h"
#include "replay/replaycache.h"

INCLUDE_ASM("replay/replaycache", __12cReplayCache);
#ifdef SKIP_ASM
cReplayCache::cReplayCache()
{
    CmdFrame = (tControlCmd*)new ("CmdFrame", 0, 0) char[0x8000];
    reset();
}
#endif

INCLUDE_ASM("replay/replaycache", _$_12cReplayCache);
#ifdef SKIP_ASM
cReplayCache::~cReplayCache()
{
    purge();
}
#endif

INCLUDE_ASM("replay/replaycache", purge__12cReplayCache);
#ifdef SKIP_ASM
void cReplayCache::purge()
{
    if (CmdFrame != 0) {
        delete[] (char*)CmdFrame;
        CmdFrame = 0;
    }
}
#endif

INCLUDE_ASM("replay/replaycache", reset__12cReplayCache);
#ifdef SKIP_ASM
void cReplayCache::reset()
{
    RecordCursor = 0;
    PlaybackCursor = 0;
    PlaybackLeft = 0;
}
#endif

INCLUDE_RODATA("replay/replaycache", D_004815A0);

INCLUDE_ASM("replay/replaycache", updateControlCmd__12cReplayCacheR11tControlCmd);

INCLUDE_ASM("replay/replaycache", addCmdFrame__12cReplayCacheRC11tControlCmd);

INCLUDE_ASM("replay/replaycache", addControlCmd__12cReplayCacheRC11tControlCmd);

INCLUDE_ASM("replay/replaycache", func_0026D390);

INCLUDE_ASM("replay/replaycache", getControlCmd__12cReplayCacheR11tControlCmd);

INCLUDE_ASM("replay/replaycache", moveTo__12cReplayCacheUi);

INCLUDE_ASM("replay/replaycache", load__12cReplayCachePPc);

