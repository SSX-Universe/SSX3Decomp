#include "common.h"
#include "main/occlude.h"

INCLUDE_ASM("main/occlude", __13cOcclusionMan);
#ifdef SKIP_ASM
cOcclusionMan::cOcclusionMan()
{
    m_iNumPlanes = 0;
    m_iNumInView = 0;
    m_iNumActive = 0;
    m_pPlanes = 0;
}
#endif

INCLUDE_ASM("main/occlude", func_00242518);

INCLUDE_ASM("main/occlude", addVisCurtain__13cOcclusionManP17tVisCurtainRecord);

INCLUDE_ASM("main/occlude", removeVisCurtain__13cOcclusionManP17tVisCurtainRecord);

