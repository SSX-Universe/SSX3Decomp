#include "common.h"
#include "object/skybox.h"

INCLUDE_ASM("object/skybox", __7cSkyBox);
#ifdef SKIP_ASM
cSkyBox::cSkyBox()
{
    m_iSectionID = -1;
    m_pInstanceSky = 0;
}
#endif

INCLUDE_ASM("object/skybox", func_00353AE8);

INCLUDE_ASM("object/skybox", func_00353B10);

INCLUDE_ASM("object/skybox", setSection__7cSkyBoxi);

INCLUDE_ASM("object/skybox", reset__7cSkyBox);
#ifdef SKIP_ASM
void cSkyBox::reset()
{
    m_pInstanceSky = 0;
    m_iSectionID = -1;
}
#endif

