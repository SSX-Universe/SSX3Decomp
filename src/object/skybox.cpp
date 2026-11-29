#include "common.h"
#include "object/skybox.h"
#include "util/objectinterface.h"
#include "world/world.h"
#include "world/worldcache.h"
#include "object/instancenode.h"
#include "render/graphicsman.h"

extern int D_004A452C; // the sky isn't drawn while set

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
    if (D_004A452C == 0) {
        cGraphicsMan* graphics = D_004A5B80;
        if (m_pInstanceSky) {
            t4Matrix transform;
            transform = t4Matrix::Identity;
            t4Vector position = cObjectInterface::getCameraPosition(cObjectInterface::getCurrentCameraNum());
            reinterpret_cast<t4Vector&>(transform.Unknown00[3]) = position;
            graphics->PushDrawState();
            int layer = graphics->CurrentDrawState()->getDrawLayer();
            graphics->SetDrawLayer(0);
            graphics->SetTextureClamp(3);
            graphics->SetDepthMask(1);
            graphics->SetPixelTest(2, 0, 0x14);
            if (m_pInstanceSky) {
                m_pInstanceSky->m_iFlags = (m_pInstanceSky->m_iFlags & ~2u) | 4;
                graphics->RenderModel(
                    m_pInstanceSky,
                    reinterpret_cast<const tMaterialBlockRecord*>(m_pInstanceSky->m_pModel->m_MaterialBlock),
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
void cSkyBox::setSection(int sectionId)
{
    m_iSectionID = sectionId;
    if (sectionId < 0) {
        reset();
        return;
    }
    cWorld* world = cObjectInterface::getWorld();
    if (world->getNumInstances(sectionId) > 0) {
        tResourceID id;
        id.m_ID = 0;
        id.m_Section = sectionId;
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

