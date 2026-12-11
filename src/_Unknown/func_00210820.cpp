#include "common.h"
#include "fe/radarriderinfo.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "main/game.h"
#include "main/ssxapp.h"

INCLUDE_ASM("_Unknown/func_00210820", getRadarRiderLateralPos__Fi);
#ifdef SKIP_ASM
extern tRadarPathNode* gpRadarSegments;
extern tRadarRiderInfo gRadarRiderInfo[];

// Single reads of the node, inlined in the original.
static inline float SubX(tRadarPathNode* node, t4Vector& p)
{
    return p.x - node->OriginX;
}

static inline float SubY(tRadarPathNode* node, t4Vector& p)
{
    return p.y - node->OriginY;
}

static inline float AxisXOf(tRadarPathNode* node)
{
    return node->AxisX;
}

static inline float AxisYOf(tRadarPathNode* node)
{
    return node->AxisY;
}

// The rider's lateral position in its course segment: its position relative to the path node's origin projected on
// the node's axis; clears the slot's flag when the slot's first word is set (devvy: getRadarRiderLateralPos).
float getRadarRiderLateralPos(int index)
{
    tRadarPathNode* nodes = gpRadarSegments;
    cRider* rider = SSXApp->Game->AI->Riders[index];
    t4Vector pos = rider->getPosition();
    float dy = SubY(&nodes[gRadarRiderInfo[index].PathNode], pos);
    float dx = SubX(&nodes[gRadarRiderInfo[index].PathNode], pos);
    float lateral = dy * AxisYOf(&nodes[gRadarRiderInfo[index].PathNode]) + dx * AxisXOf(&nodes[gRadarRiderInfo[index].PathNode]);
    if (gRadarRiderInfo[index].NeedsReset) {
        gRadarRiderInfo[index].RelLateralValid = 0;
    }
    return lateral;
}
#endif
