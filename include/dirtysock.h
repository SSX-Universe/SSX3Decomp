#ifndef DIRTYSOCK_H
#define DIRTYSOCK_H

// DirtySock library functions (C) that aren't named or placed in a module yet; they sit after ProtoAries.
// Named ones go into their module's header under src/dirtysock/.

#ifdef __cplusplus
extern "C" {
#endif

// netgamelink, between NetGameLinkDestroy and NetGameUtilCreate. Named from the PSP build and the asm
// (NetGameLinkSend tags its packet "gmlk"/"send"); the rest of the module is still unnamed.
int NetGameLinkRecv(struct NetGameLinkRefT* link, void* packet, int flag); // receives a packet; > 0 on success
int NetGameLinkSend(struct NetGameLinkRefT* link, void* packet, int flag); // sends a packet; > 0 on success
unsigned int RpcElapsed(); // milliseconds since start (rpc-e)
unsigned int NetTick();    // the same clock (dirtylibps2)
// Compares len bytes (len < 0: up to the first string end); returns the first difference (dirtylibps2).
int NetCompare(const void* a, const void* b, int len);
void IopRpcInit(); // binds IOP RPC service 0x237; initOnline calls it once VOIPF.IRX is loaded
void IopRpcShutdown(); // clears the flag IopRpcInit sets; initOnline calls it when VOIPF.IRX fails
void IopRpcVoipStop(); // network/gamecomm's voipStop calls it
void IopRpcVoipStartSession(); // starts the VoIP session (IOP RPC command 4); voipStartSession calls it
void IopRpcVoipStopSession(); // stops the VoIP session (IOP RPC command 5); voipStopSession calls it
void IopRpcVoipStart(unsigned int address, int port, int port2); // connects the voice module to a peer
int IopRpcVoipIsActive();
void IopRpcVoipGetLevel(int* first, int* second);
void IopRpcVoipSetLevel(int level, int unknown); // sets the voice level
int IopRpcGetStatus();  // the VoIP state bits (voipGetStatus passes them on; IopRpcVoipIsActive tests bit 0)
// The game's memory hooks for DirtySock (defined in online/lobbyman, called from the C library).
void* LobbyAlloc(int size); // allocates a "Lobby" block
void LobbyFree(void* ptr);  // frees it (null is fine)

#ifdef __cplusplus
}
#endif

#endif /* DIRTYSOCK_H */
