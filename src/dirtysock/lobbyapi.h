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

// The function names below are those of the same library in Burnout 3's symbol table (lobbyapi.o), matched by
// order, size and what they call; the argument names are ours.

// Queues a request (a four-letter tag and its tag-field text) with a callback for the reply; returns the
// request's id.
int LobbyApiRequestCB(LobbyApiRefT* ref, int tag, const char* request, LobbyApiCallbackT callback, void* userData);
// Cancels the request with this id (-1 for all); returns 1 if any was queued.
int LobbyApiCancelCB(LobbyApiRefT* ref, int request);
// Connects to the lobby server at an address and port; the callback gets the result.
int LobbyApiConnect(LobbyApiRefT* ref, unsigned int address, int port, LobbyApiCallbackT callback, void* userData);
// Makes one of the lobby's lists with a callback for its updates (LobbyMan passes kind 4 for a rank list);
// returns a handle.
DispListT* LobbyApiListAlloc(LobbyApiRefT* ref, int kind, LobbyApiCallbackT callback, void* userData);
// Makes the lobby API from its settings (tag fields PROD, VERS, LANG, SLUS); the argument names are ours.
LobbyApiRefT* LobbyApiCreate(const char* config, void* unknown, void (*callback)());
// Unnamed (0x3E8248): sets the callback for one kind of unrequested lobby message (LobbyMan uses 0, 1, 3, 4).
void func_003E8248(LobbyApiRefT* ref, int kind, LobbyApiCallbackT callback, void* userData);
// Closes the connection to the lobby server.
void LobbyApiDisconnect(LobbyApiRefT* ref);
void LobbyApiDestroy(LobbyApiRefT* ref);
// Pings a player at an address; the callback gets the result after at most timeout milliseconds.
int LobbyApiPing(LobbyApiRefT* ref, const char* name, unsigned int address, int timeout, LobbyApiCallbackT callback,
                 void* userData);
// Unnamed: the lobby's text for a four-letter tag ('pers' is the persona name).
const char* LobbyApiInfoPtr(LobbyApiRefT* ref, int tag);
// Runs the lobby: timeouts, pings and every message from the server.
void LobbyApiUpdate(LobbyApiRefT* ref);
// Unnamed: takes the lowest pending status bit (0x400: the server is down), clearing it.
unsigned int func_003E8FB8(LobbyApiRefT* ref);
// Unnamed: the lobby's number for a four-letter tag ('slot').
int func_003E8F08(LobbyApiRefT* ref, int tag);
// Frees a list made by LobbyApiListAlloc.
void LobbyApiListFree(LobbyApiRefT* ref, int kind, DispListT* list);
// Prints a lobby message (the debug output is compiled out).
void LobbyApiDebug(LobbyApiRefT* ref, LobbyApiMsgT* msg);

// Starts looking up a host name (protoname); the result is polled through the returned record.
struct HostentT {
    /* 0x0 */ int done;
    /* 0x4 */ unsigned int addr;
    /* 0x8 */ int (*Done)(HostentT* host);
    /* 0xC */ void (*Free)(HostentT* host);
};
HostentT* ProtoNameAsync(const char* name, int timeout);

// Decodes len characters of text into out (at most max bytes); LobbyMan::onauthentication uses it on the
// login reply's CPAT field (0x3EFD30; the real name isn't known).
int func_003EFD30(const char* text, int len, char* out, int max);

}

// The lobby callback that hands a 'chal' reply to LobbyMan::func_0025F8A0 through the member pointer at
// D_004A3248 (unnamed).
void func_00268EA0(LobbyApiRefT* ref, LobbyApiMsgT* msg, void* userData);
// The same kind of callback for a private 'mesg' reply (unnamed).
void func_00268EC8(LobbyApiRefT* ref, LobbyApiMsgT* msg, void* userData);

#endif /* DIRTYSOCK_LOBBYAPI_H */
