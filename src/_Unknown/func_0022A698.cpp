#include "common.h"
#include "main/game.h"
#include "intersect/nash.h"
#include "world/worldcache.h"
#include "vu0micro.h"

// Adds a loaded patch to the inside list unless its bounding sphere (PSP m_fvBSphere, at 0x140) falls outside one
// of the planes in visMask (PSP: cOcclusionMan::isSphereOccluded; VU0 micro subroutine 0xEF0 on the PS2).
inline void FrustumIntersector::insidepatch(tPatchRecord* patch, unsigned int visMask)
{
    if (!world->isValid(patch)) {
        return;
    }
    if (visMask != 0 && vu0MicroEF0(*reinterpret_cast<const t4Vector*>(patch->Unknown40 + 0x100), visMask) == 2) {
        return;
    }
    patchesinside[numpatchesinside++] = patch;
}

INCLUDE_ASM("_Unknown/func_0022A698", AddAllPatchesInside__18FrustumIntersectorP9CellClipTi);
#ifdef SKIP_ASM
// Adds every loaded patch in the inside cells.
void FrustumIntersector::AddAllPatchesInside(CellClipT* cells, int count)
{
    for (; count > 0; count--, cells++) {
        for (nash::Node* node = cells->pCell->nodesinside[1].head; node; node = node->next) {
            insidepatch(reinterpret_cast<tPatchRecord*>(node), cells->uVisMask);
        }
    }
}
#endif
