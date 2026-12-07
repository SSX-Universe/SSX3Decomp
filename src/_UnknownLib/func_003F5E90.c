#include "common.h"

INCLUDE_ASM("_UnknownLib/func_003F5E90", func_003F5E90);
#ifdef SKIP_ASM
int sceSifStopModule(int module, int args, const char* argp, int* result);
int sceSifUnloadModule(int module);

// Stops and unloads a module; returns error if either step fails.
int func_003F5E90(int module, int error)
{
    int result = 0;
    int stopResult;
    if (module >= 0) {
        if (sceSifStopModule(module, 0, 0, &stopResult) < 0) {
            result = error;
        }
        if (sceSifUnloadModule(module) < 0) {
            result = error;
        }
    }
    return result;
}
#endif
