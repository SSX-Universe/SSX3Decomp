#include "common.h"
#include "ai/dangerman.h"
#include "object/instancenode.h"
#include "world/world.h"
#include "world/worldcache.h"
#include "ai/ai.h"
#include "ai/rider.h"

INCLUDE_ASM("ai/dangerman", __10cDangerManP3cAI);
#ifdef SKIP_ASM
cDangerMan::cDangerMan(cAI* pAI)
{
    mpAI = pAI;
    Reset();
}
#endif

INCLUDE_ASM("ai/dangerman", Update__10cDangerMan);
#ifdef SKIP_ASM
// Checks one rider against the active danger zones, ages the riders' danger levels, then follows the
// tracked danger elements: a dying one counts down, a live one tracks its instance until that goes away.
void cDangerMan::Update()
{
    if (mpActiveList) {
        int riderIndex = mRiderIndexDangerZoneCheck;
        if (riderIndex >= mpAI->NumberOfRidersAllocated) {
            riderIndex = 0;
        }
        int level = 0;
        cRider* rider = mpAI->Riders[riderIndex];
        tRiderDangerTrack& track = mRiderDangerTrack[riderIndex];
        for (tDangerZoneTrack* zone = mpActiveList; zone; zone = zone->pNext) {
            if (rider->isIntersecting(cWorld::getTheWorld()->getInstanceResource(zone->rID))) {
                if (level < zone->level) {
                    level = zone->level;
                }
            }
        }
        if (level) {
            track.baseLevel = level;
            track.expiryTicksLeft = 60;
        }
        track.appliedLevel = CalcAppliedDangerLevel(riderIndex);
    }

    for (int i = 0; i < 6; i++) {
        tRiderDangerTrack& track = mRiderDangerTrack[i];
        if (track.baseLevel) {
            if (--track.expiryTicksLeft == 0) {
                track.baseLevel = 0;
                track.appliedLevel = 0;
            }
        }
    }

    if (mTrackedDangerElemNum) {
        int remaining = mTrackedDangerElemNum;
        for (int i = 0; i < 64 && remaining; i++) {
            tDangerElemInfo* elem = &mTrackedDangerElems[i];
            if (elem->state == keDangerElemState_Dead) {
                continue;
            }
            remaining--;
            if (elem->state == keDangerElemState_Dying) {
                elem->endDelaySecsLeft -= 1.0f / 60.0f;
                if (elem->endDelaySecsLeft <= 0.0f) {
                    DeleteTrackedDangerElemRecord(elem);
                    continue;
                }
            }
            cInstanceNode* node = cWorld::getTheWorld()->getInstanceResource(elem->rID)->m_pActiveNode;
            if (node == 0 || node->isComplete()) {
                elem->state = keDangerElemState_Dying;
            } else {
                t4Vector offset = node->getRootTransform()->getOffset();
                elem->pos.Vector.X = offset.Vector.X;
                elem->pos.Vector.Y = offset.Vector.Y;
                elem->pos.Vector.Z = offset.Vector.Z;
            }
        }
    }

    // Empty in both builds (the PSP calls cAI::getNumRiders each pass).
    for (int i = 0; i < mpAI->NumberOfRidersAllocated; i++) {
    }
}
#endif

INCLUDE_ASM("ai/dangerman", Reset__10cDangerMan);
#ifdef SKIP_ASM
void cDangerMan::Reset()
{
    mTrackedDangerElemNum = 0;
    for (int i = 0; i < 64; i++) {
        mTrackedDangerElems[i].state = keDangerElemState_Dead;
    }
    for (int j = 0; j < 6; j++) {
        mRiderDangerTrack[j].baseLevel = 0;
        mRiderDangerTrack[j].appliedLevel = 0;
    }
    for (int k = 0; k < 63; k++) {
        mDangerZoneTrackHeap[k].pNext = &mDangerZoneTrackHeap[k + 1];
    }
    mDangerZoneTrackHeap[63].pNext = 0;
    mpActiveList = 0;
    mpInactiveList = mDangerZoneTrackHeap;
    mRiderIndexDangerZoneCheck = 0;
    mNumActiveAvalanche = 0;
}
#endif

INCLUDE_ASM("ai/dangerman", AddDangerElem__10cDangerManRC11tResourceIDff);
#ifdef SKIP_ASM
// Tracks an instance as a danger, in the first free element, at the instance's current position.
void cDangerMan::AddDangerElem(const tResourceID& instID, float radius, float onEndDelaySecs)
{
    cInstanceNode* node = cWorld::getTheWorld()->getInstanceResource(instID)->m_pActiveNode;
    if (node != 0 && !node->isComplete()) {
        RemoveDangerElem(instID);
        for (int i = 0; i < 64; i++) {
            tDangerElemInfo& elem = mTrackedDangerElems[i];
            if (elem.state == keDangerElemState_Dead) {
                elem.state = keDangerElemState_Active;
                elem.rID = instID;
                elem.radius = radius;
                elem.endDelaySecsLeft = onEndDelaySecs;
                t4Vector offset = node->getRootTransform()->getOffset();
                elem.pos.Vector.X = offset.Vector.X;
                elem.pos.Vector.Y = offset.Vector.Y;
                elem.pos.Vector.Z = offset.Vector.Z;
                mTrackedDangerElemNum++;
                break;
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/dangerman", RemoveDangerElem__10cDangerManRC11tResourceID);
#ifdef SKIP_ASM
// Stops once every tracked element has been looked at.
void cDangerMan::RemoveDangerElem(const tResourceID& instID)
{
    if (mTrackedDangerElemNum == 0) {
        return;
    }
    int numTrackedProcessed = mTrackedDangerElemNum;
    for (int i = 0; i < 64 && numTrackedProcessed; i++) {
        tDangerElemInfo* elem = &mTrackedDangerElems[i];
        if (elem->state != keDangerElemState_Dead) {
            numTrackedProcessed--;
            if (elem->rID == instID) {
                DeleteTrackedDangerElemRecord(elem);
                return;
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/dangerman", AddDangerVolume__10cDangerManR11tResourceIDi);
#ifdef SKIP_ASM
// Counts another use of the zone, taking a free track for a new one.
void cDangerMan::AddDangerVolume(tResourceID& instID, int level)
{
    for (tDangerZoneTrack* track = mpActiveList; track; track = track->pNext) {
        if (track->rID.m_uiRID == instID.m_uiRID) {
            track->refCount++;
            return;
        }
    }
    tDangerZoneTrack* track = mpInactiveList;
    mpInactiveList = track->pNext;
    track->rID = instID;
    track->level = level;
    track->refCount = 1;
    track->pNext = mpActiveList;
    mpActiveList = track;
}
#endif

INCLUDE_ASM("ai/dangerman", RemoveDangerVolume__10cDangerManR11tResourceID);
#ifdef SKIP_ASM
// Drops one use of the zone; the last one returns its track. With no zones left, the riders' levels are cleared.
void cDangerMan::RemoveDangerVolume(tResourceID& instID)
{
    tDangerZoneTrack* prev = 0;
    for (tDangerZoneTrack* track = mpActiveList; track; prev = track, track = track->pNext) {
        if (track->rID.m_uiRID == instID.m_uiRID) {
            if (--track->refCount == 0) {
                if (prev) {
                    prev->pNext = track->pNext;
                } else {
                    mpActiveList = track->pNext;
                }
                track->pNext = mpInactiveList;
                mpInactiveList = track;
                if (mpActiveList == 0) {
                    for (int i = 0; i < 6; i++) {
                        mRiderDangerTrack[i].baseLevel = 0;
                        mRiderDangerTrack[i].appliedLevel = 0;
                    }
                }
            }
            return;
        }
    }
}
#endif

INCLUDE_ASM("ai/dangerman", GetRiderDangerLevel__C10cDangerMani);
#ifdef SKIP_ASM
int cDangerMan::GetRiderDangerLevel(int aiIndex) const
{
    return mRiderDangerTrack[aiIndex].appliedLevel;
}
#endif

