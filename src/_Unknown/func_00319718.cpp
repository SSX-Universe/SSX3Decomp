#include "common.h"
#include "bx/ps2main.h"
#include "sifdev.h"

INCLUDE_ASM("_Unknown/func_00319718", func_00319718__17tUnknownIopLoaderPCciiT1);
#ifdef SKIP_ASM
int tUnknownIopLoader::func_00319718(const char* name, int retry, int argLength, const char* args)
{
    char path[256];
    int result;

    func_00319690(path, name);
    do {
        result = sceSifLoadModule(path, argLength, args);
    } while (result < 0 && (retry != 0 || result == -0xCC));
    return result;
}
#endif
