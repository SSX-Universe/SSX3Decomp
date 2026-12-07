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
    /* 0x08 */ char unk08[0x30];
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

// The lobby API's state. Only what decompiled code uses is declared.
struct LobbyApiRefT {
    /* 0x000 */ ProtoAriesRefT* aries;
    /* 0x004 */ ProtoPingRefT* ping;
    /* 0x008 */ int flags;
    /* 0x00C */ int status;
    /* 0x010 */ char unk010[0x8];
    /* 0x018 */ unsigned int pingTime;
    /* 0x01C */ int pingValue;
    /* 0x020 */ int pingFails;
    /* 0x024 */ char unk024[0x10];
    /* 0x034 */ char config[0x100];
    /* 0x134 */ char user[0x40];
    /* 0x174 */ char persona[0x48];
    /* 0x1BC */ int roomFlags;
    /* 0x1C0 */ char room[0x40];
    /* 0x200 */ char play[0xCC];
    /* 0x2CC */ int playValid;
    /* 0x2D0 */ char unk2D0[0x40];
    /* 0x310 */ LobbyListT lists[8];
    /* 0x3B0 */ int unk3B0;
    /* 0x3B4 */ unsigned int serverAddress;
    /* 0x3B8 */ char down[0x144];
    /* 0x4FC */ int extAddress;
    /* 0x500 */ int localAddress;
    /* 0x504 */ int more;
    /* 0x508 */ char unk508[0x8];
    /* 0x510 */ int slot;
    /* 0x514 */ char unk514[0x18];
    /* 0x52C */ void (*connCallback)(struct LobbyApiRefT* ref, struct LobbyApiMsgT* msg, void* userData);
    /* 0x530 */ void* connData;
    /* 0x534 */ char unk534[0x8];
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

void* func_002591E8(int size); // DirtySock's alloc
void func_00259210(void* ptr); // DirtySock's free
void func_003E94F0();          // the callback for the server ping
void _LobbyApiPrintfCode(LobbyApiRefT* ref, const char* format, ...);
void func_003E7F58();          // resets the server ping
int _LobbyApiDequeueRequestCallback(LobbyApiRefT* ref, void* request, int tag);
void LobbyApiDisconnect(LobbyApiRefT* ref);
int LobbyApiPing(LobbyApiRefT* ref, const char* name, unsigned int address, int timeout, void (*callback)(),
                 void* userData);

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
    LobbyRequestT* request = func_002591E8(sizeof(LobbyRequestT));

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

INCLUDE_ASM("dirtysock/lobbyapi", _LobbyApiDequeuePingRequest);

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

INCLUDE_ASM("dirtysock/lobbyapi", func_003E7BA0);
#ifdef SKIP_ASM
// Tells each list's callback when the list has changed.
void func_003E7BA0(LobbyApiRefT* ref)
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

INCLUDE_ASM("dirtysock/lobbyapi", func_003E7C40);

INCLUDE_ASM("dirtysock/lobbyapi", func_003E7F58);
#ifdef SKIP_ASM
typedef struct Func003E7F58Obj {
    /* 0x00 */ char unk00[0x18];
    /* 0x18 */ int unk18;
    /* 0x1C */ unsigned int unk1C;
    /* 0x20 */ int unk20;
} Func003E7F58Obj;

void func_003E7F58(Func003E7F58Obj* obj) {
    obj->unk18 = 0;
    obj->unk1C = 0xFFFFFFFF;
    obj->unk20 = 0;
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", func_003E7F70);
#ifdef SKIP_ASM
// Ends the connection: records why and tells the connect callback 'disc'.
void func_003E7F70(LobbyApiRefT* ref, int error, int flags)
{
    ref->status = 'term';
    ref->flags |= flags;
    func_003E7F58(ref);
    if (ref->connCallback != 0) {
        LobbyApiMsgT msg;

        msg.type = 3;
        msg.kind = 'disc';
        msg.error = error;
        msg.data = 0;
        ref->connCallback(ref, &msg, ref->connData);
    }
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiCreate);
#ifdef SKIP_ASM
LobbyApiRefT* LobbyApiCreate(const char* config, void* printData, void (*print)(void* userData, const char* text))
{
    LobbyApiRefT* ref = func_002591E8(sizeof(LobbyApiRefT));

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
    func_00259210(ref);
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", func_003E8248);
#ifdef SKIP_ASM
typedef struct Func003E8248Pair {
    /* 0x0 */ int unk0;
    /* 0x4 */ int unk4;
} Func003E8248Pair;

typedef struct Func003E8248Obj {
    /* 0x000 */ char unk000[0x514];
    /* 0x514 */ Func003E8248Pair unk514[1];
} Func003E8248Obj;

void func_003E8248(Func003E8248Obj* obj, int index, int value0, int value4) {
    obj->unk514[index].unk0 = value0;
    obj->unk514[index].unk4 = value4;
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiConnect);

INCLUDE_ASM("dirtysock/lobbyapi", func_003E8368);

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
            func_00259210(DispListDel(list, entry));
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

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiListDel);
#ifdef SKIP_ASM
// Equivalent, 97.7%: see docs/problematic_functions.md.
int LobbyApiListDel(LobbyApiRefT* ref, unsigned int kind, const char* name)
{
    if (kind < 8 && ref->lists[kind].hasher != 0 && kind - 3 < 5) {
        void* entry = HashStrFind(ref->lists[kind].hasher, name);

        if (entry == 0) {
            return 0;
        }
        HashStrDel(ref->lists[kind].hasher, name);
        func_00259210(DispListDel(ref->lists[kind].list, entry));
        return 1;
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

INCLUDE_ASM("dirtysock/lobbyapi", func_003E8A70);
#ifdef SKIP_ASM
// The lobby's text for a four-letter tag.
const char* func_003E8A70(LobbyApiRefT* ref, int tag)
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
        return ref->playValid != 0 ? ref->play : 0;
    }
    if (tag == 'down') {
        return ref->down[0] != 0 ? ref->down : 0;
    }
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", func_003E8AF8);
#ifdef SKIP_ASM
typedef struct Func003E8AF8Obj {
    /* 0x000 */ char unk000[0x2CC];
    /* 0x2CC */ int unk2CC;
} Func003E8AF8Obj;

void func_003E8AF8(Func003E8AF8Obj* obj, int tag) {
    if (tag == 'play') {
        obj->unk2CC = 0;
    }
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiRequestCB);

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

INCLUDE_ASM("dirtysock/lobbyapi", func_003E8F08);
#ifdef SKIP_ASM
// The lobby's number for a four-letter tag.
int func_003E8F08(LobbyApiRefT* ref, int tag)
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

INCLUDE_ASM("dirtysock/lobbyapi", func_003E8FB8);
#ifdef SKIP_ASM
typedef struct Func003E8FB8Obj {
    /* 0x0 */ char unk0[8];
    /* 0x8 */ unsigned int unk8;
} Func003E8FB8Obj;

unsigned int func_003E8FB8(Func003E8FB8Obj* obj) {
    unsigned int bits = obj->unk8;
    unsigned int rest = bits & (bits - 1);
    obj->unk8 = rest;
    return bits ^ rest;
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiDebug);

INCLUDE_ASM("dirtysock/lobbyapi", func_003E9160);

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiRoomDefault);

INCLUDE_ASM("dirtysock/lobbyapi", func_003E94F0);
#ifdef SKIP_ASM
// The server ping's reply.
void func_003E94F0(LobbyApiRefT* ref, LobbyApiMsgT* msg)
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
    LobbyApiPing(ref, "@server", ref->serverAddress, 3000, func_003E94F0, 0);
}
#endif

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiUpdate);
