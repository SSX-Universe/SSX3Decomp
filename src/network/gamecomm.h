#ifndef NETWORK_GAMECOMM_H
#define NETWORK_GAMECOMM_H

#include "common.h"

// The in-race network session. Size 0x5F0 on the PS2 (0x101C in the PSP build). No members are declared yet.
class cGameComm {
public:
    cGameComm(int playerID, int numPlayers);
    static void construct(int playerID, int numPlayers);

    char Unknown000[0x5F0];

    static cGameComm* instance;
};

#endif /* NETWORK_GAMECOMM_H */
