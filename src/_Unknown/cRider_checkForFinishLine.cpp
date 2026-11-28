#include "common.h"
#include "ai/rider.h"

INCLUDE_ASM("_Unknown/cRider_checkForFinishLine", checkForFinishLine__6cRider);
#ifdef SKIP_ASM
// Switches to the finish line state once the rider has finished.
bool cRider::checkForFinishLine()
{
    if (PostFinishSec >= 0.0f) {
        setControlState(CS_FinishLine);
        return true;
    }
    return false;
}
#endif
