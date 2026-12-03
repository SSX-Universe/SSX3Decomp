#include "common.h"
#include "main/game.h"
#include "main/sectionman.h"
#include "world/world.h"
#include "world/worldcache.h"
#include "render/graphicsman.h"

INCLUDE_ASM("_Unknown/func_00244A40", updateStreamLoading__5cGame);
#ifdef SKIP_ASM
// Streams the world in, holding the game state while the streamer is behind; true while streaming has the
// bandwidth limited.
bool cGame::updateStreamLoading()
{
    if (!ViewMan->isStreamReady() || !SectionMan->isStreamReady()) {
        World->limitBandWidth(false);
        World->update();
        ViewMan->updateAll();
        if (!SectionMan->isStreamReady()) {
            updateState();
            SectionMan->update();
        }
        if (!IsStreamPaused && !ViewMan->isStreamReady()) {
            m_bFlushStreamer = true;
        }
        IsStreamPaused = true;
        if (m_bFlushStreamer) {
            cGraphicsMan::TheGraphicsMan->FlushRenderer();
            ViewMan->updateStreamFocus();
            World->flushInActivePages();
            m_bFlushStreamer = false;
        }
        return false;
    }
    World->limitBandWidth(true);
    IsStreamPaused = false;
    m_bFlushStreamer = false;
    World->update();
    SectionMan->update();
    return true;
}
#endif
