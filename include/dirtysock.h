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
void func_003F6A40(); // binds IOP RPC service 0x237; initOnline calls it once VOIPF.IRX is loaded
void func_003F6AB0(); // clears the flag func_003F6A40 sets; initOnline calls it when VOIPF.IRX fails
void func_003F6AF0(); // network/gamecomm's func_00266DF8 calls it
void func_003F7EE0(const void* config);
void func_003F7F18();
int func_003F8000(void* work);
int func_003F7F48(const void* config, void* work);
int func_003F8048(void* work);
int func_003F80C0();
int func_003F80E0(int* status); // polls the request; writes its status
int func_003FA1D0(const void* source, char* dest);
int func_003FA360(const char* name);

#ifdef __cplusplus
}
#endif

#endif /* DIRTYSOCK_H */
