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

// Create and destroy the VoIP manager, VoipMan (see docs/unnamed_symbols.md).
void createVoipMan();
void destroyVoipMan();

// The VoIP manager's functions (online/voipman and the src/inline units after it). No PSP or July 17 names; see
// docs/unnamed_symbols.md. Each takes the VoIP object (VoipMan, declared in network/gamecomm.h).
// Starts VoIP with the machine's local address (the debug menu's network game setup).
void voipStart(void* voip, unsigned int address);
// Called right after voipStart.
void voipStartSession(void* voip);
// Stops the VoIP session if there is one (calls IopRpcVoipStopSession and clears the object's +0x4).
void voipStopSession(void* voip);
// Sets the VoIP level and a second value (passed on to IopRpcVoipSetLevel when there is a session) and keeps the
// level. The in-game options pass the voice slider times 10, with the second value from voipGetLevel.
void voipSetLevel(void* voip, int level, int unknown);
// The level voipSetLevel keeps (initially 75; unnamed).
extern int gVoipLevel;
// Reads the VoIP level and a second value (from IopRpcVoipGetLevel) when there is a session.
void voipGetLevel(void* voip, int* level, int* unknown);
// What IopRpcGetStatus returns for the VoIP object; the lobby login reports a headset when bit 4 is set.
int voipGetStatus(void* voip);

#endif /* ONLINE_VOIPMAN_H */
