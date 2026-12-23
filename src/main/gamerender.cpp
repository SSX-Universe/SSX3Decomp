#include "common.h"
#include "main/game.h"
#include "intersect/nash.h"
#include "main/occlude.h"
#include "render/ps2graphicsman.h"
#include "object/flexrailnode.h"
#include "object/instancenode.h"
#include "world/worldcache.h"
#include "vu0micro.h"
#include "world/chunkresolve.h"
#include "visualfx/fogparticleman.h"
#include "visualfx/lensfx.h"
#include "render/graphicsman.h"
#include "intersect/bxnash.h"
#include "main/bxloadindicator.h"
#include "render/font.h"
#include "render/rendertoggles.h"
#include "camera/camera.h"
#include "bx/math3d.h"
#include "object/skybox.h"
#include "object/crowdman3d.h"
#include "object/particlenode.h"
#include "main/crowdman2d.h"
#include "main/streampause.h"
#include "ai/ai.h"
#include "ui/uiengine.h"
#include "util/menu.h"
#include "wscript/wscriptman.h"
#include "scripter/ssxscriptengine.h"
#include "sound/ssxaudio.h"
#include "sound/icepick/worldtriggermanager.h"
#include "render/bezierman.h"
#include "render/depthfog.h"
#include "object/objnode.h"

// Sets VU0 up for the frustum tests with the clip and guard band matrices (unnamed).
void loadClipMatrices(const t4Matrix& clipmatrix, const t4Matrix& guardbandmat);
// Empty on the PS2; called with the camera box (unnamed).
void func_00229F80(const tBoundBox& box);

// The corners of a nash cell's box in cell units, grown by 0.2 of a cell on each side: two vectors for
// vu0Micro570Cell, kept as plain floats so the table can be initialised (t4Vector has constructors).
float kFrustumCellBounds[2][4] = {
    { -0.2f, -0.2f, -0.2f, -0.2f },
    { 1.2f, 1.2f, 1.2f, 1.2f },
};

INCLUDE_ASM("main/gamerender", loadClipMatrices__FRC8t4MatrixT0);
#ifdef SKIP_ASM
// EA hand-written VU0 code: copies the two matrices to VU0 data memory from quadword 0x40 on.
void loadClipMatrices(const t4Matrix& clipmatrix, const t4Matrix& guardbandmat)
{
    asm volatile(".set push\n"
                 ".set noreorder\n"
                 "ctc2.ni %0, $vi1\n"
                 "lqc2 $vf1, 0x0(%1)\n"
                 "lqc2 $vf2, 0x10(%1)\n"
                 "lqc2 $vf3, 0x20(%1)\n"
                 "lqc2 $vf4, 0x30(%1)\n"
                 "vsqi.xyzw $vf1, ($vi1++)\n"
                 "vsqi.xyzw $vf2, ($vi1++)\n"
                 "vsqi.xyzw $vf3, ($vi1++)\n"
                 "vsqi.xyzw $vf4, ($vi1++)\n"
                 "lqc2 $vf1, 0x0(%2)\n"
                 "lqc2 $vf2, 0x10(%2)\n"
                 "lqc2 $vf3, 0x20(%2)\n"
                 "lqc2 $vf4, 0x30(%2)\n"
                 "vsqi.xyzw $vf1, ($vi1++)\n"
                 "vsqi.xyzw $vf2, ($vi1++)\n"
                 "vsqi.xyzw $vf3, ($vi1++)\n"
                 "vsqi.xyzw $vf4, ($vi1++)\n"
                 ".set pop"
                 :
                 : "r"(0x40), "r"(&clipmatrix), "r"(&guardbandmat)
                 : "memory");
}
#endif

INCLUDE_ASM("main/gamerender", func_00229F80__FRC9tBoundBox);
#ifdef SKIP_ASM
void func_00229F80(const tBoundBox& box) {}
#endif

INCLUDE_ASM("main/gamerender", loadOcclusionSlot__FiRC8t4VectorRC8t4Matrix);
#ifdef SKIP_ASM
// EA hand-written VU0 code: copies a vector and a matrix to VU0 data memory, five quadwords per slot from 0x50 on.
void loadOcclusionSlot(int slot, const t4Vector& vector, const t4Matrix& matrix)
{
    asm volatile(".set push\n"
                 ".set noreorder\n"
                 "ctc2.ni %0, $vi1\n"
                 "lqc2 $vf1, 0x0(%1)\n"
                 "lqc2 $vf2, 0x0(%2)\n"
                 "lqc2 $vf3, 0x10(%2)\n"
                 "lqc2 $vf4, 0x20(%2)\n"
                 "lqc2 $vf5, 0x30(%2)\n"
                 "vsqi.xyzw $vf1, ($vi1++)\n"
                 "vsqi.xyzw $vf2, ($vi1++)\n"
                 "vsqi.xyzw $vf3, ($vi1++)\n"
                 "vsqi.xyzw $vf4, ($vi1++)\n"
                 "vsqi.xyzw $vf5, ($vi1++)\n"
                 ".set pop"
                 :
                 : "r"(slot * 5 + 0x50), "r"(&vector), "r"(&matrix)
                 : "memory");
}
#endif

// Whether the instance can be drawn: both low flag bits set and its section and hull page loaded (PSP name).
inline bool FrustumIntersector::instancetest(tInstanceRecord* inst)
{
    if ((inst->m_iFlags & 3) != 3) {
        return false;
    }
    return world->isValid(inst);
}

INCLUDE_ASM("main/gamerender", crossinginstance__18FrustumIntersectorP15tInstanceRecordUi);
#ifdef SKIP_ASM
// Starts the frustum test of an instance and sorts the previous one by the code its test left behind: the
// VU0 micro program runs while the next record is fetched. Called with no record to sort the last one.
void FrustumIntersector::crossinginstance(tInstanceRecord* inst, unsigned int vismask)
{
    int code;
    if (inst) {
        if (!instancetest(inst)) {
            return;
        }
        t4Vector min(inst->m_fvMin, 1.0f);
        t4Vector max(inst->m_fvMax, 1.0f);
        code = vu0MicroDB8Result();
        vu0MicroDB8(min, max, inst->m_fvBSphere, vismask);
    } else {
        code = vu0MicroDB8Result();
    }
    switch (code) {
    case 0:
    case 3:
        if (lastinstance) {
            instancesinside[numinstancesinside++] = lastinstance;
        }
        break;
    case 4:
        if (lastinstance) {
            instancescrossing[numinstancescrossing++] = lastinstance;
        }
        break;
    case 1:
    case 2:
        break;
    }
    lastinstance = inst;
}
#endif

INCLUDE_ASM("main/gamerender", crossingpatch__18FrustumIntersectorP12tPatchRecordUi);
#ifdef SKIP_ASM
// Starts the frustum test of a patch and sorts the previous one by the code its test left behind: the
// VU0 micro program runs while the next record is fetched. Called with no record to sort the last one.
void FrustumIntersector::crossingpatch(tPatchRecord* patch, unsigned int vismask)
{
    int code;
    if (patch) {
        if (!world->isValid(patch)) {
            return;
        }
        t4Vector min(patch->m_fvMin, 1.0f);
        t4Vector max(patch->m_fvMax, 1.0f);
        code = vu0MicroDB8Result();
        vu0MicroDB8(min, max, patch->m_fvBSphere, vismask);
    } else {
        code = vu0MicroDB8Result();
    }
    switch (code) {
    case 0:
    case 3:
        if (lastpatch) {
            patchesinside[numpatchesinside++] = lastpatch;
        }
        break;
    case 4:
        if (lastpatch) {
            patchescrossing[numpatchescrossing++] = lastpatch;
        }
        break;
    case 1:
    case 2:
        break;
    }
    lastpatch = patch;
}
#endif

INCLUDE_ASM("main/gamerender", crossingfogvolume__18FrustumIntersectorP23tParticleInstanceRecordUi);
#ifdef SKIP_ASM
// Starts the frustum test of a fog volume and sorts the previous one by the code its test left behind: the
// VU0 micro program runs while the next record is fetched. Called with no record to sort the last one.
void FrustumIntersector::crossingfogvolume(tParticleInstanceRecord* fogvolume, unsigned int vismask)
{
    int code;
    if (fogvolume) {
        t4Vector min(fogvolume->m_fvMin, 1.0f);
        t4Vector max(fogvolume->m_fvMax, 1.0f);
        code = vu0MicroDB8Result();
        vu0MicroDB8(min, max, *reinterpret_cast<const t4Vector*>(fogvolume->m_fvBSphere), vismask);
    } else {
        code = vu0MicroDB8Result();
    }
    switch (code) {
    case 0:
    case 3:
        if (lastfogvolume) {
            fogvolumesinside[numfogvolumesinside++] = lastfogvolume;
        }
        break;
    case 4:
        if (lastfogvolume) {
            fogvolumescrossing[numfogvolumescrossing++] = lastfogvolume;
        }
        break;
    case 1:
    case 2:
        break;
    }
    lastfogvolume = fogvolume;
}
#endif

INCLUDE_ASM("main/gamerender", AddAllInstancesCrossing__18FrustumIntersectorP9CellClipTi);
#ifdef SKIP_ASM
// Tests every instance in the crossing cells, then flushes the last one (crossinginstance with no instance).
void FrustumIntersector::AddAllInstancesCrossing(CellClipT* pCellClip, int nCellClips)
{
    for (; nCellClips > 0; nCellClips--, pCellClip++) {
        for (nash::Node* node = pCellClip->pCell->nodesinside[0].head; node; node = node->next) {
            crossinginstance(reinterpret_cast<tInstanceRecord*>(node), pCellClip->uVisMask);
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
void FrustumIntersector::AddAllPatchesCrossing(CellClipT* pCellClip, int nCellClips)
{
    for (; nCellClips > 0; nCellClips--, pCellClip++) {
        for (nash::Node* node = pCellClip->pCell->nodesinside[1].head; node; node = node->next) {
            crossingpatch(reinterpret_cast<tPatchRecord*>(node), pCellClip->uVisMask);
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
void FrustumIntersector::AddAllTypedCrossing(CellClipT* pCellClip, int nCellClips)
{
    for (; nCellClips > 0; nCellClips--, pCellClip++) {
        for (nash::Node* node = pCellClip->pCell->nodesinside[2].head; node; node = node->next) {
            cTypedSpaceNode* typed = static_cast<cTypedSpaceNode*>(node);
            if (typed->type == kSNT_FogVol) {
                crossingfogvolume(reinterpret_cast<tParticleInstanceRecord*>(typed), pCellClip->uVisMask);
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

// Adds a drawable instance to the inside list unless its bounding sphere falls outside one of the planes in
// visMask (PSP: cOcclusionMan::isSphereOccluded; VU0 micro subroutine 0xEF0 on the PS2).
inline void FrustumIntersector::insideinstance(tInstanceRecord* inst, unsigned int vismask)
{
    if (!instancetest(inst)) {
        return;
    }
    if (vismask != 0 && vu0MicroEF0(inst->m_fvBSphere, vismask) == 2) {
        return;
    }
    instancesinside[numinstancesinside++] = inst;
}

INCLUDE_ASM("main/gamerender", AddAllInstancesInside__18FrustumIntersectorP9CellClipTi);
#ifdef SKIP_ASM
// Adds every drawable instance in the inside cells.
void FrustumIntersector::AddAllInstancesInside(CellClipT* pCellClip, int nCellClips)
{
    for (; nCellClips > 0; nCellClips--, pCellClip++) {
        for (nash::Node* node = pCellClip->pCell->nodesinside[0].head; node; node = node->next) {
            insideinstance(reinterpret_cast<tInstanceRecord*>(node), pCellClip->uVisMask);
        }
    }
}
#endif

// Adds a loaded patch to the inside list unless its bounding sphere (PSP m_fvBSphere, at 0x140) falls outside one
// of the planes in visMask (PSP: cOcclusionMan::isSphereOccluded; VU0 micro subroutine 0xEF0 on the PS2).
inline void FrustumIntersector::insidepatch(tPatchRecord* patch, unsigned int vismask)
{
    if (!world->isValid(patch)) {
        return;
    }
    if (vismask != 0 && vu0MicroEF0(patch->m_fvBSphere, vismask) == 2) {
        return;
    }
    patchesinside[numpatchesinside++] = patch;
}

INCLUDE_ASM("main/gamerender", AddAllPatchesInside__18FrustumIntersectorP9CellClipTi);
#ifdef SKIP_ASM
// Adds every loaded patch in the inside cells.
void FrustumIntersector::AddAllPatchesInside(CellClipT* pCellClip, int nCellClips)
{
    for (; nCellClips > 0; nCellClips--, pCellClip++) {
        for (nash::Node* node = pCellClip->pCell->nodesinside[1].head; node; node = node->next) {
            insidepatch(reinterpret_cast<tPatchRecord*>(node), pCellClip->uVisMask);
        }
    }
}
#endif

// Adds a fog volume to the inside list unless its bounding sphere (PSP m_fvBSphere, at 0x50) falls outside one of
// the planes in visMask (PSP: cOcclusionMan::isSphereOccluded; VU0 micro subroutine 0xEF0 on the PS2).
inline void FrustumIntersector::insidefogvolume(tParticleInstanceRecord* fogvolume, unsigned int vismask)
{
    if (vismask != 0 && vu0MicroEF0(*reinterpret_cast<const t4Vector*>(fogvolume->m_fvBSphere), vismask) == 2) {
        return;
    }
    fogvolumesinside[numfogvolumesinside++] = fogvolume;
}

INCLUDE_ASM("main/gamerender", AddAllTypedInside__18FrustumIntersectorP9CellClipTi);
#ifdef SKIP_ASM
// Adds every fog volume and light halo in the inside cells.
void FrustumIntersector::AddAllTypedInside(CellClipT* pCellClip, int nCellClips)
{
    for (; nCellClips > 0; nCellClips--, pCellClip++) {
        for (nash::Node* node = pCellClip->pCell->nodesinside[2].head; node; node = node->next) {
            cTypedSpaceNode* typed = static_cast<cTypedSpaceNode*>(node);
            if (typed->type == kSNT_FogVol) {
                insidefogvolume(reinterpret_cast<tParticleInstanceRecord*>(typed), pCellClip->uVisMask);
            } else if (typed->type == kSNT_Halo) {
                insidelighthalo(reinterpret_cast<tHaloRecord*>(typed));
            }
        }
    }
}
#endif

INCLUDE_ASM("main/gamerender", __cl__C15FrustumCallbackRCQ24nash4CellRCQ24nash7CellKey);
#ifdef SKIP_ASM
// A cell's bounding sphere: its middle, with a radius of 0.7 * sqrt(3) cell sizes.
static inline void cellSphere(t4Vector& sphere, const nash::CellKey& key)
{
    t4Vector s;
    float size = ipow2f(key.level);
    s.Vector.W = size * 1.2124355f;
    s.Vector.X = (key.x + 0.5f) * size;
    s.Vector.Y = (key.y + 0.5f) * size;
    s.Vector.Z = (key.z + 0.5f) * size;
    sphere = s;
}

// The box clip code from the codes vu0Micro570Cell left: 1 outside, 2 crossing, 0 inside.
static inline void clipResult(int& clip)
{
    int vi1;
    int vi2;
    vu0Micro570Result(vi1, vi2);
    if (vi2 != 0) {
        clip = 1;
    } else if (vi1 != 0) {
        clip = 2;
    } else {
        clip = 0;
    }
}

// Sorts a cell's sphere against the curtains in mask: 0 when a curtain hides it, 2 when it crosses one, else 1.
// Curtains the sphere is wholly clear of are dropped from mask.
static inline int curtainTest(cOcclusionMan& om, unsigned int& mask, const t4Vector& sphere)
{
    int result = 1;
    for (int i = 0; i < om.m_iNumActive; i++) {
        unsigned int bit = 1 << i;
        if (mask & bit) {
            int code = vu0Micro948(&om.m_InView[i].pVis->m_fvPlaneCoeffs, sphere);
            if (code == 0) {
                return 0;
            }
            if (code == 2) {
                result = 2;
            } else {
                mask &= ~bit;
            }
        }
    }
    return result;
}

// Sorts one cell against the view (DevvyDont FrustumCallback_operatorCall): unless its parent was wholly inside,
// the cell's box goes through the VU0 frustum clip (0 inside, 1 outside, 2 crossing), and with curtains in the
// mask its sphere is tested against them. Inside cells go to the frustum intersector's inside list and their
// children are all inside; crossing cells go to the crossing list and their children are tested again.
void FrustumCallback::operator()(const nash::Cell& cell, const nash::CellKey& key) const
{
    int box[4];
    t4Vector sphere;
    unsigned int mask = vismask;
    int clip;
    if (unknown) {
        clip = 0;
        if (mask != 0) {
            cellSphere(sphere, key);
        }
    } else {
        box[0] = key.x;
        box[1] = key.y;
        box[2] = key.z;
        box[3] = (key.level + 127) << 23;
        vu0Micro570Cell(box, reinterpret_cast<const t4Vector*>(kFrustumCellBounds), frustumintersector.clipmatrix);
        if (mask != 0) {
            cellSphere(sphere, key);
        }
        clipResult(clip);
    }
    bool outside = clip == 1;
    if (outside) {
        return;
    }
    if (mask != 0 && curtainTest(occlusionman, mask, sphere) == 0) {
        return;
    }
    if (clip == 0) {
        frustumintersector.cellsinside[frustumintersector.numcellsinside].pCell = &cell;
        frustumintersector.cellsinside[frustumintersector.numcellsinside].uVisMask = mask;
        frustumintersector.numcellsinside++;
        cell.traverse(FrustumCallback(frustumintersector, occlusionman, mask, true), key);
    } else if (clip == 2) {
        frustumintersector.cellscrossing[frustumintersector.numcellscrossing].pCell = &cell;
        frustumintersector.cellscrossing[frustumintersector.numcellscrossing].uVisMask = mask;
        frustumintersector.numcellscrossing++;
        cell.traverse(FrustumCallback(frustumintersector, occlusionman, mask, false), key);
    }
}
#endif

INCLUDE_ASM("main/gamerender", __18FrustumIntersectorPQ24nash4NashR13cOcclusionManRC9tBoundBoxP6cWorld);
#ifdef SKIP_ASM
// Sorts the world's cells, then their patches, instances and typed nodes, into inside and crossing the view
// frustum (PSP name and parameters).
FrustumIntersector::FrustumIntersector(nash::Nash* nash, cOcclusionMan& om, const tBoundBox& b, cWorld* w)
    : occlusionman(om), camerabox(b), world(w)
{
    numcellsinside = 0;
    numcellscrossing = 0;
    numinstancesinside = 0;
    numinstancescrossing = 0;
    numpatchesinside = 0;
    numpatchescrossing = 0;
    numfogvolumesinside = 0;
    numfogvolumescrossing = 0;
    numlighthalosinside = 0;
    numlighthaloscrossing = 0;
    lastinstance = 0;
    lastpatch = 0;
    lastfogvolume = 0;
    clipmatrix = cGraphicsMan::TheGraphicsMan->GetNetMatrix();
    guardbandmat = static_cast<cPS2GraphicsMan*>(cGraphicsMan::TheGraphicsMan)->GuardBandMatrix;
    occlusionman.updateView(camerabox);
    loadClipMatrices(clipmatrix, guardbandmat);
    func_00229F80(camerabox);
    nash->traverse(FrustumCallback(*this, occlusionman, occlusionman.getVisMask(), false));
    AddAllPatchesInside(cellsinside, numcellsinside);
    AddAllInstancesInside(cellsinside, numcellsinside);
    AddAllTypedInside(cellsinside, numcellsinside);
    AddAllPatchesCrossing(cellscrossing, numcellscrossing);
    AddAllInstancesCrossing(cellscrossing, numcellscrossing);
    AddAllTypedCrossing(cellscrossing, numcellscrossing);
}
#endif

INCLUDE_ASM("main/gamerender", render__5cGame);
#ifdef SKIP_ASM
// 97.13%: &frustum is hoisted out of the view loop and the 0xFFCFFFFF mask spilled (see
// docs/problematic_functions.md). The view box is written out here: the PSP has it as an out-of-line
// calcboundboxfromfrustum, but inlining it gives the corner stores a frame base pointer retail doesn't have.
bool cGame::render()
{
    if (!cGraphicsMan::TheGraphicsMan->IsRenderReady()) {
        return false;
    }
    cGraphicsMan::TheGraphicsMan->RenderFullScreenEffects(-1);
    if (!StreamPause->StreamFocusRender(updateStreamFocus())) {
        return true;
    }
    if (drawFade()) {
        return true;
    }
    if (ScriptEngine->mIsPlaying) {
        renderVideo();
        return true;
    }
    cGarbageMan::Update();
    cGraphicsMan* gfx = cGraphicsMan::TheGraphicsMan;
    gfx->mSpecTexID = gfx->getEffectTexMap(gfx->m_SpecularTextureId[eRSCamera0]);
    gfx->mPatchSpecTexID = gfx->getEffectTexMap(gfx->m_PatchSpecularTextureId[eRSCamera0]);
    LensFxMan->mNumViews = ViewMan->getNumView();
    gfx->mNumViews = ViewMan->getNumView();
    for (unsigned int view = 0; view < ViewMan->getNumView(); view++) {
        cGraphicsMan::TheGraphicsMan->mViewIndex = view;
        cGraphicsMan::TheGraphicsMan->ClearProjTextures();
        ViewMan->m_uiCurrentView = view;
        cCamera* camera = ViewMan->getCurrentView();
        cGraphicsMan::TheGraphicsMan->SetViewportWindow(ViewMan->m_ViewRect[view], true);
        cGraphicsMan::TheGraphicsMan->SetView(camera->CamMat);
        cGraphicsMan::TheGraphicsMan->SetViewportPerspective(camera->View, 1.0f, camera->Far);
        cGraphicsMan::TheGraphicsMan->SetPixelTest(GM_DEPTH_GREATER_EQUAL, GM_ATEST_GREATER, 0xD);
        SkyBox->render();
        cGraphicsMan::TheGraphicsMan->SetViewportPerspective(camera->View, camera->Near, camera->Far);
        cGraphicsMan::TheGraphicsMan->RenderFullScreenEffects(view);
        cGraphicsMan::TheGraphicsMan->SetDrawLayer(4);
        cGraphicsMan::TheGraphicsMan->SetTexture(
            cGraphicsMan::TheGraphicsMan->getEffectTexMap(cGraphicsMan::TheGraphicsMan->m_SpecularTextureId[eRSCamera0]), 1);
        cGraphicsMan::TheGraphicsMan->CurrentDrawState()->blendMode(GM_SRCxSRC_ALPHA__DSTxONE, DS_CONTEXT_1);
        cGraphicsMan::TheGraphicsMan->CurrentDrawState()->clampMode(GM_CLAMP_CLAMPU_CLAMPV, DS_CONTEXT_1);
        cGraphicsMan::TheGraphicsMan->SetPixelTest(GM_DEPTH_GREATER_EQUAL, GM_ATEST_GREATER, 0xD);
        cGraphicsMan::TheGraphicsMan->SetDrawLayer(4);
        tBoundBox box;
        // The box around the view frustum between the near and far planes: the eight corners of the inverse
        // view's axes at the two distances (PSP calcboundboxfromfrustum).
        const t4Matrix& netMatrix = cGraphicsMan::TheGraphicsMan->GetNetMatrix();
        float nearPlane = camera->Near;
        float farPlane = camera->Far;
        t4Matrix inverse(netMatrix);
        reinterpret_cast<t4mat*>(&inverse)->invert();
        // The rows of the inverse, read in place.
        const t4Vector& x = inverse.getXAxis();
        const t4Vector& y = inverse.getYAxis();
        const t4Vector& z = inverse.getZAxis();
        const t4Vector& offset = inverse.getOffset();
        tBoundBox& bounds = box;
        t4Vector corner;
        corner = nearPlane * (offset - z + x + y);
        corner.Vector.W = 1.0f;
        bounds.MinPoint = corner;
        bounds.MaxPoint = corner;
        corner = nearPlane * (offset - z + x - y);
        corner.Vector.W = 1.0f;
        bounds.add(corner);
        corner = nearPlane * (offset - z - x + y);
        corner.Vector.W = 1.0f;
        bounds.add(corner);
        corner = nearPlane * (offset - z - x - y);
        corner.Vector.W = 1.0f;
        bounds.add(corner);
        corner = farPlane * (offset + z - x - y);
        corner.Vector.W = 1.0f;
        bounds.add(corner);
        corner = farPlane * (offset + z - x + y);
        corner.Vector.W = 1.0f;
        bounds.add(corner);
        corner = farPlane * (offset + z + x - y);
        corner.Vector.W = 1.0f;
        bounds.add(corner);
        corner = farPlane * (offset + z + x + y);
        corner.Vector.W = 1.0f;
        bounds.add(corner);
        FrustumIntersector frustum(BXNash, *OcclusionMan, box, World);
        renderBuckets();
        CrowdMan2d->renderFlashes();
        CrowdMan3d->render();
        MultiParticleMan->render();
        cGraphicsMan::TheGraphicsMan->SetDrawLayer(4);
        AI->render();
        renderModels(frustum);
        renderFogVolumes(frustum);
        renderLightHalos(frustum, view);
        cGraphicsMan::TheGraphicsMan->SetDrawLayer(2);
        renderPatches(frustum);
    }
    cGraphicsMan::TheGraphicsMan->SetViewportWindow(0.0f, 0.0f, (float)cGraphicsMan::TheGraphicsMan->GetScreenWidth(),
                                                    (float)cGraphicsMan::TheGraphicsMan->GetScreenHeight(), true);
    cGraphicsMan::TheGraphicsMan->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f, false, false);
    cGraphicsMan::TheGraphicsMan->SetView(t4Matrix::Identity);
    cGraphicsMan::TheGraphicsMan->SetDrawLayer(24);
    cGraphicsMan::TheGraphicsMan->SetBlendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
    DebugFont->setScale(0.8f, 0.8f);
    DebugFont->setShadowOffset(t2Vector(2.0f, 2.0f));
    DebugFont->setColor(tARGB(1.0f, 0.8f, 0.8f, 0.0f));
    if (MenuSys->isActive()) {
        MenuSys->render();
        DebugFont->setShadowOffset(t2Vector(2.0f, 2.0f));
        DebugFont->setColor(tARGB(1.0f, 0.8f, 0.8f, 0.0f));
    }
    cGraphicsMan::TheGraphicsMan->SetDefaultDrawState();
    cGraphicsMan::TheGraphicsMan->SetDrawLayer(24);
    cGraphicsMan::TheGraphicsMan->SetBlendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
    DebugFont->setShadowOffset(t2Vector(2.0f, 2.0f));
    DebugFont->setColor(tARGB(1.0f, 0.8f, 0.8f, 0.0f));
    if (!cRenderToggles::m_DisableHUD) {
        DebugFont->clearShadowOffset();
        UI->render2D();
        WScriptMan->render();
    }
    ScriptEngine->Render();
    LoadIndicator->Render();
    cGraphicsMan::TheGraphicsMan->DrawFrame();
    gSSXAudio->Update((float)mUpdateTick * (1.0f / 60.0f), true);
    gWorldTriggerManager->Update();
    mUpdateTick = 0;
    return true;
}
#endif

INCLUDE_ASM("main/gamerender", renderModels__5cGameRC18FrustumIntersector);
#ifdef SKIP_ASM
// Draws the instances the frustum test found, with the camera's specular texture; flag 0x20 marks the ones
// crossing the frustum.
void cGame::renderModels(const FrustumIntersector& frustum)
{
    cGraphicsMan::TheGraphicsMan->SetTexture(
        cGraphicsMan::TheGraphicsMan->getEffectTexMap(cGraphicsMan::TheGraphicsMan->m_SpecularTextureId[eRSCamera0]), 1);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->m_bitGroups[1] =
        (cGraphicsMan::TheGraphicsMan->CurrentDrawState()->m_bitGroups[1] & ~(DS_ABLEND_BITS << 5)) | (GM_SRCxDST_ALPHA__DSTxONE << (DS_ABLEND_SHIFT + 5));
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->m_bitGroups[0] |= GM_CLAMP_CLAMPU_CLAMPV << (DS_CLAMP_SHIFT + 2); // context 1

    int flags = ViewMan->getNumView() >= 2 ? 0x400 : 0xC00;
    int count;
    tInstanceRecord* const* instances = frustum.getinstancesinside(count);
    for (int i = 0; i < count; i++) {
        cGraphicsMan::TheGraphicsMan->RenderModel(instances[i], 0, 0, flags);
    }
    instances = frustum.getinstancescrossing(count);
    for (int j = 0; j < count; j++) {
        cGraphicsMan::TheGraphicsMan->RenderModel(instances[j], 0, 0, flags | 0x20);
    }
}
#endif

// The terrain patch pass of one view (PS2 only, no known name): empties the Bezier manager's patch lists, takes each
// visible patch with a level of detail for its four edges, and draws them all when it goes out of scope.
class cTerrainPatchPass {
public:
    cTerrainPatchPass();
    ~cTerrainPatchPass();
    void addPatch(tPatchRecord* patch, bool crossing);

    /* 0x00 */ cBezierMan* Unknown00;  // the Bezier manager
    /* 0x10 */ t4Vector Unknown10;     // the camera position
    /* 0x20 */ float Unknown20;        // level scale: level = this * (the two corners' squared distances) + Unknown24
    /* 0x24 */ float Unknown24;        // level bias
    /* 0x28 */ float Unknown28;        // the lowest level
    /* 0x2C */ float Unknown2C;        // the highest level
};

// The edge level of detail for each whole level (unnamed).
extern const unsigned char kPatchLODLevels[4];

INCLUDE_ASM("main/gamerender", __17cTerrainPatchPass);
#ifdef SKIP_ASM
// The camera position from the view matrix, and the linear map from two corners' squared distances to a level: 3 at
// the near distance, 1 at the far one.
cTerrainPatchPass::cTerrainPatchPass() : Unknown00(cBezierMan::TheBezierMan)
{
    Unknown10 = -cGraphicsMan::TheGraphicsMan->GetView().getOffset();
    const t4Matrix& view = cGraphicsMan::TheGraphicsMan->GetView();
    Unknown10 = t4Vector(
        Unknown10.Vector.X * view.Matrix.M[0][0] + Unknown10.Vector.Y * view.Matrix.M[0][1] +
            Unknown10.Vector.Z * view.Matrix.M[0][2] + Unknown10.Vector.W * view.Matrix.M[0][3],
        Unknown10.Vector.X * view.Matrix.M[1][0] + Unknown10.Vector.Y * view.Matrix.M[1][1] +
            Unknown10.Vector.Z * view.Matrix.M[1][2] + Unknown10.Vector.W * view.Matrix.M[1][3],
        Unknown10.Vector.X * view.Matrix.M[2][0] + Unknown10.Vector.Y * view.Matrix.M[2][1] +
            Unknown10.Vector.Z * view.Matrix.M[2][2] + Unknown10.Vector.W * view.Matrix.M[2][3],
        Unknown10.Vector.X * view.Matrix.M[3][0] + Unknown10.Vector.Y * view.Matrix.M[3][1] +
            Unknown10.Vector.Z * view.Matrix.M[3][2] + Unknown10.Vector.W * view.Matrix.M[3][3]);
    Unknown10.Vector.W = 1.0f;
    Unknown28 = 1.0f;
    Unknown2C = 3.0f;
    float nearLOD = Unknown00->GetNearLOD();
    float farLOD = Unknown00->GetFarLOD();
    nearLOD = 2.0f * (nearLOD * nearLOD);
    farLOD = 2.0f * (farLOD * farLOD);
    Unknown20 = (Unknown28 - Unknown2C) / (farLOD - nearLOD);
    Unknown24 = Unknown2C - Unknown20 * nearLOD;
    Unknown00->ClearPatches();
}
#endif

INCLUDE_ASM("main/gamerender", _$_17cTerrainPatchPass);
#ifdef SKIP_ASM
cTerrainPatchPass::~cTerrainPatchPass()
{
    Unknown00->DrawPatches();
}
#endif

INCLUDE_ASM("main/gamerender", addPatch__17cTerrainPatchPassP12tPatchRecordb);
#ifdef SKIP_ASM
// Adds a patch with a level of detail for each edge, from the distances of the edge's two corners.
void cTerrainPatchPass::addPatch(tPatchRecord* patch, bool crossing)
{
    const t3Vector* corners = reinterpret_cast<const t3Vector*>(patch->Unknown170);
    float x;
    float y;
    float z;
    x = Unknown10.Vector.X - corners[0].Vector.X;
    y = Unknown10.Vector.Y - corners[0].Vector.Y;
    z = Unknown10.Vector.Z - corners[0].Vector.Z;
    float dist0 = x * x + y * y + z * z;
    x = Unknown10.Vector.X - corners[1].Vector.X;
    y = Unknown10.Vector.Y - corners[1].Vector.Y;
    z = Unknown10.Vector.Z - corners[1].Vector.Z;
    float dist1 = x * x + y * y + z * z;
    x = Unknown10.Vector.X - corners[2].Vector.X;
    y = Unknown10.Vector.Y - corners[2].Vector.Y;
    z = Unknown10.Vector.Z - corners[2].Vector.Z;
    float dist2 = x * x + y * y + z * z;
    x = Unknown10.Vector.X - corners[3].Vector.X;
    y = Unknown10.Vector.Y - corners[3].Vector.Y;
    z = Unknown10.Vector.Z - corners[3].Vector.Z;
    float dist3 = x * x + y * y + z * z;
    float level0 = Unknown24 + Unknown20 * (dist0 + dist1);
    float level1 = Unknown24 + Unknown20 * (dist2 + dist3);
    float level2 = Unknown24 + Unknown20 * (dist0 + dist2);
    float level3 = Unknown24 + Unknown20 * (dist1 + dist3);
    level0 = bracket(Unknown28, level0, Unknown2C);
    level1 = bracket(Unknown28, level1, Unknown2C);
    level2 = bracket(Unknown28, level2, Unknown2C);
    level3 = bracket(Unknown28, level3, Unknown2C);
    unsigned char lod[4];
    lod[0] = kPatchLODLevels[static_cast<int>(level0)];
    lod[1] = kPatchLODLevels[static_cast<int>(level1)];
    lod[2] = kPatchLODLevels[static_cast<int>(level2)];
    lod[3] = kPatchLODLevels[static_cast<int>(level3)];
    int indices[2];
    indices[0] = patch->m_sTextures[0];
    indices[1] = patch->m_sTextures[1];
    Unknown00->AddPatch(patch, lod, indices, crossing);
}
#endif

INCLUDE_ASM("main/gamerender", renderPatches__5cGameRC18FrustumIntersector);
#ifdef SKIP_ASM
void cGame::renderPatches(const FrustumIntersector& fi)
{
    cTerrainPatchPass pass;
    int count;
    tPatchRecord* const* patches = fi.getpatchesinside(count);
    for (int i = 0; i < count; i++) {
        pass.addPatch(patches[i], false);
    }
    patches = fi.getpatchescrossing(count);
    for (int j = 0; j < count; j++) {
        pass.addPatch(patches[j], true);
    }
    if (ViewMan->m_uiCurrentView == 0) {
        cBezierMan::TheBezierMan->UpdatePatchesCache();
    }
}
#endif

INCLUDE_ASM("main/gamerender", renderFogVolumes__5cGameRC18FrustumIntersector);
#ifdef SKIP_ASM
void cGame::renderFogVolumes(const FrustumIntersector& fi)
{
    int count;
    tParticleInstanceRecord* const* volumes = fi.getfogvolumesinside(count);
    if (count) {
        FogMan->addFogInstance(const_cast<const tParticleInstanceRecord**>(volumes), count, GM_CLIPCODE_INSIDE);
    }
    volumes = fi.getfogvolumescrossing(count);
    if (count) {
        FogMan->addFogInstance(const_cast<const tParticleInstanceRecord**>(volumes), count, GM_CLIPCODE_CROSSING);
    }
    FogMan->render();
}
#endif

INCLUDE_ASM("main/gamerender", renderLightHalos__5cGameRC18FrustumIntersectori);
#ifdef SKIP_ASM
void cGame::renderLightHalos(const FrustumIntersector& fi, int ViewID)
{
    LensFxMan->mbLocked = 1;
    LensFxMan->Reset(ViewID);
    int count;
    tHaloRecord* const* halos = fi.gethalorecordsinside(count);
    if (count) {
        LensFxMan->AddLightHalos(const_cast<const tHaloRecord**>(halos), count, GM_CLIPCODE_INSIDE, ViewID);
    }
    halos = fi.gethalorecordscrossing(count);
    if (count) {
        LensFxMan->AddLightHalos(const_cast<const tHaloRecord**>(halos), count, GM_CLIPCODE_CROSSING, ViewID);
    }
    LensFxMan->render(ViewID);
    LensFxMan->mbLocked = 0;
}
#endif

INCLUDE_ASM("main/gamerender", renderVideo__5cGame);
#ifdef SKIP_ASM
// Draws a frame while the script engine plays a video: only bucket 3 of the world in each view, then the 2D layers.
void cGame::renderVideo()
{
    for (unsigned int view = 0; view < ViewMan->getNumView(); view++) {
        ViewMan->m_uiCurrentView = view;
        cCamera* camera = ViewMan->getCurrentView();
        cGraphicsMan::TheGraphicsMan->SetViewportWindow(ViewMan->m_ViewRect[view], true);
        cGraphicsMan::TheGraphicsMan->SetViewportPerspective(camera->View, camera->Near, camera->Far);
        cGraphicsMan::TheGraphicsMan->SetView(camera->CamMat);
        cGraphicsMan::TheGraphicsMan->SetTexture(
            cGraphicsMan::TheGraphicsMan->getEffectTexMap(cGraphicsMan::TheGraphicsMan->m_SpecularTextureId[eRSCamera0]), 1);
        cGraphicsMan::TheGraphicsMan->CurrentDrawState()->blendMode(GM_SRCxSRC_ALPHA__DSTxONE, DS_CONTEXT_1);
        cGraphicsMan::TheGraphicsMan->CurrentDrawState()->clampMode(GM_CLAMP_CLAMPU_CLAMPV, DS_CONTEXT_1);
        cGraphicsMan::TheGraphicsMan->SetPixelTest(GM_DEPTH_GREATER_EQUAL, GM_ATEST_GREATER, 0xD);
        cGraphicsMan::TheGraphicsMan->SetDrawLayer(4);
        gBucketMan.renderBucket(3);
    }
    cGraphicsMan::TheGraphicsMan->SetViewportWindow(0.0f, 0.0f, (float)cGraphicsMan::TheGraphicsMan->GetScreenWidth(),
                                                    (float)cGraphicsMan::TheGraphicsMan->GetScreenHeight(), true);
    cGraphicsMan::TheGraphicsMan->SetViewportOrthographic(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f, false, false);
    cGraphicsMan::TheGraphicsMan->SetView(t4Matrix::Identity);
    cGraphicsMan::TheGraphicsMan->SetDrawLayer(24);
    cGraphicsMan::TheGraphicsMan->SetBlendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
    DebugFont->setScale(0.8f, 0.8f);
    DebugFont->setShadowOffset(t2Vector(2.0f, 2.0f));
    DebugFont->setColor(tARGB(1.0f, 0.8f, 0.8f, 0.0f));
    ScriptEngine->Render();
    UI->render2D();
    LoadIndicator->Render();
    if (MenuSys->isActive()) {
        MenuSys->render();
        DebugFont->setShadowOffset(t2Vector(2.0f, 2.0f));
        DebugFont->setColor(tARGB(1.0f, 0.8f, 0.8f, 0.0f));
    }
    cGraphicsMan::TheGraphicsMan->SetScreenClearColour(tRGB(0.0f, 0.0f, 0.0f));
    int depthFog = cDepthFog::Enable();
    cDepthFog::Enable() = 0;
    cGraphicsMan::TheGraphicsMan->DrawFrame();
    cDepthFog::Enable() = depthFog;
    gSSXAudio->Update((float)mUpdateTick * (1.0f / 60.0f), true);
    gWorldTriggerManager->Update();
    mUpdateTick = 0;
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
const unsigned char kPatchLODLevels[4] = {4, 4, 6, 8};
#endif
