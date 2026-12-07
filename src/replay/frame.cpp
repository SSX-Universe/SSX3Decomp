#include "main/crowdman2d.h"
#include "common.h"
#include "replay/frameptr.h"
#include "object/objnode.h"
#include "replay/replay.h"
#include "replay/replaycache.h"
#include "replay/frame.h"
#include "realmem.h"
#include "world/world.h"
#include "bx/memman.h"
#include "world/worldcache.h"
#include "util/objectinterface.h"
#include "object/instancenode.h"
#include "bx/bxutil.h"
#include "be/be.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "ai/ai.h"
#include "ai/focusbox.h"
#include "visualfx/avalanche.h"
#include "wscript/wscriptman.h"
#include "object/particlenode.h"
#include "worldpainter/worldpainterman.h"
#include "object/crowdman3d.h"
#include "object/debouncenode.h"
#include "object/animobject.h"
#include "object/animdelta.h"
#include "object/animcombo.h"
#include "object/animteeter.h"
#include "object/flexbridgenode.h"
#include "object/counternode.h"
#include "object/boostnode.h"
#include "object/fencenode.h"
#include "object/flagnode.h"
#include "object/meshanimnode.h"
#include "object/railmannode.h"
#include "object/floatingnode.h"
#include "object/conveyornode.h"
#include "object/movenode.h"
#include "object/floatrailnode.h"
#include "object/springrailnode.h"

// Crowd managers (see docs/unnamed_symbols.md) and their replay save and restore.

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3440[] = "Counter";
char D_004A3448[] = "Boost";
char D_004A3450[] = "Fence";
char D_004A3458[] = "Flag";
char D_004A3460[] = "RailMan";
char D_004A3468[] = "Restore";
char D_004A3470[] = "Hide";
char D_004A3478[] = "Object";
char D_004A3480[] = " ";
#endif

INCLUDE_ASM("replay/frame", __12cReplayFrame);
#ifdef SKIP_ASM
cReplayFrame::cReplayFrame()
{
    clearFrame();
}
#endif

INCLUDE_ASM("replay/frame", clearFrame__12cReplayFrame);
#ifdef SKIP_ASM
void cReplayFrame::clearFrame()
{
    FrameStartTick = 0;
    FrameEndTick = -1;
    FrameType = tReplayFrameType(0);
    Ranking[0] = -1;
    Ranking[1] = -1;
    Ranking[2] = -1;
    Ranking[3] = -1;
    clearBlock();
}
#endif

INCLUDE_ASM("replay/frame", loadFrame__12cReplayFramePPc);
#ifdef SKIP_ASM
bool cReplayFrame::loadFrame(char** data)
{
    tReplayFrameSave* src = reinterpret_cast<tReplayFrameSave*>(*data);
    *data += sizeof(tReplayFrameSave);
    tReplayFrameSave save;
    MEM_copy(&save, src, sizeof(save));
    Size = save.Size;
    FrameStartTick = save.FrameStartTick;
    FrameEndTick = save.FrameEndTick;
    FrameType = save.FrameType;
    Ranking[0] = save.Ranking[0];
    Ranking[1] = save.Ranking[1];
    Ranking[2] = save.Ranking[2];
    Ranking[3] = save.Ranking[3];
    loadBlock(data, &src->Data);
    putFrameBlock(true);
    return true;
}
#endif

INCLUDE_ASM("replay/frame", setRanking__12cReplayFrameii);
#ifdef SKIP_ASM
void cReplayFrame::setRanking(int rider, int ranking)
{
    Ranking[rider] = ranking;
}
#endif

INCLUDE_ASM("replay/frame", addReplayFrame__7cReplayP12cReplayFrame);
#ifdef SKIP_ASM
void cReplay::addReplayFrame(cReplayFrame* frame)
{
    FrameList.addFrame(frame);
}
#endif

INCLUDE_ASM("replay/frame", saveReplayFrame__7cReplayG16tReplayFrameType);
#ifdef SKIP_ASM
cReplayFrame* cReplay::saveReplayFrame(tReplayFrameType type)
{
    cReplayFrame* frame = allocReplayFrame();
    frame->FrameType = type;
    saveFrame(static_cast<cReplayFramePtr*>(frame));
    frame->FrameStartTick = RecordTick;
    frame->putFrameBlock(false);
    return frame;
}
#endif

INCLUDE_ASM("replay/frame", saveFrame__7cReplayP12cReplayFrameG16tReplayFrameType);
#ifdef SKIP_ASM
void cReplay::saveFrame(cReplayFrame* frame, tReplayFrameType type)
{
    frame->FrameType = type;
    saveFrame(static_cast<cReplayFramePtr*>(frame));
    frame->FrameStartTick = RecordTick;
}
#endif

INCLUDE_ASM("replay/frame", saveFrame__7cReplayP15cReplayFramePtr);
#ifdef SKIP_ASM
// Writes the whole game state into the block.
void cReplay::saveFrame(cReplayFramePtr* data)
{
    data->writeRewind();
    unsigned int seed[6];
    AIgetseed(seed);
    data->write(reinterpret_cast<const char*>(seed), sizeof(seed));
    int index = cSortObjNode::ObjNodeSortIndex;
    data->write(reinterpret_cast<const char*>(&index), sizeof(index));
    index = cSortObjNode::ObjNodeNoSortIndex;
    data->write(reinterpret_cast<const char*>(&index), sizeof(index));
    cBE::getBE()->writeToReplayFrame(data);
    SSXApp->getGame()->writeToReplayFrame(data);
    SSXApp->getGame()->getAI()->writeToReplayFrame(data);
    cAvalanche::writeToReplayFrame(data);
    cWScriptMan::TheWScriptMan->writeToReplayFrame(data);
    TheCrowdMan2d->func_00229E20(data);
    TheCrowdMan3d->func_003441A8(data);
    cMultiParticleMan::TheMultiParticleMan->writeToReplayFrame(data);
    saveBucket(data, 1);
    saveDeadBucket(data);
    SSXApp->getGame()->getAI()->getFocusMan()->writeToReplayFrame(data);
}
#endif

INCLUDE_ASM("replay/frame", saveBucket__7cReplayP15cReplayFramePtri);
#ifdef SKIP_ASM
// Saves how many object nodes the bucket holds, then each node's state.
void cReplay::saveBucket(cReplayFramePtr* data, const int bucket)
{
    tNumObj num;
    num.clear();
    cObjNode* node = TheBucketMan.first(bucket);
    for (; node; node = TheBucketMan.next(node, bucket)) {
        num.Count++;
    }
    data->write(reinterpret_cast<const char*>(&num), sizeof(num));
    if (num.Count > 0) {
        for (node = TheBucketMan.first(bucket); node; node = TheBucketMan.next(node, bucket)) {
            node->writeToReplayFrame(data);
        }
    }
}
#endif

INCLUDE_ASM("replay/frame", saveDeadBucket__7cReplayP15cReplayFramePtr);
#ifdef SKIP_ASM
// Saves which instances are dead (bucket 8): their count, then each one's resource ID.
void cReplay::saveDeadBucket(cReplayFramePtr* data)
{
    tNumObj num;
    num.clear();
    cObjNode* node;
    for (node = TheBucketMan.first(8); node; node = TheBucketMan.next(node, 8)) {
        num.Count++;
    }
    data->write(reinterpret_cast<const char*>(&num), sizeof(num));
    if (num.Count > 0) {
        for (node = TheBucketMan.first(8); node; node = TheBucketMan.next(node, 8)) {
            tResourceID id = static_cast<cInstanceNode*>(node)->Instance->m_RID;
            data->write(reinterpret_cast<const char*>(&id), sizeof(id));
        }
    }
}
#endif

INCLUDE_ASM("replay/frame", restoreReplayFrame__7cReplayP12cReplayFrame);
#ifdef SKIP_ASM
void cReplay::restoreReplayFrame(cReplayFrame* frame)
{
    frame->getFrameBlock(true);
    restoreFrame(frame);
}
#endif

INCLUDE_ASM("replay/frame", restoreFrame__7cReplayP12cReplayFrame);
#ifdef SKIP_ASM
void cReplay::restoreFrame(cReplayFrame* frame)
{
    restoreFrame((cReplayFramePtr*)frame);
}
#endif

INCLUDE_ASM("replay/frame", restoreFrame__7cReplayP15cReplayFramePtr);
#ifdef SKIP_ASM
// Puts the game back to the state saveFrame wrote into the block.
void cReplay::restoreFrame(cReplayFramePtr* data)
{
    TheBucketMan.mergeBucket(1);
    TheBucketMan.purgeBucket(1);
    TheBucketMan.purgeBucket(8);
    cWorld::m_pTheWorld->resetMap();
    data->readRewind();
    unsigned int seed[6];
    data->read(reinterpret_cast<char*>(seed), sizeof(seed));
    AIsetseed(seed);
    int index;
    data->read(reinterpret_cast<char*>(&index), sizeof(index));
    cSortObjNode::ObjNodeSortIndex = index;
    data->read(reinterpret_cast<char*>(&index), sizeof(index));
    cSortObjNode::ObjNodeNoSortIndex = index;
    cWorldPainterMan::reset();
    cBE::getBE()->readFromReplayFrame(data);
    SSXApp->getGame()->readFromReplayFrame(data);
    SSXApp->getGame()->getAI()->readFromReplayFrame(data);
    cAvalanche::readFromReplayFrame(data);
    cWScriptMan::TheWScriptMan->readFromReplayFrame(data);
    TheCrowdMan2d->func_00229E58(data);
    TheCrowdMan3d->func_00344240(data);
    cMultiParticleMan::TheMultiParticleMan->readFromReplayFrame(data);
    restoreBucket(1, data);
    restoreDeadBucket(data);
    SSXApp->getGame()->getAI()->getFocusMan()->readFromReplayFrame(data);
    applyBucket(1);
    SSXApp->getGame()->getAI()->updateOverlapList();
    SSXApp->getGame()->getViewMan()->updateAll();
}
#endif

INCLUDE_ASM("replay/frame", restoreBucket__7cReplayiP15cReplayFramePtr);
#ifdef SKIP_ASM
void cReplay::restoreBucket(int bucket, cReplayFramePtr* data)
{
    int header[2]; // the number of objects saved, then a word this function doesn't use
    data->read(reinterpret_cast<char*>(header), 8);
    for (int i = 0; i < header[0]; i++) {
        restoreObject(bucket, data);
    }
    TheBucketMan.mergeBucket(bucket);
}
#endif

INCLUDE_ASM("replay/frame", applyBucket__7cReplayi);
#ifdef SKIP_ASM
void cReplay::applyBucket(int bucket)
{
    for (cObjNode* node = TheBucketMan.first(bucket); node; node = TheBucketMan.next(node, bucket)) {
        node->apply();
    }
}
#endif

INCLUDE_RODATA("replay/frame", D_004815F0);

INCLUDE_RODATA("replay/frame", D_00481600);

INCLUDE_RODATA("replay/frame", D_00481610);

INCLUDE_RODATA("replay/frame", D_00481620);

INCLUDE_RODATA("replay/frame", D_00481630);

INCLUDE_RODATA("replay/frame", D_00481640);

INCLUDE_RODATA("replay/frame", D_00481650);

INCLUDE_RODATA("replay/frame", D_00481660);

INCLUDE_RODATA("replay/frame", D_00481670);

INCLUDE_RODATA("replay/frame", D_00481680);

INCLUDE_RODATA("replay/frame", D_00481690);

INCLUDE_RODATA("replay/frame", D_004816A0);

INCLUDE_RODATA("replay/frame", D_004816B0);

INCLUDE_ASM("replay/frame", restoreObject__7cReplayiP15cReplayFramePtr);
#ifdef SKIP_ASM
// Makes the node the frame's next object record describes; the node's constructor reads the record.
void cReplay::restoreObject(int bucket, cReplayFramePtr* data)
{
    switch (data->peekObjNodeType()) {
    case ATYPE_DEBOUNCE:
        new ("Debounce", 0x20000000, 0) cDebounceNode(bucket, data);
        break;
    case ATYPE_ANIMOBJECT:
        new ("AnimObject", 0x20000000, 0) cAnimObjectNode(bucket, data);
        break;
    case ATYPE_ANIMDELTA:
        new ("AnimDelta", 0x20000000, 0) cAnimDeltaNode(bucket, data);
        break;
    case ATYPE_ANIMCOMBO:
        new ("AnimCombo", 0x20000000, 0) cAnimComboNode(bucket, data);
        break;
    case ATYPE_ANIMTEETER:
        new ("AnimTeeter", 0x20000000, 0) cAnimTeeterNode(bucket, data);
        break;
    case ATYPE_FLEXBRIDGE:
        new ("FlexBridge", 0x20000000, 0) cFlexBridgeNode(bucket, data);
        break;
    case ATYPE_COUNTER:
        new ("Counter", 0x20000000, 0) cCounterNode(bucket, data);
        break;
    case ATYPE_BOOST:
        new ("Boost", 0x20000000, 0) cBoostNode(bucket, data);
        break;
    case ATYPE_FENCE:
        new ("Fence", 0x20000000, 0) cFenceNode(bucket, data);
        break;
    case ATYPE_FLAG:
        new ("Flag", 0x20000000, 0) cFlagNode(bucket, data);
        break;
    case ATYPE_MESHANIM:
        new ("MeshAnim", 0x20000000, 0) cMeshAnimNode(bucket, data);
        break;
    case ATYPE_PARTICLE:
        new ("Particle", 0x20000000, 0) cParticleNode(bucket, data);
        break;
    case ATYPE_RAILMAN:
        new ("RailMan", 0x20000000, 0) cRailManNode(bucket, data);
        break;
    case ATYPE_RESTORE:
        new ("Restore", 0x20000000, 0) cRestoreNode(bucket, data);
        break;
    case ATYPE_FLOATING:
        new ("Floating", 0x20000000, 0) cFloatingNode(bucket, data);
        break;
    case ATYPE_CONVEYOR:
        new ("Conveyor", 0x20000000, 0) cConveyorNode(bucket, data);
        break;
    case ATYPE_HIDE:
        new ("Hide", 0x20000000, 0) cHideNode(bucket, data);
        break;
    case ATYPE_OBJECT:
        new ("Object", 0x20000000, 0) cObjectNode(bucket, data);
        break;
    case ATYPE_FLOATRAIL:
        new ("FloatRail", 0x20000000, 0) cFloatRailNode(bucket, data);
        break;
    case ATYPE_SPRINGRAIL:
        new ("SpringRail", 0x20000000, 0) cSpringRailNode(bucket, data);
        break;
    case ATYPE_DEADFADE: {
        // Made and destroyed straight away (the destructor's work is what the replay wants).
        cDeadFadeNode* node = new ("DeadFade", 0x20000000, 0) cDeadFadeNode(bucket, data);
        delete node;
        break;
    }
    }
}
#endif

INCLUDE_ASM("replay/frame", restoreDeadBucket__7cReplayP15cReplayFramePtr);
#ifdef SKIP_ASM
// Makes a dead node again for every instance saveDeadBucket recorded.
void cReplay::restoreDeadBucket(cReplayFramePtr* data)
{
    tResourceID id;
    unsigned int invalid = 0xFFFFFFFF; // retail builds this with lui/ori
    id.m_ID = invalid;
    tNumObj num;
    data->read(reinterpret_cast<char*>(&num), sizeof(num));
    for (int i = 0; i < num.Count; i++) {
        data->read(reinterpret_cast<char*>(&id), sizeof(id));
        new ("Dead Object", 0x20000000, 0) cDeadNode(cWorld::m_pTheWorld->getInstanceResource(id));
    }
}
#endif

INCLUDE_ASM("replay/frame", findFrame__7cReplayi);
#ifdef SKIP_ASM
cReplayFrame* cReplay::findFrame(int tick)
{
    return FrameList.findFrame(tick);
}
#endif

INCLUDE_ASM("replay/frame", findNextFrame__7cReplayi);
#ifdef SKIP_ASM
// The frame after the one holding the tick, or that frame if it is the last.
cReplayFrame* cReplay::findNextFrame(int tick)
{
    cReplayFrame* frame = findFrame(tick);
    return frame->Next ? frame->Next : frame;
}
#endif

INCLUDE_ASM("replay/frame", findPrevFrame__7cReplayi);
#ifdef SKIP_ASM
cReplayFrame* cReplay::findPrevFrame(int tick)
{
    cReplayFrame* frame = findFrame(tick);
    return frame->Prev ? frame->Prev : frame;
}
#endif

INCLUDE_ASM("replay/frame", rewindFrame__7cReplay);
#ifdef SKIP_ASM
// Moves playback back to the start of the current frame.
void cReplay::rewindFrame()
{
    PlaybackFrame = findFrame(PlaybackTick);
    PlaybackTick = PlaybackFrame->FrameStartTick;
    for (int i = 0; i < 2; i++) {
        if (InputCache[i]) {
            InputCache[i]->moveTo(PlaybackTick);
        }
    }
}
#endif

INCLUDE_ASM("replay/frame", nextFrame__7cReplay);
#ifdef SKIP_ASM
void cReplay::nextFrame()
{
    PlaybackFrame = findNextFrame(PlaybackTick);
    PlaybackTick = PlaybackFrame->FrameStartTick;
    rewindFrame();
}
#endif

INCLUDE_ASM("replay/frame", prevFrame__7cReplay);
#ifdef SKIP_ASM
void cReplay::prevFrame()
{
    PlaybackFrame = findPrevFrame(PlaybackTick);
    PlaybackTick = PlaybackFrame->FrameStartTick;
    rewindFrame();
}
#endif

INCLUDE_ASM("replay/frame", __16cReplayFrameList);
#ifdef SKIP_ASM
cReplayFrameList::cReplayFrameList()
{
    Head = 0;
    Tail = 0;
    NumFrames = 0;
}
#endif

INCLUDE_ASM("replay/frame", reset__16cReplayFrameList);
#ifdef SKIP_ASM
void cReplayFrameList::reset()
{
    Head = 0;
    Tail = 0;
    NumFrames = 0;
}
#endif

INCLUDE_ASM("replay/frame", addFrame__16cReplayFrameListP12cReplayFrame);
#ifdef SKIP_ASM
// Appends a frame at the head (newest end). Debug builds also assert that the frame
// is not already in the list.
void cReplayFrameList::addFrame(cReplayFrame* frame)
{
    frame->Prev = Head;
    frame->Next = 0;

    if (Head) {
        Head->Next = frame;
    }
    Head = frame;

    if (!Tail) {
        Tail = frame;
    }

    NumFrames++;
}
#endif

INCLUDE_ASM("replay/frame", remFrame__16cReplayFrameListP12cReplayFrame);
#ifdef SKIP_ASM
// Unlinks a frame from anywhere in the list.
void cReplayFrameList::remFrame(cReplayFrame* frame)
{
    if (frame == Tail) {
        Tail = frame->Next;
    }
    if (frame == Head) {
        Head = frame->Prev;
    }

    if (frame->Next) {
        frame->Next->Prev = frame->Prev;
    }
    if (frame->Prev) {
        frame->Prev->Next = frame->Next;
    }

    frame->Next = 0;
    frame->Prev = 0;
    NumFrames--;
}
#endif

INCLUDE_ASM("replay/frame", remTail__16cReplayFrameList);
#ifdef SKIP_ASM
// Removes and returns the oldest frame.
cReplayFrame* cReplayFrameList::remTail()
{
    cReplayFrame* frame = Tail;
    remFrame(frame);
    return frame;
}
#endif

INCLUDE_ASM("replay/frame", findFrame__C16cReplayFrameListi);
#ifdef SKIP_ASM
// The frame that covers tick: the one starting at it, or the last one starting before it.
cReplayFrame* cReplayFrameList::findFrame(int tick) const
{
    cReplayFrame* frame = Tail;
    for (;;) {
        cReplayFrame* next = frame->Next;
        if (next == 0 || frame->FrameStartTick == tick) {
            break;
        }
        if (frame->FrameStartTick < tick && tick < next->FrameStartTick) {
            break;
        }
        frame = frame->Next;
    }
    return frame;
}
#endif

INCLUDE_RODATA("replay/frame", D_00481720);

INCLUDE_ASM("replay/frame", begin__16cReplayHighlightP12cReplayFramePC11tRiderStats);
#ifdef SKIP_ASM
// Marks the frame as this player's highlight and keeps the stats it started with.
void cReplayHighlight::begin(cReplayFrame* frame, const tRiderStats* stats)
{
    frame->setHighlight(PlayerId);
    frame->setRanking(PlayerId, 0);
    Frame = frame;
    Stats = *stats;
}
#endif

INCLUDE_ASM("replay/frame", end__16cReplayHighlight);
#ifdef SKIP_ASM
void cReplayHighlight::end()
{
    Frame = 0;
}
#endif

INCLUDE_ASM("replay/frame", cancel__16cReplayHighlight);
#ifdef SKIP_ASM
// Takes this player's highlight mark off its frame.
void cReplayHighlight::cancel()
{
    if (Frame) {
        Frame->resetHighlight(PlayerId);
        Frame = 0;
    }
}
#endif

INCLUDE_ASM("replay/frame", setRanking__16cReplayHighlightPC11tRiderStatsb);
#ifdef SKIP_ASM
// A landing ranks by the points gained (1000 or more), else by a long air time; otherwise the points
// lost to wipeouts rank it negatively.
bool cReplayHighlight::setRanking(const tRiderStats* stats, bool landed)
{
    if (landed) {
        int gained = stats->TotalPoints - Stats.TotalPoints;
        if (gained == 0) {
            return false;
        }
        if (gained >= 1000) {
            Frame->setRanking(PlayerId, gained);
            return true;
        }
        if (stats->AirTime >= 5.0f) {
            Frame->setRanking(PlayerId, static_cast<int>(stats->AirTime * 1000.0f));
            return true;
        }
    }
    int lost = stats->TotalPointsLostToWipeouts - Stats.TotalPointsLostToWipeouts;
    if (lost == 0) {
        return false;
    }
    Frame->setRanking(PlayerId, -lost);
    return true;
}
#endif

INCLUDE_ASM("replay/frame", __15cReplayFramePtr);
#ifdef SKIP_ASM
cReplayFramePtr::cReplayFramePtr()
{
    Block = 0;
    WriteData = 0;
    ReadData = 0;
    Size = 0;
}
#endif

