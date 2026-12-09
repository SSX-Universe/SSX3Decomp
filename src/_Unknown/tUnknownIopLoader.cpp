#include "common.h"
#include "bx/ps2main.h"
#include "sifdev.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3E98[] = "%s%s%s";
char D_004A3EA0[] = ";1";
char D_004A3EA8[] = "dev9x:";
#endif

INCLUDE_ASM("_Unknown/tUnknownIopLoader", func_00319690__17tUnknownIopLoaderPcPCc);

INCLUDE_ASM("_Unknown/tUnknownIopLoader", func_00319718__17tUnknownIopLoaderPCciiT1);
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

INCLUDE_ASM("_Unknown/tUnknownIopLoader", func_00319790__17tUnknownIopLoaderi);
#ifdef SKIP_ASM
void tUnknownIopLoader::func_00319790(int moduleId)
{
    int result;

    sceSifStopModule(moduleId, 0, 0, &result);
    sceSifUnloadModule(moduleId);
}
#endif

INCLUDE_ASM("_Unknown/tUnknownIopLoader", func_003197D0__17tUnknownIopLoader);
#ifdef SKIP_ASM
void tUnknownIopLoader::func_003197D0()
{
    D_004A3E94->func_00319718("MSIFRPC.IRX", 1, 0, 0);
}
#endif

INCLUDE_ASM("_Unknown/tUnknownIopLoader", func_00319800);

INCLUDE_ASM("_Unknown/tUnknownIopLoader", func_00319820);

INCLUDE_ASM("_Unknown/tUnknownIopLoader", func_003198A0);

INCLUDE_ASM("_Unknown/tUnknownIopLoader", func_00319910);

INCLUDE_ASM("_Unknown/tUnknownIopLoader", func_00319930__17tUnknownIopLoader);
