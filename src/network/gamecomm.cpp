#include "common.h"
#include "bx/memman.h"
#include "network/gamecomm.h"

INCLUDE_ASM("network/gamecomm", construct__9cGameCommii);
#ifdef SKIP_ASM
void cGameComm::construct(int playerID, int numPlayers)
{
    instance = new ("cGameComm", 0x20000000, 0) cGameComm(playerID, numPlayers);
}
#endif

INCLUDE_ASM("network/gamecomm", func_00256C50);

INCLUDE_ASM("network/gamecomm", __9cGameCommii);

INCLUDE_ASM("network/gamecomm", func_00256EE0);

INCLUDE_ASM("network/gamecomm", setState__9cGameComm9tGameComm);

INCLUDE_ASM("network/gamecomm", func_002570D8);

INCLUDE_ASM("network/gamecomm", func_00257610);

INCLUDE_ASM("network/gamecomm", func_00257678);

INCLUDE_ASM("network/gamecomm", func_00257750);

INCLUDE_ASM("network/gamecomm", func_002577C8);

INCLUDE_ASM("network/gamecomm", func_002578F8);

INCLUDE_ASM("network/gamecomm", func_002579C8);

INCLUDE_ASM("network/gamecomm", func_00257A80);

INCLUDE_ASM("network/gamecomm", func_00257BD8);

INCLUDE_ASM("network/gamecomm", func_00257CD8);

INCLUDE_ASM("network/gamecomm", func_00257DC0);

INCLUDE_ASM("network/gamecomm", func_00257E98);

INCLUDE_ASM("network/gamecomm", func_00257F98);

INCLUDE_ASM("network/gamecomm", func_00258160);

INCLUDE_ASM("network/gamecomm", allocPacket__9cGameComm);

INCLUDE_ASM("network/gamecomm", func_002581B8);

INCLUDE_ASM("network/gamecomm", func_002581D8);

INCLUDE_ASM("network/gamecomm", func_002581E8);

INCLUDE_ASM("network/gamecomm", func_002581F8);

INCLUDE_ASM("network/gamecomm", func_00258280);

INCLUDE_ASM("network/gamecomm", func_00258290);

INCLUDE_ASM("network/gamecomm", func_002582A0);

INCLUDE_ASM("network/gamecomm", func_00258330);

INCLUDE_ASM("network/gamecomm", func_00258360);

INCLUDE_ASM("network/gamecomm", func_002583A8);

INCLUDE_ASM("network/gamecomm", cGameComm_syncGame);

INCLUDE_ASM("network/gamecomm", func_002586B0);

INCLUDE_ASM("network/gamecomm", func_00258790);

INCLUDE_ASM("network/gamecomm", func_00258870);

INCLUDE_ASM("network/gamecomm", func_002588A8);

INCLUDE_ASM("network/gamecomm", func_00258950);

INCLUDE_ASM("network/gamecomm", gameStartGate__9cGameComm);

