#include "common.h"
#include "bx/appman.h"

INCLUDE_ASM("_Unknown/func_0031B008", func_0031B008__FPCciPPc);
#ifdef SKIP_ASM
extern "C" int sceCdMmode(int media);
extern "C" int sceCdInit(int mode);
extern "C" void sceSifExitCmd(void);
extern "C" void LoadExecPS2(const char* file, int argc, char** argv);

// Runs another executable from the disc (unnamed): the app manager purges for the load, the drive is reset and
// shut down, the SIF commands stopped, and LoadExecPS2 starts the file.
void func_0031B008(const char* file, int argc, char** argv)
{
    cAppMan::TheAppMan->loadexecpurge();
    sceCdMmode(2);
    sceCdInit(0);
    sceCdInit(5);
    sceSifExitCmd();
    LoadExecPS2(file, argc, argv);
}
#endif
