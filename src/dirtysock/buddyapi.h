#ifndef DIRTYSOCK_BUDDYAPI_H
#define DIRTYSOCK_BUDDYAPI_H

#include "common.h"

// DirtySock's buddy API (buddyapi.c). The function names are those of the same library in Burnout 3's
// symbol table, matched by order, size and arguments; the argument names are ours.

extern "C" {

struct BuddyApiRefT;
struct DispListT;

// A buddy server message; only what decompiled code uses is declared.
struct BuddyApiMsgT {
    /* 0x0 */ int Type; // the four-letter tag ('auth', 'conn', 'endr', ...)
    /* 0x4 */ int Kind; // for 'conn', the connection state
    /* 0x8 */ int Code; // for 'auth', 0 on success
    /* 0xC */ char* Data; // the message's tag fields
};

typedef void (*BuddyApiCallbackT)(BuddyApiRefT* ref, BuddyApiMsgT* msg, void* userData);

// Creates the API from the resource name and a second text (SSX 3 passes a date).
BuddyApiRefT* BuddyApiCreate(const char* resource, const char* unknown);
// Frees the API.
void BuddyApiDestroy(BuddyApiRefT* ref);
// Sets the resource, a four-letter product code and the language.
int BuddyApiConfig(BuddyApiRefT* ref, const char* resource, int product, const char* language, int unknown);
// Connects to the server; the callback gets the result.
int BuddyApiConnect(BuddyApiRefT* ref, const char* server, int port, int timeout, const char* key,
                    const char* resource, BuddyApiCallbackT callback, void* userData);
// Empties and destroys the roster.
void BuddyApiFlush(BuddyApiRefT* ref);
// Asks for the buddy roster with a callback for its updates; returns the roster's display list.
DispListT* BuddyApiRoster(BuddyApiRefT* ref, BuddyApiCallbackT callback, void* userData);
// Sends a roster record to the server (adds or changes a buddy); the callback gets the reply.
int BuddyApiAdd(BuddyApiRefT* ref, void* buddy, BuddyApiCallbackT callback, void* userData, int timeout);
// Asks the server to remove a roster record; the callback gets the reply.
int BuddyApiDel(BuddyApiRefT* ref, void* buddy, BuddyApiCallbackT callback, void* userData, int timeout);
// The roster record of the named player, or 0.
void* BuddyApiFind(BuddyApiRefT* ref, const char* name);
// The presence: start, the tag fields for players of the same game, the text and its language for players of
// other games, then send with a state and a time.
void BuddyApiPresInit(BuddyApiRefT* ref);
void BuddyApiPresSame(BuddyApiRefT* ref, const char* fields);
void BuddyApiPresDiff(BuddyApiRefT* ref, const char* text, const char* language);
int BuddyApiPresSend(BuddyApiRefT* ref, const char* resource, int state, int unknown);
// Sends a message record; the callback gets the reply.
int BuddyApiSend(BuddyApiRefT* ref, const char* message, BuddyApiCallbackT callback, void* userData, int timeout);
// Sets the callback for received messages.
void BuddyApiRecv(BuddyApiRefT* ref, BuddyApiCallbackT callback, void* userData);
// Runs the API; called every frame.
void BuddyApiUpdate(BuddyApiRefT* ref);

}

#endif /* DIRTYSOCK_BUDDYAPI_H */
