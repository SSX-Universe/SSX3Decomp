#include "common.h"
#include "main/inputsync.h"
#include "input/input.h"
#include "input/inputpad.h"
#include "bx/memman.h"
#include "realmem.h"
#include "network/gamecomm.h"

INCLUDE_ASM("main/inputsync", __10cInputSyncii);
#ifdef SKIP_ASM
cInputSync::cInputSync(int bufferTicks, int numSamples)
{
    latency = bufferTicks;
    numsamples = numSamples;
    tick = 0;
    numsyncedpads = 0;
    sendlimit = bufferTicks * numSamples;
    // round the latency to whole samples of a second
    latency = 60 / numSamples * numSamples;
}
#endif

INCLUDE_ASM("main/inputsync", _$_10cInputSync);
#ifdef SKIP_ASM
cInputSync::~cInputSync()
{
    for (int i = 0; i < numsyncedpads; i++) {
        SyncedPad& pad = syncedpads[i];
        delete[] pad.samples;
        delete pad.destinationpad;
        delete pad.input;
    }
}
#endif

INCLUDE_ASM("main/inputsync", createlocalinput__10cInputSyncP6cInput);
#ifdef SKIP_ASM
cInput* cInputSync::createlocalinput(cInput* input)
{
    SyncedPad& pad = syncedpads[numsyncedpads++];
    pad.samples = new ("InputSamples", 0, 0) PadSample[latency];
    MEM_fill(pad.samples, 0, latency * sizeof(PadSample));
    for (int i = 0; i < latency; i++) {
        pad.samples[i].NumButtons = 24;
    }
    pad.readpos = 0;
    pad.writepos = sendlimit;
    pad.sourcepad = input->Pad;
    pad.destinationpad = new ("SyncedPad", 0, 0) cInputPad;
    pad.input = new ("SyncedInput", 0, 0) cInput(pad.destinationpad, input->Map);
    return pad.input;
}
#endif

INCLUDE_ASM("main/inputsync", createremoteinput__10cInputSyncP9cInputMap);

INCLUDE_RODATA("main/inputsync", D_0047C078);

INCLUDE_RODATA("main/inputsync", D_0047C088);

INCLUDE_RODATA("main/inputsync", D_0047C098);

INCLUDE_ASM("main/inputsync", preupdate__10cInputSync);

INCLUDE_ASM("main/inputsync", postupdate__10cInputSync);
#ifdef SKIP_ASM
void cInputSync::postupdate() {}
#endif

INCLUDE_ASM("main/inputsync", aiinputready__C10cInputSync);
#ifdef SKIP_ASM
bool cInputSync::aiinputready() const
{
    cGameComm* comm = cGameComm::instance;
    if (comm->mState < 14)
        return false;
    bool unpausing = comm->mUnPauseFlag != 0 || comm->mUnPauseTimer > 0;
    if (unpausing)
        return false;
    // every synced pad needs a sample waiting
    for (int i = 0; i < numsyncedpads; i++) {
        const SyncedPad& pad = syncedpads[i];
        if (pad.readpos == pad.writepos)
            return false;
    }
    return true;
}
#endif

INCLUDE_ASM("main/inputsync", aiupdate__10cInputSync);

INCLUDE_ASM("main/inputsync", func_00237A98);

INCLUDE_ASM("main/inputsync", func_00237B28);

INCLUDE_ASM("main/inputsync", func_00237BE8);

