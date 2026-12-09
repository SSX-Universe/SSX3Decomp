#include "common.h"
#include "bx/ps2main.h"

INCLUDE_ASM("_Unknown/func_00319660", func_00319660__17tUnknownIopLoaderPc);
#ifdef SKIP_ASM
#include <stdio.h>

void tUnknownIopLoader::func_00319660(char* path)
{
    sprintf(path, "%sDATA\\MODULES\\", "cdrom0:\\");
}
#endif
