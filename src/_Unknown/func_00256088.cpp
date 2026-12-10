#include "common.h"

INCLUDE_ASM("_Unknown/func_00256088", launchNetGui__Fv);
#ifdef SKIP_ASM
void loadExec(const char* file, int argc, char** argv); // LoadExecPS2 after shutting the disc down
extern char* kNetGuiArgv[1];

// Leaves the game for the network configuration GUI.
void launchNetGui()
{
    loadExec("cdrom0:\\NETGUI\\NTGUI.ELF;1", 1, kNetGuiArgv);
}
#endif
