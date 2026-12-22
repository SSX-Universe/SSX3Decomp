#include "common.h"
#include "stdio.h"
#include "string.h"
#include "dirtysock/displist.h"
#include "dirtysock/protoaries.h"
#include "dirtysock/tags.h"

// A host name lookup (see protoname).
typedef struct BuddyHostT {
    /* 0x0 */ int done;
    /* 0x4 */ unsigned int addr;
    /* 0x8 */ int (*Done)(struct BuddyHostT* host);
    /* 0xC */ void (*Free)(struct BuddyHostT* host);
} BuddyHostT;

// A message handed to the callbacks (buddyapi.h's BuddyApiMsgT).
typedef struct BuddyMsgT {
    /* 0x0 */ int type;
    /* 0x4 */ int kind;
    /* 0x8 */ int code;
    /* 0xC */ const void* data;
} BuddyMsgT;

typedef struct BuddyApiRefT BuddyApiRefT;
typedef void (*BuddyCallbackT)(BuddyApiRefT* ref, BuddyMsgT* msg, void* userData);

// A request waiting for the server's reply. Size 0x14.
typedef struct BuddySlotT {
    /* 0x00 */ int tag;
    /* 0x04 */ int id;
    /* 0x08 */ int expires;
    /* 0x0C */ void* userData;
    /* 0x10 */ BuddyCallbackT callback;
} BuddySlotT;

// A product's name in one language; the table ends with product 0. Size 0xC.
typedef struct BuddyProdT {
    /* 0x0 */ int product;
    /* 0x4 */ short language;
    /* 0x8 */ const char* text;
} BuddyProdT;

// A player on the roster. Size 0xB8.
typedef struct BuddyRosterT {
    /* 0x00 */ char name[0x20];
    /* 0x20 */ char group[0x20];
    /* 0x40 */ char title[0x14];
    /* 0x54 */ char status[0x50];
    /* 0xA4 */ char language[3];
    /* 0xA7 */ char show;
    /* 0xA8 */ int flags;
    /* 0xAC */ int requestId;
    /* 0xB0 */ int unkB0[2];
} BuddyRosterT;

// The buddy API's state. Only what decompiled code uses is declared.
struct BuddyApiRefT {
    /* 0x000 */ BuddyHostT* host;
    /* 0x004 */ ProtoAriesRefT* aries;
    /* 0x008 */ int state;
    /* 0x00C */ int connExpires;
    /* 0x010 */ int port;
    /* 0x014 */ int lastId;
    /* 0x018 */ int unk018;
    /* 0x01C */ int productCode;
    /* 0x020 */ char unk020[0x20];
    /* 0x040 */ char presSame[0x100];
    /* 0x140 */ char presDiff[0x100];
    /* 0x240 */ char presBase[0x80];
    /* 0x2C0 */ int presDirty;
    /* 0x2C4 */ int presState;
    /* 0x2C8 */ char product[0x40];
    /* 0x308 */ int languageCount;
    /* 0x30C */ short languages[4];
    /* 0x314 */ char resource[0x40];
    /* 0x354 */ char date[0x40];
    /* 0x394 */ char connRecord[0x100];
    /* 0x494 */ char listResource[0x10];
    /* 0x4A4 */ void* hasher;
    /* 0x4A8 */ DispListT* roster;
    /* 0x4AC */ void* recvData;
    /* 0x4B0 */ BuddyCallbackT recvCallback;
    /* 0x4B4 */ void* rosterData;
    /* 0x4B8 */ BuddyCallbackT rosterCallback;
    /* 0x4BC */ int unk4BC;
    /* 0x4C0 */ void* connData;
    /* 0x4C4 */ BuddyCallbackT connCallback;
    /* 0x4C8 */ BuddySlotT slots[3];
    /* 0x504 */ void* printData;
    /* 0x508 */ void (*print)(void* userData, const char* text);
};

// dirtysock/lobbyhasher (not decompiled)
void* HasherCreate(int size, int max);
void* HasherFlush(void* hasher);
void* HashStrFind(void* hasher, const char* name);
void HasherDestroy(void* hasher);
void HashStrAdd(void* hasher, const char* name, void* value);
void* HashStrDel(void* hasher, const char* name);

void* LobbyAlloc(int size); // DirtySock's alloc
void LobbyFree(void* ptr); // DirtySock's free
// The tag of each request slot.
int _BuddyApi_SlotTags[3] = { 'addu', 'delu', 'send' };
// The SHOW text of each presence state.
#ifdef SKIP_ASM
const char* _BuddyApi_strShow[6] = { "DISC", "CHAT", "AWAY", "XA", "DND", "PASS" };
#else
// The asm build has the strings in the unnamed small data block after dirtysock/lobbycheat's; literals here would put
// them in small data a second time.
extern char D_004A4AC8[];
extern char D_004A4AC0[];
extern char D_004A4AB8[];
extern char D_004A4AB0[];
extern char D_004A4AA8[];
extern char D_004A4AA0[];
const char* _BuddyApi_strShow[6] = { D_004A4AC8, D_004A4AC0, D_004A4AB8, D_004A4AB0, D_004A4AA8, D_004A4AA0 };
#endif
// The product names: none, only the end marker.
BuddyProdT _BuddyApi_aProducts[1] = { { 0, 0, 0 } }; // descriptive name

void _BuddyApiDebug(BuddyApiRefT* ref, const char* prefix, BuddyMsgT* msg);
void _BuddyApiPrintfCode(BuddyApiRefT* ref, const char* format, ...);
void _BuddyApiPresSend(BuddyApiRefT* ref);
BuddyHostT* ProtoNameAsync(const char* name, int timeout); // dirtysock/protoname
void _BuddyApiSetCallback(BuddyApiRefT* ref, int slot, BuddyCallbackT callback, void* userData, int timeout);
void _BuddyApiStatus(BuddyApiRefT* ref, int state);
void BuddyApiFlush(BuddyApiRefT* ref);
int BuddyApiDisconnect(BuddyApiRefT* ref);

INCLUDE_ASM("dirtysock/buddyapi", _BuddyApiProd);
#ifdef SKIP_ASM
int _BuddyApiProd(BuddyApiRefT* ref, int product, const short* languages, int count, char* buffer, int size)
{
    int i;
    int j;

    for (i = 0; _BuddyApi_aProducts[i].product != 0; i++) {
        if (_BuddyApi_aProducts[i].product == product) {
            for (j = 0; j < count; j++) {
                if (languages[j] == _BuddyApi_aProducts[i].language) {
                    TagFieldDupl(buffer, size, _BuddyApi_aProducts[i].text);
                    return _BuddyApi_aProducts[i].language;
                }
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", _BuddyApiPrintfCode);
#ifdef SKIP_ASM
void _BuddyApiPrintfCode(BuddyApiRefT* ref, const char* format, ...)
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

INCLUDE_ASM("dirtysock/buddyapi", _BuddyApiDebug);
#ifdef SKIP_ASM
void _BuddyApiDebug(BuddyApiRefT* ref, const char* prefix, BuddyMsgT* msg)
{
    int kind = msg->kind;
    int code = msg->code != 0 ? msg->code : '----';
    const char* data = msg->data;
    int length;
    int binary;

    if (kind == -1) {
        kind = '****';
        if (code == -1) {
            code = 'conn';
        } else if (code == 0xFEFEFEFE) {
            code = 'disc';
        } else {
            code = '----';
        }
    }
    _BuddyApiPrintfCode(ref, "%s%c%c%c%c/%c%c%c%c\n", prefix, kind >> 24, kind >> 16, kind >> 8, kind, code >> 24,
                        code >> 16, code >> 8, code);
    length = 0;
    binary = 0;
    for (; data[length] != 0 && data[length] < 0x7F; length++) {
        if (data[length] < ' ' && (data[length] != '\t' && data[length] != '\n') && data[length] != '\r') {
            binary = 1;
            break;
        }
    }
    if (length == 0) {
        _BuddyApiPrintfCode(ref, " [null data]\n");
    } else if (binary == 1) {
        _BuddyApiPrintfCode(ref, " [binary data]\n");
    } else if (length > 0x200) {
        _BuddyApiPrintfCode(ref, " [long data]\n");
    } else {
        _BuddyApiPrintfCode(ref, "%s\n", data);
    }
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", _BuddyApiTransact);
#ifdef SKIP_ASM
void _BuddyApiTransact(BuddyApiRefT* ref, int kind, const char* data)
{
    BuddyMsgT msg;

    ProtoAriesSend(ref->aries, kind, 0, data, -1);
    if (ref->print != 0) {
        msg.kind = kind;
        msg.code = 0;
        msg.type = 0;
        msg.data = data;
        _BuddyApiDebug(ref, "send: ", &msg);
    }
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", _BuddyApiTruncUsername);
#ifdef SKIP_ASM
// Cuts a player's address down to the name before the '@' or '/'.
void _BuddyApiTruncUsername(char* name)
{
    char* end;

    end = strchr(name, '@');
    if (end != 0) {
        *end = 0;
    }
    end = strchr(name, '/');
    if (end != 0) {
        *end = 0;
    }
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", _BuddyApiRecv);
#ifdef SKIP_ASM
// Splits a received message's USER address into USER, DOMN and RSRC and hands it on as 'chat'.
void _BuddyApiRecv(BuddyApiRefT* ref, BuddyMsgT* msg)
{
    char record[0x800];
    char user[0x100];
    char* part;
    char* split;

    TagFieldDupl(record, sizeof(record), msg->data);
    TagFieldGetString(TagFieldFind(record, "USER"), user, sizeof(user), "");
    part = user;
    TagFieldDelete(record, "USER");
    split = strchr(part, '@');
    if (split != 0) {
        *split = 0;
    }
    TagFieldSetString(record, sizeof(record), "USER", part);
    if (split != 0) {
        part = split + 1;
        split = strchr(part, '/');
        if (split != 0) {
            *split = 0;
        }
        TagFieldSetString(record, sizeof(record), "DOMN", part);
        if (split != 0) {
            TagFieldSetString(record, sizeof(record), "RSRC", split + 1);
        }
    }
    msg->data = record;
    msg->type = 'chat';
    ref->recvCallback(ref, msg, ref->recvData);
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", _BuddyApiPresRecv);
#ifdef SKIP_ASM
void _BuddyApiPresRecv(BuddyApiRefT* ref, BuddyMsgT* msg, BuddyRosterT* player)
{
    char key[3];
    char text[0x100];
    short language;
    int i;
    int code;
    const char* field;

    player->show = 0;
    player->language[0] = 0;
    player->status[0] = 0;
    player->title[0] = 0;

    TagFieldGetString(TagFieldFind(msg->data, "SHOW"), text, sizeof(text), "");
    for (i = 0; i < 6; i++) {
        if (strcmp(_BuddyApi_strShow[i], text) == 0) {
            player->show = i;
            break;
        }
    }

    field = TagFieldFind(msg->data, "PROD");
    if (field != 0) {
        player->flags |= 0x2000;
    }
    TagFieldGetString(field, player->status, sizeof(player->status), "");

    if (player->status[0] != 0) {
        _BuddyApiProd(ref, ref->productCode, ref->languages, 1, player->title, sizeof(player->title));
        player->language[0] = (unsigned short)ref->languages[0] >> 8;
        code = ref->languages[0];
        player->language[1] = code;
        player->language[2] = 0;
    } else {
        int product;

        TagFieldGetString(TagFieldFind(msg->data, "STAT"), text, sizeof(text), "");
        product = TagFieldGetToken(TagFieldFind(text, "P"), 0);
        for (i = 0; i < ref->languageCount; i++) {
            short letters = ref->languages[i];

            key[0] = letters >> 8;
            key[1] = letters;
            key[2] = 0;
            field = TagFieldFind(text, key);
            if (field != 0) {
                TagFieldGetString(field, player->status, sizeof(player->status), "");
                player->language[0] = key[0];
                player->language[1] = key[1];
                player->language[2] = 0;
                language = (key[0] << 8) | key[1];
                _BuddyApiProd(ref, product, &language, 1, player->title, sizeof(player->title));
                break;
            }
        }
        if (player->language[0] == 0) {
            int result = _BuddyApiProd(ref, product, ref->languages, ref->languageCount, player->title,
                                       sizeof(player->title));
            short value = result;

            player->language[2] = 0;
            language = result;
            player->language[0] = value >> 8;
            player->language[1] = value;
        }
    }
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", _BuddyApiPresSend);
#ifdef SKIP_ASM
// Sends the presence set up by the BuddyApiPres functions.
void _BuddyApiPresSend(BuddyApiRefT* ref)
{
    char record[0x200];

    if (ref->productCode != 0) {
        TagFieldSetToken(ref->presDiff, sizeof(ref->presDiff), "P", ref->productCode);
    }
    TagFieldDupl(record, sizeof(record), ref->presBase);
    if (ref->presDiff[0] != 0) {
        TagFieldSetString(record, sizeof(record), "STAT", ref->presDiff);
    }
    if (ref->presSame[0] != 0) {
        TagFieldSetString(record, sizeof(record), "PROD", ref->presSame);
    }
    _BuddyApiTransact(ref, 'PSET', record);
    ref->presDirty = 0;
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", _BuddyApiStatus);
#ifdef SKIP_ASM
// Changes the connection state and tells the connect callback.
void _BuddyApiStatus(BuddyApiRefT* ref, int state)
{
    ref->state = state;
    if (ref->connCallback != 0) {
        BuddyMsgT msg;

        msg.type = 'conn';
        msg.kind = state;
        msg.code = 0;
        msg.data = 0;
        ref->connCallback(ref, &msg, ref->connData);
    }
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", _BuddyApiSetCallback);
#ifdef SKIP_ASM
// Fills a request slot and gives the request the next id.
void _BuddyApiSetCallback(BuddyApiRefT* ref, int slot, BuddyCallbackT callback, void* userData, int timeout)
{
    int expires = 0;

    if (timeout > 0) {
        expires = ProtoAriesTick(ref->aries) + timeout * 1000;
    }
    ref->slots[slot].tag = _BuddyApi_SlotTags[slot];
    ref->slots[slot].id = ++ref->lastId;
    ref->slots[slot].userData = userData;
    ref->slots[slot].callback = callback;
    ref->slots[slot].expires = expires;
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiCreate);
#ifdef SKIP_ASM
BuddyApiRefT* BuddyApiCreate(const char* resource, const char* date)
{
    BuddyApiRefT* ref = LobbyAlloc(sizeof(BuddyApiRefT));

    if (ref != 0) {
        memset(ref, 0, sizeof(BuddyApiRefT));
        TagFieldDupl(ref->resource, sizeof(ref->resource), resource);
        TagFieldDupl(ref->date, sizeof(ref->date), date);
        ref->aries = ProtoAriesCreate(0x8000);
        ref->lastId = 100;
    }
    return ref;
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiDestroy);
#ifdef SKIP_ASM
void BuddyApiDestroy(BuddyApiRefT* ref)
{
    if (ref->host != 0) {
        ref->host->Free(ref->host);
        ref->host = 0;
    }
    BuddyApiDisconnect(ref);
    BuddyApiFlush(ref);
    ProtoAriesDestroy(ref->aries);
    LobbyFree(ref);
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiStatus);
#ifdef SKIP_ASM
typedef struct Func003F0800Obj {
    /* 0x00 */ char unk00[0x8];
    /* 0x08 */ int unk8;
} Func003F0800Obj;

int BuddyApiStatus(const Func003F0800Obj* obj) {
    return obj->unk8;
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiDebug);
#ifdef SKIP_ASM
typedef struct Func003F0808Obj {
    /* 0x000 */ char unk000[0x504];
    /* 0x504 */ int unk504;
    /* 0x508 */ int unk508;
} Func003F0808Obj;

void BuddyApiDebug(Func003F0808Obj* obj, int value504, int value508) {
    obj->unk504 = value504;
    obj->unk508 = value508;
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiConfig);
#ifdef SKIP_ASM
int BuddyApiConfig(BuddyApiRefT* ref, const char* resource, int productCode, const char* language, int unknown)
{
    int i;

    TagFieldDupl(ref->product, sizeof(ref->product), resource);
    ref->productCode = productCode;
    i = 0;
    do {
        if (language[0] < 'a' || language[1] < 'a') {
            break;
        }
        ref->languages[i] = 0;
        ref->languages[i] = language[0] << 8;
        ref->languages[i] |= language[1];
        language += 2;
        i++;
    } while (i < 4);
    ref->unk018 = unknown;
    ref->languageCount = i;
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiConnect);
#ifdef SKIP_ASM
int BuddyApiConnect(BuddyApiRefT* ref, const char* server, int port, int timeout, const char* auth, const char* resource,
                    BuddyCallbackT callback, void* userData)
{
    char* split;

    BuddyApiDisconnect(ref);
    ref->connData = userData;
    ref->connCallback = callback;
    ref->port = port;
    ref->connRecord[0] = 0;
    TagFieldSetString(ref->connRecord, sizeof(ref->connRecord), "PROD", ref->resource);
    TagFieldSetString(ref->connRecord, sizeof(ref->connRecord), "VERS", ref->date);
    TagFieldSetString(ref->connRecord, sizeof(ref->connRecord), "PRES", ref->product);

    if (strchr(auth, ':') == 0) {
        TagFieldSetString(ref->connRecord, sizeof(ref->connRecord), "USER", resource);
        TagFieldSetString(ref->connRecord, sizeof(ref->connRecord), "LKEY", auth);
    } else {
        char user[0x100];
        char buffer[0x100];

        strncpy(buffer, auth, sizeof(buffer) - 1);
        buffer[sizeof(buffer) - 1] = 0;
        split = strchr(buffer, ':');
        if (split != 0) {
            *split = 0;
            TagFieldDupl(user, sizeof(user), buffer);
            split++;
            if (strlen(user) + strlen(resource) < sizeof(user)) {
                strcat(user, resource);
            }
            TagFieldSetString(ref->connRecord, sizeof(ref->connRecord), "USER", user);
            if (*split == '$') {
                TagFieldSetString(ref->connRecord, sizeof(ref->connRecord), "LKEY", split + 1);
            } else {
                TagFieldSetString(ref->connRecord, sizeof(ref->connRecord), "PASS", split);
            }
        }
    }

    TagFieldDupl(ref->listResource, sizeof(ref->listResource), resource);
    if (ref->listResource[0] == '/') {
        strcpy(ref->listResource, ref->listResource + 1);
    }
    split = strchr(ref->listResource, '/');
    if (split != 0) {
        *split = 0;
    }

    ref->host = ProtoNameAsync(server, timeout * 1000);
    _BuddyApiStatus(ref, 1);
    ref->connExpires = ProtoAriesTick(ref->aries) + timeout * 1000;
    ref->presState = -1;
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiDisconnect);
#ifdef SKIP_ASM
int BuddyApiDisconnect(BuddyApiRefT* ref)
{
    if (ref->host != 0) {
        ref->host->Free(ref->host);
        ref->host = 0;
    }
    _BuddyApiTransact(ref, 'DISC', "");
    ProtoAriesUnlisten(ref->aries);
    if (ref->state == 5) {
        _BuddyApiStatus(ref, 6);
    }
    _BuddyApiStatus(ref, 0);
    ref->connCallback = 0;
    BuddyApiFlush(ref);
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiFlush);
#ifdef SKIP_ASM
void BuddyApiFlush(BuddyApiRefT* ref)
{
    if (ref->roster != 0) {
        void* entry;

        while ((entry = HasherFlush(ref->hasher)) != 0) {
            LobbyFree(DispListDel(ref->roster, entry));
        }
        if (ref->rosterCallback != 0) {
            BuddyMsgT msg;

            msg.type = 'rost';
            msg.kind = 0;
            msg.code = 0;
            msg.data = ref->roster;
            ref->rosterCallback(ref, &msg, ref->rosterData);
        }
        HasherDestroy(ref->hasher);
        ref->hasher = 0;
        DispListDestroy(ref->roster);
        ref->roster = 0;
        ref->rosterData = 0;
        ref->rosterCallback = 0;
    }
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiRoster);
#ifdef SKIP_ASM
DispListT* BuddyApiRoster(BuddyApiRefT* ref, BuddyCallbackT callback, void* userData)
{
    if (ref->roster == 0) {
        char record[0x100];

        ref->rosterCallback = callback;
        ref->rosterData = userData;
        ref->hasher = HasherCreate(1000, 2000);
        ref->roster = DispListCreate(100, 100, 0);

        record[0] = 0;
        TagFieldSetString(record, sizeof(record), "LRSC", ref->listResource);
        TagFieldSetString(record, sizeof(record), "LIST", "B");
        TagFieldSetString(record, sizeof(record), "PRES", "Y");
        TagFieldSetNumber(record, sizeof(record), "ID", 1);
        _BuddyApiTransact(ref, 'RGET', record);

        record[0] = 0;
        TagFieldSetString(record, sizeof(record), "LRSC", ref->listResource);
        TagFieldSetString(record, sizeof(record), "LIST", "I");
        TagFieldSetString(record, sizeof(record), "PRES", "Y");
        TagFieldSetNumber(record, sizeof(record), "ID", 2);
        _BuddyApiTransact(ref, 'RGET', record);

        DispListDirty(ref->roster, 1);
    }
    return ref->roster;
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiRosterList);
#ifdef SKIP_ASM
typedef struct Func003F0E30Obj {
    /* 0x00 */ char unk00[0x4A8];
    /* 0x4A8 */ int unk4A8;
} Func003F0E30Obj;

int BuddyApiRosterList(const Func003F0E30Obj* obj) {
    return obj->unk4A8;
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiAdd);
#ifdef SKIP_ASM
int BuddyApiAdd(BuddyApiRefT* ref, const BuddyRosterT* buddy, BuddyCallbackT callback, void* userData, int timeout)
{
    void* entry;
    BuddyRosterT* player;
    char record[0x100];

    if (buddy == 0 || buddy->flags == 0 || buddy->name[0] == 0) {
        return -3;
    }
    if (strchr(buddy->name, '/') != 0) {
        return -3;
    }
    if (strchr(buddy->name, '@') != 0) {
        return -3;
    }
    if (ref->unk018 == 0) {
        if (strchr(buddy->name, '.') != 0) {
            return -3;
        }
    }
    _BuddyApiSetCallback(ref, 0, callback, userData, timeout);
    if (ref->roster == 0) {
        return 0;
    }

    entry = HashStrFind(ref->hasher, buddy->name);
    if (entry == 0) {
        player = LobbyAlloc(sizeof(BuddyRosterT));
        *player = *buddy;
        HashStrAdd(ref->hasher, player->name, DispListAdd(ref->roster, player));
    } else {
        player = DispListGet(ref->roster, entry);
        player->flags |= buddy->flags;
    }
    player->requestId = 0;

    if (buddy->flags & 4) {
        record[0] = 0;
        TagFieldSetString(record, sizeof(record), "LRSC", ref->listResource);
        TagFieldSetNumber(record, sizeof(record), "ID", ref->slots[0].id);
        TagFieldSetString(record, sizeof(record), "LIST", "B");
        TagFieldSetString(record, sizeof(record), "PRES", "Y");
        TagFieldSetString(record, sizeof(record), "USER", buddy->name);
        TagFieldSetString(record, sizeof(record), "GROUP", buddy->group);
        _BuddyApiTransact(ref, 'RADD', record);
        player->flags |= 0x10000;
        player->requestId = ref->lastId;
    }
    if (buddy->flags & 0x200) {
        record[0] = 0;
        TagFieldSetString(record, sizeof(record), "LRSC", ref->listResource);
        TagFieldSetNumber(record, sizeof(record), "ID", ref->slots[0].id);
        TagFieldSetString(record, sizeof(record), "LIST", "I");
        TagFieldSetString(record, sizeof(record), "USER", buddy->name);
        _BuddyApiTransact(ref, 'RADD', record);
        player->flags |= 0x10000;
        player->requestId = ref->lastId;
    }
    if (buddy->flags & 0x800000) {
        record[0] = 0;
        TagFieldSetString(record, sizeof(record), "USER", buddy->name);
        _BuddyApiTransact(ref, 'PADD', record);
    }
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiDel);
#ifdef SKIP_ASM
int BuddyApiDel(BuddyApiRefT* ref, const BuddyRosterT* buddy, BuddyCallbackT callback, void* userData, int timeout)
{
    int result = -2;

    if (buddy != 0 && ref->roster != 0) {
        void* entry;
        BuddyRosterT* player;
        int removed;
        char record[0x100];

        if (strchr(buddy->name, '/') != 0) {
            return -3;
        }
        if (strchr(buddy->name, '@') != 0) {
            return -3;
        }
        if (ref->unk018 == 0 && strchr(buddy->name, '.') != 0) {
            return -3;
        }
        _BuddyApiSetCallback(ref, 1, callback, userData, timeout);
        entry = HashStrFind(ref->hasher, buddy->name);
        if (entry != 0) {
            player = DispListGet(ref->roster, entry);
            removed = player->flags & buddy->flags;
            player->flags ^= removed;

            if (removed & 4) {
                record[0] = 0;
                TagFieldSetNumber(record, sizeof(record), "ID", ref->slots[1].id);
                TagFieldSetString(record, sizeof(record), "LRSC", ref->listResource);
                TagFieldSetString(record, sizeof(record), "LIST", "B");
                TagFieldSetString(record, sizeof(record), "PRES", "Y");
                TagFieldSetString(record, sizeof(record), "USER", buddy->name);
                TagFieldSetString(record, sizeof(record), "GROUP", buddy->group);
                _BuddyApiTransact(ref, 'RDEL', record);
            }
            if (removed & 0x200) {
                record[0] = 0;
                TagFieldSetNumber(record, sizeof(record), "ID", ref->slots[1].id);
                TagFieldSetString(record, sizeof(record), "LRSC", ref->listResource);
                TagFieldSetString(record, sizeof(record), "LIST", "I");
                TagFieldSetString(record, sizeof(record), "USER", buddy->name);
                _BuddyApiTransact(ref, 'RDEL', record);
            }
            if (removed & 0x800000) {
                record[0] = 0;
                TagFieldSetString(record, sizeof(record), "LRSC", ref->listResource);
                TagFieldSetString(record, sizeof(record), "USER", buddy->name);
                _BuddyApiTransact(ref, 'PDEL', record);
            }
            if ((player->flags & 0x100204) == 0) {
                HashStrDel(ref->hasher, buddy->name);
                LobbyFree(DispListDel(ref->roster, entry));
            }
            result = 0;
        }
    }
    return result;
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiFind);
#ifdef SKIP_ASM
void* BuddyApiFind(BuddyApiRefT* ref, const char* name)
{
    void* record = 0;

    if (ref->hasher != 0 && name != 0) {
        void* entry = HashStrFind(ref->hasher, name);

        if (entry != 0) {
            record = DispListGet(ref->roster, entry);
        }
    }
    return record;
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiPresInit);
#ifdef SKIP_ASM
typedef struct Func003F1538Obj {
    /* 0x000 */ char unk000[0x40];
    /* 0x040 */ char unk040[0x100];
    /* 0x140 */ char unk140[1];
} Func003F1538Obj;

void BuddyApiPresInit(Func003F1538Obj* obj) {
    obj->unk040[0] = 0;
    obj->unk140[0] = 0;
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiPresSame);
#ifdef SKIP_ASM
void BuddyApiPresSame(BuddyApiRefT* ref, const char* fields)
{
    if (ref->product[0] != 0) {
        TagFieldDupl(ref->presSame, sizeof(ref->presSame), fields);
    }
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiPresDiff);
#ifdef SKIP_ASM
void BuddyApiPresDiff(BuddyApiRefT* ref, const char* text, const char* language)
{
    if (language[0] != 0 && language[1] != 0 && language[2] == 0 && text[0] != 0) {
        TagFieldSetString(ref->presDiff, sizeof(ref->presDiff), language, text);
    }
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiPresSend);
#ifdef SKIP_ASM
int BuddyApiPresSend(BuddyApiRefT* ref, const char* resource, int state, int delay)
{
    unsigned int now = ProtoAriesTick(ref->aries);
    const char* show;

    if (state >= 1 && state <= 5) {
        show = _BuddyApi_strShow[state];
    } else {
        show = _BuddyApi_strShow[0];
    }
    ref->presBase[0] = 0;
    TagFieldSetString(ref->presBase, sizeof(ref->presBase), "RSRC", resource);
    TagFieldSetString(ref->presBase, sizeof(ref->presBase), "SHOW", show);
    if (ref->presDirty == 0) {
        ref->presDirty = now + delay;
    }
    if (ref->presState != state) {
        ref->presState = state;
        ref->presDirty = now;
    }
    if (now >= ref->presDirty) {
        _BuddyApiPresSend(ref);
    }
    return 0;
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiSend);
#ifdef SKIP_ASM
int BuddyApiSend(BuddyApiRefT* ref, const char* message, BuddyCallbackT callback, void* userData, int timeout)
{
    if (TagFieldGetString(TagFieldFind(message, "BODY"), 0, 0, "") < 0x40 &&
        TagFieldGetString(TagFieldFind(message, "SUBJ"), 0, 0, "") <= 0) {
        _BuddyApiSetCallback(ref, 2, callback, userData, timeout);
        _BuddyApiTransact(ref, 'SEND', message);
        return 0;
    }
    return -3;
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiRecv);
#ifdef SKIP_ASM
typedef struct Func003F17C8Obj {
    /* 0x000 */ char unk000[0x4AC];
    /* 0x4AC */ int unk4AC;
    /* 0x4B0 */ int unk4B0;
} Func003F17C8Obj;

void BuddyApiRecv(Func003F17C8Obj* obj, int value4B0, int value4AC) {
    obj->unk4B0 = value4B0;
    obj->unk4AC = value4AC;
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiUpdate);
#ifdef SKIP_ASM
void BuddyApiUpdate(BuddyApiRefT* ref)
{
    unsigned int now = ProtoAriesTick(ref->aries);
    char name[0x20];
    BuddyMsgT msg;
    char* data;
    int i;
    int id;
    void* entry;
    BuddyRosterT* player;

    ProtoAriesUpdate(ref->aries);
    memset(&msg, 0, sizeof(msg));

    if (ref->connCallback != 0 && ref->host != 0) {
        i = ref->host->Done(ref->host);
        if (i != 0) {
            if (i > 0) {
                ProtoAriesListen(ref->aries, ref->host->addr, ref->port);
                _BuddyApiPrintfCode(ref, "connecting to %08x:%d\n", ref->host->addr, ref->port);
                _BuddyApiTransact(ref, 'AUTH', ref->connRecord);
            }
            if (i < 0) {
                _BuddyApiStatus(ref, 2);
                ref->connCallback = 0;
            }
            ref->host->Free(ref->host);
            ref->host = 0;
        }
    }

    if (ref->connExpires != 0 && ref->connExpires < now) {
        _BuddyApiStatus(ref, 3);
        ref->connCallback = 0;
    }

    if (ref->state == 5) {
        if (ref->presDirty != 0 && now >= ref->presDirty) {
            _BuddyApiPresSend(ref);
        }
    }

    if (ref->state == 5) {
        for (i = 0; i < 3; i++) {
            if (ref->slots[i].callback != 0 && ref->slots[i].expires != 0 && ref->slots[i].expires < now) {
                ProtoAriesUnlisten(ref->aries);
                _BuddyApiStatus(ref, 6);
                break;
            }
        }
    }

    if (ref->state == 6 || ref->state == 3) {
        for (i = 0; i < 3; i++) {
            if (ref->slots[i].callback != 0) {
                msg.type = ref->slots[i].tag;
                msg.code = -4;
                ref->slots[i].callback(ref, &msg, ref->slots[i].userData);
                ref->slots[i].callback = 0;
            }
        }
    }

    while (ProtoAriesPeek(ref->aries, &msg.kind, &msg.code, &data) >= 0) {
        int rosterEnd = 0;

        msg.data = data;
        if (ref->print != 0) {
            _BuddyApiDebug(ref, "recv: ", &msg);
        }
        if (msg.kind == -1 && msg.code == -1) {
            _BuddyApiStatus(ref, 5);
        }
        if (msg.kind == -1 && msg.code == 0xFEFEFEFE) {
            _BuddyApiStatus(ref, 6);
        }
        if (msg.kind == 'PING') {
            ProtoAriesSend(ref->aries, 'PING', msg.code, msg.data, -1);
        }
        if (msg.kind == 'AUTH') {
            msg.type = 'auth';
            ref->connCallback(ref, &msg, ref->connData);
            ref->connExpires = 0;
            if (msg.code != 0) {
                BuddyApiDisconnect(ref);
            }
        }
        if (msg.kind == 'RECV') {
            if (ref->recvCallback != 0) {
                _BuddyApiRecv(ref, &msg);
            }
        }
        if (msg.kind == 'SEND') {
            if (ref->slots[2].callback != 0) {
                msg.type = 'send';
                ref->slots[2].callback(ref, &msg, ref->slots[2].userData);
                ref->slots[2].callback = 0;
            }
        }
        if (msg.kind == 'ADMN') {
            if (ref->recvCallback != 0) {
                msg.type = 'admn';
                ref->recvCallback(ref, &msg, ref->recvData);
            }
        }
        if (msg.kind == 'RGET') {
            if (TagFieldGetNumber(TagFieldFind(msg.data, "ID"), 0) == 2) {
                ref->unk4BC = TagFieldGetNumber(TagFieldFind(msg.data, "SIZE"), 0);
                rosterEnd = ref->unk4BC == 0;
            }
        }
        if (msg.kind == 'ROST') {
            if (ref->roster != 0) {
                int list = 4;

                id = TagFieldGetNumber(TagFieldFind(msg.data, "ID"), 0);
                if (id != 1) {
                    list = 0;
                }
                if (id == 2) {
                    list = 0x200;
                }
                if (list == 0x200) {
                    ref->unk4BC--;
                    if (ref->unk4BC == 0) {
                        rosterEnd = 1;
                    }
                }
                TagFieldGetString(TagFieldFind(msg.data, "USER"), name, sizeof(name), "");
                _BuddyApiTruncUsername(name);
                if (ref->unk018 != 0 || strchr(name, '.') == 0) {
                    entry = HashStrFind(ref->hasher, name);
                    if (entry == 0) {
                        if (strlen(name) < sizeof(name)) {
                            player = LobbyAlloc(sizeof(BuddyRosterT));
                            memset(player, 0, sizeof(BuddyRosterT));
                            strcpy(player->name, name);
                            entry = DispListAdd(ref->roster, player);
                            HashStrAdd(ref->hasher, player->name, entry);
                        }
                    }
                    if (entry != 0) {
                        player = DispListGet(ref->roster, entry);
                        if (player != 0) {
                            TagFieldGetString(TagFieldFind(msg.data, "GROUP"), player->group, sizeof(player->group), "");
                            if (list != 0) {
                                player->flags = (player->flags | list) & ~0x100000;
                            }
                        }
                    }
                }
            }
        }
        if (msg.kind == 'PGET') {
            if (ref->roster != 0) {
                TagFieldGetString(TagFieldFind(msg.data, "USER"), name, sizeof(name), "");
                _BuddyApiTruncUsername(name);
                entry = HashStrFind(ref->hasher, name);
                if (entry != 0) {
                    BuddyRosterT old;

                    player = DispListGet(ref->roster, entry);
                    old = *player;
                    _BuddyApiPresRecv(ref, &msg, player);
                    if (memcmp(&old, player, sizeof(BuddyRosterT)) != 0) {
                        DispListDirty(ref->roster, 1);
                        _BuddyApiPrintfCode(ref, "PRES: buddy=%s, show=%d, prod=%s, pres=%s, lang=%s\n", player->name,
                                            player->show, player->title, player->status, player->language);
                    }
                }
            }
        }
        if (msg.kind == 'RADD') {
            if (ref->roster != 0) {
                msg.type = 'addu';
                id = TagFieldGetNumber(TagFieldFind(msg.data, "ID"), 0);
                for (i = 0; (player = DispListIndex(ref->roster, i)) != 0; i++) {
                    if ((player->flags & 0x10000) && player->requestId == id) {
                        if (msg.code != 0) {
                            if (ref->slots[0].callback != 0) {
                                msg.code = -2;
                                msg.data = (const void*)player;
                                ref->slots[0].callback(ref, &msg, ref->slots[0].userData);
                            }
                            DispListDel(ref->roster, HashStrDel(ref->hasher, player->name));
                            LobbyFree(player);
                        } else {
                            TagFieldGetString(TagFieldFind(msg.data, "FUSR"), name, sizeof(name), "");
                            _BuddyApiTruncUsername(name);
                            if (name[0] != 0 && strlen(name) < sizeof(name)) {
                                entry = HashStrDel(ref->hasher, player->name);
                                TagFieldDupl(player->name, sizeof(player->name), name);
                                HashStrAdd(ref->hasher, player->name, entry);
                            }
                            if (ref->slots[0].callback != 0) {
                                msg.code = 0;
                                msg.data = (const void*)player;
                                ref->slots[0].callback(ref, &msg, ref->slots[0].userData);
                            }
                            player->requestId = 0;
                            player->flags ^= 0x10000;
                        }
                        break;
                    }
                }
                DispListDirty(ref->roster, 1);
            }
        }
        if (msg.kind == 'RDEL') {
            if (ref->slots[1].callback != 0) {
                if (TagFieldGetNumber(TagFieldFind(msg.data, "ID"), 0) == ref->slots[1].id) {
                    msg.type = 'delu';
                    ref->slots[1].callback(ref, &msg, ref->slots[1].userData);
                    ref->slots[1].callback = 0;
                }
            }
        }
        if (rosterEnd != 0) {
            if (ref->rosterCallback != 0) {
                msg.type = 'endr';
                msg.kind = 0;
                msg.code = 0;
                msg.data = 0;
                ref->rosterCallback(ref, &msg, ref->rosterData);
            }
        }
        ProtoAriesRecv(ref->aries, 0, 0, 0, 0);
    }

    if (ref->rosterCallback != 0) {
        if (DispListOrder(ref->roster) > 0) {
            msg.type = 'rost';
            msg.kind = 0;
            msg.code = 0;
            msg.data = ref->roster;
            ref->rosterCallback(ref, &msg, ref->rosterData);
        }
    }
}
#endif
