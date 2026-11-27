#ifndef DIRTYSOCK_LOBBYAPI_H
#define DIRTYSOCK_LOBBYAPI_H

// EA's DirtySock lobby API (a C library). Only what decompiled code uses is declared.
extern "C" {

struct LobbyApiRefT;
struct LobbyApiMsgT;

// Handles a message for the lobby connection (0x3E8FD0; the real name isn't known).
void func_003E8FD0(LobbyApiRefT* ref, LobbyApiMsgT* msg);

}

#endif /* DIRTYSOCK_LOBBYAPI_H */
