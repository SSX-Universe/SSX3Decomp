#include "common.h"
#include <stdio.h>
#include <string.h>
#include "fe/festatecharequip.h"
#include "be/be.h"
#include "be/beintoption.h"

// getDollarString's result (see docs/unnamed_symbols.md).
extern char D_004C6310[];
// The "%d" format string, in retail small data (shared, so not a literal here).
extern const char D_004A12C0[];

INCLUDE_RODATA("fe/festatecharequip", D_004607A8);

INCLUDE_RODATA("fe/festatecharequip", D_004607B8);

INCLUDE_ASM("fe/festatecharequip", getDollarString__Fi);
#ifdef SKIP_ASM
// The amount with the currency sign and thousands separator of the chosen language: "$ 1,234", "$ 1.234"
// or "1 234 $". The next call overwrites the string.
const char* getDollarString(int amount)
{
    bool prefix = true;
    char separator = ' ';
    switch (static_cast<cBEOptionInterface*>(cBE::getBE()->getInterface(static_cast<eBE_Interface>(4)))
                ->getOptions().iLanguage) {
    case 0:
        separator = ',';
        break;
    case 1:
        prefix = false;
        break;
    case 2:
        separator = '.';
        break;
    case 3:
        prefix = false;
        break;
    }
    char n = 0;
    if (prefix) {
        D_004C6310[0] = '$';
        D_004C6310[1] = ' ';
        n = 2;
    }
    if (amount < 0) {
        D_004C6310[n++] = '-';
        amount = -amount;
    }
    char value[32];
    sprintf(value, D_004A12C0, amount);
    char length = strlen(value);
    for (char i = 0; i != length; i++) {
        D_004C6310[n++] = value[i];
        char left = length - i - 1;
        if (left != 0 && left % 3 == 0) {
            D_004C6310[n++] = separator;
        }
    }
    if (!prefix) {
        D_004C6310[n++] = ' ';
        D_004C6310[n++] = '$';
    }
    D_004C6310[n] = 0;
    return D_004C6310;
}
#endif

INCLUDE_ASM("fe/festatecharequip", func_00198DA0);

INCLUDE_ASM("fe/festatecharequip", cFEStateCharEquip_cFEStateCharEquip);

INCLUDE_ASM("fe/festatecharequip", func_00199148);

INCLUDE_ASM("fe/festatecharequip", cFEStateCharEquip_onCreateScreen);

INCLUDE_ASM("fe/festatecharequip", func_00199350);

INCLUDE_ASM("fe/festatecharequip", func_001993A0);

INCLUDE_ASM("fe/festatecharequip", func_00199420);

INCLUDE_ASM("fe/festatecharequip", cFEStateCharEquip_onWidgetCreate);

INCLUDE_ASM("fe/festatecharequip", func_00199870);

INCLUDE_ASM("fe/festatecharequip", cFEStateCharEquip_onUpdate);

INCLUDE_ASM("fe/festatecharequip", func_00199A38);

INCLUDE_ASM("fe/festatecharequip", func_00199C28);

INCLUDE_RODATA("fe/festatecharequip", D_004607E8);

INCLUDE_RODATA("fe/festatecharequip", D_004607F8);

INCLUDE_RODATA("fe/festatecharequip", D_00460810);

INCLUDE_RODATA("fe/festatecharequip", D_00460820);

INCLUDE_RODATA("fe/festatecharequip", D_00460830);

INCLUDE_RODATA("fe/festatecharequip", D_00460840);

INCLUDE_RODATA("fe/festatecharequip", D_00460850);

INCLUDE_RODATA("fe/festatecharequip", D_00460860);

INCLUDE_RODATA("fe/festatecharequip", D_00460870);

INCLUDE_RODATA("fe/festatecharequip", D_00460880);

INCLUDE_RODATA("fe/festatecharequip", D_00460890);

INCLUDE_RODATA("fe/festatecharequip", D_004608A0);

INCLUDE_ASM("fe/festatecharequip", func_00199F20);

INCLUDE_ASM("fe/festatecharequip", func_0019A098);

INCLUDE_ASM("fe/festatecharequip", func_0019A1E0);

INCLUDE_ASM("fe/festatecharequip", func_0019A238);

INCLUDE_ASM("fe/festatecharequip", func_0019A308);

INCLUDE_ASM("fe/festatecharequip", func_0019A3D0);

INCLUDE_ASM("fe/festatecharequip", func_0019A498);

INCLUDE_ASM("fe/festatecharequip", func_0019A4E8);

INCLUDE_ASM("fe/festatecharequip", func_0019A638);

INCLUDE_ASM("fe/festatecharequip", func_0019A758);

INCLUDE_ASM("fe/festatecharequip", func_0019A798);

INCLUDE_ASM("fe/festatecharequip", func_0019A9B8);

INCLUDE_ASM("fe/festatecharequip", func_0019AA08);

INCLUDE_ASM("fe/festatecharequip", func_0019AB78);

INCLUDE_ASM("fe/festatecharequip", func_0019ACA0);

INCLUDE_ASM("fe/festatecharequip", func_0019AD18);

INCLUDE_ASM("fe/festatecharequip", func_0019AFD0);

INCLUDE_ASM("fe/festatecharequip", func_0019B098);

INCLUDE_ASM("fe/festatecharequip", func_0019B180);

INCLUDE_ASM("fe/festatecharequip", func_0019B458);

INCLUDE_ASM("fe/festatecharequip", func_0019B518);

INCLUDE_ASM("fe/festatecharequip", func_0019B598);

INCLUDE_ASM("fe/festatecharequip", func_0019B618);

INCLUDE_ASM("fe/festatecharequip", func_0019B7E0);

INCLUDE_ASM("fe/festatecharequip", func_0019BA60);

INCLUDE_ASM("fe/festatecharequip", func_0019BBA0);

INCLUDE_ASM("fe/festatecharequip", cFEStateCharEquip_updateHeading);

INCLUDE_ASM("fe/festatecharequip", func_0019BC90);

INCLUDE_ASM("fe/festatecharequip", func_0019BD48);

INCLUDE_ASM("fe/festatecharequip", func_0019BE80);

INCLUDE_ASM("fe/festatecharequip", func_0019BEE8);

INCLUDE_ASM("fe/festatecharequip", func_0019BFE0__Fv);
#ifdef SKIP_ASM
void func_0019BFE0() {}
#endif

INCLUDE_ASM("fe/festatecharequip", func_0019BFE8);

INCLUDE_ASM("fe/festatecharequip", func_0019C7E8);

INCLUDE_RODATA("fe/festatecharequip", D_004608D8);

INCLUDE_RODATA("fe/festatecharequip", D_004608F0);

INCLUDE_RODATA("fe/festatecharequip", D_00460908);

INCLUDE_RODATA("fe/festatecharequip", D_00460920);

INCLUDE_RODATA("fe/festatecharequip", D_00460940);

INCLUDE_RODATA("fe/festatecharequip", D_00460958);

INCLUDE_RODATA("fe/festatecharequip", D_00460970);

INCLUDE_RODATA("fe/festatecharequip", D_00460988);

INCLUDE_RODATA("fe/festatecharequip", D_004609A0);

INCLUDE_RODATA("fe/festatecharequip", D_004609B0);

