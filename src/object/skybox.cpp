#include "common.h"
#include "object/skybox.h"
#include "util/objectinterface.h"
#include "world/world.h"
#include "world/worldcache.h"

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

