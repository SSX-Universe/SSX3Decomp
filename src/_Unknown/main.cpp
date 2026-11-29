#include "common.h"
#include "bx/memman.h"
#include "bx/ps2main.h"

INCLUDE_ASM("_Unknown/main", main);

#ifdef SKIP_ASM
int main(int argc, char** argv)
{
    systemInit();
    cPS2ExecutionMan* execMan = new ("PS2ExecutionMan", 0, 0) cPS2ExecutionMan;
    return cAppMan::getAppMan()->run(execMan, argc, argv);
}
#endif
