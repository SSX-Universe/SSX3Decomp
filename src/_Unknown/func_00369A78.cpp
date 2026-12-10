#include "common.h"
#include "render/mdfblendedmatrix.h"

// A component's matrix id and part id as one halfword: retail compares the two bytes with a single lhu.
static inline unsigned short componentKey(const tMdfBlendedMatrixComponent* c)
{
    return *(const unsigned short*)&c->m_iMatrixId;
}

static inline int AbsInt(int v)
{
    return v < 0 ? -v : v;
}

INCLUDE_ASM("_Unknown/func_00369A78", func_00369A78__FPC17tMdfBlendedMatrixT0iii);
#ifdef SKIP_ASM
// Whether two blended matrices (a count and up to three weight/id components) name the same matrices with weights
// within the tolerances. The counts and first ids must be equal; count 1 matches when the first weights are equal and
// count 2 when the first weights, second ids and second weights are. Otherwise the second and third components are
// compared in order, or crosswise when their ids are swapped. (An inexact count 1 or 2 falls into this test and reads
// components such a record does not have.)
bool func_00369A78(const tMdfBlendedMatrix* a, const tMdfBlendedMatrix* b, int tolerance0, int tolerance1,
                   int tolerance2)
{
    if (a->m_iNumMatrices != b->m_iNumMatrices) {
        goto fail;
    }
    if (componentKey(&a->m_matrixList[0]) != componentKey(&b->m_matrixList[0])) {
        goto fail;
    }
    switch (a->m_iNumMatrices) {
    case 1:
        if (a->m_matrixList[0].m_iWeight == b->m_matrixList[0].m_iWeight) {
            return true;
        }
        break;
    case 2:
        if (a->m_matrixList[0].m_iWeight == b->m_matrixList[0].m_iWeight &&
            componentKey(&a->m_matrixList[1]) == componentKey(&b->m_matrixList[1]) &&
            a->m_matrixList[1].m_iWeight == b->m_matrixList[1].m_iWeight) {
            return true;
        }
        break;
    case 3:
        break;
    default:
        goto fail;
    }
    if (componentKey(&a->m_matrixList[1]) == componentKey(&b->m_matrixList[1]) &&
        componentKey(&a->m_matrixList[2]) == componentKey(&b->m_matrixList[2])) {
        if (AbsInt(a->m_matrixList[0].m_iWeight - b->m_matrixList[0].m_iWeight) > tolerance0 ||
            AbsInt(a->m_matrixList[1].m_iWeight - b->m_matrixList[1].m_iWeight) > tolerance1 ||
            AbsInt(a->m_matrixList[2].m_iWeight - b->m_matrixList[2].m_iWeight) > tolerance2) {
            goto fail;
        }
        return true;
    }
    if (componentKey(&a->m_matrixList[2]) == componentKey(&b->m_matrixList[1]) &&
        componentKey(&a->m_matrixList[1]) == componentKey(&b->m_matrixList[2])) {
        if (AbsInt(a->m_matrixList[0].m_iWeight - b->m_matrixList[0].m_iWeight) <= tolerance0 &&
            AbsInt(a->m_matrixList[2].m_iWeight - b->m_matrixList[1].m_iWeight) <= tolerance1 &&
            AbsInt(a->m_matrixList[1].m_iWeight - b->m_matrixList[2].m_iWeight) <= tolerance2) {
            return true;
        }
    }
fail:
    return false;
}
#endif
