#include "common.h"
#include "bx/ps2main.h"

INCLUDE_ASM("_Unknown/func_00319610", init__17tUnknownIopLoader);
#ifdef SKIP_ASM
extern "C" void func_00426408(int arg);
extern "C" void sceSifInitIopHeap(void);
extern "C" int sceCdInit(int mode);
extern "C" int sceCdMmode(int media);
extern "C" int sceFsReset(void);
extern "C" void ResetIopAndLoadModules(tUnknownIopLoader* loader);

void tUnknownIopLoader::init()
{
    func_00426408(0);
    sceSifInitIopHeap();
    ResetIopAndLoadModules(this);
    sceCdInit(0);
    sceCdMmode(2);
    sceFsReset();
}
#endif
