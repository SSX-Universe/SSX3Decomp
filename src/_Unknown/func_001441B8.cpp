#include "common.h"
#include "ai/dangerman.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "visualfx/avalanche.h"

// cDangerMan::CalcAppliedDangerLevel (PSP name; cDangerMan::Update calls it in both builds).
INCLUDE_ASM("_Unknown/func_001441B8", CalcAppliedDangerLevel__10cDangerMani);
#ifdef SKIP_ASM
// The rider's danger level after its surroundings: an active avalanche nearby can raise it (3 within 1200,
// 2 within 3000, else 1); a level of 2 or more stands only while the rider is inside a live tracked danger
// element, and drops to 1 otherwise.
// 98.30%, see docs/problematic_functions.md
int cDangerMan::CalcAppliedDangerLevel(int riderIndex)
{
    cRider* rider = mpAI->Riders[riderIndex];
    int baseLevel = mRiderDangerTrack[riderIndex].baseLevel;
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
        float dx = pos.x - elem.pos.x;
        float radiusSq = elem.radius * elem.radius;
        float distSq = dx * dx;
        if (radiusSq < distSq) {
            continue;
        }
        float dy = pos.y - elem.pos.y;
        float dySq = dy * dy;
        if (radiusSq < dySq) {
            continue;
        }
        distSq += dySq;
        float dz = pos.z - elem.pos.z;
        distSq += dz * dz;
        if (!(radiusSq < distSq)) {
            return baseLevel;
        }
    }
    return 1;
}
#endif
