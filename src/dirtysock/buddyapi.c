#include "common.h"

INCLUDE_ASM("dirtysock/buddyapi", _BuddyApiProd);

INCLUDE_ASM("dirtysock/buddyapi", _BuddyApiPrintfCode);

INCLUDE_ASM("dirtysock/buddyapi", _BuddyApiDebug);

INCLUDE_ASM("dirtysock/buddyapi", _BuddyApiTransact);

INCLUDE_ASM("dirtysock/buddyapi", func_003F0150);

INCLUDE_ASM("dirtysock/buddyapi", func_003F0198);

INCLUDE_ASM("dirtysock/buddyapi", func_003F02D0);

INCLUDE_ASM("dirtysock/buddyapi", func_003F0568);

INCLUDE_ASM("dirtysock/buddyapi", func_003F0610);

INCLUDE_ASM("dirtysock/buddyapi", func_003F0658);

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiCreate);

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiDestroy);

INCLUDE_ASM("dirtysock/buddyapi", func_003F0800);
#ifdef SKIP_ASM
typedef struct Func003F0800Obj {
    /* 0x00 */ char unk00[0x8];
    /* 0x08 */ int unk8;
} Func003F0800Obj;

int func_003F0800(const Func003F0800Obj* obj) {
    return obj->unk8;
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", func_003F0808);
#ifdef SKIP_ASM
typedef struct Func003F0808Obj {
    /* 0x000 */ char unk000[0x504];
    /* 0x504 */ int unk504;
    /* 0x508 */ int unk508;
} Func003F0808Obj;

void func_003F0808(Func003F0808Obj* obj, int value504, int value508) {
    obj->unk504 = value504;
    obj->unk508 = value508;
}
#endif

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiConfig);

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiConnect);

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiDisconnect);

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiFlush);

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiRoster);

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

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiDel);

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiFind);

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

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiPresDiff);

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiPresSend);

INCLUDE_ASM("dirtysock/buddyapi", BuddyApiSend);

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
