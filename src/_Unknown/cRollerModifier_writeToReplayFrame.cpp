#include "common.h"
#include "object/rollermodifier.h"

INCLUDE_ASM("_Unknown/cRollerModifier_writeToReplayFrame", writeToReplayFrame__15cRollerModifierP14cBxReplayFrame);
#ifdef SKIP_ASM
void cRollerModifier::writeToReplayFrame(cBxReplayFrame* data)
{
    cRigidBody::writeToReplayFrame(data);
    const cRollerNodeState* state = this;
    data->write(reinterpret_cast<const char*>(state), sizeof(cRollerNodeState));
    data->writeReplayInstance(m_pInstance);
}
#endif
