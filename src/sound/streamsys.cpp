#include "common.h"
#include "sound/streamsys.h"
#include "filesys.h"
#include "realmem.h"
#include "string.h"

INCLUDE_ASM("sound/streamsys", __15cStreamInstanceP12cSndPlayOptsii);
#ifdef SKIP_ASM
// A stream that allocates its own buffer: the library's overhead plus size bytes.
cStreamInstance::cStreamInstance(cSndPlayOpts* opts, int memflags, int size)
{
    mFileHeader = 0;
    mHandle = -1;
    Unknown78 = 0;
    Unknown7C = memflags;
    Unknown80 = 0;
    mVolumeScale = opts->OPTS_GetVolControl();
    mBaseVol = opts->OPTS_GetVol();
    if (mVolumeScale) {
        opts->OPTS_ScaleVol(*mVolumeScale);
    }
    int bytes = SNDSTRM_overhead(8, 300) + size;
    mBuffer = new ("Stream", memflags, 0) char[bytes];
    mExternalBuffer = false;
    mHandle = func_003B7818(opts->OPTS_Current(), 8, 300, mBuffer, bytes);
}
#endif

INCLUDE_ASM("sound/streamsys", __15cStreamInstanceP12cSndPlayOptsPciii);
#ifdef SKIP_ASM
// A stream in a buffer the caller owns.
cStreamInstance::cStreamInstance(cSndPlayOpts* opts, char* buffer, int size, int requests, int priority)
{
    mVolumeScale = opts->OPTS_GetVolControl();
    mBaseVol = opts->OPTS_GetVol();
    if (mVolumeScale) {
        opts->OPTS_ScaleVol(*mVolumeScale);
    }
    mBuffer = buffer;
    mExternalBuffer = true;
    mHandle = func_003B7818(opts->OPTS_Current(), requests, priority, buffer, size);
}
#endif

INCLUDE_ASM("sound/streamsys", __15cStreamInstancei);
#ifdef SKIP_ASM
cStreamInstance::cStreamInstance(int handle)
{
    mHandle = handle;
    mBuffer = 0;
    mFileHeader = 0;
    Unknown78 = 0;
}
#endif

INCLUDE_ASM("sound/streamsys", _$_15cStreamInstance);
#ifdef SKIP_ASM
cStreamInstance::~cStreamInstance()
{
    if (mBuffer) {
        func_003B7838(mHandle);
        if (!mExternalBuffer) {
            delete[] mBuffer;
        }
    }
    if (mFileHeader) {
        MEM_free(mFileHeader);
    }
}
#endif

INCLUDE_ASM("sound/streamsys", func_002A9E78__15cStreamInstancePCc);
#ifdef SKIP_ASM
// Opens a sound file's header, if the file exists.
void cStreamInstance::func_002A9E78(const char* path)
{
    if (BXFILE_exists(path)) {
        strcpy(mFileName, path);
        mFileHeader = func_003E1EC8(mFileName, Unknown7C);
    }
}
#endif

INCLUDE_ASM("sound/streamsys", Set3DPosition__15cStreamInstanceii);
#ifdef SKIP_ASM
void cStreamInstance::Set3DPosition(int azimuth, int elevation)
{
    SNDSYS_entercritical();
    SNDSTRM_setazimuth(mHandle, azimuth, elevation);
    SNDSYS_leavecritical();
}
#endif

INCLUDE_ASM("sound/streamsys", SetBaseVolume__15cStreamInstancei);
#ifdef SKIP_ASM
void cStreamInstance::SetBaseVolume(int Vol)
{
    mBaseVol = Vol;
}
#endif

INCLUDE_ASM("sound/streamsys", SetPitch__15cStreamInstancei);
#ifdef SKIP_ASM
void cStreamInstance::SetPitch(int pitch)
{
    SNDSYS_entercritical();
    SNDSTRM_pitchmult(mHandle, pitch);
    SNDSYS_leavecritical();
}
#endif

INCLUDE_ASM("sound/streamsys", func_002A9F80__15cStreamInstance);
#ifdef SKIP_ASM
void cStreamInstance::func_002A9F80()
{
    if (func_0028B240() * 2 < Unknown80) {
        Purge();
        Unknown80 = 0;
    } else if (mVolumeScale) {
        int volume = static_cast<int>(mBaseVol * *mVolumeScale);
        if (volume > 127) {
            volume = 127;
        }
        if (volume < 0) {
            volume = 0;
        }
        SNDSYS_entercritical();
        func_003B7E70(mHandle, volume);
        SNDSYS_leavecritical();
    }
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AA020__15cStreamInstanceP20tUnknownStreamStatus);
#ifdef SKIP_ASM
int cStreamInstance::func_002AA020(tUnknownStreamStatus* status)
{
    SNDSYS_entercritical();
    int result = func_003B7B48(mHandle, status);
    SNDSYS_leavecritical();
    return result;
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AA068__15cStreamInstanceP16SNDREQUESTSTATUSP20tUnknownStreamStatus);
#ifdef SKIP_ASM
// The state of the request that is playing now.
int cStreamInstance::func_002AA068(SNDREQUESTSTATUS* request, tUnknownStreamStatus* status)
{
    tUnknownStreamStatus localStatus;
    if (!status) {
        status = &localStatus;
    }
    func_002AA020(status);
    SNDSYS_entercritical();
    int result = SNDSTRM_requeststatus(status->CurrentRequest, request);
    SNDSYS_leavecritical();
    return result;
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AA0C0__15cStreamInstance);
#ifdef SKIP_ASM
float cStreamInstance::func_002AA0C0()
{
    SNDREQUESTSTATUS request;
    func_002AA068(&request, 0);
    if (request.state == 2) {
        return request.currenttime;
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AA108__15cStreamInstance);
#ifdef SKIP_ASM
float cStreamInstance::func_002AA108()
{
    SNDREQUESTSTATUS request;
    func_002AA068(&request, 0);
    if (request.state == 2) {
        return request.timetoend;
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AA150__15cStreamInstancei);
#ifdef SKIP_ASM
bool cStreamInstance::func_002AA150(int count)
{
    tUnknownStreamStatus status;
    func_002AA020(&status);
    return status.Unknown8 >= count;
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AA188__15cStreamInstance);
#ifdef SKIP_ASM
bool cStreamInstance::func_002AA188()
{
    SNDREQUESTSTATUS request;
    func_002AA068(&request, 0);
    return request.state == 1;
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AA1B8__15cStreamInstance);
#ifdef SKIP_ASM
bool cStreamInstance::func_002AA1B8()
{
    SNDREQUESTSTATUS request;
    func_002AA068(&request, 0);
    return request.state == 2;
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AA1E8__15cStreamInstance);
#ifdef SKIP_ASM
void cStreamInstance::func_002AA1E8()
{
    tUnknownStreamStatus status;
    func_002AA020(&status);
    func_003B7D80(status.CurrentRequest, 0);
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AA210__15cStreamInstance);
#ifdef SKIP_ASM
int cStreamInstance::func_002AA210()
{
    tUnknownStreamStatus status;
    func_002AA020(&status);
    if (status.Unknown0) {
        return status.CurrentRequest;
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AA240__15cStreamInstancei);
#ifdef SKIP_ASM
void cStreamInstance::func_002AA240(int request)
{
    func_003B7D80(request, 0);
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AA260__15cStreamInstance);
#ifdef SKIP_ASM
float cStreamInstance::func_002AA260()
{
    SNDREQUESTSTATUS request;
    func_002AA068(&request, 0);
    if (request.state == 2) {
        return request.currenttime + request.timetoend;
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AA2B0__15cStreamInstance);
#ifdef SKIP_ASM
// Stops playback by setting the pitch to zero.
void cStreamInstance::func_002AA2B0()
{
    SNDSYS_entercritical();
    SNDSTRM_pitchmult(mHandle, 0);
    SNDSYS_leavecritical();
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AA2E8__15cStreamInstance);
#ifdef SKIP_ASM
// Restores the normal pitch.
void cStreamInstance::func_002AA2E8()
{
    SNDSYS_entercritical();
    SNDSTRM_pitchmult(mHandle, 0x1000);
    SNDSYS_leavecritical();
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AA320__15cStreamInstanceiPCci);
#ifdef SKIP_ASM
// Queues a file, or the named entry of the opened sound file.
int cStreamInstance::func_002AA320(int priority, const char* name, int offset)
{
    if (mFileHeader) {
        int entryOffset;
        BIG_locateentry(mFileHeader, name, 0, &entryOffset, 0);
        return func_003B78D8(mHandle, priority, mFileName, offset + entryOffset);
    }
    return func_003B78D8(mHandle, priority, name, offset);
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AA398__15cStreamInstanceiii);
#ifdef SKIP_ASM
// Queues an entry of the opened sound file by number.
int cStreamInstance::func_002AA398(int priority, int index, int offset)
{
    int request;
    if (!mFileHeader) {
        request = 0;
    } else {
        int entryOffset;
        BIG_locateentry(mFileHeader, 0, index, &entryOffset, 0);
        request = func_003B78D8(mHandle, priority, mFileName, offset + entryOffset);
    }
    return request;
}
#endif

INCLUDE_ASM("sound/streamsys", Purge__15cStreamInstance);
#ifdef SKIP_ASM
void cStreamInstance::Purge()
{
    SNDSTRM_purge(mHandle);
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AA428__15cStreamInstance);
#ifdef SKIP_ASM
int cStreamInstance::func_002AA428()
{
    tUnknownStreamStatus status;
    func_002AA020(&status);
    return status.Unknown0;
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AA448__15cStreamInstancei);
#ifdef SKIP_ASM
int cStreamInstance::func_002AA448(int request)
{
    SNDSYS_entercritical();
    int result = func_003B80E0(mHandle, request);
    SNDSYS_leavecritical();
    return result;
}
#endif

INCLUDE_ASM("sound/streamsys", __10cStreamSysiii14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
cStreamSys::cStreamSys(int maxBanks, int numStreams, eSOUNDDEF_MODE mode)
    : cSoundSys(mode), cBankManager(maxBanks, mode)
{
    mNumStreams = numStreams;
    mStreamInstance = new ("StreamArray", 0, 0) cStreamInstance*[numStreams];
    for (int i = 0; i < mNumStreams; i++) {
        mStreamInstance[i] = 0;
    }
}
#endif

INCLUDE_ASM("sound/streamsys", _$_10cStreamSys);
#ifdef SKIP_ASM
cStreamSys::~cStreamSys()
{
    for (int i = 0; i < mNumStreams; i++) {
        if (mStreamInstance[i] != 0) {
            delete mStreamInstance[i];
        }
    }
    delete[] mStreamInstance;
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_CreateInstance__10cStreamSysiii);
#ifdef SKIP_ASM
void cStreamSys::STREAM_CreateInstance(int stream, int memflags, int size)
{
    mStreamInstance[stream] = new ("StreamBuffer", memflags, 0) cStreamInstance(this, memflags, size);
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_CreateInstance__10cStreamSysiiPciii);
#ifdef SKIP_ASM
void cStreamSys::STREAM_CreateInstance(int stream, int memflags, char* buffer, int size, int requests, int priority)
{
    mStreamInstance[stream] = new ("StreamBuffer", memflags, 0) cStreamInstance(this, buffer, size, requests, priority);
}
#endif

INCLUDE_ASM("sound/streamsys", STREAM_Create__10cStreamSysiPfii);
#ifdef SKIP_ASM
// Creates a stream under its own level of play options, with the given volume control.
void cStreamSys::STREAM_Create(int stream, float* volumeScale, int memflags, int size)
{
    OPTS_Open();
    OPTS_VolControl(volumeScale);
    STREAM_CreateInstance(stream, memflags, size);
    OPTS_Close();
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AAB98__10cStreamSysiPCc);
#ifdef SKIP_ASM
void cStreamSys::func_002AAB98(int stream, const char* path)
{
    if (mStreamInstance[stream]) {
        mStreamInstance[stream]->func_002A9E78(path);
    }
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AABD0__10cStreamSysi);
#ifdef SKIP_ASM
void cStreamSys::func_002AABD0(int stream)
{
    delete mStreamInstance[stream];
    mStreamInstance[stream] = 0;
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AAC28__10cStreamSys);
#ifdef SKIP_ASM
void cStreamSys::func_002AAC28()
{
    for (int i = 0; i < mNumStreams; i++) {
        if (mStreamInstance[i]) {
            mStreamInstance[i]->func_002A9F80();
        }
    }
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AAC98__10cStreamSys);
#ifdef SKIP_ASM
void cStreamSys::func_002AAC98()
{
    for (int i = 0; i < mNumStreams; i++) {
        if (mStreamInstance[i]) {
            mStreamInstance[i]->func_002AA2B0();
        }
    }
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AAD08__10cStreamSys);
#ifdef SKIP_ASM
void cStreamSys::func_002AAD08()
{
    for (int i = 0; i < mNumStreams; i++) {
        if (mStreamInstance[i]) {
            mStreamInstance[i]->func_002AA2E8();
        }
    }
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AAD78__10cStreamSysiiPCci);
#ifdef SKIP_ASM
int cStreamSys::func_002AAD78(int stream, int priority, const char* name, int offset)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->func_002AA320(priority, name, offset);
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AADC0__10cStreamSysiiii);
#ifdef SKIP_ASM
int cStreamSys::func_002AADC0(int stream, int priority, int index, int offset)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->func_002AA398(priority, index, offset);
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AAE08__10cStreamSysi);
#ifdef SKIP_ASM
int cStreamSys::func_002AAE08(int stream)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->func_002AA428();
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AAE40__10cStreamSysi);
#ifdef SKIP_ASM
void cStreamSys::func_002AAE40(int stream)
{
    if (mStreamInstance[stream]) {
        mStreamInstance[stream]->Purge();
    }
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AAE78__10cStreamSysi);
#ifdef SKIP_ASM
float cStreamSys::func_002AAE78(int stream)
{
    if (stream < 0 || !mStreamInstance[stream]) {
        return 0.0f;
    }
    return mStreamInstance[stream]->func_002AA108();
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AAEC0__10cStreamSysi);
#ifdef SKIP_ASM
float cStreamSys::func_002AAEC0(int stream)
{
    if (stream < 0 || !mStreamInstance[stream]) {
        return 0.0f;
    }
    return mStreamInstance[stream]->func_002AA260();
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AAF08__10cStreamSysii);
#ifdef SKIP_ASM
bool cStreamSys::func_002AAF08(int stream, int count)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->func_002AA150(count);
    }
    return false;
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AAF40__10cStreamSysi);
#ifdef SKIP_ASM
bool cStreamSys::func_002AAF40(int stream)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->func_002AA188();
    }
    return false;
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AAF78__10cStreamSysi);
#ifdef SKIP_ASM
// True once a stream request is in state 3, or can't be queried.
bool cStreamSys::func_002AAF78(int request)
{
    SNDREQUESTSTATUS status;
    SNDSYS_entercritical();
    int result = SNDSTRM_requeststatus(request, &status);
    SNDSYS_leavecritical();
    bool done = false;
    if (status.state == 3 || result < 0) {
        done = true;
    }
    return done;
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AAFD0__10cStreamSysi);
#ifdef SKIP_ASM
// True while a stream request is in state 2.
bool cStreamSys::func_002AAFD0(int request)
{
    SNDREQUESTSTATUS status;
    SNDSYS_entercritical();
    int result = SNDSTRM_requeststatus(request, &status);
    SNDSYS_leavecritical();
    return status.state == 2 && result >= 0;
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AB028__10cStreamSysi);
#ifdef SKIP_ASM
bool cStreamSys::func_002AB028(int stream)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->func_002AA1B8();
    }
    return false;
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AB060__10cStreamSysi);
#ifdef SKIP_ASM
void cStreamSys::func_002AB060(int stream)
{
    if (mStreamInstance[stream]) {
        mStreamInstance[stream]->func_002AA1E8();
    }
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AB098__10cStreamSysii);
#ifdef SKIP_ASM
void cStreamSys::func_002AB098(int stream, int request)
{
    if (mStreamInstance[stream]) {
        mStreamInstance[stream]->func_002AA240(request);
    }
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AB0D0__10cStreamSysiPf);
#ifdef SKIP_ASM
void cStreamSys::func_002AB0D0(int stream, float* volumeScale)
{
    if (mStreamInstance[stream]) {
        mStreamInstance[stream]->mVolumeScale = volumeScale;
    }
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AB0F0__10cStreamSysii);
#ifdef SKIP_ASM
void cStreamSys::func_002AB0F0(int stream, int volume)
{
    if (mStreamInstance[stream]) {
        mStreamInstance[stream]->SetBaseVolume(volume);
    }
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AB128__10cStreamSysi);
#ifdef SKIP_ASM
int cStreamSys::func_002AB128(int stream)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->mHandle;
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AB150__10cStreamSysi);
#ifdef SKIP_ASM
int cStreamSys::func_002AB150(int stream)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->func_002AA210();
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AB188__10cStreamSysi);
#ifdef SKIP_ASM
cStreamInstance* cStreamSys::func_002AB188(int stream)
{
    return mStreamInstance[stream];
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AB1A0__10cStreamSysP16cMonitorInstance);
#ifdef SKIP_ASM
int cStreamSys::func_002AB1A0(cMonitorInstance* instance)
{
    func_003B7D80(instance->mData1, 0);
    return 1;
}
#endif

INCLUDE_ASM("sound/streamsys", func_002AB1C8__10cStreamSysii);
#ifdef SKIP_ASM
int cStreamSys::func_002AB1C8(int stream, int request)
{
    if (mStreamInstance[stream]) {
        return mStreamInstance[stream]->func_002AA448(request);
    }
    return -1;
}
#endif

INCLUDE_RODATA("sound/streamsys", D_00483218);

INCLUDE_RODATA("sound/streamsys", D_00483228);

