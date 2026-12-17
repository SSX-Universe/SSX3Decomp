#include "common.h"
#include "object/skybox.h"
#include "util/objectinterface.h"
#include "world/world.h"
#include "world/worldcache.h"
#include "object/instancenode.h"
#include "render/graphicsman.h"
#include "render/rendertoggles.h"


INCLUDE_ASM("object/skybox", __7cSkyBox);
#ifdef SKIP_ASM
cSkyBox::cSkyBox()
{
    m_iSectionID = -1;
    m_pInstanceSky = 0;
}
#endif

INCLUDE_ASM("object/skybox", _$_7cSkyBox);
#ifdef SKIP_ASM
cSkyBox::~cSkyBox()
{
}
#endif

INCLUDE_ASM("object/skybox", render__7cSkyBox);
#ifdef SKIP_ASM
// Draws the sky model centred on the camera.
void cSkyBox::render()
{
    if (cRenderToggles::m_DisableSkyBox == 0) {
        cGraphicsMan* graphics = GrMan;
        if (m_pInstanceSky) {
            t4Matrix transform;
            transform = t4Matrix::Identity;
            t4Vector position = cObjectInterface::getCameraPosition(cObjectInterface::getCurrentCameraNum());
            transform.Rows.Offset = position;
            graphics->PushDrawState();
            int layer = graphics->CurrentDrawState()->getDrawLayer();
            graphics->SetDrawLayer(0);
            graphics->SetTextureClamp(GM_CLAMP_CLAMPU_CLAMPV);
            graphics->SetDepthMask(GM_ZMASK_ON);
            graphics->SetPixelTest(GM_DEPTH_ALWAYS, GM_ATEST_NONE, 0x14);
            if (m_pInstanceSky) {
                m_pInstanceSky->m_iFlags = (m_pInstanceSky->m_iFlags & ~2u) | 4;
                graphics->RenderModel(
                    m_pInstanceSky,
                    reinterpret_cast<const tMaterialBlockRecord*>(m_pInstanceSky->m_Model.m_pModel->m_MaterialBlock),
                    transform, 1.0f, 0, 0, 0x5420);
            }
            graphics->PopDrawState();
            graphics->SetDrawLayer(layer);
        }
    }
}
#endif

INCLUDE_ASM("object/skybox", setSection__7cSkyBoxi);
#ifdef SKIP_ASM
// The section's sky is its first instance; a negative section clears it.
void cSkyBox::setSection(int sectionid)
{
    m_iSectionID = sectionid;
    if (sectionid < 0) {
        reset();
        return;
    }
    cWorld* world = cObjectInterface::getWorld();
    if (world->getNumInstances(sectionid) > 0) {
        tResourceID id;
        id.m_uiRID = 0;
        id.m_bfRID.m_uiSectionID = sectionid;
        m_pInstanceSky = world->getInstanceResource(id);
    }
}
#endif

INCLUDE_ASM("object/skybox", reset__7cSkyBox);
#ifdef SKIP_ASM
void cSkyBox::reset()
{
    m_pInstanceSky = 0;
    m_iSectionID = -1;
}
#endif

