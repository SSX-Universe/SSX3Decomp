#include "common.h"
#include "main/game.h"
#include "intersect/nash.h"
#include "object/flexrailnode.h"
#include "world/chunkresolve.h"
#include "vu0micro.h"

// Adds a fog volume to the inside list unless its bounding sphere (PSP m_fvBSphere, at 0x50) falls outside one of
// the planes in visMask (PSP: cOcclusionMan::isSphereOccluded; VU0 micro subroutine 0xEF0 on the PS2).
inline void FrustumIntersector::insidefogvolume(tParticleInstanceRecord* volume, unsigned int visMask)
{
    if (visMask != 0 && vu0MicroEF0(*reinterpret_cast<const t4Vector*>(volume->Unknown00 + 0x50), visMask) == 2) {
        return;
    }
    fogvolumesinside[numfogvolumesinside++] = volume;
}

INCLUDE_ASM("_Unknown/func_0022A770", AddAllTypedInside__18FrustumIntersectorP9CellClipTi);
#ifdef SKIP_ASM
// Adds every fog volume and light halo in the inside cells.
void FrustumIntersector::AddAllTypedInside(CellClipT* cells, int count)
{
    for (; count > 0; count--, cells++) {
        for (nash::Node* node = cells->pCell->nodesinside[2].head; node; node = node->next) {
            cTypedSpaceNode* typed = static_cast<cTypedSpaceNode*>(node);
            if (typed->type == kSNT_FogVol) {
                insidefogvolume(reinterpret_cast<tParticleInstanceRecord*>(typed), cells->uVisMask);
            } else if (typed->type == kSNT_Halo) {
                insidelighthalo(reinterpret_cast<tHaloRecord*>(typed));
            }
        }
    }
}
#endif
