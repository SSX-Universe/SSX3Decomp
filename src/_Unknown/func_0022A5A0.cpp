#include "common.h"
#include "main/game.h"
#include "intersect/nash.h"
#include "object/instancenode.h"
#include "world/worldcache.h"
#include "vu0micro.h"

// Whether the instance can be drawn: both low flag bits set and its section and hull page loaded (PSP name).
inline bool FrustumIntersector::instancetest(tInstanceRecord* instance)
{
    if ((instance->m_iFlags & 3) != 3) {
        return false;
    }
    return world->isValid(instance);
}

// Adds a drawable instance to the inside list unless its bounding sphere falls outside one of the planes in
// visMask (PSP: cOcclusionMan::isSphereOccluded; VU0 micro subroutine 0xEF0 on the PS2).
inline void FrustumIntersector::insideinstance(tInstanceRecord* instance, unsigned int visMask)
{
    if (!instancetest(instance)) {
        return;
    }
    if (visMask != 0 && vu0MicroEF0(instance->m_fvBSphere, visMask) == 2) {
        return;
    }
    instancesinside[numinstancesinside++] = instance;
}

INCLUDE_ASM("_Unknown/func_0022A5A0", AddAllInstancesInside__18FrustumIntersectorP9CellClipTi);
#ifdef SKIP_ASM
// Adds every drawable instance in the inside cells.
void FrustumIntersector::AddAllInstancesInside(CellClipT* cells, int count)
{
    for (; count > 0; count--, cells++) {
        for (nash::Node* node = cells->pCell->nodesinside[0].head; node; node = node->next) {
            insideinstance(reinterpret_cast<tInstanceRecord*>(node), cells->uVisMask);
        }
    }
}
#endif
