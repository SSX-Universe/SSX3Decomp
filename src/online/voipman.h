#ifndef ONLINE_VOIPMAN_H
#define ONLINE_VOIPMAN_H

#include "common.h"

// The VoIP manager. The class name is the retail allocation tag; its members have no names.
class cVoipMan {
public:
    cVoipMan();
    ~cVoipMan();

    /* 0x0 */ int Unknown0;
    /* 0x4 */ int Unknown4;
};

// Create and destroy the VoIP manager, D_004A33F4 (see docs/unnamed_symbols.md).
void func_00266CA0();
void func_00266CD8();

// The VoIP manager's functions (online/voipman and the _Unknown units after it). No PSP or July 17 names; see
// docs/unnamed_symbols.md. Each takes the VoIP object (D_004A33F4, declared in network/gamecomm.h).
// Starts VoIP with the machine's local address (the debug menu's network game setup).
void func_00266D58(void* voip, unsigned int address);
// Called right after func_00266D58.
void func_00266E30(void* voip);
// Stops the VoIP session if there is one (calls func_003F6B50 and clears the object's +0x4).
void func_00266E88(void* voip);
// Sets the VoIP level and a second value (passed on to func_003F6C10 when there is a session) and keeps the
// level. The in-game options pass the voice slider times 10, with the second value from func_00266F90.
void func_00266F58(void* voip, int level, int unknown);
// The level func_00266F58 keeps (initially 75; unnamed).
extern int D_004A33F8;
// Reads the VoIP level and a second value (from func_003F6BA0) when there is a session.
void func_00266F90(void* voip, int* level, int* unknown);
// What func_003F6C40 returns for the VoIP object; the lobby login reports a headset when bit 4 is set.
int func_00266F38(void* voip);

#endif /* ONLINE_VOIPMAN_H */
