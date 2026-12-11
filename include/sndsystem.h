#ifndef SNDSYSTEM_H
#define SNDSYSTEM_H

// Snd::System, the C++ front end of the sound system options (SNDSYSOPTS). Names and parameter names from the
// PSP build's DWARF (SSX On Tour) and the NASCAR 2005 / GoldenEye: Rogue Agent symbols.

namespace Snd {

enum Result {
    RESULT_ERR_INVDATAFORMAT = -11,
    RESULT_ERR_INVPARAM = -10,
    RESULT_ERR_DRIVER = -9,
    RESULT_ERR_UNSUPPORTEDOPT = -8,
    RESULT_ERR_ALREADYINUSE = -7,
    RESULT_ERR_GENERAL = -6,
    RESULT_ERR_INVOPT = -5,
    RESULT_ERR_NOTINIT = -4,
    RESULT_ERR_INVPLAYERTYPE = -3,
    RESULT_ERR_MEMERROR = -2,
    RESULT_ERR_FILEERROR = -1,
    RESULT_OK = 0
};

enum Device {
    DEVICE_MAIN = 0,
    DEVICE_IOP = 1,
    DEVICE_HARDWARE = 2,
    DEVICE_HARDWARE3D = 3,
    DEVICE_MAX = 4
};

enum OutputMode {
    OUTPUTMODE_MONO = 0,
    OUTPUTMODE_STEREO = 1,
    OUTPUTMODE_4POINT0 = 2,
    OUTPUTMODE_5POINT1 = 3,
    OUTPUTMODE_DTS4POINT0 = 4,
    OUTPUTMODE_DTS5POINT1 = 5,
    OUTPUTMODE_DD5POINT1 = 6,
    OUTPUTMODE_PROLOGIC = 7,
    OUTPUTMODE_PROLOGIC2 = 8,
    OUTPUTMODE_MAX = 9
};

class System {
public:
    static Result Init(const int headerversion);
    static bool IsInited();
    static Result Restore();
    static Result SetMaxBanks(int banks);
    static Result GetMaxBanks(int* pbanks);
    static Result SetMaxStreams(int maxstreams);
    static Result SetStealEqualPriorityVoices(bool stealequalpriority);
    static Result SetRandomSeed(unsigned int seed);
    static Result SetUpdateRate(float rate);
    static Result GetUpdateRate(float* prate);
    // The PSP build has bool* here; this build stores a whole word.
    static Result CapOutputMode(OutputMode mode, int* psupported);
    static Result GetOutputModeName(OutputMode mode, const char** pmodename);
    static Result SetOutputMode(OutputMode mode);
    static Result GetOutputMode(OutputMode* pmode);
    static Result CapOutputSampleRate(Device device, int requestedsamplerate, int* pclosestsamplerate);
    static Result SetOutputSampleRate(Device device, int samplerate);
    static Result GetOutputSampleRate(Device device, int* psamplerate);
    static Result CapVoices(Device device, int* pvoices);
    static Result SetVoices(Device device, int voices);
    static Result GetVoices(Device device, int* pvoices);
    static Result SetResampleQuality(Device device, float quality);
    static Result GetResampleQuality(Device device, float* pQuality);
    static Result SetSndLoadsIopModules(bool loadIopModules);
    static Result SetIopModulePath(const char* iopModulePath);
    static Result SetDtsQuality(float quality);
    static Result SetRouteMainFxToIop(bool enable);
    static Result SetRouteHardwareFxToIop(bool enable);
    static Result SetAbortHandler(void (*abortMessage)(const char*));
    static Result SetHeap(Device device, void* pmem, int size);
    static Result GetHeap(Device device, void** ppmem, int* psize);
    static Result SetHeapFastRam(void* pmem, int size);
    static Result SetHeapThreshold(Device device, float threshold);
    static Result GetHeapThreshold(Device device, float* pthreshold);
    // The hook types are not known (the PSP DWARF only says "function pointer").
    static Result SetFunctionProfiler(void (*enter)(), void (*leave)());
};

} // namespace Snd

#endif /* SNDSYSTEM_H */
