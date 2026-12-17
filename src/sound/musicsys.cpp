#include "common.h"
#include "snd.h"
#include "path.h"
#include "asyncfile.h"
#include "sound/musicsys.h"
#include "sound/pathxsnd.h"
#include "sound/ssxaudio.h"
#include "sound/soundsys.h"
#include "sound/streamsys.h"
#include "sound/bankmanager.h"
#include "filesys.h"
#include "stdio.h"
#include "string.h"
#include "eamath.h"
#include "sound/fileparser.h"

extern float gMusicScaling; // the music volume scale (see sound/ssxAudio)
extern const char D_004A3588[]; // "%s%s%s" (see sound/ssxAudio)
extern const char D_004A3590[]; // "data/"
extern const char D_004A3570[]; // "GLOBAL" (see sound/ssxAudio)
extern char D_004A35A8[]; // "" (see sound/ssxAudio)
extern const char* kpMusicConfigFilename; // "data/config/music.inf", the song list cMusicSys reads

// The monitor callbacks are cController members; cMusicSys sits at 0x118 in cController, and the retail
// member-pointer constants have that delta.
#define MUSIC_CALLBACK(method) static_cast<int (cController::*)(cController&, cMonitorInstance*)>(&cMusicSys::method)
// The same for a callback that takes only the monitor instance.
#define MUSIC_CALLBACK1(method)                                                                                    \
    reinterpret_cast<int (cController::*)(cController&, cMonitorInstance*)>(                                       \
        static_cast<int (cController::*)(cMonitorInstance*)>(&cMusicSys::method))

INCLUDE_ASM("sound/musicsys", CreateMusicStream__FP11SNDPLAYOPTSiiPci);
#ifdef SKIP_ASM
int CreateMusicStream(SNDPLAYOPTS* opts, int requests, int priority, char* buffer, int size)
{
    gMusicSys->OPTS_Open();
    *gMusicSys->OPTS_Current() = *opts;
    gMusicSys->STREAM_CreateInstance(2, 0, buffer, size, requests, priority);
    gMusicSys->OPTS_Close();
    return gMusicSys->STREAM_GetHandle(2);
}
#endif

INCLUDE_ASM("sound/musicsys", PurgeMusicStream__Fv);
#ifdef SKIP_ASM

// Purges music stream 2.
void PurgeMusicStream()
{
    gMusicSys->STREAM_Purge(2);
}
#endif

INCLUDE_ASM("sound/musicsys", __18cSongConfiguration);
#ifdef SKIP_ASM
cSongConfiguration::cSongConfiguration()
{
    mNumBankData = 0;
    mBeatsPerMeasure = 4;
    mMeasuresPerBar = 2;
    mPhrasesPerBank = 4;
    mBeatsPerPhrase = 8;
    mPhraseAlign = 16;
    mDelayCount = 0;
    mDelayFeedback = 90;
    mDelayTime = 100;
    mDelayLevel = 50;
    mPathLevel = 100;
    mAsyncLevel = 100;
    mBPM = 120.0f;
    mDuckToLoops = 1;
    mSEDValue = -1;
    mLowPass = 0xFFFF;
    mPreview = -1;
    mSongBig = 1;
    strcpy(mPathData, "");
    strcpy(mMusData, "");
    for (int i = 0; i < 1; i++) {
        strcpy(mLoopData[i], "");
    }
}
#endif

INCLUDE_ASM("sound/musicsys", _$_18cSongConfiguration);
#ifdef SKIP_ASM
cSongConfiguration::~cSongConfiguration()
{
}
#endif

INCLUDE_ASM("sound/musicsys", NewSongInstance__FPCcT0P18cSongConfigurationP8cMonitorScPfii);
#ifdef SKIP_ASM
cMusicStream* NewSongInstance(const char* path, const char* name, cSongConfiguration* song, cMonitor* monitor,
                                   signed char volume, float* volControl, int bank, int load)
{
    return new ("SongInstance", 0, 0) cMusicStream(path, name, song, monitor, volume, volControl, bank, load);
}
#endif

INCLUDE_ASM("sound/musicsys", __12cMusicStreamPCcT1P18cSongConfigurationP8cMonitorScPfii);
#ifdef SKIP_ASM
// monitor is the music system bank manager (cMusicSys::MUSIC_Start passes GetBankManager()): its current play
// options are scaled by the song volume and copied for the streams. mBigPath is "data/audio/music.big" (or
// music2.big) followed by path.
cMusicStream::cMusicStream(const char* path, const char* name, cSongConfiguration* song,
                                         cMonitor* monitor, signed char volume, float* volControl, int bank, int load)
    : mHandle(-1), mpStreamBuffer(0), mpOverlayBuffer(0), mStreamsCreated(0), mPendingEvent(-1), mBank(bank), mLoopBankState(0),
      mpVolControl(volControl), mVolume(volume), mFadingOut(0), mTransitioning(0), mLoopBankRequested(0), mLoopEnabled(1), mState(-1),
      mHoldEvents(0)
{
    mLowpass = monitor->OPTS_Current()->lowpasscutoff;
    mpStreamBuffer = new ("PathfinderStream", 0, 0) char[0x37000];
    mpOverlayBuffer = new ("PathfinderOverlay", 0, 0) char[PATH_streammemsize(1, 0)];
    monitor->OPTS_ScaleVol(song->mPathLevel * 0.01f);
    if (song->mSongBig == 1) {
        sprintf(mBigPath, D_004A3588, D_004A3590, "audio/music.big", path);
    } else {
        sprintf(mBigPath, D_004A3588, D_004A3590, "audio/music2.big", path);
    }
    Song = song;
    mPlayOpts = *monitor->OPTS_Current();
    char buf[0x100];
    sprintf(buf, "%s%s", mBigPath, song->mPathData);
    gMusicSys->MUSIC_LoadFile(buf, load);
    if (load) {
        Start(1);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", _$_12cMusicStream);
#ifdef SKIP_ASM
cMusicStream::~cMusicStream()
{
    gMusicSys->GetStreamSys()->ASYNCSYS_Cancel(mBank);
    PATH_destroy(0x11000001);
    if (static_cast<int>(Song->mNumBankData) > 0) {
        PATH_destroy(0x11000002);
    }
    delete[] mpStreamBuffer;
    delete[] mpOverlayBuffer;
}
#endif

INCLUDE_ASM("sound/musicsys", Pause__12cMusicStream);
#ifdef SKIP_ASM
void cMusicStream::Pause()
{
    SNDSYS_entercritical();
    int handle = GetHandle();
    if (handle >= 0) {
        SNDSTRM_pitchmult(handle, 0);
    }
    SNDSYS_leavecritical();
    PATH_pause(0x11000002, 1);
}
#endif

INCLUDE_ASM("sound/musicsys", Resume__12cMusicStream);
#ifdef SKIP_ASM
void cMusicStream::Resume()
{
    SNDSYS_entercritical();
    int handle = GetHandle();
    if (handle >= 0) {
        SNDSTRM_pitchmult(handle, 0x1000);
    }
    SNDSYS_leavecritical();
    PATH_pause(0x11000002, 0);
}
#endif

INCLUDE_ASM("sound/musicsys", SendEvent__12cMusicStreamii);
#ifdef SKIP_ASM
void cMusicStream::SendEvent(int value, int force)
{
    if (mHoldEvents == 0 || force) {
        if (mStreamsCreated) {
            PATH_event(-1, static_cast<short>(value));
        } else if (mPendingEvent == -1) {
            mPendingEvent = value;
        }
    }
}
#endif

INCLUDE_ASM("sound/musicsys", SetControl__12cMusicStreami);
#ifdef SKIP_ASM
void cMusicStream::SetControl(int value)
{
    PATH_control(0x11000001, value);
}
#endif

INCLUDE_ASM("sound/musicsys", SetLatency__12cMusicStreami);
#ifdef SKIP_ASM
void cMusicStream::SetLatency(int value)
{
    PATH_latency(0x11000001, value);
}
#endif

INCLUDE_ASM("sound/musicsys", SetLowpass__12cMusicStreami);
#ifdef SKIP_ASM
void cMusicStream::SetLowpass(int value)
{
    if (value > 0xFFFF) {
        value = 0xFFFF;
    }
    if (value < 0) {
        value = 0;
    }
    if (value != mLowpass) {
        SNDSYS_entercritical();
        int handle = GetHandle();
        if (handle >= 0) {
            mLowpass = value;
            SNDSTRM_lowpass(handle, value);
        }
        SNDSYS_leavecritical();
    }
}
#endif

INCLUDE_ASM("sound/musicsys", Start__12cMusicStreami);
#ifdef SKIP_ASM
// The per-frame update: the first call (once the bank is ready) starts loading the song's MUSDATA and LOOPDATA
// streams; later ones set the stream volume from the song, the path and the channel.
void cMusicStream::Start(int value)
{
    if (mStreamsCreated == 0) {
        if (gMusicSys->MUSIC_IsFileLoaded(value)) {
            mStreamsCreated = 1;
            char path[0x100];
            PATH_addmapfile((char*)gMusicSys->GetMPFFile());
            sprintf(path, "%s%s", mBigPath, Song->mMusData);
            mHandle =
                PATH_createstream(0x11000001, path, 500, &mPlayOpts, 2, 0x96, mpStreamBuffer, 0x37000);
            if (static_cast<int>(Song->mNumBankData) > 0) {
                sprintf(path, "%s%s", mBigPath, Song->mLoopData[0]);
                mLoopHandle =
                    PATH_createstream(0x11000002, path, 10, &mPlayOpts, 1, 0, mpOverlayBuffer, 0x6A400);
            }
            if (mPendingEvent != -1) {
                SendEvent(mPendingEvent, 1);
                mPendingEvent = -1;
            }
        }
    } else {
        SetLowpass(Song->mLowPass);
        if (mFadingOut == 0 && mLoopEnabled != 0) {
            float volume;
            if (mpVolControl) {
                volume = mVolume * 0.01f * Song->mPathLevel * *mpVolControl;
            } else {
                volume = mVolume * 0.01f * Song->mPathLevel;
            }
            volume *= gMusicScaling;
            SNDSYS_entercritical();
            int handle = GetHandle();
            if (handle >= 0) {
                SNDSTRM_vol(handle,
                              static_cast<signed char>(static_cast<int>(EA::Math::fMax(EA::Math::fMin(volume, 127.0f), 0.0f))));
            }
            SNDSYS_leavecritical();
        }
    }
}
#endif

INCLUDE_ASM("sound/musicsys", SetLoopVolume__12cMusicStreamSc);
#ifdef SKIP_ASM
void cMusicStream::SetLoopVolume(signed char value)
{
    if (mLoopEnabled) {
        PATH_volume(0x11000002, value);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", FadeOut__12cMusicStreamf);
#ifdef SKIP_ASM
void cMusicStream::FadeOut(float seconds)
{
    SNDSYS_entercritical();
    int handle = GetHandle();
    if (handle >= 0) {
        SNDSTRM_autovol(handle, static_cast<int>(seconds * 1000.0f), 0);
    }
    SNDSYS_leavecritical();
    mFadingOut = 1;
}
#endif

INCLUDE_ASM("sound/musicsys", GetHandle__12cMusicStream);
#ifdef SKIP_ASM
int cMusicStream::GetHandle()
{
    int index = PATH_getplayer(0x11000001);
    if (index < 0) {
        return -1;
    }
    return getMusicStreamSlot(index)->Handle;
}
#endif

INCLUDE_ASM("sound/musicsys", GetRandomBank__12cMusicStream);
#ifdef SKIP_ASM
int cMusicStream::GetRandomBank()
{
    return SoundSys->SndRand() % Song->mNumBankData;
}
#endif

INCLUDE_ASM("sound/musicsys", GetRandomPhraseOffset__12cMusicStream);
#ifdef SKIP_ASM
int cMusicStream::GetRandomPhraseOffset()
{
    unsigned int index = SoundSys->SndRand() % (Song->mPhrasesPerBank - 1);
    return index * Song->mPhraseAlign;
}
#endif

INCLUDE_ASM("sound/musicsys", GetPosition__12cMusicStream);
#ifdef SKIP_ASM
int cMusicStream::GetPosition()
{
    PATHSTATUS info;
    PATH_status(0x11000001, &info);
    return info.Unknown24;
}
#endif

INCLUDE_ASM("sound/musicsys", GetStatus__12cMusicStreamP15SNDSTREAMSTATUS);
#ifdef SKIP_ASM
int cMusicStream::GetStatus(SNDSTREAMSTATUS* overhead)
{
    if (GetHandle() >= 0) {
        return SNDSTRM_status(GetHandle(), overhead);
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/musicsys", GetRequestStatus__12cMusicStreamP16SNDREQUESTSTATUS);
#ifdef SKIP_ASM
void cMusicStream::GetRequestStatus(SNDREQUESTSTATUS* status)
{
    SNDSTREAMSTATUS overhead;
    GetStatus(&overhead);
    SNDSTRM_requeststatus(overhead.currentrequest, status);
}
#endif

INCLUDE_ASM("sound/musicsys", GetCurrentTime__12cMusicStream);
#ifdef SKIP_ASM
float cMusicStream::GetCurrentTime()
{
    SNDREQUESTSTATUS status;
    GetRequestStatus(&status);
    if (status.state == 2) {
        return status.currenttime;
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("sound/musicsys", GetTimeToEnd__12cMusicStream);
#ifdef SKIP_ASM
float cMusicStream::GetTimeToEnd()
{
    SNDREQUESTSTATUS status;
    GetRequestStatus(&status);
    if (status.state == 2) {
        return status.timetoend;
    }
    return GetBarLength();
}
#endif

INCLUDE_ASM("sound/musicsys", GetBeatLength__12cMusicStream);
#ifdef SKIP_ASM
float cMusicStream::GetBeatLength()
{
    return 60.0f / Song->mBPM * 1000.0f;
}
#endif

INCLUDE_ASM("sound/musicsys", GetBarLength__12cMusicStream);
#ifdef SKIP_ASM
float cMusicStream::GetBarLength()
{
    return GetBeatLength() * Song->mBeatsPerMeasure * Song->mMeasuresPerBar;
}
#endif

INCLUDE_ASM("sound/musicsys", GetTimeRemaining__12cMusicStream);
#ifdef SKIP_ASM
float cMusicStream::GetTimeRemaining()
{
    return GetTimeToEnd();
}
#endif

INCLUDE_ASM("sound/musicsys", GetTimeToNextBeat__12cMusicStream);
#ifdef SKIP_ASM
float cMusicStream::GetTimeToNextBeat()
{
    float beat = GetBeatLength();
    return beat - fmodf(GetCurrentTime(), GetBeatLength());
}
#endif

INCLUDE_ASM("sound/musicsys", GetCurrentBeat__12cMusicStream);
#ifdef SKIP_ASM
int cMusicStream::GetCurrentBeat()
{
    return static_cast<int>(GetCurrentTime() / GetBeatLength());
}
#endif

INCLUDE_ASM("sound/musicsys", IsLoopBankBusy__12cMusicStreamP12cBankManager);
#ifdef SKIP_ASM
int cMusicStream::IsLoopBankBusy(cBankManager* banks)
{
    if (!mTransitioning) {
        if (!banks->BANK_InUse(mBank)) {
            return 0;
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/musicsys", ApplyDelay__12cMusicStreamP9cMusicSys);
#ifdef SKIP_ASM
static inline void setDelayCount(cBankManager* opts, int count)
{
    opts->mDelay[opts->mInst].mCount = count;
}

static inline void setDelayFeedback(cBankManager* opts, int feedback)
{
    opts->mDelay[opts->mInst].mFeedback = feedback;
}

static inline void setDelayTime(cBankManager* opts, int time)
{
    opts->mDelay[opts->mInst].mTime = time;
}

void cMusicStream::ApplyDelay(cMusicSys* sys)
{
    setDelayCount(sys->GetBankManager(), Song->mDelayCount);
    setDelayFeedback(sys->GetBankManager(), Song->mDelayFeedback);
    setDelayTime(sys->GetBankManager(), Song->mDelayTime);
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
cMusicSys* gMusicSys = 0;
#endif

INCLUDE_ASM("sound/musicsys", __9cMusicSysiii14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
// Reads the song list from data/config/music.inf: the GLOBAL section's BASEPATH, then one cSongConfiguration per
// other section (up to 64), with its display title, artist and album, front-end flag and categories.
cMusicSys::cMusicSys(int maxBanks, int numStreams, eSOUNDDEF_MODE mode)
    : cSoundSys(mode), cBankManager(maxBanks, mode), cStreamSys(maxBanks, numStreams, mode)
{
    mNumSongs = 0;
    mNumActiveSongs = 0;
    mNumFESongs = 0;
    CurrentSong = 0;
    PlayedSongMask = 0;
    mSongInstance = 0;
    mSongPlaying = 0;
    FileHandle = 0;
    Unknown543C = 0;
    gMusicSys = this;
    mMPFFile = reinterpret_cast<int>(new ("MPF data file", 0, 0) char[0x6400]);
    for (int i = 0; i < 64; i++) {
        for (int j = 0; j < 5; j++) {
            SongGroups[i][j] = 0;
        }
    }
    for (int j = 0; j < 5; j++) {
        GroupPlayCounts[j] = 0;
    }
    for (int i = 0; i < 64; i++) {
        *mDisplaySongName[i] = *D_004A35A8;
        *mDisplaySongArtist[i] = *D_004A35A8;
        *mDisplaySongAlbum[i] = *D_004A35A8;
    }

    FileParser parser(kpMusicConfigFilename, 0x100);
    char path[0x20];
    int addToFE;
    int category;
    int value;
    float fvalue;
    parser.rewind();
    if (parser.FindSection(D_004A3570)) {
        while (!parser.IsEOF()) {
            parser.GetName();
            parser.AssignString("BASEPATH", mBasePath);
        }
    }
    parser.rewind();
    mNumSongs = 0;
    mNumFESongs = 0;
    char* section;
    while (mNumSongs < 64 && (section = parser.FindNextSection()) != 0) {
        if (strcasecmp(section, D_004A3570) == 0) {
            continue;
        }
        unsigned long bit = 1;
        bit <<= mNumSongs;
        PlayedSongMask |= bit;
        strcpy(SongNames[mNumSongs], section);
        cSongConfiguration* song = new ("cSongConfiguration", 0, 0) cSongConfiguration;
        mSongConfigurations[mNumSongs] = song;
        while (!parser.IsEOF()) {
            char* key = parser.GetName();
            if (strcasecmp(key, "TITLE") == 0) {
                parser.AssignString("TITLE", mDisplaySongName[mNumSongs]);
            } else if (strcasecmp(key, "ARTIST") == 0) {
                parser.AssignString("ARTIST", mDisplaySongArtist[mNumSongs]);
            } else if (strcasecmp(key, "ALBUM") == 0) {
                parser.AssignString("ALBUM", mDisplaySongAlbum[mNumSongs]);
            } else if (strcasecmp(key, "ADDTOFE") == 0) {
                parser.AssignInt("ADDTOFE", &addToFE);
                if (addToFE == 1) {
                    mNumFESongs++;
                }
            } else if (strcasecmp(key, "CATEGORY") == 0) {
                parser.AssignInt("CATEGORY", &category);
                if (category < 5) {
                    SongGroups[mNumSongs][category] = 1;
                }
            } else if (strcasecmp(key, "PATHDATA") == 0) {
                parser.AssignString("PATHDATA", path);
                strcpy(mSongConfigurations[mNumSongs]->mPathData, path);
            } else if (strcasecmp(key, "MUSDATA") == 0) {
                parser.AssignString("MUSDATA", path);
                strcpy(mSongConfigurations[mNumSongs]->mMusData, path);
            } else if (strcasecmp(key, "LOOPDATA") == 0) {
                parser.AssignString("LOOPDATA", path);
                strcpy(mSongConfigurations[mNumSongs]->mLoopData[mSongConfigurations[mNumSongs]->mNumBankData], path);
                mSongConfigurations[mNumSongs]->mNumBankData++;
            } else if (strcasecmp(key, "BeatsPerMeasure") == 0) {
                parser.AssignInt("BeatsPerMeasure", &value);
                mSongConfigurations[mNumSongs]->mBeatsPerMeasure = value;
            } else if (strcasecmp(key, "MeasuresPerBar") == 0) {
                parser.AssignInt("MeasuresPerBar", &value);
                mSongConfigurations[mNumSongs]->mMeasuresPerBar = value;
            } else if (strcasecmp(key, "PhrasesPerBank") == 0) {
                parser.AssignInt("PhrasesPerBank", &value);
                mSongConfigurations[mNumSongs]->mPhrasesPerBank = value;
            } else if (strcasecmp(key, "BeatsPerPhrase") == 0) {
                parser.AssignInt("BeatsPerPhrase", &value);
                mSongConfigurations[mNumSongs]->mBeatsPerPhrase = value;
            } else if (strcasecmp(key, "PhraseAlign") == 0) {
                parser.AssignInt("PhraseAlign", &value);
                mSongConfigurations[mNumSongs]->mPhraseAlign = value;
            } else if (strcasecmp(key, "DelayCount") == 0) {
                parser.AssignInt("DelayCount", &value);
                mSongConfigurations[mNumSongs]->mDelayCount = value;
            } else if (strcasecmp(key, "DelayFeedback") == 0) {
                parser.AssignInt("DelayFeedback", &value);
                mSongConfigurations[mNumSongs]->mDelayFeedback = value;
            } else if (strcasecmp(key, "DelayTime") == 0) {
                parser.AssignInt("DelayTime", &value);
                mSongConfigurations[mNumSongs]->mDelayTime = value;
            } else if (strcasecmp(key, "DelayLevel") == 0) {
                parser.AssignInt("DelayLevel", &value);
                mSongConfigurations[mNumSongs]->mDelayLevel = value;
            } else if (strcasecmp(key, "Pathlevel") == 0) {
                parser.AssignInt("Pathlevel", &value);
                mSongConfigurations[mNumSongs]->mPathLevel = value;
            } else if (strcasecmp(key, "Asynclevel") == 0) {
                parser.AssignInt("Asynclevel", &value);
                mSongConfigurations[mNumSongs]->mAsyncLevel = value;
            } else if (strcasecmp(key, "BPM") == 0) {
                parser.AssignFloat("BPM", &fvalue);
                mSongConfigurations[mNumSongs]->mBPM = fvalue;
            } else if (strcasecmp(key, "SEDVALUE") == 0) {
                parser.AssignInt("SEDVALUE", &value);
                mSongConfigurations[mNumSongs]->mSEDValue = value;
            } else if (strcasecmp(key, "LOWPASS") == 0) {
                parser.AssignInt("LOWPASS", &value);
                mSongConfigurations[mNumSongs]->mLowPass = value;
            } else if (strcasecmp(key, "DUCKTOLOOPS") == 0) {
                parser.AssignInt("DUCKTOLOOPS", &value);
                mSongConfigurations[mNumSongs]->mDuckToLoops = value;
            } else if (strcasecmp(key, "PREVIEW") == 0) {
                parser.AssignInt("PREVIEW", &value);
                mSongConfigurations[mNumSongs]->mPreview = value;
            } else if (strcasecmp(key, "SONGBIG") == 0) {
                parser.AssignInt("SONGBIG", &value);
                mSongConfigurations[mNumSongs]->mSongBig = value;
            }
        }
        mNumSongs++;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", _$_9cMusicSys);
#ifdef SKIP_ASM
// Deletes the song configurations, the buffer and the stream.
cMusicSys::~cMusicSys()
{
    for (int i = 0; i < mNumSongs; i++) {
        if (mSongConfigurations[i]) {
            delete mSongConfigurations[i];
        }
    }
    if (mMPFFile) {
        delete[] reinterpret_cast<char*>(mMPFFile);
    }
    if (mSongInstance) {
        delete mSongInstance;
    }
    gMusicSys = 0;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_Play__9cMusicSysPCciPfi);
#ifdef SKIP_ASM
// Plays a song (MUSIC_Start) under its own play-options level, with the given volume control.
void cMusicSys::MUSIC_Play(const char* name, int bank, float* volControl, int load)
{
    GetBankManager()->OPTS_Open();
    GetBankManager()->OPTS_VolControl(volControl);
    MUSIC_Start(name, bank, load);
    GetBankManager()->OPTS_Close();
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_Start__9cMusicSysPCcii);
#ifdef SKIP_ASM
// Starts the named song (or the current one) as a stream, with the volume the play options hold.
// The g++ <? and >? operators give retail's min.s/max.s clamp; passing this as the monitor avoids a null check.
void cMusicSys::MUSIC_Start(const char* name, int bank, int load)
{
    MUSIC_Stop();
    cBankManager* banks = GetBankManager();
    signed char volume = banks->OPTS_GetVol();
    float* volControl = banks->OPTS_GetVolControl();
    if (volControl) {
        banks->OPTS_Vol(static_cast<signed char>((volume * *volControl) <? 127.0f >? 0.0f));
    }
    if (name) {
        int i = mNumSongs - 1;
        while (i >= 0 && strcmp(SongNames[i], name) != 0) {
            i--;
        }
        CurrentSong = i;
        mSongInstance = NewSongInstance(mBasePath, name, mSongConfigurations[i], this, volume, volControl, bank, load);
    } else {
        mSongInstance = NewSongInstance(mBasePath, SongNames[CurrentSong], mSongConfigurations[CurrentSong], this, volume, volControl,
                                   bank, load);
    }
    MUSIC_LoadLoopBank();
    mLastEvent = -1;
    mSongPlaying = 1;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_Pause__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_Pause()
{
    if (mSongInstance) {
        mSongInstance->Pause();
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_Resume__FPv);
#ifdef SKIP_ASM
void MUSIC_Resume(void* music)
{
    cMusicSys* sys = static_cast<cMusicSys*>(music);
    if (sys->mSongInstance) {
        sys->mSongInstance->Resume();
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_Stop__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_Stop()
{
    GetStreamSys()->MONITOR_DestroyAll(MUSIC_CALLBACK(MUSIC_BeatMonitorCallback));
    GetStreamSys()->MONITOR_DestroyAll(MUSIC_CALLBACK1(MUSIC_BeatCallback));
    GetStreamSys()->MONITOR_DestroyAll(MUSIC_CALLBACK(MUSIC_LoopBankFreeCallback));
    if (mSongInstance) {
        GetStreamSys()->ASYNCSYS_Cancel(mSongInstance->mBank);
        GetStreamSys()->BANK_UnLoad(mSongInstance->mBank);
    }
    MUSIC_Resume(this);
    mSongPlaying = 0;
    delete mSongInstance;
    mSongInstance = 0;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_Event__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_Event(int value)
{
    if (mSongPlaying && mSongInstance) {
        mSongInstance->SendEvent(value, 0);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_EventIfChanged__9cMusicSysi);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_EventIfChanged(int value)
{
    int changed = 0;
    if (mSongPlaying && value != mLastEvent) {
        MUSIC_Event(value);
        mLastEvent = value;
        changed = 1;
    }
    return changed;
}
#endif

INCLUDE_ASM("sound/musicsys", SetControl__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::SetControl(int unused)
{
    if (mSongPlaying && mSongInstance) {
        mSongInstance->SetControl(unused);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", SetLatency__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::SetLatency(int value)
{
    if (mSongPlaying && mSongInstance) {
        mSongInstance->SetLatency(value);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_SetVolume__9cMusicSysSc);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_SetVolume(signed char value)
{
    if (mSongPlaying && mSongInstance) {
        mSongInstance->mVolume = value;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_SetLoopEnabled__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_SetLoopEnabled(int value)
{
    if (mSongInstance) {
        mSongInstance->mLoopEnabled = value;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_SetLowpass__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_SetLowpass(int value)
{
    if (mSongPlaying && mSongInstance) {
        mSongInstance->SetLowpass(value);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_SetLoopVolume__9cMusicSysSc);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_SetLoopVolume(signed char value)
{
    if (mSongPlaying && mSongInstance) {
        mSongInstance->SetLoopVolume(value);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_FadeOut__9cMusicSysf);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_FadeOut(float seconds)
{
    if (mSongPlaying && mSongInstance) {
        mSongInstance->FadeOut(seconds);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_FadeVolume__9cMusicSysScf);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_FadeVolume(signed char value, float seconds)
{
    if (mSongInstance && value != mSongInstance->mVolume) {
        int current = mSongInstance->mVolume;
        int delta = (value - current) / 25;
        mFadeTarget = value;
        mFadeVolume = current;
        mFadeStep = delta / seconds;
        GetStreamSys()->MONITOR_Create(40, MUSIC_CALLBACK(MUSIC_FadeVolumeCallback), 0, 0, 0, 0, 0);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_FadeVolumeCallback__9cMusicSysR11cControllerP16cMonitorInstance);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_FadeVolumeCallback(cController& controller, cMonitorInstance* instance)
{
    float step = mFadeStep;
    mFadeVolume += step;
    if ((step > 0.0f && mFadeVolume < mFadeTarget) || (step < 0.0f && mFadeVolume > mFadeTarget)) {
        mSongInstance->SetVolume(static_cast<int>(mFadeVolume));
        return 0;
    }
    mSongInstance->SetVolume(mFadeTarget);
    return 1;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_ClearActiveSongs__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_ClearActiveSongs()
{
    PlayedSongMask = 0;
    mNumActiveSongs = 0;
    for (int i = 0; i < 5; i++) {
        GroupPlayCounts[i] = 0;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_AddActiveSongByName__9cMusicSysPCc);
#ifdef SKIP_ASM
// Marks the first song whose name contains the text as played.
void cMusicSys::MUSIC_AddActiveSongByName(const char* song)
{
    if (mNumActiveSongs < 0x40) {
        for (int i = 0; i < mNumSongs; i++) {
            if (strstr(SongNames[i], song) != 0) {
                PlayedSongMask |= 1L << i;
                mNumActiveSongs++;
                for (int j = 0; j < 5; j++) {
                    if (SongGroups[i][j] != 0) {
                        GroupPlayCounts[j]++;
                    }
                }
                return;
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_AddActiveSong__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_AddActiveSong(int song)
{
    if (mNumActiveSongs < 0x40) {
        PlayedSongMask |= 1L << song;
        mNumActiveSongs++;
        for (int i = 0; i < 5; i++) {
            if (SongGroups[song][i]) {
                GroupPlayCounts[i]++;
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B4060__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_002B4060()
{
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_GetActiveMap__9cMusicSys);
#ifdef SKIP_ASM
long cMusicSys::MUSIC_GetActiveMap()
{
    return PlayedSongMask;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_SetActiveMap__9cMusicSysUl);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_SetActiveMap(unsigned long songs)
{
    MUSIC_ClearActiveSongs();
    for (int i = 0; i < mNumFESongs; i++) {
        if (static_cast<int>((songs >> i) & 1)) {
            MUSIC_AddActiveSong(i);
        }
    }
    func_002B4060();
}
#endif

INCLUDE_ASM("sound/musicsys", GetSongName__9cMusicSysi);
#ifdef SKIP_ASM
char* cMusicSys::GetSongName(int song)
{
    if (song < 0) {
        song = CurrentSong;
        if (song < 0) {
            return 0;
        }
    }
    return mDisplaySongName[song];
}
#endif

INCLUDE_ASM("sound/musicsys", GetSongArtist__9cMusicSysi);
#ifdef SKIP_ASM
char* cMusicSys::GetSongArtist(int song)
{
    if (song < 0) {
        song = CurrentSong;
        if (song < 0) {
            return 0;
        }
    }
    return mDisplaySongArtist[song];
}
#endif

INCLUDE_ASM("sound/musicsys", GetSongAlbum__9cMusicSysi);
#ifdef SKIP_ASM
char* cMusicSys::GetSongAlbum(int song)
{
    if (song < 0) {
        song = CurrentSong;
        if (song < 0) {
            return 0;
        }
    }
    return mDisplaySongAlbum[song];
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_SelectSong__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_SelectSong(int count)
{
    CurrentSong = -1;
    MUSIC_NextSong(0, 0);
    for (int i = 0; i < count; i++) {
        MUSIC_NextSong(0, 0);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_PrevSong__9cMusicSysii);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_PrevSong(int a, int group)
{
    if (!a || !GroupPlayCounts[group]) {
        do {
            if (--CurrentSong < 0) {
                CurrentSong = mNumSongs - 1;
            }
        } while (!(static_cast<int>(PlayedSongMask >> CurrentSong) & 1));
    } else {
        do {
            if (--CurrentSong < 0) {
                CurrentSong = mNumSongs - 1;
            }
        } while (!(static_cast<int>(PlayedSongMask >> CurrentSong) & 1) || !SongGroups[CurrentSong][group]);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_NextSong__9cMusicSysii);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_NextSong(int a, int group)
{
    if (!a || !GroupPlayCounts[group]) {
        do {
            if (++CurrentSong >= mNumSongs) {
                CurrentSong = 0;
            }
        } while (!(static_cast<int>(PlayedSongMask >> CurrentSong) & 1));
    } else {
        do {
            if (++CurrentSong >= mNumSongs) {
                CurrentSong = 0;
            }
        } while (!(static_cast<int>(PlayedSongMask >> CurrentSong) & 1) || !SongGroups[CurrentSong][group]);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_Update__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_Update()
{
    if (mSongInstance) {
        mSongInstance->Start(0);
        if (mSongInstance->mLoopBankRequested) {
            MUSIC_StartLoopBank();
        }
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_LoadLoopBank__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_LoadLoopBank()
{
    cMusicStream* stream = mSongInstance;
    if (stream) {
        int bank = stream->mBank;
        if (stream->Song->mNumBankData) {
            int index = stream->GetRandomBank();
            char path[256];
            sprintf(path, "%s%s", mSongInstance->mBigPath, mSongInstance->Song->mLoopData[index]);
            GetStreamSys()->BANK_AsyncLoad(bank, path, 0x100);
            mSongInstance->mLoopBankState = 1;
        }
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_StartBeatMonitor__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_StartBeatMonitor()
{
    if (mSongInstance && !mSongInstance->mTransitioning) {
        mSongInstance->mTransitioning = 1;
        GetStreamSys()->MONITOR_Create(0, MUSIC_CALLBACK(MUSIC_BeatMonitorCallback), 0, 0, 0, 0, 0);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_StopBeatMonitor__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_StopBeatMonitor()
{
    if (mSongInstance) {
        GetStreamSys()->MONITOR_DestroyAll(MUSIC_CALLBACK(MUSIC_BeatMonitorCallback));
        GetStreamSys()->MONITOR_DestroyAll(MUSIC_CALLBACK1(MUSIC_BeatCallback));
        MUSIC_ClearBeatMonitor();
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_BeatCallback__9cMusicSysP16cMonitorInstance);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_BeatCallback(cMonitorInstance* instance)
{
    return MusicBeatCallback(instance);
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_QueueBeat__9cMusicSysP12cMusicStream);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_QueueBeat(cMusicStream* stream)
{
    if (mSongInstance) {
        float beatLength = stream->GetBeatLength();
        float timeLeft = stream->GetTimeToNextBeat();
        int beat = stream->GetCurrentBeat() + 1;
        int offset = stream->GetRandomPhraseOffset();
        GetStreamSys()->MONITOR_Create(static_cast<int>(timeLeft), MUSIC_CALLBACK1(MUSIC_BeatCallback), mSongInstance, offset, beat,
                                      static_cast<int>(beatLength), 0);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_StartLoopBank__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_StartLoopBank()
{
    if (!mSongInstance) {
        return 0;
    }
    mSongInstance->mTransitioning = 1;
    int result = 0;
    if (mSongInstance->mLoopBankState == 1) {
        int bank = mSongInstance->mBank;
        cBankManager* banks = GetBankManager();
        bool loaded = banks->mBank[bank].mBankStatus == USED;
        if (loaded) {
            PATH_loadsubbank(0x11000002, 0, banks->mBank[bank].mBankHandle);
            mSongInstance->mLoopBankState = 2;
            result = 1;
        }
    } else if (mSongInstance->mLoopBankState == 2) {
        result = 1;
    }
    return result;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_RequestLoopBank__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_RequestLoopBank()
{
    if (mSongInstance) {
        mSongInstance->mLoopBankRequested = 1;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_IsTransitioning__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_IsTransitioning()
{
    if (!mSongInstance) {
        return 0;
    }
    return mSongInstance->mTransitioning;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_ClearBeatMonitor__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_ClearBeatMonitor()
{
    if (mSongInstance) {
        mSongInstance->mTransitioning = 0;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_GetVolume__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_GetVolume()
{
    return mSongInstance ? mSongInstance->mVolume : 0;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_BeatMonitorCallback__9cMusicSysR11cControllerP16cMonitorInstance);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_BeatMonitorCallback(cController& controller, cMonitorInstance* instance)
{
    cMusicStream* stream = mSongInstance;
    switch (GetStreamSys()->mBank[stream->mBank].mBankStatus) {
        case USED:
            MUSIC_QueueBeat(stream);
            break;
        case LOADING:
            return 0;
        case EMPTY:
            break;
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_LoopBankFreeCallback__9cMusicSysR11cControllerP16cMonitorInstance);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_LoopBankFreeCallback(cController& controller, cMonitorInstance* instance)
{
    int bank = mSongInstance->mBank;
    if (GetBankManager()->BANK_InUse(bank)) {
        return 0;
    }
    mSongInstance->mTransitioning = 0;
    return 1;
}
#endif

INCLUDE_ASM("sound/musicsys", GetDuckToLoops__12cMusicStream);
#ifdef SKIP_ASM
int cMusicStream::GetDuckToLoops()
{
    return Song->mDuckToLoops;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_GetDuckToLoops__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_GetDuckToLoops()
{
    if (mSongPlaying && mSongInstance) {
        return mSongInstance->GetDuckToLoops();
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/musicsys", GetSEDValue__12cMusicStream);
#ifdef SKIP_ASM
int cMusicStream::GetSEDValue()
{
    return Song->mSEDValue;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_GetSEDValue__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_GetSEDValue()
{
    if (mSongPlaying && mSongInstance) {
        return mSongInstance->GetSEDValue();
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_GetSongSEDValue__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_GetSongSEDValue()
{
    return mSongConfigurations[CurrentSong]->mSEDValue;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_GetTimeToNextBeat__9cMusicSys);
#ifdef SKIP_ASM
float cMusicSys::MUSIC_GetTimeToNextBeat()
{
    if (!mSongPlaying) {
        return 0.0f;
    }
    SNDSYS_entercritical();
    float time = mSongInstance->GetTimeToNextBeat();
    SNDSYS_leavecritical();
    return time;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_PlayPreview__FPvi);
#ifdef SKIP_ASM
void MUSIC_PlayPreview(void* music, int song)
{
    cMusicSys* sys = static_cast<cMusicSys*>(music);
    if (sys->mSongConfigurations[song]->mPreview >= 0) {
        sys->MUSIC_Event(sys->mSongConfigurations[song]->mPreview);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", SetStreamVolume__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::SetStreamVolume(int value)
{
    if (mSongPlaying && mSongInstance) {
        mSongInstance->mState = value;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_GetState__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_GetState()
{
    if (mSongPlaying && mSongInstance) {
        return mSongInstance->mState;
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_SetState__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_SetState(int value)
{
    if (mSongInstance) {
        mSongInstance->mHoldEvents = value;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_LoadFile__9cMusicSysPCci);
#ifdef SKIP_ASM
void cMusicSys::MUSIC_LoadFile(const char* name, int sync)
{
    if (FileHandle) {
        ASYNCFILE_cancel(FileHandle);
        ASYNCFILE_release(FileHandle, 0, 0);
    }
    if (!sync) {
        FileHandle = ASYNCFILE_loadat(name, reinterpret_cast<void*>(mMPFFile), 0x6400);
    } else {
        FILE_loadat(name, reinterpret_cast<void*>(mMPFFile), 0x6400);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", MUSIC_IsFileLoaded__9cMusicSysi);
#ifdef SKIP_ASM
int cMusicSys::MUSIC_IsFileLoaded(int force)
{
    if (force) {
        return 1;
    }
    if (FileHandle && ASYNCFILE_getstatus(FileHandle) == 1) {
        return 1;
    }
    return 0;
}
#endif

INCLUDE_ASM("sound/musicsys", GetMPFFile__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::GetMPFFile()
{
    return mMPFFile;
}
#endif

INCLUDE_RODATA("sound/musicsys", D_004833E0);

INCLUDE_RODATA("sound/musicsys", D_004833F0);

INCLUDE_RODATA("sound/musicsys", D_00483408);

INCLUDE_RODATA("sound/musicsys", D_00483420);

INCLUDE_RODATA("sound/musicsys", D_00483430);

INCLUDE_RODATA("sound/musicsys", D_00483448);

INCLUDE_RODATA("sound/musicsys", D_00483458);

INCLUDE_RODATA("sound/musicsys", D_00483470);

INCLUDE_RODATA("sound/musicsys", D_00483480);

INCLUDE_RODATA("sound/musicsys", D_00483490);

INCLUDE_RODATA("sound/musicsys", D_004834A0);

INCLUDE_RODATA("sound/musicsys", D_004834B0);

INCLUDE_RODATA("sound/musicsys", D_004834C0);

INCLUDE_RODATA("sound/musicsys", D_004834D0);

INCLUDE_RODATA("sound/musicsys", D_004834E0);

INCLUDE_RODATA("sound/musicsys", D_004834F0);

INCLUDE_RODATA("sound/musicsys", D_00483500);

INCLUDE_RODATA("sound/musicsys", D_00483510);

INCLUDE_RODATA("sound/musicsys", D_00483520);

INCLUDE_RODATA("sound/musicsys", D_00483530);

INCLUDE_RODATA("sound/musicsys", D_00483540);

INCLUDE_RODATA("sound/musicsys", D_00483550);

INCLUDE_RODATA("sound/musicsys", D_00483560);

INCLUDE_ASM("sound/musicsys", MUSIC_IsCurrentSongActive__9cMusicSys);
#ifdef SKIP_ASM
unsigned long cMusicSys::MUSIC_IsCurrentSongActive()
{
    return (PlayedSongMask >> CurrentSong) & 1;
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
const char* kpTriggerInfoFilename = "data/config/watrig.adl";
#endif

#ifdef SKIP_ASM
// Defined at the end of the file, after the functions that read it: defined above them, GCC sees the
// initialiser and compiles them differently (the linked build takes the data from the asm piece).
const char* kpMusicConfigFilename = "data/config/music.inf";
#endif
