#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003B13D8", func_003B13D8);
#ifdef SKIP_ASM
void func_003B1498(void);
int func_003B13A8(void);
void func_003B14F0(void);
void func_003B16E0(void);
void func_003B17A8(void);

int func_003B13D8(void)
{
    for (;;) {
        func_003B1498();
        switch (func_003B13A8()) {
        case 0x1B3:
            func_003B14F0();
            break;
        case 0x1B8:
            func_003B16E0();
            break;
        case 0x100:
            func_003B17A8();
            return 1;
        case 0x1B7:
            return 0;
        }
    }
}
#endif
