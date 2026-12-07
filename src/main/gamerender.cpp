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

INCLUDE_ASM("main/gamerender", func_00229F30);

INCLUDE_ASM("main/gamerender", func_00229F80__Fv);
#ifdef SKIP_ASM
void func_00229F80() {}
#endif

INCLUDE_ASM("main/gamerender", func_00229F88);

// Whether the instance can be drawn: both low flag bits set and its section and hull page loaded (PSP name).
inline bool FrustumIntersector::instancetest(tInstanceRecord* instance)
{
    if ((instance->m_iFlags & 3) != 3) {
        return false;
    }
    return world->isValid(instance);
}

INCLUDE_ASM("main/gamerender", crossinginstance__18FrustumIntersectorP15tInstanceRecordUi);
#ifdef SKIP_ASM
// Starts the frustum test of an instance and sorts the previous one by the code its test left behind: the
// VU0 micro program runs while the next record is fetched. Called with no record to sort the last one.
void FrustumIntersector::crossinginstance(tInstanceRecord* instance, unsigned int visMask)
{
    int code;
    if (instance) {
        if (!instancetest(instance)) {
            return;
        }
        t4Vector min(instance->m_fvMin, 1.0f);
        t4Vector max(instance->m_fvMax, 1.0f);
        code = vu0MicroDB8Result();
        vu0MicroDB8(min, max, instance->m_fvBSphere, visMask);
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
    lastinstance = instance;
}
#endif

INCLUDE_ASM("main/gamerender", crossingpatch__18FrustumIntersectorP12tPatchRecordUi);
#ifdef SKIP_ASM
// Starts the frustum test of a patch and sorts the previous one by the code its test left behind: the
// VU0 micro program runs while the next record is fetched. Called with no record to sort the last one.
void FrustumIntersector::crossingpatch(tPatchRecord* patch, unsigned int visMask)
{
    int code;
    if (patch) {
        if (!world->isValid(patch)) {
            return;
        }
        t4Vector min(patch->m_fvMin, 1.0f);
        t4Vector max(patch->m_fvMax, 1.0f);
        code = vu0MicroDB8Result();
        vu0MicroDB8(min, max, *reinterpret_cast<const t4Vector*>(patch->Unknown40 + 0x100), visMask);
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
void FrustumIntersector::crossingfogvolume(tParticleInstanceRecord* volume, unsigned int visMask)
{
    int code;
    if (volume) {
        t4Vector min(volume->m_fvMin, 1.0f);
        t4Vector max(volume->m_fvMax, 1.0f);
        code = vu0MicroDB8Result();
        vu0MicroDB8(min, max, *reinterpret_cast<const t4Vector*>(volume->Unknown00 + 0x50), visMask);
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
    lastfogvolume = volume;
}
#endif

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
#ifdef SKIP_ASM
// The box around the view frustum between nearPlane and farPlane: the eight corners of the inverse view's
// axes at the two distances (PSP name; out of line in the PSP build).
static inline void calcboundboxfromfrustum(tBoundBox& box, const t4Matrix& view, float nearPlane, float farPlane)
{
    t4Matrix inverse(view);
    reinterpret_cast<t4mat*>(&inverse)->invert();
    t4Vector x = inverse.getXAxis();
    t4Vector y = inverse.getYAxis();
    t4Vector z = inverse.getZAxis();
    t4Vector offset = inverse.getOffset();
    t4Vector corner;
    corner = nearPlane * (offset - z + x + y);
    corner.w = 1.0f;
    box.MinPoint = corner;
    box.MaxPoint = corner;
    corner = nearPlane * (offset - z + x - y);
    corner.w = 1.0f;
    box.add(corner);
    corner = nearPlane * (offset - z - x + y);
    corner.w = 1.0f;
    box.add(corner);
    corner = nearPlane * (offset - z - x - y);
    corner.w = 1.0f;
    box.add(corner);
    corner = farPlane * (offset + z - x - y);
    corner.w = 1.0f;
    box.add(corner);
    corner = farPlane * (offset + z - x + y);
    corner.w = 1.0f;
    box.add(corner);
    corner = farPlane * (offset + z + x - y);
    corner.w = 1.0f;
    box.add(corner);
    corner = farPlane * (offset + z + x + y);
    corner.w = 1.0f;
    box.add(corner);
}

bool cGame::render()
{
    if (!cGraphicsMan::TheGraphicsMan->IsRenderReady()) {
        return false;
    }
    cGraphicsMan::TheGraphicsMan->RenderFullScreenEffects(-1);
    if (!StreamPause->StreamFocusRender(func_00244888())) {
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
        cGraphicsMan::TheGraphicsMan->SetPixelTest(1, 3, 0xD);
        SkyBox->render();
        cGraphicsMan::TheGraphicsMan->SetViewportPerspective(camera->View, camera->Near, camera->Far);
        cGraphicsMan::TheGraphicsMan->RenderFullScreenEffects(view);
        cGraphicsMan::TheGraphicsMan->SetDrawLayer(4);
        cGraphicsMan::TheGraphicsMan->SetTexture(
            cGraphicsMan::TheGraphicsMan->getEffectTexMap(cGraphicsMan::TheGraphicsMan->m_SpecularTextureId[eRSCamera0]), 1);
        cGraphicsMan::TheGraphicsMan->CurrentDrawState()->Unknown0[1] =
            (cGraphicsMan::TheGraphicsMan->CurrentDrawState()->Unknown0[1] & ~0xF80) | 0x380;
        cGraphicsMan::TheGraphicsMan->CurrentDrawState()->Unknown0[0] |= 0x30;
        cGraphicsMan::TheGraphicsMan->SetPixelTest(1, 3, 0xD);
        cGraphicsMan::TheGraphicsMan->SetDrawLayer(4);
        tBoundBox box;
        calcboundboxfromfrustum(box, cGraphicsMan::TheGraphicsMan->GetNetMatrix(), camera->Near, camera->Far);
        FrustumIntersector frustum(BXNash, *OcclusionMan, box, World);
        renderBuckets();
        Unknown38->func_00229BA8();
        Unknown3C->func_00344138();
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
    cGraphicsMan::TheGraphicsMan->SetBlendMode(5);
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
    cGraphicsMan::TheGraphicsMan->SetBlendMode(5);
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
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->Unknown0[1] =
        (cGraphicsMan::TheGraphicsMan->CurrentDrawState()->Unknown0[1] & ~0xF80) | 0x880;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->Unknown0[0] |= 0x30;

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

INCLUDE_ASM("main/gamerender", func_0022C1B0);

INCLUDE_ASM("main/gamerender", func_0022C3B8);

INCLUDE_ASM("main/gamerender", func_0022C410);

INCLUDE_ASM("main/gamerender", renderPatches__5cGameRC18FrustumIntersector);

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
