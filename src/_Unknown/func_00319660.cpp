#include "common.h"
#include "bx/ps2main.h"

INCLUDE_ASM("_Unknown/func_00319660", getModuleFolder__10tIopLoaderPc);
#ifdef SKIP_ASM
#include <stdio.h>

void tIopLoader::getModuleFolder(char* path)
{
    sprintf(path, "%sDATA\\MODULES\\", "cdrom0:\\");
}
#endif
