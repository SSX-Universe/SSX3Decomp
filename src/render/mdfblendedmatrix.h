#ifndef RENDER_MDFBLENDEDMATRIX_H
#define RENDER_MDFBLENDEDMATRIX_H

#include "common.h"

// One bone weight of a blended matrix (PSP names and layout).
struct tMdfBlendedMatrixComponent {
    /* 0x0 */ short m_iWeight;
    /* 0x2 */ unsigned char m_iMatrixId;
    /* 0x3 */ unsigned char m_iPartId;
};

// A matrix blended from several bone matrices (PSP names and layout). Size 0xC.
struct tMdfBlendedMatrix {
    /* 0x0 */ int m_iNumMatrices;
    /* 0x4 */ tMdfBlendedMatrixComponent* m_matrixList;
    /* 0x8 */ int m_iMatrixId;
};

// Whether two blended matrices use the same bones with weights within the tolerances (unnamed; see
// docs/unnamed_symbols.md).
bool isSameBlendedMatrix(const tMdfBlendedMatrix* a, const tMdfBlendedMatrix* b, int tolerance0, int tolerance1,
                   int tolerance2);

#endif /* RENDER_MDFBLENDEDMATRIX_H */
