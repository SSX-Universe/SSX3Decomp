#include "common.h"
#include "asyncfile.h"
#include "sound/musicsys.h"
#include "sound/soundsys.h"
#include "sound/streamsys.h"

INCLUDE_ASM("sound/musicsys", func_002B1A98);

INCLUDE_ASM("sound/musicsys", func_002B1B68);

INCLUDE_ASM("sound/musicsys", func_002B1B98);

INCLUDE_ASM("sound/musicsys", func_002B1C50);

INCLUDE_ASM("sound/musicsys", func_002B1F78);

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

INCLUDE_ASM("sound/musicsys", func_002B2160__19tUnknownMusicStream);

INCLUDE_ASM("sound/musicsys", func_002B21E0__19tUnknownMusicStreami);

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
        func_003B7EB0(handle, static_cast<int>(seconds * 1000.0f), 0);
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
    return D_004A377C->SndRand() % Song->Unknown40;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B2500__19tUnknownMusicStream);
#ifdef SKIP_ASM
int tUnknownMusicStream::func_002B2500()
{
    unsigned int index = D_004A377C->SndRand() % (Song->Unknown6C - 1);
    return index * Song->Unknown74;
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
        return func_003B7B48(func_002B2488(), overhead);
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
    return 60.0f / Song->Unknown90 * 1000.0f;
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B26B8__19tUnknownMusicStream);
#ifdef SKIP_ASM
float tUnknownMusicStream::func_002B26B8()
{
    return func_002B2690() * Song->Unknown64 * Song->Unknown68;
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

INCLUDE_ASM("sound/musicsys", func_002B27C0);

INCLUDE_ASM("sound/musicsys", func_002B2850__19tUnknownMusicStreamP9cMusicSys);

INCLUDE_ASM("sound/musicsys", func_002B28C0);

INCLUDE_ASM("sound/musicsys", func_002B3398);

INCLUDE_ASM("sound/musicsys", func_002B35A0);

INCLUDE_ASM("sound/musicsys", func_002B3838);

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

INCLUDE_ASM("sound/musicsys", func_002B3AC0__9cMusicSys);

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

INCLUDE_ASM("sound/musicsys", func_002B3CD8__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_002B3CD8()
{
    if (Unknown418 && Unknown408) {
        Unknown408->func_002B2160();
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

INCLUDE_ASM("sound/musicsys", func_002B3D80);

INCLUDE_ASM("sound/musicsys", func_002B3E20);

INCLUDE_ASM("sound/musicsys", func_002B3EB0__9cMusicSys);
#ifdef SKIP_ASM
void cMusicSys::func_002B3EB0()
{
    PlayedSongMask = 0;
    NumPlayedSongs = 0;
    for (int i = 0; i < 5; i++) {
        GroupPlayCounts[i] = 0;
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B3EE8);

INCLUDE_ASM("sound/musicsys", func_002B3FE8__9cMusicSysi);
#ifdef SKIP_ASM
void cMusicSys::func_002B3FE8(int song)
{
    if (NumPlayedSongs < 0x40) {
        PlayedSongMask |= 1L << song;
        NumPlayedSongs++;
        for (int i = 0; i < 5; i++) {
            if (SongGroups[song][i]) {
                GroupPlayCounts[i]++;
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B4060__Fv);
#ifdef SKIP_ASM
void func_002B4060()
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

INCLUDE_ASM("sound/musicsys", func_002B4070);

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
    return DisplaySongName[song];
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
    return DisplaySongArtist[song];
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
    return DisplaySongAlbum[song];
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

INCLUDE_ASM("sound/musicsys", func_002B41E8);

INCLUDE_ASM("sound/musicsys", func_002B42B8__9cMusicSysii);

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

INCLUDE_ASM("sound/musicsys", func_002B43D8);

INCLUDE_ASM("sound/musicsys", func_002B4470);

INCLUDE_ASM("sound/musicsys", func_002B44D8);

INCLUDE_ASM("sound/musicsys", func_002B4540__9cMusicSysi);
#ifdef SKIP_ASM
int cMusicSys::func_002B4540(int value)
{
    return unknownSlot1(value);
}
#endif

INCLUDE_ASM("sound/musicsys", func_002B4568);

INCLUDE_ASM("sound/musicsys", func_002B4620__9cMusicSys);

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

INCLUDE_ASM("sound/musicsys", func_002B4740);

INCLUDE_ASM("sound/musicsys", func_002B47C0);

INCLUDE_ASM("sound/musicsys", func_002B4868__19tUnknownMusicStream);
#ifdef SKIP_ASM
int tUnknownMusicStream::func_002B4868()
{
    return Song->Unknown94;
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
    return Song->Unknown98;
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
    return Songs[CurrentSong]->Unknown98;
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

INCLUDE_ASM("sound/musicsys", func_002B4A20);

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

