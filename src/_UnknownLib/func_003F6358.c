#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F6358", UsbKbdConfigure);
#ifdef SKIP_ASM
int func_0040C550(int port, int mode);
int func_0040C628(int port, int mode);
int func_0040C728(int port, int arg1, int arg2);
int func_0040C770(int port, int arg1);
int func_0040C810(int mode, int* result);
int func_0040D4A0(int port);

void UsbKbdConfigure(int port, int enable)
{
    int result;
    if (enable) {
        result = func_0040C550(port, 1);
        if (result == 0) {
            func_0040C810(0, &result);
        }
        result = func_0040C628(port, 1);
        if (result == 0) {
            func_0040C810(0, &result);
        }
        func_0040D4A0(port);
        func_0040C728(port, 30, 2);
        func_0040C770(port, 0);
    }
}
#endif
