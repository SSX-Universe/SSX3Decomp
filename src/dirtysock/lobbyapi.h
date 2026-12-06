#ifndef DIRTYSOCK_LOBBYAPI_H
#define DIRTYSOCK_LOBBYAPI_H

#include "dirtysock/buddyapi.h"

// EA's DirtySock lobby API (a C library). Only what decompiled code uses is declared.
extern "C" {

struct LobbyApiRefT;
// A lobby reply or message. Only what decompiled code uses is declared.
struct LobbyApiMsgT {
    /* 0x0 */ int Unknown00;
    /* 0x4 */ int Kind; // the four-letter tag ('disc' for a disconnect)
    /* 0x8 */ int Error; // 0 when the request succeeded
    /* 0xC */ char* Data; // the reply's tag fields
};
typedef void (*LobbyApiCallbackT)(LobbyApiRefT* ref, LobbyApiMsgT* msg, void* userData);

// Queues a request (a four-letter tag and its tag-field text) with a callback for the reply; returns the
// request's id (0x3E8B10; the real name isn't known).
int func_003E8B10(LobbyApiRefT* ref, int tag, const char* request, LobbyApiCallbackT callback, void* userData);

// Unnamed: connects to the lobby server at an address and port; the callback gets the result (0x3E8260).
int func_003E8260(LobbyApiRefT* ref, unsigned int address, int port, LobbyApiCallbackT callback, void* userData);
// Starts looking up a host name (protoname); the result is polled through the returned record.
struct HostentT;
HostentT* ProtoNameAsync(const char* name, int timeout);

// Unnamed: registers a callback for updates of one of the lobby's lists (LobbyMan passes kind 4 for the rank
// list); returns a handle (0x3E85B0).
int func_003E85B0(LobbyApiRefT* ref, int kind, LobbyApiCallbackT callback, void* userData);
// Unnamed: cancels the request with this id (0x3E8D70).
void func_003E8D70(LobbyApiRefT* ref, int request);

// Handles a message for the lobby connection (0x3E8FD0; the real name isn't known).
void func_003E8FD0(LobbyApiRefT* ref, LobbyApiMsgT* msg);

// Decodes len characters of text into out (at most max bytes); LobbyMan::onauthentication uses it on the
// login reply's CPAT field (0x3EFD30; the real name isn't known).
int func_003EFD30(const char* text, int len, char* out, int max);

}

#endif /* DIRTYSOCK_LOBBYAPI_H */
