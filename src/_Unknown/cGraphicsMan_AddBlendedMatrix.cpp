#include "common.h"
#include "render/graphicsman.h"
#include "render/mdfblendedmatrix.h"
#include "bx/memman.h"

INCLUDE_ASM("_Unknown/cGraphicsMan_AddBlendedMatrix", AddBlendedMatrix__12cGraphicsManR17tMdfBlendedMatrix);
#ifdef SKIP_ASM
void cGraphicsMan::AddBlendedMatrix(tMdfBlendedMatrix& matrix)
{
    if (!m_blendedMatrixHistory) {
        // 512 matrices followed by three weights for each.
        m_blendedMatrixHistory =
            reinterpret_cast<tMdfBlendedMatrix*>(new ("BlendedMatrixHistory", 0x100, 0) char[0x3000]);
        tMdfBlendedMatrixComponent* components =
            reinterpret_cast<tMdfBlendedMatrixComponent*>(m_blendedMatrixHistory + 512);
        for (int i = 0; i < 512; i++) {
            m_blendedMatrixHistory[i].m_matrixList = components;
            components += 3;
        }
    }
    tMdfBlendedMatrix* entry = m_blendedMatrixHistory;
    for (int i = 0; i < m_blendedMatrixHistorySize; i++, entry++) {
        if (func_00369A78(entry, &matrix, 10, 20, 20)) {
            for (int j = 0; j < entry->m_iNumMatrices; j++) {
                matrix.m_matrixList[j].m_iWeight = entry->m_matrixList[j].m_iWeight;
            }
            return;
        }
    }
    m_blendedMatrixHistory[m_blendedMatrixHistorySize].m_iNumMatrices = matrix.m_iNumMatrices;
    for (int j = 0; j < matrix.m_iNumMatrices; j++) {
        m_blendedMatrixHistory[m_blendedMatrixHistorySize].m_matrixList[j] = matrix.m_matrixList[j];
    }
    m_blendedMatrixHistorySize++;
}
#endif
