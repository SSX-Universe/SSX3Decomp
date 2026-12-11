#include "common.h"
#include "libcdvd.h"
#include "sifdev.h"
#include "sifrpc.h"
#include "bx/ps2main.h"
#include <stdio.h>

INCLUDE_ASM("bx/ioploader", init__10tIopLoader);
#ifdef SKIP_ASM
void tIopLoader::init()
{
    func_00426408(0);
    sceSifInitIopHeap();
    ResetIopAndLoadModules(this);
    sceCdInit(0);
    sceCdMmode(2);
    sceFsReset();
}
#endif

INCLUDE_ASM("bx/ioploader", getModuleFolder__10tIopLoaderPc);
#ifdef SKIP_ASM

void tIopLoader::getModuleFolder(char* path)
{
    sprintf(path, "%sDATA\\MODULES\\", "cdrom0:\\");
}
#endif
