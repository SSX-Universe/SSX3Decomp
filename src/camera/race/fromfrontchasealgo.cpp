#include "common.h"
#include "camera/race/fromfrontchasealgo.h"

INCLUDE_ASM("camera/race/fromfrontchasealgo", __24cDEFAULT_3ChaseAlgorithm);
#ifdef SKIP_ASM
cDEFAULT_3ChaseAlgorithm::cDEFAULT_3ChaseAlgorithm()
{
    AlgorithmType = CAMERA_ALGORITHM_CHASE_DEFAULT_3;
}
#endif

INCLUDE_ASM("camera/race/fromfrontchasealgo", _$_24cDEFAULT_3ChaseAlgorithm);
#ifdef SKIP_ASM
cDEFAULT_3ChaseAlgorithm::~cDEFAULT_3ChaseAlgorithm()
{
}
#endif

