#include "common.h"
#include "render/ps2graphicsman.h"
#include "render/mdfblendedmatrix.h"

INCLUDE_ASM("_Unknown/func_003698A0", ResetBlendedMatrixHistory__12cGraphicsMan);
#ifdef SKIP_ASM
void cGraphicsMan::ResetBlendedMatrixHistory()
{
    if (m_blendedMatrixHistory) {
        delete[] m_blendedMatrixHistory;
    }
    m_blendedMatrixHistory = 0;
    m_blendedMatrixHistorySize = 0;
}
#endif
