#include "common.h"
#include "object/spring.h"

INCLUDE_ASM("_Unknown/func_00353E08", setupSpring__7cSpringP11tSpringDataf);
#ifdef SKIP_ASM
// Takes the spring settings from the world data and allocates the nodes; length is the strip's full length.
void cSpring::setupSpring(tSpringData* data, float length)
{
    Width = data->Width;
    LSpring = data->LSpring;
    LDamp = data->LDamp;
    ASpring = data->ASpring;
    ADamp = data->ADamp;
    ForceScale = data->ForceScale;
    TorqueScale = data->TorqueScale * 1.0e-6f;
    Length = data->LengthScale;
    SegLen = length / (Width - 1);
    setupNodes();
}
#endif
