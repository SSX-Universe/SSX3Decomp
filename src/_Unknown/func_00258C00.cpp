#include "common.h"
#include "network/gamecomm.h"

INCLUDE_ASM("_Unknown/func_00258C00", func_00258C00__9cGameComm);
#ifdef SKIP_ASM
// Sends command 2 to the other machine while the session is connected and has no error.
void cGameComm::func_00258C00()
{
    if (!mError && mConnected) {
        tGameCmdPacket packet;
        packet.Cmd = 2;
        Unknown054[0]++;
        writePacket(3, &packet, sizeof(packet));
    }
}
#endif
