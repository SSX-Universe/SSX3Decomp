// Out-of-line copies of cDangerMan functions in the ai unity unit's inline run (after inline/ai_144068): retail
// emits them among the deferred inline copies, so they were inline there. The bodies stay in this unit because
// ai/dangerman's callers only match while they can't be seen (see src/inline/README.md).
#include "common.h"
#include "ai/dangerman.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "visualfx/avalanche.h"

INCLUDE_ASM("inline/dangerman_1441A0", DeleteTrackedDangerElemRecord__10cDangerManPQ210cDangerMan15tDangerElemInfo);
#ifdef SKIP_ASM
void cDangerMan::DeleteTrackedDangerElemRecord(tDangerElemInfo* pElemInfo)
{
    pElemInfo->state = keDangerElemState_Dead;
    mTrackedDangerElemNum--;
}
#endif

// cDangerMan::CalcAppliedDangerLevel (PSP name; cDangerMan::Update calls it in both builds).
INCLUDE_ASM("inline/dangerman_1441A0", CalcAppliedDangerLevel__10cDangerMani);
#ifdef SKIP_ASM
// The rider's danger level after its surroundings: an active avalanche nearby can raise it (3 within 1200,
// 2 within 3000, else 1); a level of 2 or more stands only while the rider is inside a live tracked danger
// element, and drops to 1 otherwise.
int cDangerMan::CalcAppliedDangerLevel(int aiIndex)
{
    cRider* rider = mpAI->Riders[aiIndex];
    int baseLevel = mRiderDangerTrack[aiIndex].baseLevel;
    if (baseLevel == 0) {
        return 0;
    }
    const t4Vector& pos = rider->getPosition();
    if (mNumActiveAvalanche) {
        tAvalanchePositionalData data = cAvalanche::getAvalancheDataByPosition(t3Vector(pos));
        int level = 1;
        if (data.m_distance < 1200.446f) {
            level = 3;
        } else if (data.m_distance < 2999.697f) {
            level = 2;
        }
        if (baseLevel < level) {
            return level;
        }
    }
    if (baseLevel < 2) {
        return 1;
    }
    if (mTrackedDangerElemNum == 0) {
        return 1;
    }
    int numLeft = mTrackedDangerElemNum;
    for (int i = 0; i < 64 && numLeft != 0; i++) {
        tDangerElemInfo& elem = mTrackedDangerElems[i];
        if (elem.state == keDangerElemState_Dead) {
            continue;
        }
        numLeft--;
        float radiusSq = elem.radius * elem.radius;
        float dx = elem.pos.Vector.X - pos.Vector.X;
        dx *= dx;
        if (dx > radiusSq) {
            continue;
        }
        float dy = elem.pos.Vector.Y - pos.Vector.Y;
        dy *= dy;
        if (dy > radiusSq) {
            continue;
        }
        float dz = elem.pos.Vector.Z - pos.Vector.Z;
        dz *= dz;
        if (!(dx + dy + dz > radiusSq)) {
            return baseLevel;
        }
    }
    return 1;
}
#endif
