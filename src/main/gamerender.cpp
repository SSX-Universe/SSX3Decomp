#include "common.h"
#include "main/game.h"
#include "intersect/nash.h"
#include "object/flexrailnode.h"
#include "object/instancenode.h"
#include "world/worldcache.h"
#include "vu0micro.h"
#include "world/chunkresolve.h"
#include "visualfx/fogparticleman.h"
#include "visualfx/lensfx.h"

INCLUDE_ASM("main/gamerender", func_00229F30);

INCLUDE_ASM("main/gamerender", func_00229F80__Fv);
#ifdef SKIP_ASM
void func_00229F80() {}
#endif

INCLUDE_ASM("main/gamerender", func_00229F88);

INCLUDE_ASM("main/gamerender", crossinginstance__18FrustumIntersectorP15tInstanceRecordUi);

INCLUDE_ASM("main/gamerender", crossingpatch__18FrustumIntersectorP12tPatchRecordUi);

INCLUDE_ASM("main/gamerender", crossingfogvolume__18FrustumIntersectorP23tParticleInstanceRecordUi);

INCLUDE_ASM("main/gamerender", AddAllInstancesCrossing__18FrustumIntersectorP9CellClipTi);
#ifdef SKIP_ASM
// Tests every instance in the crossing cells, then flushes the last one (crossinginstance with no instance).
void FrustumIntersector::AddAllInstancesCrossing(CellClipT* cells, int count)
{
    for (; count > 0; count--, cells++) {
        for (nash::Node* node = cells->pCell->nodesinside[0].head; node; node = node->next) {
            crossinginstance(reinterpret_cast<tInstanceRecord*>(node), cells->uVisMask);
        }
    }
    if (lastinstance) {
        crossinginstance(0, 0);
    }
}
#endif

INCLUDE_ASM("main/gamerender", AddAllPatchesCrossing__18FrustumIntersectorP9CellClipTi);
#ifdef SKIP_ASM
// Tests every patch in the crossing cells, then flushes the last one (crossingpatch with no patch).
void FrustumIntersector::AddAllPatchesCrossing(CellClipT* cells, int count)
{
    for (; count > 0; count--, cells++) {
        for (nash::Node* node = cells->pCell->nodesinside[1].head; node; node = node->next) {
            crossingpatch(reinterpret_cast<tPatchRecord*>(node), cells->uVisMask);
        }
    }
    if (lastpatch) {
        crossingpatch(0, 0);
    }
}
#endif

INCLUDE_ASM("main/gamerender", AddAllTypedCrossing__18FrustumIntersectorP9CellClipTi);
#ifdef SKIP_ASM
// Tests every fog volume and light halo in the crossing cells, then flushes the last fog volume (crossingfogvolume
// with no volume).
void FrustumIntersector::AddAllTypedCrossing(CellClipT* cells, int count)
{
    for (; count > 0; count--, cells++) {
        for (nash::Node* node = cells->pCell->nodesinside[2].head; node; node = node->next) {
            cTypedSpaceNode* typed = static_cast<cTypedSpaceNode*>(node);
            if (typed->type == kSNT_FogVol) {
                crossingfogvolume(reinterpret_cast<tParticleInstanceRecord*>(typed), cells->uVisMask);
            } else if (typed->type == kSNT_Halo) {
                crossinglighthalo(reinterpret_cast<tHaloRecord*>(typed));
            }
        }
    }
    if (lastfogvolume) {
        crossingfogvolume(0, 0);
    }
}
#endif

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

INCLUDE_ASM("main/gamerender", AddAllInstancesInside__18FrustumIntersectorP9CellClipTi);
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

INCLUDE_ASM("main/gamerender", AddAllPatchesInside__18FrustumIntersectorP9CellClipTi);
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

// Adds a fog volume to the inside list unless its bounding sphere (PSP m_fvBSphere, at 0x50) falls outside one of
// the planes in visMask (PSP: cOcclusionMan::isSphereOccluded; VU0 micro subroutine 0xEF0 on the PS2).
inline void FrustumIntersector::insidefogvolume(tParticleInstanceRecord* volume, unsigned int visMask)
{
    if (visMask != 0 && vu0MicroEF0(*reinterpret_cast<const t4Vector*>(volume->Unknown00 + 0x50), visMask) == 2) {
        return;
    }
    fogvolumesinside[numfogvolumesinside++] = volume;
}

INCLUDE_ASM("main/gamerender", AddAllTypedInside__18FrustumIntersectorP9CellClipTi);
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

INCLUDE_ASM("main/gamerender", func_0022A830);

INCLUDE_ASM("main/gamerender", __18FrustumIntersectorPQ24nash4NashR13cOcclusionManRC9tBoundBoxP6cWorld);

INCLUDE_ASM("main/gamerender", render__5cGame);

INCLUDE_ASM("main/gamerender", func_0022C078);

INCLUDE_ASM("main/gamerender", func_0022C1B0);

INCLUDE_ASM("main/gamerender", func_0022C3B8);

INCLUDE_ASM("main/gamerender", func_0022C410);

INCLUDE_ASM("main/gamerender", func_0022C620);

INCLUDE_ASM("main/gamerender", renderFogVolumes__5cGameRC18FrustumIntersector);
#ifdef SKIP_ASM
void cGame::renderFogVolumes(const FrustumIntersector& frustum)
{
    int count;
    tParticleInstanceRecord* const* volumes = frustum.getfogvolumesinside(count);
    if (count) {
        FogMan->addFogInstance(const_cast<const tParticleInstanceRecord**>(volumes), count, kGMClipCodes_Unknown);
    }
    volumes = frustum.getfogvolumescrossing(count);
    if (count) {
        FogMan->addFogInstance(const_cast<const tParticleInstanceRecord**>(volumes), count, static_cast<GMClipCodes>(2));
    }
    FogMan->render();
}
#endif

INCLUDE_ASM("main/gamerender", renderLightHalos__5cGameRC18FrustumIntersectori);
#ifdef SKIP_ASM
void cGame::renderLightHalos(const FrustumIntersector& frustum, int view)
{
    LensFxMan->mbLocked = 1;
    LensFxMan->Reset(view);
    int count;
    tHaloRecord* const* halos = frustum.gethalorecordsinside(count);
    if (count) {
        LensFxMan->AddLightHalos(const_cast<const tHaloRecord**>(halos), count, kGMClipCodes_Unknown, view);
    }
    halos = frustum.gethalorecordscrossing(count);
    if (count) {
        LensFxMan->AddLightHalos(const_cast<const tHaloRecord**>(halos), count, static_cast<GMClipCodes>(2), view);
    }
    LensFxMan->render(view);
    LensFxMan->mbLocked = 0;
}
#endif

INCLUDE_ASM("main/gamerender", renderVideo__5cGame);
