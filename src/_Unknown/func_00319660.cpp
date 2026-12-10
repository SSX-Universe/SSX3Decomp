#include "common.h"
#include "bx/ps2main.h"

INCLUDE_ASM("_Unknown/func_00319660", getModuleFolder__17tUnknownIopLoaderPc);
#ifdef SKIP_ASM
#include <stdio.h>

void tUnknownIopLoader::getModuleFolder(char* path)
{
    sprintf(path, "%sDATA\\MODULES\\", "cdrom0:\\");
}
#endif
