#ifndef BX_PS2MAIN_H
#define BX_PS2MAIN_H

#include "bx/appman.h"

// Boot-time system setup (PSP name).
void systemInit();

// The PS2 execution manager; the name is its allocation tag, "PS2ExecutionMan" (PSP: cPSPExecutionMan).
// Size 0x142C0; no members are declared yet.
class cPS2ExecutionMan : public cExecutionMan {
public:
    virtual void init();

    char Unknown000C[0x142B4];
};

#endif /* BX_PS2MAIN_H */
