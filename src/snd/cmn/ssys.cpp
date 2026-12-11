#include "common.h"
#include "sndsysopts.h"
#include "sndsystem.h"
#include "snd.h"

// The library's version string (SNDSYSI_init sets its first byte).
signed char sndlibauthor[64] = "SNDAUTHOR:  Rgerhards, Thursday 10:51AM Aug 21, 2003, V8.03.03";
void* sndheap = 0;
Snd::OutputMode sndoutputmode = Snd::OUTPUTMODE_PROLOGIC2;

INCLUDE_ASM("snd/cmn/ssys", SetMaxBanks__Q23Snd6Systemi);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.set.maxbanks.
Snd::Result Snd::System::SetMaxBanks(int banks)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    sso.set.maxbanks = banks;
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", GetMaxBanks__Q23Snd6SystemPi);
#ifdef SKIP_ASM
Snd::Result Snd::System::GetMaxBanks(int* pbanks)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    *pbanks = sso.set.maxbanks;
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", SetMaxStreams__Q23Snd6Systemi);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.set.maxstreams.
Snd::Result Snd::System::SetMaxStreams(int maxstreams)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    sso.set.maxstreams = maxstreams;
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", SetStealEqualPriorityVoices__Q23Snd6Systemb);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.set.stealequalpriorityvoices.
Snd::Result Snd::System::SetStealEqualPriorityVoices(bool stealequalpriority)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    sso.set.stealequalpriorityvoices = stealequalpriority;
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", SetRandomSeed__Q23Snd6SystemUi);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.set.randomseed.
Snd::Result Snd::System::SetRandomSeed(unsigned int seed)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    sso.set.randomseed = seed;
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", SetUpdateRate__Q23Snd6Systemf);
#ifdef SKIP_ASM
// A rate in Hz is stored as a period in milliseconds; a negative value is kept as it is.
Snd::Result Snd::System::SetUpdateRate(float rate)
{
    SNDSYSOPTS sso;
    if (rate >= 0.0f) {
        rate = 1000.0f / rate;
    }
    SNDSYS_getopts(&sso);
    sso.set.updateperiod = rate;
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", GetUpdateRate__Q23Snd6SystemPf);
#ifdef SKIP_ASM
Snd::Result Snd::System::GetUpdateRate(float* prate)
{
    SNDSYSOPTS sso;
    float period;
    SNDSYS_getopts(&sso);
    period = sso.set.updateperiod;
    *prate = period;
    if (period >= 0.0f) {
        *prate = 1000.0f / period;
    }
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", CapOutputMode__Q23Snd6SystemQ23Snd10OutputModePi);
#ifdef SKIP_ASM
Snd::Result Snd::System::CapOutputMode(OutputMode mode, int* psupported)
{
    SNDSYSOPTS sso;
    *psupported = 0;
    SNDSYS_getopts(&sso);
    switch (mode) {
    case OUTPUTMODE_STEREO:
        if ((unsigned char)sso.cap[5] >= 2) {
            *psupported = 1;
        }
        break;
    case OUTPUTMODE_MONO:
    case OUTPUTMODE_DTS4POINT0:
    case OUTPUTMODE_DTS5POINT1:
    case OUTPUTMODE_PROLOGIC2:
        *psupported = 1;
        break;
    }
    return RESULT_OK;
}
#endif

INCLUDE_RODATA("snd/cmn/ssys", D_004958C8);

INCLUDE_RODATA("snd/cmn/ssys", D_004958D0);

INCLUDE_RODATA("snd/cmn/ssys", D_004958D8);

INCLUDE_RODATA("snd/cmn/ssys", D_004958E0);

INCLUDE_RODATA("snd/cmn/ssys", D_004958E8);

INCLUDE_RODATA("snd/cmn/ssys", D_004958F0);

INCLUDE_RODATA("snd/cmn/ssys", D_004958F8);

INCLUDE_RODATA("snd/cmn/ssys", D_00495910);

INCLUDE_RODATA("snd/cmn/ssys", D_00495920);

INCLUDE_ASM("snd/cmn/ssys", GetOutputModeName__Q23Snd6SystemQ23Snd10OutputModePPCc);
#ifdef SKIP_ASM
extern char D_004958C8[];
extern char D_004958D0[];
extern char D_004958D8[];
extern char D_004958E0[];
extern char D_004958E8[];
extern char D_004958F0[];
extern char D_004958F8[];
extern char D_00495910[];
extern char D_00495920[];

Snd::Result Snd::System::GetOutputModeName(OutputMode mode, const char** pmodename)
{
    switch (mode) {
    case OUTPUTMODE_MONO:
        *pmodename = D_004958C8;
        break;
    case OUTPUTMODE_STEREO:
        *pmodename = D_004958D0;
        break;
    case OUTPUTMODE_4POINT0:
        *pmodename = D_004958D8;
        break;
    case OUTPUTMODE_5POINT1:
        *pmodename = D_004958E0;
        break;
    case OUTPUTMODE_DTS4POINT0:
        *pmodename = D_004958E8;
        break;
    case OUTPUTMODE_DTS5POINT1:
        *pmodename = D_004958F0;
        break;
    case OUTPUTMODE_DD5POINT1:
        *pmodename = D_004958F8;
        break;
    case OUTPUTMODE_PROLOGIC:
        *pmodename = D_00495910;
        break;
    case OUTPUTMODE_PROLOGIC2:
        *pmodename = D_00495920;
        break;
    default:
        return RESULT_ERR_INVOPT;
    }
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", SetOutputMode__Q23Snd6SystemQ23Snd10OutputMode);
#ifdef SKIP_ASM
extern Snd::OutputMode sndoutputmode;

Snd::Result Snd::System::SetOutputMode(OutputMode mode)
{
    int modesupported;
    CapOutputMode(mode, &modesupported);
    if (modesupported == 0) {
        return RESULT_ERR_INVOPT;
    }
    sndoutputmode = mode;
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", GetOutputMode__Q23Snd6SystemPQ23Snd10OutputMode);
#ifdef SKIP_ASM
extern Snd::OutputMode sndoutputmode;

Snd::Result Snd::System::GetOutputMode(OutputMode* pmode)
{
    *pmode = sndoutputmode;
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", CapOutputSampleRate__Q23Snd6SystemQ23Snd6DeviceiPi);
#ifdef SKIP_ASM
// The output rate that serves a wanted rate on the main CPU or the IOP.
Snd::Result Snd::System::CapOutputSampleRate(Device device, int requestedsamplerate, int* pclosestsamplerate)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    switch (device) {
    case DEVICE_MAIN:
        if (requestedsamplerate <= 24000) {
            *pclosestsamplerate = 24000;
        } else if (requestedsamplerate <= 36000) {
            *pclosestsamplerate = 36000;
        } else {
            *pclosestsamplerate = 48000;
        }
        break;
    case DEVICE_IOP:
        if (requestedsamplerate <= 24000) {
            *pclosestsamplerate = 24000;
        } else if (requestedsamplerate <= 36000) {
            *pclosestsamplerate = 36000;
        } else {
            *pclosestsamplerate = 48000;
        }
        break;
    default:
        return RESULT_ERR_INVOPT;
    }
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", SetOutputSampleRate__Q23Snd6SystemQ23Snd6Devicei);
#ifdef SKIP_ASM
Snd::Result Snd::System::SetOutputSampleRate(Device device, int samplerate)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    if (samplerate > 0xFFFF) {
        samplerate = 0xFFFF;
    }
    sso.set.outputrate = (unsigned char)samplerate;
    switch (device) {
    case DEVICE_MAIN:
        sso.set.outputrate = samplerate;
        break;
    case DEVICE_IOP:
        sso.set.outputrateiopcpu = samplerate;
        break;
    default:
        return RESULT_ERR_INVOPT;
    }
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", GetOutputSampleRate__Q23Snd6SystemQ23Snd6DevicePi);
#ifdef SKIP_ASM
Snd::Result Snd::System::GetOutputSampleRate(Device device, int* psamplerate)
{
    SNDSYSOPTS sso;
    *psamplerate = 0;
    SNDSYS_getopts(&sso);
    switch (device) {
    case DEVICE_MAIN:
        *psamplerate = sso.set.outputrate;
        break;
    case DEVICE_IOP:
        *psamplerate = sso.set.outputrateiopcpu;
        break;
    default:
        return RESULT_ERR_INVOPT;
    }
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", CapVoices__Q23Snd6SystemQ23Snd6DevicePi);
#ifdef SKIP_ASM
// The most voices each device can have (the capability bytes at 6, 7 and 8).
Snd::Result Snd::System::CapVoices(Device device, int* pvoices)
{
    SNDSYSOPTS sso;
    *pvoices = 0;
    SNDSYS_getopts(&sso);
    switch (device) {
    case DEVICE_MAIN:
        *pvoices = (unsigned char)sso.cap[6];
        break;
    case DEVICE_IOP:
        *pvoices = (unsigned char)sso.cap[7];
        break;
    case DEVICE_HARDWARE:
        *pvoices = (unsigned char)sso.cap[8];
        break;
    default:
        return RESULT_ERR_INVOPT;
    }
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", SetVoices__Q23Snd6SystemQ23Snd6Devicei);
#ifdef SKIP_ASM
Snd::Result Snd::System::SetVoices(Device device, int voices)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    switch (device) {
    case DEVICE_MAIN:
        sso.set.voicesmaincpu = voices;
        break;
    case DEVICE_IOP:
        sso.set.voicesiopcpu = voices;
        break;
    case DEVICE_HARDWARE:
        sso.set.voicesspu = voices;
        break;
    default:
        return RESULT_ERR_INVOPT;
    }
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", GetVoices__Q23Snd6SystemQ23Snd6DevicePi);
#ifdef SKIP_ASM
Snd::Result Snd::System::GetVoices(Device device, int* pvoices)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    switch (device) {
    case DEVICE_MAIN:
        *pvoices = sso.set.voicesmaincpu;
        break;
    case DEVICE_IOP:
        *pvoices = sso.set.voicesiopcpu;
        break;
    case DEVICE_HARDWARE:
        *pvoices = sso.set.voicesspu;
        break;
    default:
        return RESULT_ERR_INVOPT;
    }
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", SetResampleQuality__Q23Snd6SystemQ23Snd6Devicef);
#ifdef SKIP_ASM
// The quality is given from 0 to 1 and stored as a percentage.
Snd::Result Snd::System::SetResampleQuality(Device device, float quality)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    switch (device) {
    case DEVICE_MAIN:
        sso.set.resamplequality = quality * 100.0f;
        break;
    case DEVICE_IOP:
        sso.set.iopcpuresamplequality = quality * 100.0f;
        break;
    default:
        return RESULT_ERR_INVOPT;
    }
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", GetResampleQuality__Q23Snd6SystemQ23Snd6DevicePf);
#ifdef SKIP_ASM
// Gives the resample quality of the main CPU or the IOP as a fraction.
Snd::Result Snd::System::GetResampleQuality(Device device, float* pQuality)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    switch (device) {
    case DEVICE_MAIN:
        *pQuality = sso.set.resamplequality * 0.01f;
        break;
    case DEVICE_IOP:
        *pQuality = sso.set.iopcpuresamplequality * 0.01f;
        break;
    default:
        return RESULT_ERR_INVOPT;
    }
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", func_003C5AA0__Fv);
#ifdef SKIP_ASM
int func_003C5AA0(void)
{
    return -0x5;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", func_003C5AA8__Fv);
#ifdef SKIP_ASM
int func_003C5AA8(void)
{
    return -0x5;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", func_003C5AB0__Fv);
#ifdef SKIP_ASM
int func_003C5AB0(void)
{
    return -0x5;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", func_003C5AB8__Fv);
#ifdef SKIP_ASM
int func_003C5AB8(void)
{
    return -0x5;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", SetSndLoadsIopModules__Q23Snd6Systemb);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.set.loadiopmodules.
Snd::Result Snd::System::SetSndLoadsIopModules(bool loadIopModules)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    sso.set.loadiopmodules = loadIopModules;
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", SetIopModulePath__Q23Snd6SystemPCc);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.set.iopmodulepath.
Snd::Result Snd::System::SetIopModulePath(const char* iopModulePath)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    sso.set.iopmodulepath = (char*)iopModulePath;
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", SetDtsQuality__Q23Snd6Systemf);
#ifdef SKIP_ASM
// Sets the DTS quality (a fraction, 0 to 1, stored as a percentage) in the sound options.
Snd::Result Snd::System::SetDtsQuality(float quality)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    sso.set.dtsquality = (int)(quality * 100.0f);
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", SetRouteMainFxToIop__Q23Snd6Systemb);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.set.routemaincpufxtoiopcpu.
Snd::Result Snd::System::SetRouteMainFxToIop(bool enable)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    sso.set.routemaincpufxtoiopcpu = enable;
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", SetRouteHardwareFxToIop__Q23Snd6Systemb);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.set.routespufxtoiopcpu.
Snd::Result Snd::System::SetRouteHardwareFxToIop(bool enable)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    sso.set.routespufxtoiopcpu = enable;
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", func_003C5BF0__Fv);
#ifdef SKIP_ASM
int func_003C5BF0(void)
{
    return -0x5;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", SetAbortHandler__Q23Snd6SystemPFPCc_v);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.vec.abortmsg.
Snd::Result Snd::System::SetAbortHandler(void (*abortMessage)(const char*))
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    sso.vec.abortmsg = (void (*)(char*))abortMessage;
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", Init__Q23Snd6Systemi);
#ifdef SKIP_ASM
extern Snd::OutputMode sndoutputmode;
extern void* sndheap;
extern int sndheapsize;
int SNDSYSI_init(void* heap, int heapSize, int headerVersion);

// Starts the sound system with the selected output mode, in the heap set up earlier. Builds the render-mode list
// (0x24 and 0x28 always, 0x120 with IOP-CPU voices, and 0x44, 0x140, 0x48 for Dolby Pro Logic II), picks the output
// channels and S/PDIF mode from the output mode, then applies the options and starts the sound system.
Snd::Result Snd::System::Init(const int headerversion)
{
    SNDSYSOPTS sso;
    int mainRate;
    int ia;
    SNDSYS_getopts(&sso);
    sso.set.numrendermodes = 0;
    if (sndoutputmode == OUTPUTMODE_PROLOGIC2) {
        sso.set.rendermode[0] = 68;
        sso.set.numrendermodes = 1;
    }
    sso.set.rendermode[sso.set.numrendermodes] = 36;
    sso.set.numrendermodes += 1;
    if (sso.set.voicesiopcpu != 0) {
        if (sndoutputmode == OUTPUTMODE_PROLOGIC2) {
            sso.set.rendermode[sso.set.numrendermodes] = 320;
            sso.set.numrendermodes += 1;
        }
        sso.set.rendermode[sso.set.numrendermodes] = 288;
        sso.set.numrendermodes += 1;
    }
    if (sndoutputmode == OUTPUTMODE_PROLOGIC2) {
        sso.set.rendermode[sso.set.numrendermodes] = 72;
        sso.set.numrendermodes += 1;
    }
    sso.set.rendermode[sso.set.numrendermodes] = 40;
    sso.set.outputspdifmode = 1;
    sso.set.outputlfe = 0;
    sso.set.numrendermodes += 1;
    switch (sndoutputmode) {
    case OUTPUTMODE_MONO:
        sso.set.outputchannels = 1;
        break;
    case OUTPUTMODE_DTS4POINT0:
        sso.set.outputchannels = 4;
        sso.set.outputspdifmode = 2;
        break;
    case OUTPUTMODE_DTS5POINT1:
        sso.set.outputchannels = 5;
        sso.set.outputspdifmode = 2;
        break;
    case OUTPUTMODE_STEREO:
    case OUTPUTMODE_PROLOGIC2:
        sso.set.outputchannels = 2;
        break;
    }
    ia = sso.set.outputrate;
    mainRate = ia & 0xFFFF;
    if (mainRate != sso.set.outputrateiopcpu && (mainRate != 36000 || sso.set.outputrateiopcpu != 24000)) {
        sso.set.outputrateiopcpu = ia;
    }
    SNDSYS_setopts(&sso);
    SNDSYSI_init(sndheap, sndheapsize, headerversion);
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", IsInited__Q23Snd6System);
#ifdef SKIP_ASM
extern signed char D_0050AA5C[];

bool Snd::System::IsInited()
{
    return D_0050AA5C[0] == 1;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", Restore__Q23Snd6System);
#ifdef SKIP_ASM
extern void* sndheap;

Snd::Result Snd::System::Restore()
{
    SNDSYS_restore();
    sndheap = 0;
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", SetHeap__Q23Snd6SystemQ23Snd6DevicePvi);
#ifdef SKIP_ASM
extern void* sndheap;
extern int sndheapsize;

Snd::Result Snd::System::SetHeap(Device device, void* pmem, int size)
{
    if (device == DEVICE_MAIN) {
        sndheap = pmem;
        sndheapsize = size;
        return RESULT_OK;
    }
    return RESULT_ERR_INVOPT;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", GetHeap__Q23Snd6SystemQ23Snd6DevicePPvPi);
#ifdef SKIP_ASM
extern void* sndheap;
extern int sndheapsize;

Snd::Result Snd::System::GetHeap(Device device, void** ppmem, int* psize)
{
    *ppmem = 0;
    *psize = 0;
    if (device == DEVICE_MAIN) {
        if (!IsInited()) {
            return RESULT_ERR_NOTINIT;
        }
        *ppmem = sndheap;
        *psize = sndheapsize;
    } else {
        return RESULT_ERR_INVOPT;
    }
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", SetHeapFastRam__Q23Snd6SystemPvi);
#ifdef SKIP_ASM
Snd::Result Snd::System::SetHeapFastRam(void* pmem, int size)
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    sso.set.fastramaddr = pmem;
    sso.set.fastramsize = size;
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", SetHeapThreshold__Q23Snd6SystemQ23Snd6Devicef);
#ifdef SKIP_ASM
// The threshold is given from 0 to 1 and stored as a percentage; only the main heap has one.
Snd::Result Snd::System::SetHeapThreshold(Device device, float threshold)
{
    SNDSYSOPTS sso;
    Result result;
    if (device) {
        result = RESULT_ERR_INVOPT;
    } else {
        SNDSYS_getopts(&sso);
        sso.set.sndheapthreshold = threshold * 100.0f;
        SNDSYS_setopts(&sso);
        result = RESULT_OK;
    }
    return result;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", GetHeapThreshold__Q23Snd6SystemQ23Snd6DevicePf);
#ifdef SKIP_ASM
// Gives the stored percentage as a fraction; only the main heap has one.
Snd::Result Snd::System::GetHeapThreshold(Device device, float* pthreshold)
{
    SNDSYSOPTS sso;
    Result result;
    *pthreshold = 0.0f;
    if (device != DEVICE_MAIN) {
        result = RESULT_ERR_INVOPT;
    } else {
        SNDSYS_getopts(&sso);
        result = RESULT_OK;
        *pthreshold = sso.set.sndheapthreshold * 0.01f;
    }
    return result;
}
#endif

INCLUDE_ASM("snd/cmn/ssys", SetFunctionProfiler__Q23Snd6SystemPFv_vT1);
#ifdef SKIP_ASM
// Sets SNDSYSOPTS.vec.profileenter and profileleave.
Snd::Result Snd::System::SetFunctionProfiler(void (*enter)(), void (*leave)())
{
    SNDSYSOPTS sso;
    SNDSYS_getopts(&sso);
    sso.vec.profileenter = (void*)enter;
    sso.vec.profileleave = (void*)leave;
    SNDSYS_setopts(&sso);
    return RESULT_OK;
}
#endif
