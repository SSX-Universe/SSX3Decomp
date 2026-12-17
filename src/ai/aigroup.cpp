#include "common.h"
#include "math.h"
#include "realmem.h"
#include "replay/replaycache.h"
#include "ai/ridermetrix.h"
#include "ai/computer.h"
#include "ai/control/boardpresscontrol.h"
#include "eamath.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "be/beintaggression.h"
#include "be/berules.h"
#include "ai/rider.h"
#include "path/pathsys.h"
#include "path/basepath.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "ai/ai.h"
#include "bx/bxutil.h"
#include "replay/frameptr.h"
#include "be/beintnewrace.h"
#include "be/beintplayer.h"
#include "be/be.h"
#include "be/beintstat.h"
#include "be/beintreward.h"
#include "be/beintbagt.h"
#include "ai/rideranim.h"
#include "ai/airpredictor.h"
#include "main/gamemodeman.h"
#include "replay/replay.h"
#include "ai/control/gatecontrol.h"
#include "ai/control/naturalaircontrol.h"
#include "ai/control/railslidecontrol.h"
#include "ai/control/prewindcontrol.h"
#include "ai/control/spincontrol.h"

INCLUDE_ASM("ai/aigroup", InitGroupAI__3cAI);
#ifdef SKIP_ASM
void cAI::InitGroupAI()
{
    RefreshGroupAI();
}
#endif

INCLUDE_ASM("ai/aigroup", RefreshGroupAI__3cAI);
#ifdef SKIP_ASM
// Resets what every rider knows about the others.
void cAI::RefreshGroupAI()
{
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        for (int j = 0; j < 6; j++) {
            Riders[i]->Opponents[j].IsValid = i != j && j < NumberOfRidersAllocated && Riders[i]->isLoaded();
            if (j < NumberOfRidersAllocated) {
                Riders[i]->Opponents[j].IsHuman = Riders[j]->isHuman();
            }
            Riders[i]->Opponents[j].XYDist = 1.0e10f;
            Riders[i]->Opponents[j].Theta = 0.0f;
            Riders[i]->Opponents[j].CollideTick = 0;
            Riders[i]->Opponents[j].OverlapTick = 0;
            Riders[i]->Opponents[j].PunchTick = 0;
            Riders[i]->Opponents[j].ShouldTaunt = false;
            Riders[i]->Opponents[j].LastTauntTick = 0;
        }
        int ranking = -1;
        Riders[i]->TotalPathDistance = Riders[i]->getDistanceLeft();
        Riders[i]->PrevRanking = ranking;
    }
}
#endif

INCLUDE_ASM("ai/aigroup", UpdateGroupAI__3cAI);
#ifdef SKIP_ASM
// Every sixth tick: updates the race placings, then gives each pair of riders their distance and bearing to each
// other and whether one is aggressive towards the other, and updates who is angry with whom.
void cAI::UpdateGroupAI()
{
    if (AITick % 6 != 0) {
        return;
    }
    UpdateRankingPlacement();
    int numRiders = getNumRiders() - NumberOfActorsAllocated;
    if (numRiders < 2) {
        return;
    }
    for (int i = 0; i < numRiders; i++) {
        Riders[i]->LoCheckOffset = -50000.0f;
        Riders[i]->HiCheckOffset = 50000.0f;
        for (int j = i + 1; j < numRiders; j++) {
            if (!Riders[i]->Opponents[j].IsValid) {
                continue;
            }
            t4Vector delta = Riders[i]->getPosition() - Riders[j]->getPosition();
            float dist = EA::Math::fSqrt(delta.Vector.X * delta.Vector.X + delta.Vector.Y * delta.Vector.Y);
            float heading = EA::Math::fATan2(delta.Vector.Y, delta.Vector.X);
            Riders[i]->Opponents[j].XYDist = dist;
            Riders[j]->Opponents[i].XYDist = dist;
            Riders[i]->Opponents[j].Theta = minradian(heading + EA::Math::kPi);
            Riders[j]->Opponents[i].Theta = heading;
            if (cBEAggressionInterface::getThis()->getAggression(i, j) >= kAGG_MOD) {
                Riders[i]->Opponents[j].ShouldTaunt = true;
            } else {
                Riders[i]->Opponents[j].ShouldTaunt = false;
            }
        }
    }
    UpdateAggression();
}
#endif

INCLUDE_ASM("ai/aigroup", UpdateAggression__3cAI);
#ifdef SKIP_ASM
// Works out which rider, if any, each rider is angry with.
void cAI::UpdateAggression()
{
    if (NumberOfComputersAllocated <= 0) {
        return;
    }
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        Riders[i]->PissedOff = false;
        Riders[i]->PissedAIIndex = -1;
        for (int j = 0; j < NumberOfRidersAllocated; j++) {
            if (i != j) {
                int level = cBEAggressionInterface::getThis()->getAggression(i, j);
                if (level == kAGG_CHASE) {
                    Riders[i]->PissedOff = true;
                    Riders[i]->PissedAIIndex = j;
                }
                Riders[i]->PissedOffType = level;
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/aigroup", UpdateRankingPlacement__3cAI);
#ifdef SKIP_ASM
// Sorts the riders by the race's ranking type and gives each its new place, telling the audio when a place changes.
void cAI::UpdateRankingPlacement()
{
    int order[6];
    int keys[6];
    int i;

    if (RaceRankType == AI_RR_None) {
        return;
    }
    if (!isAILoadedAndReady()) {
        return;
    }
    for (i = 0; i < getNumRiders(); i++) {
        order[i] = i;
        cRider* rider = Riders[i];
        switch (RaceRankType) {
        case AI_RR_DistToFinish:
            if (rider->Actor) {
                keys[i] = 0xFFFF;
            } else {
                // Both branches are the same; retail still evaluates isFinishedRace (the PSP build calls it too).
                if (rider->isFinishedRace()) {
                    keys[i] = -(int)(rider->getDistanceLeft() + (float)(rider->RaceRanking * 20));
                } else {
                    keys[i] = -(int)(rider->getDistanceLeft() + (float)(rider->RaceRanking * 20));
                }
            }
            break;
        case AI_RR_TotalPoints:
            if (rider->Actor) {
                keys[i] = -0xFFFF;
            } else {
                keys[i] = rider->getMetrix()->getTotals().TotalPoints;
            }
            break;
        }
    }
    SORT_shell(getNumRiders(), keys, order);
    for (int j = 0; j < NumberOfRidersAllocated; j++) {
        if (Riders[order[j]]->RaceRanking != j) {
            cRider* behind = 0;
            cRider* ahead = 0;
            if (j > 0) {
                ahead = Riders[order[j - 1]];
            }
            if (j < NumberOfRidersAllocated - 1) {
                behind = Riders[order[j + 1]];
            }
            cAudioInterface::bxAudio()->ChangePosition(Riders[order[j]], behind, ahead, Riders[order[j]]->RaceRanking, j);
        }
        Riders[order[j]]->RaceRanking = j;
    }
}
#endif

INCLUDE_ASM("ai/aigroup", ridersOnPath__3cAIP7cAIPath);
#ifdef SKIP_ASM
int cAI::ridersOnPath(cAIPath* path)
{
    int count = 0;
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        if (Riders[i]->getAIPath() == path) {
            count++;
        }
    }
    return count;
}
#endif

INCLUDE_ASM("ai/aigroup", aiRidersOnPath__3cAIP7cAIPath);
#ifdef SKIP_ASM
int cAI::aiRidersOnPath(cAIPath* path)
{
    int count = 0;
    for (int i = 0; i < NumberOfRidersAllocated; i++) {
        if (Riders[i]->isComputer() && Riders[i]->getAIPath() == path) {
            count++;
        }
    }
    return count;
}
#endif

