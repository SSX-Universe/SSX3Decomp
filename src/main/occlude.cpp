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

INCLUDE_ASM("main/occlude", _$_13cOcclusionMan);
#ifdef SKIP_ASM
cOcclusionMan::~cOcclusionMan()
{
}
#endif

INCLUDE_ASM("main/occlude", addVisCurtain__13cOcclusionManP17tVisCurtainRecord);
#ifdef SKIP_ASM
void cOcclusionMan::addVisCurtain(tVisCurtainRecord* pRecord)
{
    pRecord->m_pNext = m_pPlanes;
    pRecord->m_pPrev = 0;
    if (m_pPlanes) {
        m_pPlanes->m_pPrev = pRecord;
    }
    m_pPlanes = pRecord;
    m_iNumPlanes++;
}
#endif

INCLUDE_ASM("main/occlude", removeVisCurtain__13cOcclusionManP17tVisCurtainRecord);
#ifdef SKIP_ASM
void cOcclusionMan::removeVisCurtain(tVisCurtainRecord* pRecord)
{
    if (pRecord->m_pPrev) {
        pRecord->m_pPrev->m_pNext = pRecord->m_pNext;
    }
    if (pRecord->m_pNext) {
        pRecord->m_pNext->m_pPrev = pRecord->m_pPrev;
    }
    if (pRecord == m_pPlanes) {
        m_pPlanes = pRecord->m_pNext;
    }
    m_iNumPlanes--;
}
#endif

INCLUDE_ASM("main/occlude", updateView__13cOcclusionManRC9tBoundBox);

INCLUDE_ASM("main/occlude", func_00242978);

INCLUDE_ASM("main/occlude", func_002429B0);

