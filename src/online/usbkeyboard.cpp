#include "common.h"
#include "online/usbkeyboard.h"
#include "realmem.h"
#include "usbkb.h"
#include "bx/memman.h"

// The keyboard library's state buffer.
extern char D_005371D0[];

INCLUDE_ASM("online/usbkeyboard", func_00266788__Fv);
#ifdef SKIP_ASM
void func_00266788()
{
    D_004A33F0 = new ("cUsbKeyboard", 0x20000000, 0) cUsbKeyboard;
}
#endif

INCLUDE_ASM("online/usbkeyboard", func_002667C0__Fv);
#ifdef SKIP_ASM
void func_002667C0()
{
    if (D_004A33F0) {
        delete D_004A33F0;
        D_004A33F0 = 0;
    }
}
#endif

INCLUDE_ASM("online/usbkeyboard", __12cUsbKeyboard);
#ifdef SKIP_ASM
cUsbKeyboard::cUsbKeyboard()
{
    mbInitialised = 0;
    if (func_003F61D0(0, 0, D_005371D0, func_002668A8, 0) >= 0) {
        mbInitialised = 1;
    }
    MEM_fill(this, 0, 0x460);
}
#endif

INCLUDE_ASM("online/usbkeyboard", _$_12cUsbKeyboard);
#ifdef SKIP_ASM
cUsbKeyboard::~cUsbKeyboard()
{
    if (mbInitialised) {
        func_003F62F8();
        mbInitialised = 0;
    }
}
#endif

INCLUDE_ASM("online/usbkeyboard", func_002668A8__Fii);
#ifdef SKIP_ASM
void func_002668A8(int keyboard, int unknown)
{
    func_003F6358(keyboard, unknown);
    func_0040C7C0(keyboard, 0);
    func_0040D430(keyboard, 0);
}
#endif

INCLUDE_RODATA("online/usbkeyboard", D_00481090);

