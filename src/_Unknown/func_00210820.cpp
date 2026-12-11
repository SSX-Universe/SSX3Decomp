#include "common.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "main/game.h"
#include "main/ssxapp.h"

INCLUDE_ASM("_Unknown/func_00210820", getRadarRiderLateralPos__Fi);
#ifdef SKIP_ASM
// One node of the radar's course path (unnamed): the axis and the origin in the plane. Size 0x14.
struct tUnknownRadarPathNode {
    /* 0x00 */ float AxisX;
    /* 0x04 */ float AxisY;
    /* 0x08 */ float OriginX;
    /* 0x0C */ float OriginY;
    int Unknown10;
};

// One rider's radar slot (unnamed, see resetRadarRiders). Size 0x18.
struct tUnknownRadarSlot {
    /* 0x00 */ int Reset;
    /* 0x04 */ int PathNode;
    int Unknown08[3];
    /* 0x14 */ int RelLateralValid;
};

extern tUnknownRadarPathNode* gpRadarSegments;
extern tUnknownRadarSlot gRadarRiderInfo[];

// Single reads of the node, inlined in the original.
static inline float SubX(tUnknownRadarPathNode* node, t4Vector& p)
{
    return p.x - node->OriginX;
}

static inline float SubY(tUnknownRadarPathNode* node, t4Vector& p)
{
    return p.y - node->OriginY;
}

static inline float AxisXOf(tUnknownRadarPathNode* node)
{
    return node->AxisX;
}

static inline float AxisYOf(tUnknownRadarPathNode* node)
{
    return node->AxisY;
}

// The rider's lateral position in its course segment: its position relative to the path node's origin projected on
// the node's axis; clears the slot's flag when the slot's first word is set (devvy: getRadarRiderLateralPos).
float getRadarRiderLateralPos(int index)
{
    tUnknownRadarPathNode* nodes = gpRadarSegments;
    cRider* rider = SSXApp->Game->AI->Riders[index];
    t4Vector pos = rider->getPosition();
    float dy = SubY(&nodes[gRadarRiderInfo[index].PathNode], pos);
    float dx = SubX(&nodes[gRadarRiderInfo[index].PathNode], pos);
    float lateral = dy * AxisYOf(&nodes[gRadarRiderInfo[index].PathNode]) + dx * AxisXOf(&nodes[gRadarRiderInfo[index].PathNode]);
    if (gRadarRiderInfo[index].Reset) {
        gRadarRiderInfo[index].RelLateralValid = 0;
    }
    return lateral;
}
#endif
