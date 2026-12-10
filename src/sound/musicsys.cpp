#include "common.h"
#include "snd.h"
#include "asyncfile.h"
#include "sound/musicsys.h"
#include "sound/ssxaudio.h"
#include "sound/soundsys.h"
#include "sound/streamsys.h"
#include "sound/bankmanager.h"
#include "filesys.h"
#include "stdio.h"
#include "string.h"
#include "eamath.h"
#include "sound/fileparser.h"

extern float D_004A3508; // the music volume scale (see sound/ssxAudio)
extern const char D_004A3588[]; // "%s%s%s" (see sound/ssxAudio)
extern const char D_004A3590[]; // "data/"
extern const char D_004A3570[]; // "GLOBAL" (see sound/ssxAudio)
extern char D_004A35A8[]; // "" (see sound/ssxAudio)
extern const char* D_004A37E8; // "data/config/music.inf", the song list cMusicSys reads

// The monitor callbacks are cController members; cMusicSys sits at 0x118 in cController, and the retail
// member-pointer constants have that delta.
#define MUSIC_CALLBACK(method) \
    static_cast<int (cController::*)(cController&, cMonitorInstance*)>(&cMusicSys::method)

INCLUDE_ASM("sound/musicsys", func_002B1780__FP11SNDPLAYOPTSiiPci);
#ifdef SKIP_ASM
int func_002B1780(SNDPLAYOPTS* opts, int requests, int priority, char* buffer, int size)
{
    gMusicSys->OPTS_Open();
    *gMusicSys->OPTS_Current() = *opts;
    gMusicSys->STREAM_CreateInstance(2, 0, buffer, size, requests, priority);
    gMusicSys->OPTS_Close();
    return gMusicSys->STREAM_GetHandle(2);
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B1A70__Fv);
#ifdef SKIP_ASM

// Purges music stream 2.
void func_002B1A70()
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

INCLUDE_ASM("sound/musicsys", func_002B1B98__FPCcT0P18cSongConfigurationP8cMonitorScPfii);
#ifdef SKIP_ASM
tUnknownMusicStream* func_002B1B98(const char* path, const char* name, cSongConfiguration* song, cMonitor* monitor,
                                   signed char volume, float* volControl, int bank, int load)
{
    return new ("SongInstance", 0, 0) tUnknownMusicStream(path, name, song, monitor, volume, volControl, bank, load);
}
#endif

INCLUDE_ASM("sound/musicsys", __19tUnknownMusicStreamPCcT1P18cSongConfigurationP8cMonitorScPfii);
#ifdef SKIP_ASM
// monitor is the music system bank manager (cMusicSys::func_002B3838 passes GetBankManager()): its current play
// options are scaled by the song volume and copied for the streams. Unknown60 is "data/audio/music.big" (or
// music2.big) followed by path.
tUnknownMusicStream::tUnknownMusicStream(const char* path, const char* name, cSongConfiguration* song,
                                         cMonitor* monitor, signed char volume, float* volControl, int bank, int load)
    : Unknown1C(-1), Unknown24(0), Unknown28(0), Unknown2C(0), Unknown30(-1), Unknown34(bank), Unknown38(0),
      Unknown3C(volControl), Unknown40(volume), Unknown48(0), Unknown4C(0), Unknown50(0), Unknown54(1), Unknown58(-1),
      Unknown5C(0)
{
    Unknown44 = monitor->OPTS_Current()->lowpasscutoff;
    Unknown24 = new ("PathfinderStream", 0, 0) char[0x37000];
    Unknown28 = new ("PathfinderOverlay", 0, 0) char[func_003D3058(1, 0)];
    monitor->OPTS_ScaleVol(song->mPathLevel * 0.01f);
    if (song->mSongBig == 1) {
        sprintf(Unknown60, D_004A3588, D_004A3590, "audio/music.big", path);
    } else {
        sprintf(Unknown60, D_004A3588, D_004A3590, "audio/music2.big", path);
    }
    Song = song;
    Unknown04 = *monitor->OPTS_Current();
    char buf[0x100];
    sprintf(buf, "%s%s", Unknown60, song->mPathData);
    gMusicSys->func_002B4A20(buf, load);
    if (load) {
        func_002B21E0(1);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", _$_19tUnknownMusicStream);
#ifdef SKIP_ASM
tUnknownMusicStream::~tUnknownMusicStream()
{
    gMusicSys->GetStreamSys()->ASYNCSYS_Cancel(Unknown34);
    func_003D2A68(0x11000001);
    if (static_cast<int>(Song->mNumBankData) > 0) {
        func_003D2A68(0x11000002);
    }
    delete[] Unknown24;
    delete[] Unknown28;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B2018__19tUnknownMusicStream);
#ifdef SKIP_ASM
void tUnknownMusicStream::func_002B2018()
{
    SNDSYS_entercritical();
    int handle = func_002B2488();
    if (handle >= 0) {
        SNDSTRM_pitchmult(handle, 0);
    }
    SNDSYS_leavecritical();
    func_003D1038(0x11000002, 1);
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B2070__19tUnknownMusicStream);
#ifdef SKIP_ASM
void tUnknownMusicStream::func_002B2070()
{
    SNDSYS_entercritical();
    int handle = func_002B2488();
    if (handle >= 0) {
        SNDSTRM_pitchmult(handle, 0x1000);
    }
    SNDSYS_leavecritical();
    func_003D1038(0x11000002, 0);
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B20C8__19tUnknownMusicStreamii);
#ifdef SKIP_ASM
void tUnknownMusicStream::func_002B20C8(int value, int force)
{
    if (Unknown5C == 0 || force) {
        if (Unknown2C) {
            func_003D16F0(-1, static_cast<short>(value));
        } else if (Unknown30 == -1) {
            Unknown30 = value;
        }
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B2120__19tUnknownMusicStream);
#ifdef SKIP_ASM
void tUnknownMusicStream::func_002B2120()
{
    func_003D0D70(0x11000001);
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B2140__19tUnknownMusicStream);
#ifdef SKIP_ASM
void tUnknownMusicStream::func_002B2140()
{
    func_003D15C8(0x11000001);
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B2160__19tUnknownMusicStreami);
#ifdef SKIP_ASM
void tUnknownMusicStream::func_002B2160(int value)
{
    if (value > 0xFFFF) {
        value = 0xFFFF;
    }
    if (value < 0) {
        value = 0;
    }
    if (value != Unknown44) {
        SNDSYS_entercritical();
        int handle = func_002B2488();
        if (handle >= 0) {
            Unknown44 = value;
            SNDSTRM_lowpass(handle, value);
        }
        SNDSYS_leavecritical();
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B21E0__19tUnknownMusicStreami);
#ifdef SKIP_ASM
// The per-frame update: the first call (once the bank is ready) starts loading the song's MUSDATA and LOOPDATA
// streams; later ones set the stream volume from the song, the path and the channel.
void tUnknownMusicStream::func_002B21E0(int value)
{
    if (Unknown2C == 0) {
        if (gMusicSys->func_002B4AA0(value)) {
            Unknown2C = 1;
            char path[0x100];
            func_003D2350(gMusicSys->func_002B4AE8());
            sprintf(path, "%s%s", Unknown60, Song->mMusData);
            Unknown1C =
                func_003D25F0(0x11000001, path, 500, &Unknown04, 2, 0x96, Unknown24, 0x37000);
            if (static_cast<int>(Song->mNumBankData) > 0) {
                sprintf(path, "%s%s", Unknown60, Song->mLoopData[0]);
                Unknown20 =
                    func_003D25F0(0x11000002, path, 10, &Unknown04, 1, 0, Unknown28, 0x6A400);
            }
            if (Unknown30 != -1) {
                func_002B20C8(Unknown30, 1);
                Unknown30 = -1;
            }
        }
    } else {
        func_002B2160(Song->mLowPass);
        if (Unknown48 == 0 && Unknown54 != 0) {
            float volume;
            if (Unknown3C) {
                volume = Unknown40 * 0.01f * Song->mPathLevel * *Unknown3C;
            } else {
                volume = Unknown40 * 0.01f * Song->mPathLevel;
            }
            volume *= D_004A3508;
            SNDSYS_entercritical();
            int handle = func_002B2488();
            if (handle >= 0) {
                SNDSTRM_vol(handle,
                              static_cast<signed char>(static_cast<int>(EA::Math::fMax(EA::Math::fMin(volume, 127.0f), 0.0f))));
            }
            SNDSYS_leavecritical();
        }
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B23E8__19tUnknownMusicStreamSc);
#ifdef SKIP_ASM
void tUnknownMusicStream::func_002B23E8(signed char value)
{
    if (Unknown54) {
        func_003D5508(0x11000002, value);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B2418__19tUnknownMusicStreamf);
#ifdef SKIP_ASM
void tUnknownMusicStream::func_002B2418(float seconds)
{
    SNDSYS_entercritical();
    int handle = func_002B2488();
    if (handle >= 0) {
        SNDSTRM_autovol(handle, static_cast<int>(seconds * 1000.0f), 0);
    }
    SNDSYS_leavecritical();
    Unknown48 = 1;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B2488__19tUnknownMusicStream);
#ifdef SKIP_ASM
int tUnknownMusicStream::func_002B2488()
{
    int index = func_003D3030(0x11000001);
    if (index < 0) {
        return -1;
    }
    return *func_002ADFB0(index);
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B24C0__19tUnknownMusicStream);
#ifdef SKIP_ASM
int tUnknownMusicStream::func_002B24C0()
{
    return SoundSys->SndRand() % Song->mNumBankData;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B2500__19tUnknownMusicStream);
#ifdef SKIP_ASM
int tUnknownMusicStream::func_002B2500()
{
    unsigned int index = SoundSys->SndRand() % (Song->mPhrasesPerBank - 1);
    return index * Song->mPhraseAlign;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B2550__19tUnknownMusicStream);
#ifdef SKIP_ASM
int tUnknownMusicStream::func_002B2550()
{
    tUnknownStreamInfo info;
    func_003D11B8(0x11000001, &info);
    return info.Unknown24;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B2578__19tUnknownMusicStreamP20tUnknownStreamStatus);
#ifdef SKIP_ASM
int tUnknownMusicStream::func_002B2578(tUnknownStreamStatus* overhead)
{
    if (func_002B2488() >= 0) {
        return SNDSTRM_status(func_002B2488(), overhead);
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B25C8__19tUnknownMusicStreamP16SNDREQUESTSTATUS);
#ifdef SKIP_ASM
void tUnknownMusicStream::func_002B25C8(SNDREQUESTSTATUS* status)
{
    tUnknownStreamStatus overhead;
    func_002B2578(&overhead);
    SNDSTRM_requeststatus(overhead.CurrentRequest, status);
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B2600__19tUnknownMusicStream);
#ifdef SKIP_ASM
float tUnknownMusicStream::func_002B2600()
{
    SNDREQUESTSTATUS status;
    func_002B25C8(&status);
    if (status.state == 2) {
        return status.currenttime;
    }
    return 0.0f;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B2640__19tUnknownMusicStream);
#ifdef SKIP_ASM
float tUnknownMusicStream::func_002B2640()
{
    SNDREQUESTSTATUS status;
    func_002B25C8(&status);
    if (status.state == 2) {
        return status.timetoend;
    }
    return func_002B26B8();
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B2690__19tUnknownMusicStream);
#ifdef SKIP_ASM
float tUnknownMusicStream::func_002B2690()
{
    return 60.0f / Song->mBPM * 1000.0f;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B26B8__19tUnknownMusicStream);
#ifdef SKIP_ASM
float tUnknownMusicStream::func_002B26B8()
{
    return func_002B2690() * Song->mBeatsPerMeasure * Song->mMeasuresPerBar;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B26F8__19tUnknownMusicStream);
#ifdef SKIP_ASM
float tUnknownMusicStream::func_002B26F8()
{
    return func_002B2640();
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B2718__19tUnknownMusicStream);
#ifdef SKIP_ASM
float tUnknownMusicStream::func_002B2718()
{
    float beat = func_002B2690();
    return beat - fmodf(func_002B2600(), func_002B2690());
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B2778__19tUnknownMusicStream);
#ifdef SKIP_ASM
int tUnknownMusicStream::func_002B2778()
{
    return static_cast<int>(func_002B2600() / func_002B2690());
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B27C0__19tUnknownMusicStreamP12cBankManager);
#ifdef SKIP_ASM
int tUnknownMusicStream::func_002B27C0(cBankManager* banks)
{
    if (!Unknown4C) {
        if (!banks->BANK_InUse(Unknown34)) {
            return 0;
        }
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B2850__19tUnknownMusicStreamP9cMusicSys);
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

void tUnknownMusicStream::func_002B2850(cMusicSys* sys)
{
    setDelayCount(sys->GetBankManager(), Song->mDelayCount);
    setDelayFeedback(sys->GetBankManager(), Song->mDelayFeedback);
    setDelayTime(sys->GetBankManager(), Song->mDelayTime);
}
#endif

INCLUDE_ASM("sound/musicsys", __9cMusicSysiii14eSOUNDDEF_MODE);
#ifdef SKIP_ASM
// 99.28%, equivalent: register allocation only (see docs/problematic_functions.md).
// Reads the song list from data/config/music.inf: the GLOBAL section's BASEPATH, then one cSongConfiguration per
// other section (up to 64), with its display title, artist and album, front-end flag and categories.
// An inline test keeps the constructor from holding the constant 1 in a saved register.
static inline bool func_unknownIsSame(int value, const int& other)
{
    return value == other;
}

cMusicSys::cMusicSys(int maxBanks, int numStreams, eSOUNDDEF_MODE mode)
    : cSoundSys(mode), cBankManager(maxBanks, mode), cStreamSys(maxBanks, numStreams, mode)
{
    mNumSongs = 0;
    mNumActiveSongs = 0;
    mNumFESongs = 0;
    CurrentSong = 0;
    PlayedSongMask = 0;
    Unknown408 = 0;
    Unknown418 = 0;
    FileHandle = 0;
    Unknown543C = 0;
    gMusicSys = this;
    Unknown5434 = reinterpret_cast<int>(new ("MPF data file", 0, 0) char[0x6400]);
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

    FileParser parser(D_004A37E8, 0x100);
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
        PlayedSongMask |= 1L << mNumSongs;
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
                if (func_unknownIsSame(addToFE, 1)) {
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
    if (Unknown5434) {
        delete[] reinterpret_cast<char*>(Unknown5434);
    }
    if (Unknown408) {
        delete Unknown408;
    }
    gMusicSys = 0;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B35A0__9cMusicSysPCciPfi);
#ifdef SKIP_ASM
// Plays a song (func_002B3838) under its own play-options level, with the given volume control.
void cMusicSys::func_002B35A0(const char* name, int bank, float* volControl, int load)
{
    GetBankManager()->OPTS_Open();
    GetBankManager()->OPTS_VolControl(volControl);
    func_002B3838(name, bank, load);
    GetBankManager()->OPTS_Close();
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B3838__9cMusicSysPCcii);
#ifdef SKIP_ASM
// Starts the named song (or the current one) as a stream, with the volume the play options hold.
// The g++ <? and >? operators give retail's min.s/max.s clamp; passing this as the monitor avoids a null check.
void cMusicSys::func_002B3838(const char* name, int bank, int load)
{
    func_002B3AC0();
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
        Unknown408 = func_002B1B98(mBasePath, name, mSongConfigurations[i], this, volume, volControl, bank, load);
    } else {
        Unknown408 = func_002B1B98(mBasePath, SongNames[CurrentSong], mSongConfigurations[CurrentSong], this, volume, volControl,
                                   bank, load);
    }
    func_002B43D8();
    Unknown41C = -1;
    Unknown418 = 1;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B3A70__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_002B3A70()
{
    if (Unknown408) {
        Unknown408->func_002B2018();
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B3A98__FPv);
#ifdef SKIP_ASM
void func_002B3A98(void* music)
{
    cMusicSys* sys = static_cast<cMusicSys*>(music);
    if (sys->Unknown408) {
        sys->Unknown408->func_002B2070();
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B3AC0__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_002B3AC0()
{
    GetStreamSys()->MONITOR_DestroyAll(MUSIC_CALLBACK(func_002B4740));
    GetStreamSys()->MONITOR_DestroyAll(MUSIC_CALLBACK(func_002B4540));
    GetStreamSys()->MONITOR_DestroyAll(MUSIC_CALLBACK(func_002B47C0));
    if (Unknown408) {
        GetStreamSys()->ASYNCSYS_Cancel(Unknown408->Unknown34);
        GetStreamSys()->BANK_UnLoad(Unknown408->Unknown34);
    }
    func_002B3A98(this);
    Unknown418 = 0;
    delete Unknown408;
    Unknown408 = 0;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B3B88__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::func_002B3B88(int value)
{
    if (Unknown418 && Unknown408) {
        Unknown408->func_002B20C8(value, 0);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B3BC0__9cMusicSysi);
#ifdef SKIP_ASM
int cMusicSys::func_002B3BC0(int value)
{
    int changed = 0;
    if (Unknown418 && value != Unknown41C) {
        unknownSlot3(value);
        Unknown41C = value;
        changed = 1;
    }
    return changed;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B3C28__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::func_002B3C28(int unused)
{
    if (Unknown418 && Unknown408) {
        Unknown408->func_002B2120();
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B3C60__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_002B3C60()
{
    if (Unknown418 && Unknown408) {
        Unknown408->func_002B2140();
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B3C98__9cMusicSysSc);
#ifdef SKIP_ASM
void cMusicSys::func_002B3C98(signed char value)
{
    if (Unknown418 && Unknown408) {
        Unknown408->Unknown40 = value;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B3CC0__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::func_002B3CC0(int value)
{
    if (Unknown408) {
        Unknown408->Unknown54 = value;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B3CD8__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::func_002B3CD8(int value)
{
    if (Unknown418 && Unknown408) {
        Unknown408->func_002B2160(value);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B3D10__9cMusicSysSc);
#ifdef SKIP_ASM
void cMusicSys::func_002B3D10(signed char value)
{
    if (Unknown418 && Unknown408) {
        Unknown408->func_002B23E8(value);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B3D48__9cMusicSysf);
#ifdef SKIP_ASM
void cMusicSys::func_002B3D48(float seconds)
{
    if (Unknown418 && Unknown408) {
        Unknown408->func_002B2418(seconds);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B3D80__9cMusicSysScf);
#ifdef SKIP_ASM
void cMusicSys::func_002B3D80(signed char value, float seconds)
{
    if (Unknown408 && value != Unknown408->Unknown40) {
        int current = Unknown408->Unknown40;
        int delta = (value - current) / 25;
        Unknown414 = value;
        Unknown410 = current;
        Unknown40C = delta / seconds;
        GetStreamSys()->MONITOR_Create(40, MUSIC_CALLBACK(func_002B3E20), 0, 0, 0, 0, 0);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B3E20__9cMusicSysR11cControllerP16cMonitorInstance);
#ifdef SKIP_ASM
int cMusicSys::func_002B3E20(cController& controller, cMonitorInstance* instance)
{
    float step = Unknown40C;
    Unknown410 += step;
    if ((step > 0.0f && Unknown410 < Unknown414) || (step < 0.0f && Unknown410 > Unknown414)) {
        Unknown408->SetUnknown40(static_cast<int>(Unknown410));
        return 0;
    }
    Unknown408->SetUnknown40(Unknown414);
    return 1;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B3EB0__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_002B3EB0()
{
    PlayedSongMask = 0;
    mNumActiveSongs = 0;
    for (int i = 0; i < 5; i++) {
        GroupPlayCounts[i] = 0;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B3EE8__9cMusicSysPCc);
#ifdef SKIP_ASM
// Marks the first song whose name contains the text as played.
void cMusicSys::func_002B3EE8(const char* song)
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

INCLUDE_ASM("sound/musicsys", func_002B3FE8__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::func_002B3FE8(int song)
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

INCLUDE_ASM("sound/musicsys", func_002B4068__9cMusicSys);
#ifdef SKIP_ASM
long cMusicSys::func_002B4068()
{
    return PlayedSongMask;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B4070__9cMusicSysUl);
#ifdef SKIP_ASM
void cMusicSys::func_002B4070(unsigned long songs)
{
    func_002B3EB0();
    for (int i = 0; i < mNumFESongs; i++) {
        if (static_cast<int>((songs >> i) & 1)) {
            func_002B3FE8(i);
        }
    }
    func_002B4060();
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B40F0__9cMusicSysi);
#ifdef SKIP_ASM
char* cMusicSys::func_002B40F0(int song)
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

INCLUDE_ASM("sound/musicsys", func_002B4120__9cMusicSysi);
#ifdef SKIP_ASM
char* cMusicSys::func_002B4120(int song)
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

INCLUDE_ASM("sound/musicsys", func_002B4150__9cMusicSysi);
#ifdef SKIP_ASM
char* cMusicSys::func_002B4150(int song)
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

INCLUDE_ASM("sound/musicsys", func_002B4180__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::func_002B4180(int count)
{
    CurrentSong = -1;
    func_002B42B8(0, 0);
    for (int i = 0; i < count; i++) {
        func_002B42B8(0, 0);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B41E8__9cMusicSysii);
#ifdef SKIP_ASM
void cMusicSys::func_002B41E8(int a, int group)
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

INCLUDE_ASM("sound/musicsys", func_002B42B8__9cMusicSysii);
#ifdef SKIP_ASM
void cMusicSys::func_002B42B8(int a, int group)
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

INCLUDE_ASM("sound/musicsys", func_002B4388__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_002B4388()
{
    if (Unknown408) {
        Unknown408->func_002B21E0(0);
        if (Unknown408->Unknown50) {
            func_002B4620();
        }
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B43D8__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_002B43D8()
{
    tUnknownMusicStream* stream = Unknown408;
    if (stream) {
        int bank = stream->Unknown34;
        if (stream->Song->mNumBankData) {
            int index = stream->func_002B24C0();
            char path[256];
            sprintf(path, "%s%s", Unknown408->Unknown60, Unknown408->Song->mLoopData[index]);
            GetStreamSys()->BANK_AsyncLoad(bank, path, 0x100);
            Unknown408->Unknown38 = 1;
        }
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B4470__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_002B4470()
{
    if (Unknown408 && !Unknown408->Unknown4C) {
        Unknown408->Unknown4C = 1;
        GetStreamSys()->MONITOR_Create(0, MUSIC_CALLBACK(func_002B4740), 0, 0, 0, 0, 0);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B44D8__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_002B44D8()
{
    if (Unknown408) {
        GetStreamSys()->MONITOR_DestroyAll(MUSIC_CALLBACK(func_002B4740));
        GetStreamSys()->MONITOR_DestroyAll(MUSIC_CALLBACK(func_002B4540));
        func_002B4708();
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B4540__9cMusicSysR11cControllerP16cMonitorInstance);
#ifdef SKIP_ASM
int cMusicSys::func_002B4540(cController& controller, cMonitorInstance* instance)
{
    return unknownSlot1(controller);
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B4568__9cMusicSysP19tUnknownMusicStream);
#ifdef SKIP_ASM
void cMusicSys::func_002B4568(tUnknownMusicStream* stream)
{
    if (Unknown408) {
        float beatLength = stream->func_002B2690();
        float timeLeft = stream->func_002B2718();
        int beat = stream->func_002B2778() + 1;
        int offset = stream->func_002B2500();
        GetStreamSys()->MONITOR_Create(static_cast<int>(timeLeft), MUSIC_CALLBACK(func_002B4540), Unknown408, offset, beat,
                                      static_cast<int>(beatLength), 0);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B4620__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::func_002B4620()
{
    if (!Unknown408) {
        return 0;
    }
    Unknown408->Unknown4C = 1;
    int result = 0;
    if (Unknown408->Unknown38 == 1) {
        int bank = Unknown408->Unknown34;
        cBankManager* banks = GetBankManager();
        bool loaded = banks->mBank[bank].mBankStatus == 1;
        if (loaded) {
            func_003D2DF8(0x11000002, 0, banks->mBank[bank].mBankHandle);
            Unknown408->Unknown38 = 2;
            result = 1;
        }
    } else if (Unknown408->Unknown38 == 2) {
        result = 1;
    }
    return result;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B46D0__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_002B46D0()
{
    if (Unknown408) {
        Unknown408->Unknown50 = 1;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B46E8__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::func_002B46E8()
{
    if (!Unknown408) {
        return 0;
    }
    return Unknown408->Unknown4C;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B4708__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_002B4708()
{
    if (Unknown408) {
        Unknown408->Unknown4C = 0;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B4720__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::func_002B4720()
{
    return Unknown408 ? Unknown408->Unknown40 : 0;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B4740__9cMusicSysR11cControllerP16cMonitorInstance);
#ifdef SKIP_ASM
int cMusicSys::func_002B4740(cController& controller, cMonitorInstance* instance)
{
    tUnknownMusicStream* stream = Unknown408;
    switch (GetStreamSys()->mBank[stream->Unknown34].mBankStatus) {
        case 1:
            func_002B4568(stream);
            break;
        case 2:
            return 0;
        case 0:
            break;
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B47C0__9cMusicSysR11cControllerP16cMonitorInstance);
#ifdef SKIP_ASM
int cMusicSys::func_002B47C0(cController& controller, cMonitorInstance* instance)
{
    int bank = Unknown408->Unknown34;
    if (GetBankManager()->BANK_InUse(bank)) {
        return 0;
    }
    Unknown408->Unknown4C = 0;
    return 1;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B4868__19tUnknownMusicStream);
#ifdef SKIP_ASM
int tUnknownMusicStream::func_002B4868()
{
    return Song->mDuckToLoops;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B4878__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::func_002B4878()
{
    if (Unknown418 && Unknown408) {
        return Unknown408->func_002B4868();
    }
    return 1;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B48B8__19tUnknownMusicStream);
#ifdef SKIP_ASM
int tUnknownMusicStream::func_002B48B8()
{
    return Song->mSEDValue;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B48C8__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::func_002B48C8()
{
    if (Unknown418 && Unknown408) {
        return Unknown408->func_002B48B8();
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B4908__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::func_002B4908()
{
    return mSongConfigurations[CurrentSong]->mSEDValue;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B4920__9cMusicSys);
#ifdef SKIP_ASM
float cMusicSys::func_002B4920()
{
    if (!Unknown418) {
        return 0.0f;
    }
    SNDSYS_entercritical();
    float time = Unknown408->func_002B2718();
    SNDSYS_leavecritical();
    return time;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B4978__FPvi);
#ifdef SKIP_ASM
void func_002B4978(void* music, int song)
{
    cMusicSys* sys = static_cast<cMusicSys*>(music);
    if (sys->mSongConfigurations[song]->mPreview >= 0) {
        sys->unknownSlot3(sys->mSongConfigurations[song]->mPreview);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B49C0__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::func_002B49C0(int value)
{
    if (Unknown418 && Unknown408) {
        Unknown408->Unknown58 = value;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B49E0__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::func_002B49E0()
{
    if (Unknown418 && Unknown408) {
        return Unknown408->Unknown58;
    }
    return -1;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B4A08__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::func_002B4A08(int value)
{
    if (Unknown408) {
        Unknown408->Unknown5C = value;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B4A20__9cMusicSysPCci);
#ifdef SKIP_ASM
void cMusicSys::func_002B4A20(const char* name, int sync)
{
    if (FileHandle) {
        ASYNCFILE_cancel(FileHandle);
        ASYNCFILE_release(FileHandle, 0, 0);
    }
    if (!sync) {
        FileHandle = ASYNCFILE_loadat(name, reinterpret_cast<void*>(Unknown5434), 0x6400);
    } else {
        FILE_loadat(name, reinterpret_cast<void*>(Unknown5434), 0x6400);
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B4AA0__9cMusicSysi);
#ifdef SKIP_ASM
int cMusicSys::func_002B4AA0(int force)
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

INCLUDE_ASM("sound/musicsys", func_002B4AE8__9cMusicSys);
#ifdef SKIP_ASM
int cMusicSys::func_002B4AE8()
{
    return Unknown5434;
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

INCLUDE_ASM("sound/musicsys", func_002B4AF0__9cMusicSys);
#ifdef SKIP_ASM
unsigned long cMusicSys::func_002B4AF0()
{
    return (PlayedSongMask >> CurrentSong) & 1;
}
#endif

