#include "common.h"
#include "sound/crowdsys.h"

INCLUDE_ASM("_Unknown/func_002A8B28", func_002A8B28__9cCrowdSysP19tUnknownEchoMonitor);
#ifdef SKIP_ASM
// The monitor instance a crowd echo callback receives; only what this function uses is declared.
struct tUnknownEchoMonitor {
    char Unknown00[0x18];
    float* Unknown18; // the vol control
    int Unknown1C;    // the bank
    char* Unknown20;  // the sequence
    int Unknown24;    // the volume
};

// Monitor callback for a MIDI echo (cMidiSys_EchoCallback in the DevvyDont decomp; name kept func_): plays the
// monitor sequence again at its volume through the crowd system.
int cCrowdSys::func_002A8B28(tUnknownEchoMonitor* obj)
{
    gpCrowdSys->func_002A8450(obj->Unknown1C, obj->Unknown20);
    gpCrowdSys->OPTS_VolControl(obj->Unknown18);
    gpCrowdSys->OPTS_Vol(obj->Unknown24);
    gpCrowdSys->func_002A86B8();
    return 1;
}
#endif
