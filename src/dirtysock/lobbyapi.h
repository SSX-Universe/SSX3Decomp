#ifndef DIRTYSOCK_LOBBYAPI_H
#define DIRTYSOCK_LOBBYAPI_H

// EA's DirtySock lobby API (a C library). Only what decompiled code uses is declared.
extern "C" {

struct LobbyApiRefT;
struct LobbyApiMsgT;
typedef void (*LobbyApiCallbackT)(LobbyApiRefT* ref, LobbyApiMsgT* msg, void* userData);

// Queues a request (a four-letter tag and its tag-field text) with a callback for the reply; returns the
// request's id (0x3E8B10; the real name isn't known).
int func_003E8B10(LobbyApiRefT* ref, int tag, const char* request, LobbyApiCallbackT callback, void* userData);

// Handles a message for the lobby connection (0x3E8FD0; the real name isn't known).
void func_003E8FD0(LobbyApiRefT* ref, LobbyApiMsgT* msg);

}

#endif /* DIRTYSOCK_LOBBYAPI_H */
