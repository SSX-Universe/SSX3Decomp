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
void func_003F6A40(); // binds IOP RPC service 0x237; initOnline calls it once VOIPF.IRX is loaded
void func_003F6AB0(); // clears the flag func_003F6A40 sets; initOnline calls it when VOIPF.IRX fails
void func_003F6AF0(); // network/gamecomm's func_00266DF8 calls it
void func_003F6B20(); // starts the VoIP session (IOP RPC command 4); func_00266E30 calls it
void func_003F6B50(); // stops the VoIP session (IOP RPC command 5); func_00266E88 calls it
int func_003F6C40();  // the VoIP state bits (func_00266F38 passes them on; func_003F6B80 tests bit 0)
// The game's memory hooks for DirtySock (defined in online/lobbyman, called from the C library).
void* func_002591E8(int size); // allocates a "Lobby" block
void func_00259210(void* ptr);  // frees it (null is fine)

#ifdef __cplusplus
}
#endif

#endif /* DIRTYSOCK_H */
