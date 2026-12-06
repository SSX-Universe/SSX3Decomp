#include "common.h"

INCLUDE_ASM("dirtysock/lobbyapi", _LobbyApiPrintfCode);

INCLUDE_ASM("dirtysock/lobbyapi", _LobbyApiEnqueueRequestCallback);

INCLUDE_ASM("dirtysock/lobbyapi", _LobbyApiDequeueRequestCallback);

INCLUDE_ASM("dirtysock/lobbyapi", _LobbyApiDequeuePingRequest);

INCLUDE_ASM("dirtysock/lobbyapi", _LobbyApiClearQueue);

INCLUDE_ASM("dirtysock/lobbyapi", _LobbyApiPopul);

INCLUDE_ASM("dirtysock/lobbyapi", func_003E7BA0);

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

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiCreate);

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiDisconnect);

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiDestroy);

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

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiListCallback);

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiListFree);

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiListAdd);

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiListDel);

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiListFindByName);

INCLUDE_ASM("dirtysock/lobbyapi", func_003E8A70);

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

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiPing);

INCLUDE_ASM("dirtysock/lobbyapi", func_003E8F08);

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

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiRoomEntry);

INCLUDE_ASM("dirtysock/lobbyapi", LobbyApiUpdate);
