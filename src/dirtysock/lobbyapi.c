#include "common.h"
#include "dirtysock.h"
#include "stdio.h"
#include "dirtysock/displist.h"
#include "dirtysock/protoaries.h"
#include "dirtysock/protoping.h"
#include "dirtysock/tags.h"
#include "string.h"

// One of the lobby's lists: its name index, its entries and the callback for its updates. Size 0x14.
typedef struct LobbyListT {
    /* 0x00 */ void* hasher;
    /* 0x04 */ DispListT* list;
    /* 0x08 */ void* callback;
    /* 0x0C */ void* userData;
    /* 0x10 */ int unk10;
} LobbyListT;

// A queued request. Only what decompiled code uses is declared.
typedef struct LobbyRequestT {
    /* 0x00 */ int id;
    /* 0x04 */ int tag;
    /* 0x08 */ unsigned int address;
    /* 0x0C */ int expires;
    /* 0x10 */ char unk10[0x8];
    /* 0x18 */ char name[0x20];
    /* 0x38 */ void* callback;
    /* 0x3C */ void* userData;
    /* 0x40 */ struct LobbyRequestT* next;
} LobbyRequestT;

// A message handed to the lobby callbacks (lobbyapi.h's LobbyApiMsgT, which this C file cannot include).
typedef struct LobbyApiMsgT {
    /* 0x0 */ int type;
    /* 0x4 */ int kind;
    /* 0x8 */ int error;
    /* 0xC */ const void* data;
} LobbyApiMsgT;

// The records LobbyApiListAdd copies into a list, keyed by name. Sizes 0xA8 and 0x138.
typedef struct LobbyRecordT {
    /* 0x0 */ int unk0[2];
    /* 0x8 */ char name[0xA0];
} LobbyRecordT;
typedef struct LobbyNameRecordT {
    /* 0x0 */ int unk0[2];
    /* 0x8 */ char name[0x130];
} LobbyNameRecordT;

// A room in list 0, made from a '+rom' message (field names ours, from its tags). Size 0x68.
typedef struct LobbyRoomT {
    /* 0x00 */ int id;        // I
    /* 0x04 */ int unk4;
    /* 0x08 */ int flags;     // F
    /* 0x0C */ int limit;     // L
    /* 0x10 */ int count;     // T
    /* 0x14 */ char countText[4];
    /* 0x18 */ char flagText[4]; // "Yes" when flags has 0x10000, else "No"
    /* 0x1C */ char name[0x20]; // N
    /* 0x3C */ char host[0x20]; // H
    /* 0x5C */ char ping[8];
    /* 0x64 */ int address;   // A
} LobbyRoomT;

// A user in list 1, made from a '+usr' message (field names ours, from its tags). Size 0x138.
typedef struct LobbyUserT {
    /* 0x00 */ int id;          // I
    /* 0x04 */ int flags;       // F
    /* 0x08 */ char name[0x20]; // N
    /* 0x28 */ char ping[8];    // P
    /* 0x30 */ int address;     // A
    /* 0x34 */ int rank;        // R
    /* 0x38 */ char stats[0x80]; // S
    /* 0xB8 */ char extra[0x80]; // X
} LobbyUserT;

// An entry of list 2 ('+rnk') or of the snapshot lists 4-7 ('+snp'), which LobbyApiRerank renumbers (no
// source name). Size 0xA8.
typedef struct LobbyUnknownEntryT {
    /* 0x00 */ int unk0;      // a rank from 1 to 0x1FFF (LobbyApiRerank sets 500 for others, 0 to drop it)
    /* 0x04 */ int unk4;      // its place, which LobbyApiRerank fills
    /* 0x08 */ char name[0x20]; // the hash key
    /* 0x28 */ char stats[0x80]; // S
} LobbyUnknownEntryT;

// The game session of the last '+ses' message (field names ours, from its tags). Size 0x110.
typedef struct LobbyPlayT {
    /* 0x000 */ char name[0x20];
    /* 0x020 */ char self[0x20];
    /* 0x040 */ char host[0x20];
    /* 0x060 */ char oppo[0x20];
    /* 0x080 */ char player[4][0x10]; // P1-P4
    /* 0x0C0 */ unsigned int address;
    /* 0x0C4 */ unsigned int from;
    /* 0x0C8 */ int seed;
    /* 0x0CC */ int when; // nonzero once a session arrived (LobbyApiInfoPtr 'play')
    /* 0x0D0 */ char auth[0x40];
} LobbyPlayT;

typedef struct LobbyCallbackT {
    void (*callback)(struct LobbyApiRefT* ref, struct LobbyApiMsgT* msg, void* userData);
    void* userData;
} LobbyCallbackT;

// The lobby API's state. Only what decompiled code uses is declared.
struct LobbyApiRefT {
    /* 0x000 */ ProtoAriesRefT* aries;
    /* 0x004 */ ProtoPingRefT* ping;
    /* 0x008 */ int flags;
    /* 0x00C */ int status;
    /* 0x010 */ int expires;
    /* 0x014 */ int startTime;
    /* 0x018 */ unsigned int pingTime;
    /* 0x01C */ unsigned int pingValue;
    /* 0x020 */ int pingFails;
    /* 0x024 */ char sessionKey[0x10];
    /* 0x034 */ char config[0x100];
    /* 0x134 */ char user[0x40];
    /* 0x174 */ char persona[0x40];
    /* 0x1B4 */ int userFlags; // F of '+who' and of our own '+usr' entry
    /* 0x1B8 */ int roomId;
    /* 0x1BC */ int roomFlags;
    /* 0x1C0 */ char room[0x40];
    /* 0x200 */ LobbyPlayT play;
    /* 0x310 */ LobbyListT lists[8];
    /* 0x3B0 */ int unk3B0;
    /* 0x3B4 */ unsigned int serverAddress;
    /* 0x3B8 */ char down[0x100];
    /* 0x4B8 */ int passMask;
    /* 0x4BC */ char passKey[0x40];
    /* 0x4FC */ int extAddress;
    /* 0x500 */ int localAddress;
    /* 0x504 */ int more;
    /* 0x508 */ int unk508;
    /* 0x50C */ int unk50C;
    /* 0x510 */ int slot;
    // The callbacks for unrequested messages, by kind (LobbyApiSetCallback): 0 every message, 1 chat, 3 the
    // connection, 4 a game session.
    /* 0x514 */ LobbyCallbackT callbacks[5];
    /* 0x53C */ LobbyRequestT* queue;
    /* 0x540 */ int unk540;
    /* 0x544 */ void* printData;
    /* 0x548 */ void (*print)(void* userData, const char* text);
    /* 0x54C */ int nextId;
};
typedef struct LobbyApiRefT LobbyApiRefT;

// One user in the user list: the count and its text.
typedef struct LobbyPopulT {
    /* 0x00 */ char unk00[0x10];
    /* 0x10 */ int count;
    /* 0x14 */ char text[4];
} LobbyPopulT;

// dirtysock/lobbyhasher (not decompiled)
void* HasherCreate(int size, int max);
void* HasherFlush(void* hasher);
void* HashNumFind(void* hasher, int key);
void* HashStrDel(void* hasher, const char* name);
void HasherDestroy(void* hasher);
void* HashStrFind(void* hasher, const char* name);
int ProtoAriesTick(ProtoAriesRefT* ref); // the connection's millisecond tick
int HashNumAdd(void* hasher, int key, void* value);
void* HashNumDel(void* hasher, int key);
int TagFieldGetBinary(const char* data, void* buffer, int buflen);
int TagFieldDupl(char* buffer, int size, const char* string);
int TagFieldSetAddress(char* record, int reclen, const char* name, unsigned int address);
LobbyRequestT* _LobbyApiEnqueueRequestCallback(LobbyApiRefT* ref, int tag, void* callback, void* userData);
void _LobbyApiClearQueue(LobbyApiRefT* ref);
void HashStrAdd(void* hasher, const char* name, void* value);
int TagFieldSetMerge(char* record, int reclen, const char* source);
int TagFieldSetCrypt(char* record, int reclen, const char* name, const char* key, const char* value);
void CryptSSC2StringEncrypt(char* out, int outlen, const char* in, const char* key, int keylen, int rounds);

void* LobbyAlloc(int size); // DirtySock's alloc
void LobbyFree(void* ptr); // DirtySock's free
void _LobbyApiServerPingReply();          // the callback for the server ping
void _LobbyApiPrintfCode(LobbyApiRefT* ref, const char* format, ...);
void _LobbyApiResetServerIcmpPingState(); // resets the server ping
int _LobbyApiDequeueRequestCallback(LobbyApiRefT* ref, void* request, int tag);
void LobbyApiDisconnect(LobbyApiRefT* ref);
int LobbyApiPing(LobbyApiRefT* ref, const char* name, unsigned int address, int timeout, void (*callback)(),
                 void* userData);

INCLUDE_RODATA("dirtysock/lobbyapi", D_00495F30);

INCLUDE_RODATA("dirtysock/lobbyapi", D_00495F48);

INCLUDE_RODATA("dirtysock/lobbyapi", D_00495F68);

INCLUDE_RODATA("dirtysock/lobbyapi", D_00495F78);

INCLUDE_RODATA("dirtysock/lobbyapi", D_00495F88);

INCLUDE_RODATA("dirtysock/lobbyapi", D_00495F98);

INCLUDE_RODATA("dirtysock/lobbyapi", D_00495FB0);

INCLUDE_ASM("dirtysock/lobbyapi", _LobbyApiPrintfCode);
#ifdef SKIP_ASM
void _LobbyApiPrintfCode(LobbyApiRefT* ref, const char* format, ...)
{
    char text[4096];
    va_list args;

    va_start(args, format);
    vsprintf(text, format, args);
    va_end(args);
    if (ref->print != 0) {
        ref->print(ref->printData, text);
    }
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", _LobbyApiEnqueueRequestCallback);
#ifdef SKIP_ASM
LobbyRequestT* _LobbyApiEnqueueRequestCallback(LobbyApiRefT* ref, int tag, void* callback, void* userData)
{
    LobbyRequestT* request = LobbyAlloc(sizeof(LobbyRequestT));

    if (request != 0) {
        LobbyRequestT** link;
        LobbyRequestT* next;

        request->tag = tag;
        request->callback = callback;
        request->userData = userData;
        request->next = 0;
        request->id = ref->nextId;
        ref->nextId = (ref->nextId + 1) & 0x7FFFFFFF;
        for (link = &ref->queue; *link != 0 && (*link)->tag != 'ping'; link = &(*link)->next) {
        }
        next = *link;
        *link = request;
        request->next = next;
    }
    return request;
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", _LobbyApiDequeueRequestCallback);
#ifdef SKIP_ASM
// Takes the first queued request if it has this tag ('DQUE' for any); returns whether more are queued.
int _LobbyApiDequeueRequestCallback(LobbyApiRefT* ref, void* out, int tag)
{
    LobbyRequestT* request;

    memset(out, 0, sizeof(LobbyRequestT));
    request = ref->queue;
    if (request != 0 && (request->tag == tag || tag == 'DQUE')) {
        ref->queue = request->next;
        *(LobbyRequestT*)out = *request;
        LobbyFree(request);
    }
    return ref->queue != 0;
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", _LobbyApiDequeuePingRequest);
#ifdef SKIP_ASM
int _LobbyApiDequeuePingRequest(LobbyApiRefT* ref, LobbyRequestT* out, const char* name, int address, int now)
{
    LobbyRequestT** link;

    for (link = &ref->queue; *link != 0; link = &(*link)->next) {
        LobbyRequestT* request = *link;

        if (request->tag == 'ping') {
            if ((request->address == address && strcmp(name, request->name) == 0) ||
                (address == -1 && request->expires < now)) {
                *link = request->next;
                *out = *request;
                LobbyFree(request);
                ref->unk540--;
                return 1;
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", _LobbyApiClearQueue);
#ifdef SKIP_ASM
void _LobbyApiClearQueue(LobbyApiRefT* ref)
{
    char request[0x50];

    while (_LobbyApiDequeueRequestCallback(ref, request, 'DQUE') != 0) {
    }
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", _LobbyApiPopul);
#ifdef SKIP_ASM
void _LobbyApiPopul(LobbyApiRefT* ref, int key, int count)
{
    if (ref->lists[0].hasher != 0) {
        void* entry = HashNumFind(ref->lists[0].hasher, key);

        if (entry != 0) {
            LobbyPopulT* record = DispListGet(ref->lists[0].list, entry);

            if (record != 0 && count != record->count) {
                record->count = count;
                sprintf(record->text, "%d", count);
                DispListSet(ref->lists[0].list, entry, record);
            }
        }
    }
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", _LobbyApiUpdateDispLists);
#ifdef SKIP_ASM
// Tells each list's callback when the list has changed.
void _LobbyApiUpdateDispLists(LobbyApiRefT* ref)
{
    int i;

    for (i = 0; i < 8; i++) {
        LobbyListT* list = &ref->lists[i];

        if (list->hasher != 0 && list->callback != 0) {
            if (DispListOrder(list->list) > 0) {
                LobbyApiMsgT msg;

                msg.data = list->list;
                msg.type = 2;
                msg.kind = i;
                msg.error = 0;
                ((void (*)(LobbyApiRefT*, LobbyApiMsgT*, void*))list->callback)(ref, &msg, list->userData);
            }
        }
    }
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", _LobbyApiUpdatePing);
#ifdef SKIP_ASM
// The ping fields of an entry of the room list and of the user list (no source names).
typedef struct LobbyPingRoomT {
    /* 0x00 */ char unk00[0x5C];
    /* 0x5C */ char ping[0x8];
    /* 0x64 */ int address;
} LobbyPingRoomT;
typedef struct LobbyPingUserT {
    /* 0x00 */ int unk00[2];
    /* 0x08 */ char name[0x20];
    /* 0x28 */ char ping[0x8];
} LobbyPingUserT;

// Unnamed: handles the ping replies (the caller's callback, then the ping text of the matching rooms and users)
// and the pings that timed out.
void _LobbyApiUpdatePing(LobbyApiRefT* ref)
{
    ProtoPingResponseT response;
    char data[256];
    char name[32];
    LobbyRequestT request;
    LobbyApiMsgT msg;
    char record[512];
    int length;
    int now;

    while (length = sizeof(data), ProtoPingResponse(ref->ping, data, &length, &response) != 0) {
        int address = TagFieldGetAddress(TagFieldFind(data, "ORIG"), response.Unknown04);

        TagFieldGetString(TagFieldFind(data, "NAME"), name, sizeof(name), "");
        if (_LobbyApiDequeuePingRequest(ref, &request, name, address, 0) != 0 && request.callback != 0) {
            msg.type = 0;
            msg.kind = 'ping';
            msg.error = 0;
            msg.data = record;
            record[0] = 0;
            TagFieldSetString(record, sizeof(record), "NAME", name);
            TagFieldSetNumber(record, sizeof(record), "ADDR", request.address);
            TagFieldSetNumber(record, sizeof(record), "PING", response.Unknown00);
            ((void (*)(LobbyApiRefT*, LobbyApiMsgT*, void*))request.callback)(ref, &msg, request.userData);
        }
        if (ref->lists[0].hasher != 0) {
            LobbyPingRoomT* room;

            for (length = 0; (room = DispListIndex(ref->lists[0].list, length)) != 0; length++) {
                if (room->address == address) {
                    sprintf(room->ping, "%dms", response.Unknown00);
                    if (length < DispListShown(ref->lists[0].list)) {
                        DispListDirty(ref->lists[0].list, 1);
                    }
                }
            }
        }
        if (ref->lists[1].hasher != 0) {
            LobbyPingUserT* user;

            for (length = 0; (user = DispListIndex(ref->lists[1].list, length)) != 0; length++) {
                if (strcasecmp(user->name, name) == 0) {
                    sprintf(user->ping, "%dms", response.Unknown00);
                    DispListDirty(ref->lists[1].list, 1);
                }
            }
        }
    }

    now = ProtoAriesTick(ref->aries);
    while (_LobbyApiDequeuePingRequest(ref, &request, name, -1, now) != 0) {
        if (request.callback != 0) {
            msg.type = 0;
            msg.kind = 'ping';
            msg.error = -1;
            msg.data = record;
            record[0] = 0;
            TagFieldSetString(record, sizeof(record), "NAME", request.name);
            TagFieldSetNumber(record, sizeof(record), "ADDR", request.address);
            TagFieldSetNumber(record, sizeof(record), "PING", 0);
            ((void (*)(LobbyApiRefT*, LobbyApiMsgT*, void*))request.callback)(ref, &msg, request.userData);
        }
    }
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", _LobbyApiResetServerIcmpPingState);
#ifdef SKIP_ASM
void _LobbyApiResetServerIcmpPingState(LobbyApiRefT* ref)
{
    ref->pingTime = 0;
    ref->pingValue = 0xFFFFFFFF;
    ref->pingFails = 0;
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", _LobbyApiDisconnectCode);
#ifdef SKIP_ASM
// Ends the connection: records why and tells the connect callback 'disc'.
void _LobbyApiDisconnectCode(LobbyApiRefT* ref, int error, int flags)
{
    ref->status = 'term';
    ref->flags |= flags;
    _LobbyApiResetServerIcmpPingState(ref);
    if (ref->callbacks[3].callback != 0) {
        LobbyApiMsgT msg;

        msg.type = 3;
        msg.kind = 'disc';
        msg.error = error;
        msg.data = 0;
        ref->callbacks[3].callback(ref, &msg, ref->callbacks[3].userData);
    }
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiCreate);
#ifdef SKIP_ASM
LobbyApiRefT* LobbyApiCreate(const char* config, void* printData, void (*print)(void* userData, const char* text))
{
    LobbyApiRefT* ref = LobbyAlloc(sizeof(LobbyApiRefT));

    if (ref != 0) {
        memset(ref, 0, sizeof(LobbyApiRefT));
        if (config != 0) {
            if (strchr(config, '=') != 0) {
                TagFieldDupl(ref->config, sizeof(ref->config), config);
            } else {
                TagFieldSetString(ref->config, sizeof(ref->config), "VERS", config);
            }
        }
        ref->aries = ProtoAriesCreate(0x8000);
        ref->ping = ProtoPingCreate();
        ref->printData = printData;
        ref->print = print;
        LobbyApiDisconnect(ref);
    }
    return ref;
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiDisconnect);
#ifdef SKIP_ASM
void LobbyApiDisconnect(LobbyApiRefT* ref)
{
    int i;

    ref->status = 'offl';
    ProtoAriesUnlisten(ref->aries);
    for (i = 0; i < 8; i++) {
        if (ref->lists[i].hasher != 0) {
            void* entry;

            while ((entry = HasherFlush(ref->lists[i].hasher)) != 0) {
                LobbyFree(DispListDel(ref->lists[i].list, entry));
            }
        }
    }
    while (ref->queue != 0) {
        LobbyRequestT* request = ref->queue;

        ref->queue = request->next;
        LobbyFree(request);
    }
    _LobbyApiResetServerIcmpPingState(ref);
    ref->unk540 = 0;
    ref->nextId = 0;
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiDestroy);
#ifdef SKIP_ASM
void LobbyApiDestroy(LobbyApiRefT* ref)
{
    int i;

    LobbyApiDisconnect(ref);
    for (i = 0; i < 8; i++) {
        if (ref->lists[i].hasher != 0) {
            HasherDestroy(ref->lists[i].hasher);
            DispListDestroy(ref->lists[i].list);
        }
    }
    ProtoPingDestroy(ref->ping);
    ProtoAriesDestroy(ref->aries);
    LobbyFree(ref);
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiSetCallback);
#ifdef SKIP_ASM
typedef struct Func003E8248Pair {
    /* 0x0 */ int unk0;
    /* 0x4 */ int unk4;
} Func003E8248Pair;

typedef struct Func003E8248Obj {
    /* 0x000 */ char unk000[0x514];
    /* 0x514 */ Func003E8248Pair unk514[1];
} Func003E8248Obj;

void LobbyApiSetCallback(Func003E8248Obj* obj, int index, int value0, int value4) {
    obj->unk514[index].unk0 = value0;
    obj->unk514[index].unk4 = value4;
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiConnect);
#ifdef SKIP_ASM
int LobbyApiConnect(LobbyApiRefT* ref, unsigned int address, int port, void* callback, void* userData)
{
    ref->serverAddress = address;
    ref->unk3B0 = port;
    _LobbyApiClearQueue(ref);
    ref->unk50C = 0;
    _LobbyApiResetServerIcmpPingState(ref);
    if (_LobbyApiEnqueueRequestCallback(ref, 'skey', callback, userData) == 0) {
        return -1;
    }
    ProtoAriesUnlisten(ref->aries);
    ProtoAriesListen(ref->aries, ref->serverAddress, ref->unk3B0);
    _LobbyApiPrintfCode(ref, "connecting to %08x:%d\n", ref->serverAddress, ref->unk3B0);
    {
        char config[0x100];

        TagFieldDupl(config, sizeof(config), ref->config);
        ProtoAriesSend(ref->aries, '@dir', 0, config, -1);
    }
    ref->status = 'rdir';
    ref->expires = ProtoAriesTick(ref->aries) + 120000;
    ref->startTime = ProtoAriesTick(ref->aries);
    ref->down[0] = 0;
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiShowList);
#ifdef SKIP_ASM
// Unnamed: starts or stops the updates of the rooms (0), users (1) or ranks (2) list, making or emptying the list
// to go with it; returns the list.
DispListT* LobbyApiShowList(LobbyApiRefT* ref, unsigned int kind, int select)
{
    char text[256];
    void* entry;

    if (kind >= 8) {
        return 0;
    }
    if (kind == 0) {
        strcpy(text, "ROOMS=");
    } else if (kind == 2) {
        strcpy(text, "RANKS=");
    } else if (kind == 1) {
        strcpy(text, "USERS=");
    } else {
        text[0] = 0;
    }

    if (select && ref->lists[kind].hasher == 0) {
        ref->lists[kind].hasher = HasherCreate(1000, 2000);
        ref->lists[kind].list = DispListCreate(100, 100, 0);
        if (ref->status != 'offl' && ref->status != 'rdir' && ref->status != 'conn' && text[0] != 0) {
            strcat(text, "1");
            ProtoAriesSend(ref->aries, 'sele', 0, text, -1);
        }
    }
    if (!select && ref->lists[kind].hasher != 0) {
        while ((entry = HasherFlush(ref->lists[kind].hasher)) != 0) {
            LobbyFree(DispListDel(ref->lists[kind].list, entry));
        }
        HasherDestroy(ref->lists[kind].hasher);
        ref->lists[kind].hasher = 0;
        DispListDestroy(ref->lists[kind].list);
        ref->lists[kind].list = 0;
        if (ref->status != 'offl' && ref->status != 'rdir' && ref->status != 'conn' && text[0] != 0) {
            strcat(text, "0");
            ProtoAriesSend(ref->aries, 'sele', 0, text, -1);
        }
    }
    return ref->lists[kind].list;
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiListAlloc);
#ifdef SKIP_ASM
DispListT* LobbyApiListAlloc(LobbyApiRefT* ref, unsigned int kind, void* callback, void* userData)
{
    DispListT* list = 0;

    if (kind < 8) {
        ref->lists[kind].callback = callback;
        ref->lists[kind].userData = userData;
        ref->lists[kind].hasher = HasherCreate(1000, 2000);
        ref->lists[kind].list = DispListCreate(100, 100, 0);
        DispListDataSet(ref->lists[kind].list, ref->lists[kind].hasher);
        list = ref->lists[kind].list;
    }
    return list;
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiListCallback);
#ifdef SKIP_ASM
DispListT* LobbyApiListCallback(LobbyApiRefT* ref, unsigned int kind, void* callback, void* userData)
{
    DispListT* list = 0;

    if (kind < 8) {
        ref->lists[kind].callback = callback;
        ref->lists[kind].userData = userData;
        list = ref->lists[kind].list;
    }
    return list;
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiListFree);
#ifdef SKIP_ASM
void LobbyApiListFree(LobbyApiRefT* ref, unsigned int kind, DispListT* list)
{
    if (kind < 8 && list != 0) {
        void* hasher = DispListDataGet(list);
        void* entry;

        while ((entry = HasherFlush(hasher)) != 0) {
            LobbyFree(DispListDel(list, entry));
        }
        HasherDestroy(hasher);
        DispListDestroy(list);
        if (ref->lists[kind].list == list) {
            ref->lists[kind].hasher = 0;
            ref->lists[kind].list = 0;
        }
        ref->lists[kind].callback = 0;
        ref->lists[kind].userData = 0;
    }
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiListAdd);
#ifdef SKIP_ASM
int LobbyApiListAdd(LobbyApiRefT* ref, unsigned int kind, const char* record)
{
    if (kind < 8) {
        if (ref->lists[kind].hasher == 0) {
            return -1;
        }
        if (kind == 3) {
            LobbyNameRecordT* entry;

            if (HashStrFind(ref->lists[3].hasher, record) != 0) {
                return 0;
            }
            entry = LobbyAlloc(sizeof(LobbyNameRecordT));
            memset(entry, 0, sizeof(LobbyNameRecordT));
            strcpy(entry->name, record);
            HashStrAdd(ref->lists[3].hasher, entry->name, DispListAdd(ref->lists[3].list, entry));
        } else if (kind - 4 < 4) {
            LobbyRecordT* entry;
            void* item;

            if (HashStrFind(ref->lists[kind].hasher, ((const LobbyRecordT*)record)->name) != 0) {
                return 0;
            }
            entry = LobbyAlloc(sizeof(LobbyRecordT));
            *entry = *(const LobbyRecordT*)record;
            item = DispListAdd(ref->lists[kind].list, entry);
            HashStrAdd(ref->lists[kind].hasher, entry->name, item);
        } else {
            return -1;
        }
        return 1;
    }
    return -1;
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiListDel);
#ifdef SKIP_ASM
// The no-hasher test is its own early return. Joined into the kind 3..7 test with &&, it branched to the
// shared -1 block; retail branches to the return with -1 in the delay slot.
int LobbyApiListDel(LobbyApiRefT* ref, unsigned int kind, const char* name)
{
    if (kind < 8) {
        if (ref->lists[kind].hasher == 0) {
            return -1;
        }
        if (kind - 3 < 5) {
            void* entry = HashStrFind(ref->lists[kind].hasher, name);

            if (entry == 0) {
                return 0;
            }
            HashStrDel(ref->lists[kind].hasher, name);
            LobbyFree(DispListDel(ref->lists[kind].list, entry));
            return 1;
        }
    }
    return -1;
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiListFindByName);
#ifdef SKIP_ASM
int LobbyApiListFindByName(LobbyApiRefT* ref, unsigned int kind, const char* name)
{
    if (kind < 8 && ref->lists[kind].hasher != 0) {
        return HashStrFind(ref->lists[kind].hasher, name) != 0;
    }
    return -1;
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiInfoPtr);
#ifdef SKIP_ASM
// The lobby's text for a four-letter tag.
const char* LobbyApiInfoPtr(LobbyApiRefT* ref, int tag)
{
    if (tag == 'user' || tag == 'acct') {
        return ref->user;
    }
    if (tag == 'pers') {
        return ref->persona;
    }
    if (tag == 'room') {
        return ref->room;
    }
    if (tag == 'play') {
        return ref->play.when != 0 ? ref->play.name : 0;
    }
    if (tag == 'down') {
        return ref->down[0] != 0 ? ref->down : 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiResetPlay);
#ifdef SKIP_ASM
typedef struct Func003E8AF8Obj {
    /* 0x000 */ char unk000[0x2CC];
    /* 0x2CC */ int unk2CC;
} Func003E8AF8Obj;

void LobbyApiResetPlay(Func003E8AF8Obj* obj, int tag) {
    if (tag == 'play') {
        obj->unk2CC = 0;
    }
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiRequestCB);
#ifdef SKIP_ASM
int LobbyApiRequestCB(LobbyApiRefT* ref, int tag, const char* request, void* callback, void* userData)
{
    LobbyRequestT* queued;
    char record[0x200];
    char password[0x20];

    if (ref->status != 'idle' && ref->status != 'auth' && ref->status != 'acct' && ref->status != 'skey') {
        return -1;
    }
    queued = _LobbyApiEnqueueRequestCallback(ref, tag, callback, userData);
    if (queued == 0) {
        return -2;
    }

    if (tag == 'auth' || tag == 'acct' || tag == 'pass') {
        TagFieldDupl(record, sizeof(record), request);
        TagFieldSetMerge(record, sizeof(record), ref->config);
        TagFieldGetString(TagFieldFind(record, "PASS"), password + 1, sizeof(password) - 1, "");
        if (ref->sessionKey[0] == 0) {
            TagFieldSetCrypt(record, sizeof(record), "PASS", ref->passKey, password + 1);
            TagFieldSetNumber(record, sizeof(record), "MASK", ref->passMask);
        } else {
            password[0] = '~';
            CryptSSC2StringEncrypt(password + 1, sizeof(password) - 1, password + 1, ref->sessionKey, 0x10, 0x10);
            TagFieldSetString(record, sizeof(record), "PASS", password);
        }
        request = record;
    }

    if (tag == 'snap') {
        unsigned int kind = TagFieldGetNumber(TagFieldFind(request, "CHAN"), 0);

        if (kind - 4 < 4 && ref->lists[kind].hasher != 0) {
            void* entry;

            while ((entry = HasherFlush(ref->lists[kind].hasher)) != 0) {
                LobbyFree(DispListDel(ref->lists[kind].list, entry));
            }
        }
        ref->unk508 = 0;
        ref->unk50C++;
    }

    ProtoAriesSend(ref->aries, tag, 0, request, -1);
    return queued->id;
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiCancelCB);
#ifdef SKIP_ASM
int LobbyApiCancelCB(LobbyApiRefT* ref, int id)
{
    LobbyRequestT** link;
    int found = 0;

    for (link = &ref->queue; *link != 0; link = &(*link)->next) {
        if ((*link)->id == id || id == -1) {
            (*link)->callback = 0;
            found = 1;
        }
    }
    return found;
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiPing);
#ifdef SKIP_ASM
int LobbyApiPing(LobbyApiRefT* ref, const char* name, unsigned int address, int timeout, void (*callback)(),
                 void* userData)
{
    LobbyRequestT* request;
    char record[0x100];

    if (ref->status != 'conn' && ref->status != 'idle' && ref->status != 'auth' && ref->status != 'acct') {
        return -1;
    }
    if (ref->ping == 0) {
        return -2;
    }
    if (ref->unk540 >= 0x40) {
        return -3;
    }
    request = _LobbyApiEnqueueRequestCallback(ref, 'ping', callback, userData);
    if (request == 0) {
        return -4;
    }
    request->address = address;
    request->expires = ProtoAriesTick(ref->aries) + timeout;
    strncpy(request->name, name, sizeof(request->name) - 1);

    record[0] = 0;
    TagFieldSetString(record, sizeof(record), "NAME", name);
    TagFieldSetAddress(record, sizeof(record), "ADDR", address);
    ProtoPingRequestServer(ref->ping, address, record, sizeof(record));
    ref->unk540++;
    return request->id;
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiInfoInt);
#ifdef SKIP_ASM
// The lobby's number for a four-letter tag.
int LobbyApiInfoInt(LobbyApiRefT* ref, int tag)
{
    if (tag == 'stat') {
        return ref->status;
    }
    if (tag == 'rflg') {
        return ref->roomFlags;
    }
    if (tag == 'extn') {
        return ref->extAddress;
    }
    if (tag == 'locl') {
        return ref->localAddress;
    }
    if (tag == 'inat') {
        if (ref->extAddress != 0 && ref->localAddress != 0) {
            return ref->extAddress != ref->localAddress;
        }
        return 0;
    }
    if (tag == 'more') {
        return ref->more;
    }
    if (tag == 'slot') {
        return ref->slot;
    }
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiNextEvent);
#ifdef SKIP_ASM
typedef struct Func003E8FB8Obj {
    /* 0x0 */ char unk0[8];
    /* 0x8 */ unsigned int unk8;
} Func003E8FB8Obj;

unsigned int LobbyApiNextEvent(Func003E8FB8Obj* obj) {
    unsigned int bits = obj->unk8;
    unsigned int rest = bits & (bits - 1);
    obj->unk8 = rest;
    return bits ^ rest;
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiDebug);
#ifdef SKIP_ASM
// Prints a lobby message: its kind and error as tags, then its text if it can be printed.
void LobbyApiDebug(LobbyApiRefT* ref, LobbyApiMsgT* msg)
{
    int error = msg->error ? msg->error : '----';
    int kind = msg->kind;
    const char* data = msg->data;
    int binary;
    int length;

    if (kind == -1) {
        kind = '****';
        if (error == -1) {
            error = 'conn';
        } else if (error == (int)0xFEFEFEFE) {
            error = 'disc';
        } else {
            error = '----';
        }
    }
    _LobbyApiPrintfCode(ref, "recv: %c%c%c%c/%c%c%c%c\n", kind >> 24, kind >> 16, kind >> 8, kind, error >> 24,
                        error >> 16, error >> 8, error);

    length = 0;
    binary = 0;
    for (; data[length] != 0 && data[length] < 0x7F; length++) {
        if (data[length] < ' ' && (data[length] < '\t' || data[length] > '\n') && data[length] != '\r') {
            binary = 1;
            break;
        }
    }

    if (length == 0) {
        _LobbyApiPrintfCode(ref, " [null data]\n");
    } else if (binary == 1) {
        _LobbyApiPrintfCode(ref, " [binary data]\n");
    } else if (length > 0xF0) {
        _LobbyApiPrintfCode(ref, " [long data]\n");
    } else {
        _LobbyApiPrintfCode(ref, "%s\n", data);
    }
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiRerank);
#ifdef SKIP_ASM
// Unnamed: renumbers list 2 by rank (unk0, counted in a table) into unk4, drops the entries below the best max and
// returns how many are left. By order this is Burnout 3's LobbyApiRerank, but that one is 0x19C bytes and comes
// with a qsort comparator (_LobbyApiRerankSort) that this copy does not have.
int LobbyApiRerank(LobbyApiRefT* ref, int max)
{
    DispListT* list = ref->lists[2].list;
    void* hasher = ref->lists[2].hasher;
    short* ranks;
    LobbyUnknownEntryT* entry;
    int i;
    int total;
    int count;

    if (hasher == 0 || list == 0) {
        return -1;
    }
    ranks = LobbyAlloc(0x2000 * sizeof(short));
    memset(ranks, 0, 0x2000 * sizeof(short));

    for (i = 0; (entry = DispListIndex(list, i)) != 0; i++) {
        if ((unsigned int)(entry->unk0 - 1) >= 0x1FFF) {
            entry->unk0 = 500;
            strcpy(entry->name, "bogus");
        }
        ranks[entry->unk0]++;
    }

    total = 1;
    for (i = 0x1FFF; i >= 0; i--) {
        count = ranks[i];
        ranks[i] = total;
        total += count;
        if (total > max) {
            if (DispListCount(list) >= total) {
                for (total = 0; (entry = DispListIndex(list, total)) != 0; total++) {
                    if (entry->unk0 <= i) {
                        entry->unk0 = 0;
                    }
                }
            }
            break;
        }
    }

    count = 0;
    for (i = 0; (entry = DispListIndex(list, i)) != 0; i++) {
        if (entry->unk0 > 0) {
            count++;
            entry->unk4 = ranks[entry->unk0];
        }
    }

    for (i = 0; (entry = DispListIndex(list, i)) != 0;) {
        if (entry->unk0 == 0) {
            LobbyFree(DispListDel(list, HashStrDel(hasher, entry->name)));
        } else {
            i++;
        }
    }

    LobbyFree(ranks);
    return count;
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiRoomDefault);
#ifdef SKIP_ASM
int LobbyApiRoomDefault(LobbyApiRefT* ref, int maxPercent, int mask, int flags, const char* prefix, int fallback)
{
    int result = fallback;
    int emptiest = fallback;
    int best = -1;
    int least = 999;
    int i;

    if (prefix == 0) {
        prefix = "";
    }
    if (ref->lists[0].hasher != 0) {
        DispListDirty(ref->lists[0].list, DispListOrder(ref->lists[0].list));
        for (i = 0; i < DispListShown(ref->lists[0].list); i++) {
            LobbyRoomT* room = DispListIndex(ref->lists[0].list, i);

            if ((room->flags & mask) == flags && strncmp(room->name, prefix, strlen(prefix)) == 0) {
                int percent = room->count * 100 / room->limit;

                if (percent < maxPercent && percent > best) {
                    result = i;
                    best = percent;
                }
                if (percent < least) {
                    least = percent;
                    emptiest = i;
                }
            }
        }
        if (best >= 0) {
            return result;
        }
        result = emptiest;
    }
    return result;
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", _LobbyApiServerPingReply);
#ifdef SKIP_ASM
// The server ping's reply.
void _LobbyApiServerPingReply(LobbyApiRefT* ref, LobbyApiMsgT* msg)
{
    if (msg->kind == 'ping') {
        int ping = TagFieldGetNumber(TagFieldFind(msg->data, "PING"), 0);

        if (ping == 0) {
            _LobbyApiPrintfCode(ref, "server ICMP timeout\n");
            ref->pingFails++;
            if (ref->pingFails == 3) {
                ref->pingFails = 0;
            } else {
                ref->pingTime = NetTick();
            }
        } else {
            ref->pingValue = ping;
            ref->pingTime = NetTick() + 30000;
            ref->pingFails = 0;
        }
    }
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiRoomEntry);
#ifdef SKIP_ASM
void LobbyApiRoomEntry(LobbyApiRefT* ref)
{
    LobbyApiPing(ref, "@server", ref->serverAddress, 3000, _LobbyApiServerPingReply, 0);
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiUpdate);
#ifdef SKIP_ASM
// 99.38%: same instructions; only the raw `lui s5, 0x4a` of the shared .sdata literals is unpaired (see
// docs/problematic_functions.md).
// Runs the lobby: the inactivity timeout, ping replies and every message from the server. The '@dir' reply
// gives the real server and moves to 'conn'; the connection sends 'skey', whose reply enters 'idle'. Replies
// and pushed messages ('+ses', '+msg', '+who', '+rom', '+pop', '+usr', '+rnk', '+snp') keep the state and the
// lists up to date; then the lists' callbacks are told and the server is pinged every 30 seconds.
void LobbyApiUpdate(LobbyApiRefT* ref)
{
    char record[0x100];
    LobbyApiMsgT msg;
    LobbyRequestT request;
    char popul[0x200];
    int kind;
    int error;
    char* data;
    unsigned int now;
    int length;
    void* entry;
    int id;

    if (ref->aries == 0) {
        return;
    }
    now = ProtoAriesTick(ref->aries);
    if (ref->status != 'offl') {
        int elapsed = now - ref->startTime;

        if (ref->startTime != 0 && elapsed > 5000) {
            ref->expires += elapsed;
        }
        if ((int)(ref->expires - now) < 0) {
            _LobbyApiDisconnectCode(ref, 'time', 0x800);
        }
    }
    ref->startTime = now;
    if (ref->status == 'term' || ref->status == 'offl') {
        return;
    }
    _LobbyApiUpdatePing(ref);
    while ((length = ProtoAriesPeek(ref->aries, &kind, &error, &data)) >= 0) {
        ref->expires = now + 60000;
        if (kind == '~png') {
            if (ref->pingValue != 0xFFFFFFFF) {
                TagFieldDupl(record, sizeof(record), data);
                TagFieldSetNumber(record, sizeof(record), "TIME", ref->pingValue);
                data = record;
                length = -1;
            }
            ProtoAriesSend(ref->aries, kind, error, data, length);
        } else {
            msg.kind = kind;
            msg.error = error;
            msg.data = data;
            msg.type = 0;
            if (ref->callbacks[0].callback != 0) {
                ref->callbacks[0].callback(ref, &msg, ref->callbacks[0].userData);
            }
            _LobbyApiDequeueRequestCallback(ref, &request, kind);
            if (request.callback != 0) {
                ((void (*)(LobbyApiRefT*, LobbyApiMsgT*, void*))request.callback)(ref, &msg, request.userData);
            }
            if (ref->status == 'rdir') {
                if (kind == '@dir') {
                    int port = ProtoAriesStatus(ref->aries, 'lprt');

                    ref->localAddress = ProtoAriesStatus(ref->aries, 'ladr');
                    if (TagFieldFind(data, "DIRECT") == 0) {
                        ref->serverAddress = TagFieldGetAddress(TagFieldFind(data, "ADDR"), 0);
                        ref->unk3B0 = TagFieldGetNumber(TagFieldFind(data, "PORT"), 0);
                    }
                    ref->passMask = TagFieldGetNumber(TagFieldFind(data, "SESS"), 0);
                    TagFieldGetString(TagFieldFind(data, "MASK"), ref->passKey, sizeof(ref->passKey), "");
                    ProtoAriesUnlisten(ref->aries);
                    if (ref->serverAddress != 0) {
                        ref->status = 'conn';
                        LobbyApiRoomEntry(ref);
                        _LobbyApiPrintfCode(ref, "connecting to %08x:%d\n", ref->serverAddress, ref->unk3B0);
                        ProtoAriesListen(ref->aries, ref->serverAddress, ref->unk3B0);
                        record[0] = 0;
                        TagFieldSetAddress(record, sizeof(record), "ADDR", ref->localAddress);
                        TagFieldSetNumber(record, sizeof(record), "PORT", port);
                        ProtoAriesSend(ref->aries, 'addr', 0, record, -1);
                        break;
                    }
                    TagFieldGetString(TagFieldFind(data, "DOWN"), ref->down, sizeof(ref->down), "");
                    ref->flags |= 0x400;
                }
                kind = 0;
            }
            if (kind == -1 && error == -1) {
                record[0] = 0;
                TagFieldSetBinary(record, sizeof(record), "SKEY", "Public Key", 10);
                ProtoAriesSend(ref->aries, 'skey', 0, record, -1);
                ref->more = 1;
                ref->status = 'skey';
                kind = 'conn';
                error = 0;
            }
            if (ref->status == 'skey' && (kind == 'skey' || kind == 'sele') && error == 0) {
                if (kind == 'skey') {
                    TagFieldGetBinary(TagFieldFind(data, "SKEY"), ref->sessionKey, sizeof(ref->sessionKey));
                }
                ref->flags |= 1;
                ref->status = 'idle';
                kind = 'conn';
                error = 0;
                ref->pingTime = now;
                if (ref->callbacks[3].callback != 0) {
                    msg.type = 3;
                    msg.kind = 'conn';
                    msg.error = 0;
                    msg.data = 0;
                    ref->callbacks[3].callback(ref, &msg, ref->callbacks[3].userData);
                }
            }
            if (kind == -1 && error == (int)0xFEFEFEFE && ref->status != 'conn') {
                _LobbyApiDisconnectCode(ref, 0xFEFEFEFE, 0x800);
            }
            if (error == 'auth') {
                _LobbyApiDisconnectCode(ref, 'auth', 2);
            }
            if (kind == 'auth' && error == 0) {
                ref->status = 'auth';
                ref->flags |= 2;
                TagFieldGetString(TagFieldFind(data, "NAME"), ref->user, sizeof(ref->user), "");
                ref->extAddress = TagFieldGetAddress(TagFieldFind(data, "ADDR"), 0);
            }
            if (kind == 'acct' && error == 0) {
                ref->status = 'acct';
                ref->flags |= 2;
            }
            if (kind == 'snap' && --ref->unk50C == 0 && error == 0) {
                ref->unk508 = TagFieldGetNumber(TagFieldFind(data, "CHAN"), 0);
            }
            if (kind == 'sele' && error == 0) {
                ref->more = TagFieldGetNumber(TagFieldFind(data, "MORE"), 0);
                ref->slot = TagFieldGetNumber(TagFieldFind(data, "SLOTS"), 0);
            }
            if (kind == 'pers' && error == 0) {
                TagFieldGetString(TagFieldFind(data, "PERS"), ref->persona, sizeof(ref->persona), "");
                ref->pingTime = now;
            }
            if (kind == '+ses') {
                memset(&ref->play, 0, sizeof(ref->play));
                TagFieldGetString(TagFieldFind(data, "NAME"), ref->play.name, sizeof(ref->play.name), "");
                TagFieldGetString(TagFieldFind(data, "SELF"), ref->play.self, sizeof(ref->play.self), "");
                TagFieldGetString(TagFieldFind(data, "HOST"), ref->play.host, sizeof(ref->play.host), "");
                TagFieldGetString(TagFieldFind(data, "OPPO"), ref->play.oppo, sizeof(ref->play.oppo), "");
                TagFieldGetString(TagFieldFind(data, "P1"), ref->play.player[0], sizeof(ref->play.player[0]), "");
                TagFieldGetString(TagFieldFind(data, "P2"), ref->play.player[1], sizeof(ref->play.player[1]), "");
                TagFieldGetString(TagFieldFind(data, "P3"), ref->play.player[2], sizeof(ref->play.player[2]), "");
                TagFieldGetString(TagFieldFind(data, "P4"), ref->play.player[3], sizeof(ref->play.player[3]), "");
                TagFieldGetString(TagFieldFind(data, "AUTH"), ref->play.auth, sizeof(ref->play.auth), "");
                ref->play.address = TagFieldGetAddress(TagFieldFind(data, "ADDR"), 0);
                ref->play.from = TagFieldGetAddress(TagFieldFind(data, "FROM"), 0);
                ref->play.seed = TagFieldGetNumber(TagFieldFind(data, "SEED"), 0);
                ref->play.when = TagFieldGetEpoch(TagFieldFind(data, "WHEN"), 0);
                ref->flags |= 0x200;
                if (ref->callbacks[4].callback != 0) {
                    msg.type = 4;
                    msg.kind = 'play';
                    msg.data = data;
                    msg.error = 0;
                    ref->callbacks[4].callback(ref, &msg, ref->callbacks[4].userData);
                }
            }
            if (kind == '+msg') {
                LobbyCallbackT* chat = &ref->callbacks[1];

                if (chat->callback != 0) {
                    msg.type = 1;
                    msg.kind = 'chat';
                    msg.error = 0;
                    msg.data = data;
                    msg.error = TagFieldGetFlags(TagFieldFind(data, "F"), 0);
                    if (msg.error & 4) {
                        msg.kind = 'cast';
                    }
                    if (msg.error & 0x10000) {
                        msg.kind = 'priv';
                    }
                    chat->callback(ref, &msg, chat->userData);
                }
            }
            if (kind == '+who') {
                int room;
                int count;

                TagFieldGetString(TagFieldFind(data, "N"), ref->persona, sizeof(ref->persona), "");
                ref->userFlags = TagFieldGetFlags(TagFieldFind(data, "F"), 0);
                room = TagFieldGetNumber(TagFieldFind(data, "RI"), 0);
                count = TagFieldGetNumber(TagFieldFind(data, "RT"), 0);
                if (room != ref->roomId) {
                    ref->roomId = room;
                    _LobbyApiPopul(ref, room, count);
                    TagFieldGetString(TagFieldFind(data, "R"), ref->room, sizeof(ref->room), "");
                    ref->roomFlags = TagFieldGetFlags(TagFieldFind(data, "RF"), 0);
                    ref->flags |= 8;
                    if (ref->lists[1].hasher != 0) {
                        while ((entry = HasherFlush(ref->lists[1].hasher)) != 0) {
                            LobbyFree(DispListDel(ref->lists[1].list, entry));
                        }
                        ref->flags |= 0x40;
                    }
                }
            }
            if (kind == '+rom' && ref->lists[0].hasher != 0) {
                id = TagFieldGetNumber(TagFieldFind(data, "I"), -1);
                if (id >= 0) {
                    if (TagFieldFind(data, "N") != 0) {
                        LobbyRoomT* room = LobbyAlloc(sizeof(LobbyRoomT));

                        memset(room, 0, sizeof(LobbyRoomT));
                        room->id = id;
                        TagFieldGetString(TagFieldFind(data, "N"), room->name, sizeof(room->name), "");
                        TagFieldGetString(TagFieldFind(data, "H"), room->host, sizeof(room->host), "");
                        room->flags = TagFieldGetFlags(TagFieldFind(data, "F"), -1);
                        room->address = TagFieldGetAddress(TagFieldFind(data, "A"), 0);
                        room->count = TagFieldGetNumber(TagFieldFind(data, "T"), 0);
                        room->limit = TagFieldGetNumber(TagFieldFind(data, "L"), 0);
                        sprintf(room->countText, "%d", room->count);
                        strcpy(room->flagText, (room->flags & 0x10000) ? "No" : "Yes");
                        room->ping[0] = 0;
                        length = TagFieldGetNumber(TagFieldFind(data, "P"), -1);
                        if (length == 0) {
                            memcpy(room->ping, "---", 4);
                        } else if (length > 0) {
                            sprintf(room->ping, "~%dms", length);
                        }
                        entry = HashNumFind(ref->lists[0].hasher, room->id);
                        if (entry != 0) {
                            LobbyRoomT* old = DispListGet(ref->lists[0].list, entry);

                            if (old != 0 && old->ping[0] >= '0' && old->ping[0] <= '9') {
                                strcpy(room->ping, old->ping);
                            }
                            LobbyFree(old);
                            DispListSet(ref->lists[0].list, entry, room);
                        } else {
                            HashNumAdd(ref->lists[0].hasher, room->id, DispListAdd(ref->lists[0].list, room));
                        }
                    } else {
                        entry = HashNumFind(ref->lists[0].hasher, id);
                        if (entry != 0) {
                            HashNumDel(ref->lists[0].hasher, id);
                            LobbyFree(DispListDel(ref->lists[0].list, entry));
                            ref->flags |= 0x20;
                        }
                    }
                    ref->flags |= 0x20;
                }
            }
            if (kind == '+pop' && ref->lists[0].hasher != 0) {
                char* text;

                TagFieldGetString(TagFieldFind(data, "Z"), popul, sizeof(popul), "");
                text = popul;
                while (*text != 0) {
                    int count;

                    {
                        unsigned int digit;

                        for (id = 0; (digit = (unsigned char)*text) - '0' < 10; text++) {
                            id = id * 10 + (digit & 0xF);
                        }
                    }
                    if (id == 0) {
                        break;
                    }
                    if (*text != 0) {
                        text++;
                    }
                    {
                        unsigned int digit;

                        for (count = 0; (digit = (unsigned char)*text) - '0' < 10; text++) {
                            count = count * 10 + (digit & 0xF);
                        }
                    }
                    if (*text != 0) {
                        text++;
                    }
                    if (id != ref->roomId) {
                        _LobbyApiPopul(ref, id, count);
                    }
                }
            }
            if (kind == '+usr' && ref->lists[1].hasher != 0) {
                id = TagFieldGetNumber(TagFieldFind(data, "I"), -1);
                if (id >= 0) {
                    if (TagFieldFind(data, "N") != 0) {
                        LobbyUserT* user = LobbyAlloc(sizeof(LobbyUserT));

                        memset(user, 0, sizeof(LobbyUserT));
                        user->id = id;
                        TagFieldGetString(TagFieldFind(data, "N"), user->name, sizeof(user->name), "");
                        user->address = TagFieldGetAddress(TagFieldFind(data, "A"), 0);
                        TagFieldGetString(TagFieldFind(data, "P"), user->ping, sizeof(user->ping), "");
                        user->flags = TagFieldGetFlags(TagFieldFind(data, "F"), 0);
                        TagFieldGetString(TagFieldFind(data, "S"), user->stats, sizeof(user->stats), "");
                        user->rank = TagFieldGetNumber(TagFieldFind(data, "R"), 0);
                        TagFieldGetString(TagFieldFind(data, "X"), user->extra, sizeof(user->extra), "");
                        entry = HashNumFind(ref->lists[1].hasher, user->id);
                        if (entry != 0) {
                            LobbyUserT* old = DispListGet(ref->lists[1].list, entry);

                            *old = *user;
                            DispListSet(ref->lists[1].list, entry, old);
                            LobbyFree(user);
                            user = old;
                        } else {
                            HashNumAdd(ref->lists[1].hasher, user->id, DispListAdd(ref->lists[1].list, user));
                        }
                        if (user->flags & 0x200000) {
                            ref->userFlags = user->flags;
                        }
                    } else {
                        entry = HashNumFind(ref->lists[1].hasher, id);
                        if (entry != 0) {
                            HashNumDel(ref->lists[1].hasher, id);
                            LobbyFree(DispListDel(ref->lists[1].list, entry));
                        }
                    }
                    _LobbyApiPopul(ref, ref->roomId, TagFieldGetNumber(TagFieldFind(data, "T"), 0));
                    ref->flags |= 0x40;
                }
            }
            if (kind == '+rnk' && ref->lists[2].hasher != 0) {
                if (TagFieldGetNumber(TagFieldFind(data, "D"), 0) == -2) {
                    while ((entry = HasherFlush(ref->lists[2].hasher)) != 0) {
                        LobbyFree(DispListDel(ref->lists[2].list, entry));
                    }
                } else {
                    LobbyUnknownEntryT* rank = LobbyAlloc(sizeof(LobbyUnknownEntryT));

                    rank->unk4 = 0;
                    rank->unk0 = TagFieldGetNumber(TagFieldFind(data, "A"), 0);
                    TagFieldGetString(TagFieldFind(data, "N"), rank->name, sizeof(rank->name), "");
                    TagFieldGetString(TagFieldFind(data, "S"), rank->stats, sizeof(rank->stats), "");
                    if (rank->unk0 >= 0x2000) {
                        rank->unk0 = 0x1FFF;
                    }
                    entry = HashStrFind(ref->lists[2].hasher, rank->name);
                    if (entry == 0 && rank->unk0 > 0) {
                        HashStrAdd(ref->lists[2].hasher, rank->name, DispListAdd(ref->lists[2].list, rank));
                    } else if (entry != 0) {
                        if (rank->unk0 > 0) {
                            LobbyUnknownEntryT* old = DispListGet(ref->lists[2].list, entry);

                            *old = *rank;
                            DispListSet(ref->lists[2].list, entry, old);
                        } else {
                            LobbyFree(DispListDel(ref->lists[2].list, HashStrDel(ref->lists[2].hasher,
                                                                                         rank->name)));
                        }
                        LobbyFree(rank);
                    } else {
                        LobbyFree(rank);
                    }
                }
                ref->flags |= 0x80;
            }
            if (kind == '+snp' && ref->unk508 >= 4 && ref->unk508 < 8 && ref->lists[ref->unk508].hasher != 0) {
                LobbyUnknownEntryT* rank = LobbyAlloc(sizeof(LobbyUnknownEntryT));

                rank->unk4 = TagFieldGetNumber(TagFieldFind(data, "R"), 0);
                rank->unk0 = TagFieldGetNumber(TagFieldFind(data, "P"), 0);
                TagFieldGetString(TagFieldFind(data, "N"), rank->name, sizeof(rank->name), "");
                TagFieldGetString(TagFieldFind(data, "S"), rank->stats, sizeof(rank->stats), "");
                if (rank->unk0 >= 0x2000) {
                    rank->unk0 = 0x1FFF;
                }
                entry = HashStrFind(ref->lists[ref->unk508].hasher, rank->name);
                if (entry == 0) {
                    void* added = DispListAdd(ref->lists[ref->unk508].list, rank);

                    HashStrAdd(ref->lists[ref->unk508].hasher, rank->name, added);
                } else {
                    LobbyUnknownEntryT* old = DispListGet(ref->lists[ref->unk508].list, entry);

                    *old = *rank;
                    DispListSet(ref->lists[ref->unk508].list, entry, old);
                    LobbyFree(rank);
                }
                ref->flags |= 0x80;
            }
            if ((kind == 'move' || kind == 'room') && error == 0) {
                int left = TagFieldGetNumber(TagFieldFind(data, "LIDENT"), -1);

                if (left >= 0) {
                    _LobbyApiPopul(ref, left, TagFieldGetNumber(TagFieldFind(data, "LCOUNT"), 0));
                }
            }
            if (kind == 'move') {
                int room = TagFieldGetNumber(TagFieldFind(data, "IDENT"), 0);
                int count = TagFieldGetNumber(TagFieldFind(data, "COUNT"), 0);

                if (room != ref->roomId) {
                    ref->roomId = room;
                    _LobbyApiPopul(ref, room, count);
                    TagFieldGetString(TagFieldFind(data, "NAME"), ref->room, sizeof(ref->room), "");
                    ref->roomFlags = TagFieldGetFlags(TagFieldFind(data, "FLAGS"), 0);
                    ref->flags |= 8;
                    if (ref->lists[1].hasher != 0) {
                        while ((entry = HasherFlush(ref->lists[1].hasher)) != 0) {
                            LobbyFree(DispListDel(ref->lists[1].list, entry));
                        }
                        ref->flags |= 0x40;
                    }
                }
            }
        }
        ProtoAriesRecv(ref->aries, 0, 0, 0, 0);
    }
    _LobbyApiUpdateDispLists(ref);
    if (ref->pingTime != 0 && ref->pingTime <= now) {
        LobbyApiRoomEntry(ref);
        ref->pingTime = now + 30000;
    }
}
#endif
