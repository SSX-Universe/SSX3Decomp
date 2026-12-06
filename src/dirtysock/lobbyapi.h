#ifndef DIRTYSOCK_LOBBYAPI_H
#define DIRTYSOCK_LOBBYAPI_H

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

// Handles a message for the lobby connection (0x3E8FD0; the real name isn't known).
void func_003E8FD0(LobbyApiRefT* ref, LobbyApiMsgT* msg);

// Decodes len characters of text into out (at most max bytes); LobbyMan::onauthentication uses it on the
// login reply's CPAT field (0x3EFD30; the real name isn't known).
int func_003EFD30(const char* text, int len, char* out, int max);

// The buddy API (also DirtySock). A buddy server message; only what decompiled code uses is declared.
struct BuddyApiRefT;
struct BuddyApiMsgT {
    /* 0x0 */ int Type; // the four-letter tag ('auth', 'conn', 'endr', ...)
    /* 0x4 */ int Kind; // for 'conn', the connection state
    /* 0x8 */ int Code; // for 'auth', 0 on success
    /* 0xC */ char* Data; // the message's tag fields
};
struct DispListT;
typedef void (*BuddyApiCallbackT)(BuddyApiRefT* ref, BuddyApiMsgT* msg, void* userData);
// Asks for the buddy roster with a callback for its updates; returns the roster's display list (0x3F0C90; the
// real name isn't known).
DispListT* func_003F0C90(BuddyApiRefT* ref, BuddyApiCallbackT callback, void* userData);
// Unnamed buddy API functions, by what BuddyMan passes them (see docs/unnamed_symbols.md):
// creates the API from the resource name and a second text
BuddyApiRefT* func_003F0710(const char* resource, const char* unknown);
// sets the resource, a four-letter product code and the language
int func_003F0818(BuddyApiRefT* ref, const char* resource, int product, const char* language, int unknown);
// connects to the server; the callback gets the result
int func_003F08E8(BuddyApiRefT* ref, const char* server, int port, int timeout, const char* key,
                  const char* resource, BuddyApiCallbackT callback, void* userData);
// the presence calls: start, the tag fields, the text and its language, then send with a state and a time
void func_003F1538(BuddyApiRefT* ref);
void func_003F1548(BuddyApiRefT* ref, const char* fields);
void func_003F1578(BuddyApiRefT* ref, const char* text, const char* language);
int func_003F15C8(BuddyApiRefT* ref, const char* resource, int state, int unknown);
// sends a message record; the callback gets the reply
int func_003F16D8(BuddyApiRefT* ref, const char* message, BuddyApiCallbackT callback, void* userData, int timeout);
// sets the callback for received messages
void func_003F17C8(BuddyApiRefT* ref, BuddyApiCallbackT callback, void* userData);
// called every frame while the API exists
void func_003F17D8(BuddyApiRefT* ref);
// the two calls that shut the API down (the second frees it)
void func_003F0BE0(BuddyApiRefT* ref);
void func_003F07A0(BuddyApiRefT* ref);
// Unnamed: the roster record of the named player, or 0.
void* func_003F14D8(BuddyApiRefT* ref, const char* name);
// Unnamed: asks the buddy server to remove a roster record; the callback gets the reply.
int func_003F11F8(BuddyApiRefT* ref, void* buddy, BuddyApiCallbackT callback, void* userData, int timeout);
// Unnamed: sends a roster record to the buddy server (adds or changes a buddy); the callback gets the reply.
int func_003F0E38(BuddyApiRefT* ref, void* buddy, BuddyApiCallbackT callback, void* userData, int timeout);

}

#endif /* DIRTYSOCK_LOBBYAPI_H */
