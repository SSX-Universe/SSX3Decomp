#ifndef DIRTYSOCK_PROTOARIES_H
#define DIRTYSOCK_PROTOARIES_H

// DirtySock's Aries protocol (protoaries.c). Real unmangled C library functions; names from Burnout 3's
// PS2 debug symbols (same-era libdirtysock.a).

typedef struct ProtoAriesRefT ProtoAriesRefT;

#ifdef __cplusplus
extern "C" {
#endif

// Makes a session with a receive buffer of size bytes (clamped to 0x1000-0x2000); NULL on failure.
ProtoAriesRefT* ProtoAriesCreate(int size);
void ProtoAriesDestroy(ProtoAriesRefT* ref);
// Connects to addr:port; -1 if already connected.
int ProtoAriesListen(ProtoAriesRefT* ref, unsigned int addr, int port);
int ProtoAriesUnlisten(ProtoAriesRefT* ref);
// Reads a status item named by a four-character code ('port', 'addr', 'ladr', 'lprt', 'ibuf').
int ProtoAriesStatus(ProtoAriesRefT* ref, int kind);
// Does nothing in this version.
void ProtoAriesUpdate(ProtoAriesRefT* ref);
// Sends a packet (size -1: data is a string); returns 0.
int ProtoAriesSend(ProtoAriesRefT* ref, int kind, int tag, const char* data, int size);
// Returns the next packet's payload size without taking it, or -1 if there is none.
int ProtoAriesPeek(ProtoAriesRefT* ref, int* kind, int* tag, char** data);
// Takes the next packet, copying at most size bytes of it to buf; returns its payload size or -1.
int ProtoAriesRecv(ProtoAriesRefT* ref, int* kind, int* tag, char* buf, int size);
// The connection's millisecond tick (RpcElapsed).
int ProtoAriesTick(ProtoAriesRefT* ref);

#ifdef __cplusplus
}
#endif

#endif /* DIRTYSOCK_PROTOARIES_H */
