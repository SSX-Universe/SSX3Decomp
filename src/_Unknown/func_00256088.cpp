#include "common.h"

INCLUDE_ASM("_Unknown/func_00256088", func_00256088__Fv);
#ifdef SKIP_ASM
void func_0031B008(const char* file, int argc, char** argv); // LoadExecPS2 after shutting the disc down
extern char* D_004A2EC0[1];

// Leaves the game for the network configuration GUI.
void func_00256088()
{
    func_0031B008("cdrom0:\\NETGUI\\NTGUI.ELF;1", 1, D_004A2EC0);
}
#endif
