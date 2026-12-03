#include "common.h"
#include "huff.h"
#include "realmem.h"
#include "bx/memman.h"
#include "replay/replaycache.h"
#include <string.h>
#include "replay/replay.h"
#include "main/game.h"
#include "main/ssxapp.h"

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
#ifdef SKIP_ASM
bool cReplayCache::updateControlCmd(tControlCmd& cmd)
{
    if (CmdFrame == 0) {
        return false;
    }
    bool result = true;
    switch (SSXApp->getGame()->getReplay()->State) {
    case kGameRecording:
        if (SSXApp->getGame()->getReplay()->EndReplay || SSXApp->getGame()->getReplay()->Loaded
            || SSXApp->getGame()->getReplay()->ReplayError) {
            break;
        }
        addControlCmd(cmd);
    case kPreRace:
    case kStartRace:
    case kStartRace1:
    case kReplayPaused:
        result = false;
        break;
    case kGamePlayback:
    case kInstantPlayback:
    case kPlaybackStep:
        result = getControlCmd(cmd);
        break;
    }
    return result;
}
#endif

INCLUDE_ASM("replay/replaycache", addCmdFrame__12cReplayCacheRC11tControlCmd);
#ifdef SKIP_ASM
// Records a new command lasting one frame; with the buffer full, the replay is marked as failed.
void cReplayCache::addCmdFrame(const tControlCmd& cmd)
{
    if (RecordCursor >= 0x1000) {
        SSXApp->getGame()->getReplay()->setError();
    } else {
        CmdFrame[RecordCursor] = cmd;
        CmdFrame[RecordCursor].VoidCmd.Count = 1;
        RecordCursor++;
    }
}
#endif

INCLUDE_ASM("replay/replaycache", addControlCmd__12cReplayCacheRC11tControlCmd);
#ifdef SKIP_ASM
// Lengthens the last command when this one repeats it, and records a new one otherwise.
bool cReplayCache::addControlCmd(const tControlCmd& cmd)
{
    if (RecordCursor > 0) {
        int last = RecordCursor - 1;
        tControlCmd previous = CmdFrame[last];
        previous.CruiseCmd.Count = 0;
        if (memcmp(&previous, &cmd, sizeof(tControlCmd)) == 0 && static_cast<int>(CmdFrame[last].VoidCmd.Count) < 0xFFF) {
            CmdFrame[last].VoidCmd.Count++;
        } else {
            addCmdFrame(cmd);
        }
    } else {
        addCmdFrame(cmd);
    }
    return true;
}
#endif

INCLUDE_ASM("replay/replaycache", func_0026D390__12cReplayCacheUi);
#ifdef SKIP_ASM
void cReplayCache::func_0026D390(unsigned int frame)
{
    tControlCmd* cmd = CmdFrame;
    unsigned int total = 0;
    int index;
    for (index = 0; index < RecordCursor; index++) {
        total += cmd->VoidCmd.Count;
        cmd++;
        if (frame < total) {
            break;
        }
    }
    CmdFrame[index].VoidCmd.Count = total - frame + 1;
    RecordCursor = index + 1;
}
#endif

INCLUDE_ASM("replay/replaycache", getControlCmd__12cReplayCacheR11tControlCmd);
#ifdef SKIP_ASM
// Gives the command that covers the next played frame; false once all of them have been played.
bool cReplayCache::getControlCmd(tControlCmd& cmd)
{
    MEM_fill(&cmd, 0, sizeof(tControlCmd));
    if (PlaybackCursor >= RecordCursor) {
        return false;
    }
    if (PlaybackLeft <= 0) {
        PlaybackLeft = CmdFrame[PlaybackCursor].VoidCmd.Count;
    }
    cmd = CmdFrame[PlaybackCursor];
    PlaybackLeft--;
    if (PlaybackLeft <= 0) {
        PlaybackCursor++;
    }
    return true;
}
#endif

INCLUDE_ASM("replay/replaycache", moveTo__12cReplayCacheUi);
#ifdef SKIP_ASM
// Puts the playback cursor on the command that covers the given frame.
bool cReplayCache::moveTo(unsigned int frame)
{
    tControlCmd* cmd = CmdFrame;
    unsigned int total = 0;
    int index;
    for (index = 0; index < RecordCursor; index++) {
        total += cmd->VoidCmd.Count;
        cmd++;
        if (frame < total) {
            break;
        }
    }
    if (index >= RecordCursor) {
        return false;
    }
    PlaybackCursor = index;
    PlaybackLeft = total - frame;
    return true;
}
#endif

INCLUDE_ASM("replay/replaycache", load__12cReplayCachePPc);
#ifdef SKIP_ASM
// Reads a saved command cache: two header words (a signature, then the record cursor), the compressed size
// and the Huffman-coded commands, moving *data past them.
bool cReplayCache::load(char** data)
{
    int header[2];
    MEM_copy(header, *data, sizeof(header));
    *data += sizeof(header);
    RecordCursor = header[1];
    int size;
    MEM_copy(&size, *data, sizeof(size));
    *data += sizeof(size);
    HUFF_decode(*data, 0, CmdFrame);
    *data += size;
    return true;
}
#endif

