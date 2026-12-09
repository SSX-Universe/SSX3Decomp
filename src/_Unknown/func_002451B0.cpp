#include "common.h"
#include "main/game.h"
#include "ai/ai.h"
#include "ai/rider.h"

INCLUDE_ASM("_Unknown/func_002451B0", updateVibration__5cGame);
#ifdef SKIP_ASM
// Lets every rider update its pad rumble (cRider::vibrationUpdate; the human player's rider does the work).
void cGame::updateVibration()
{
    int i = 0;
    if (0 < AI->NumberOfRidersAllocated) {
        do {
            AI->Riders[i++]->vibrationUpdate();
        } while (i < AI->NumberOfRidersAllocated);
    }
}
#endif
