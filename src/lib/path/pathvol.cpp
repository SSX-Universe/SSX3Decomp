// EA PathFinder: pathvol. Official file name: GoldenEye: Rogue Agent's symbol table lists the PATH files as pathreal5,
// pathserv, pathsnd, pathbank, pathcontrol, pathdebug, pathinit, pathaction, pathtrack, pathvol, pathevent, author.cpp,
// pathnode, pathrand (NFL Street 2 and NFS Most Wanted have the same names); which functions belong to which file is
// from NFL Street 2's per-file source. GoldenEye names them .c but compiles them as C++ (PATH_control__FiUi, ...), so
// .cpp here. SSX 3's PATH is older: its link order differs (ours, by address: pathaction, pathcontrol, pathdebug,
// pathevent, pathinit, pathnode, pathserv, pathvol), and pathtrack, pathbank and pathrand have no run of their own
// (the track and bank functions are interleaved in pathinit and pathserv).
#include "common.h"
#include "lib/path/pathi.h"

// descriptive
static inline unsigned int hasBits(unsigned int a, unsigned int b)
{
    return a & b;
}

INCLUDE_ASM("lib/path/pathvol", PATH_volume__FiSc);
#ifdef SKIP_ASM
// Sets a volume percent (0..100) on the tracks a handle mask selects. Does nothing unless the path system is up and
// idle; a mask of -1 also stores it as the global volume scale.
void PATH_volume(int tracks, signed char scale)
{
    unsigned int mask = tracks;
    int i;
    int j;
    unsigned int id;
    if (inited == 0) {
        return;
    }
    if (pflock != 0) {
        return;
    }
    if (PATHI_switchproject(-1) == 0) {
        return;
    }
    if (scale > 100) {
        scale = 100;
    }
    if (scale < 0) {
        scale = 0;
    }
    if (mask == 0xFFFFFFFF) {
        volscale = scale;
    }
    for (i = 0; i < 4; i++) {
        if (pfstates[i].Map == 0) {
            continue;
        }
        id = pfstates[i].Handle;
        if (hasBits(id & 0xF0000000, mask) == 0) {
            continue;
        }
        if (hasBits(id & 0x0F000000, mask) == 0) {
            continue;
        }
        if (PATHI_switchproject(i) == 0) {
            continue;
        }
        for (j = 0; j < 24; j++) {
            PATHTRACK* track = pfstate->Tracks[j];
            if (track != 0 && (((mask >> j) ^ 1) & 1) == 0) {
                PATHI_volume(track, scale);
            }
        }
    }
    pflock = 0;
    pfstate = 0;
}
#endif

INCLUDE_ASM("lib/path/pathvol", PATH_fade__Fiii);
#ifdef SKIP_ASM
// Fades the tracks a handle mask selects to a volume over a time, with the project's fade type. Does nothing unless
// the path system is up and idle.
void PATH_fade(int tracks, int volume, int milliseconds)
{
    unsigned int mask = tracks;
    int i;
    int j;
    unsigned int id;
    if (inited == 0) {
        return;
    }
    if (pflock != 0) {
        return;
    }
    if (PATHI_switchproject(-1) == 0) {
        return;
    }
    for (i = 0; i < 4; i++) {
        if (pfstates[i].Map == 0) {
            continue;
        }
        id = pfstates[i].Handle;
        if (hasBits(id & 0xF0000000, mask) == 0) {
            continue;
        }
        if (hasBits(id & 0x0F000000, mask) == 0) {
            continue;
        }
        if (PATHI_switchproject(i) == 0) {
            continue;
        }
        for (j = 0; j < 24; j++) {
            PATHTRACK* track = pfstate->Tracks[j];
            if (track != 0 && (((mask >> j) ^ 1) & 1) == 0) {
                PATHI_fade(track, volume, milliseconds, pfstate->Fades[0].Type);
            }
        }
    }
    pflock = 0;
    pfstate = 0;
}
#endif

INCLUDE_ASM("lib/path/pathvol", PATH_sfxfade__Fiii);
#ifdef SKIP_ASM
// Sets the effect-send target of the tracks a handle mask selects, with the project's fade type. Does nothing unless
// the path system is up and idle. Clears the selection at the end.
void PATH_sfxfade(int tracks, int target, int milliseconds)
{
    unsigned int mask = tracks;
    int i, j;
    if (inited == 0)
        return;
    if (pflock != 0)
        return;
    if (PATHI_switchproject(-1) == 0)
        return;
    for (i = 0; i < 4; i++) {
        unsigned int id;
        if (pfstates[i].Map == 0)
            continue;
        id = pfstates[i].Handle;
        if (hasBits(id & 0xF0000000, mask) == 0)
            continue;
        if (hasBits(id & 0x0F000000, mask) == 0)
            continue;
        if (PATHI_switchproject(i) == 0)
            continue;
        for (j = 0; j < 24; j++) {
            PATHTRACK* track = pfstate->Tracks[j];
            if (track != 0 && (((mask >> j) ^ 1) & 1) == 0) {
                PATHI_setsfxfade(track, target, milliseconds, pfstate->Fades[0].Type);
            }
        }
    }
    pflock = 0;
    pfstate = 0;
}
#endif

INCLUDE_ASM("lib/path/pathvol", PATHI_finishfades__FUi);
#ifdef SKIP_ASM
// Settles the volume fades of the selected project's tracks in a mask, stopping tracks that faded to silence.
void PATHI_finishfades(unsigned int tracks)
{
    int i;
    PATHTRACK* track;
    int level;
    int target;
    for (i = 0; i < 0x18; i++) {
        track = pfstate->Tracks[i];
        if (track != 0 && (((tracks >> i) ^ 1) & 1) == 0 && track->Node >= 0) {
            level = track->Level * track->Volume / 100;
            target = track->FadeTo;
            if (target >= 0 && target * track->Volume / 100 != PATHI_getplayervolume(track->Sound)) {
                continue;
            }
            if (target >= 0 && track->FadeTo == 0) {
                pathxSND_stop(track->Sound);
                track->Node = -1;
            } else if (level >= 0) {
                pathxSND_setvolume(track->Sound, level);
            }
            track->FadeTo = -1;
        }
    }
}
#endif

INCLUDE_ASM("lib/path/pathvol", PATHI_setfadevolume__FP9PATHTRACK);
#ifdef SKIP_ASM
// Steps a track's volume fade: sets the volume along the project's fade curve, or the track's level once the fade
// has run out.
void PATHI_setfadevolume(PATHTRACK* track)
{
    struct {
        unsigned mode : 7;
        int neg : 1;
        unsigned mid : 8;
        unsigned dur : 16;
    } setting;
    float curve = -1.0f;
    float diff;
    float elapsed;
    float lowLevel;
    int pos;
    int none;
    unsigned sel;

    diff = (float)track->FadeTo - (float)track->FadeFrom;
    setting.dur = pfstate->Fades[0].Time;
    setting.mode = pfstate->Fades[0].Type;
    pos = 1;
    if (diff < 0.0f) {
        pos = 0;
    }
    setting.neg = pos;
    elapsed = (float)(unsigned)(milliseconds - track->FadeStart) / (float)setting.dur;
    if (elapsed >= 1.0f) {
        pathxSND_setvolume(track->Sound, track->Level);
        none = -1;
        track->FadeFrom = none;
        sel = none;
        track->FadeType = track->FadeTo = sel;
        track->FadeStart = 0;
        track->Level = sel;
        return;
    }
    if (setting.neg) {
        elapsed = 1.0f - elapsed;
    }
    sel = setting.mode;
    switch (sel) {
    case 1:
        curve = 1.0f - elapsed;
        break;
    case 2:
        curve = 1.0f - elapsed * elapsed;
        break;
    case 3:
        curve = 1.0f / elapsed / 25.0f;
        break;
    }
    lowLevel = track->FadeFrom;
    if (track->FadeTo < track->FadeFrom) {
        lowLevel = track->FadeTo;
    }
    if (diff < 0.0f) {
        diff = -diff;
    }
    if (curve >= 0.0f && curve <= 1.0f) {
        curve = lowLevel + diff * curve;
        pathxSND_setvolume(track->Sound, (int)curve);
    }
}
#endif

INCLUDE_ASM("lib/path/pathvol", PATHI_setsfxfadevolume__FP9PATHTRACK);
#ifdef SKIP_ASM
// Steps a track's effect-send fade: the volume fade's curve with the project's second fade setting, applied as the
// effect level of bus 0.
void PATHI_setsfxfadevolume(PATHTRACK* track)
{
    struct {
        unsigned mode : 7;
        int neg : 1;
        unsigned mid : 8;
        unsigned dur : 16;
    } setting;
    float curve = -1.0f;
    float diff;
    float elapsed;
    float lowLevel;
    int pos;
    int none;
    unsigned sel;

    diff = (float)track->SfxFadeTo - (float)track->SfxFadeFrom;
    setting.dur = pfstate->Fades[1].Time;
    setting.mode = pfstate->Fades[1].Type;
    pos = 1;
    if (diff < 0.0f) {
        pos = 0;
    }
    setting.neg = pos;
    elapsed = (float)(unsigned)(milliseconds - track->SfxFadeStart) / (float)setting.dur;
    if (elapsed >= 1.0f) {
        pathxSND_setfxlevel(track->Sound, 0, track->SfxFadeTo);
        none = -1;
        track->SfxFadeFrom = none;
        track->SfxFadeType = track->SfxFadeTo = none;
        track->SfxFadeStart = 0;
        return;
    }
    if (setting.neg) {
        elapsed = 1.0f - elapsed;
    }
    sel = setting.mode;
    switch (sel) {
    case 1:
        curve = 1.0f - elapsed;
        break;
    case 2:
        curve = 1.0f - elapsed * elapsed;
        break;
    case 3:
        curve = 1.0f / elapsed / 25.0f;
        break;
    }
    lowLevel = track->SfxFadeFrom;
    if (track->SfxFadeTo < track->SfxFadeFrom) {
        lowLevel = track->SfxFadeTo;
    }
    if (diff < 0.0f) {
        diff = -diff;
    }
    if (curve >= 0.0f && curve <= 1.0f) {
        curve = lowLevel + diff * curve;
        pathxSND_setfxlevel(track->Sound, 0, (int)curve);
    }
}
#endif

INCLUDE_ASM("lib/path/pathvol", PATHI_setdrylevelfadevolume__FP9PATHTRACK);
#ifdef SKIP_ASM
// Steps a track's dry-level fade: the volume fade's curve with the project's third fade setting, applied as the dry
// level.
void PATHI_setdrylevelfadevolume(PATHTRACK* track)
{
    struct {
        unsigned mode : 7;
        int neg : 1;
        unsigned mid : 8;
        unsigned dur : 16;
    } setting;
    float curve = -1.0f;
    float diff;
    float elapsed;
    float lowLevel;
    int pos;
    int none;
    unsigned sel;

    diff = (float)track->DryFadeTo - (float)track->DryFadeFrom;
    setting.dur = pfstate->Fades[2].Time;
    setting.mode = pfstate->Fades[2].Type;
    pos = 1;
    if (diff < 0.0f) {
        pos = 0;
    }
    setting.neg = pos;
    elapsed = (float)(unsigned)(milliseconds - track->DryFadeStart) / (float)setting.dur;
    if (elapsed >= 1.0f) {
        pathxSND_setdrylevel(track->Sound, track->DryFadeTo);
        none = -1;
        track->DryFadeFrom = none;
        track->DryFadeType = track->DryFadeTo = none;
        track->DryFadeStart = 0;
        return;
    }
    if (setting.neg) {
        elapsed = 1.0f - elapsed;
    }
    sel = setting.mode;
    switch (sel) {
    case 1:
        curve = 1.0f - elapsed;
        break;
    case 2:
        curve = 1.0f - elapsed * elapsed;
        break;
    case 3:
        curve = 1.0f / elapsed / 25.0f;
        break;
    }
    lowLevel = track->DryFadeFrom;
    if (track->DryFadeTo < track->DryFadeFrom) {
        lowLevel = track->DryFadeTo;
    }
    if (diff < 0.0f) {
        diff = -diff;
    }
    if (curve >= 0.0f && curve <= 1.0f) {
        curve = lowLevel + diff * curve;
        pathxSND_setdrylevel(track->Sound, (int)curve);
    }
}
#endif

INCLUDE_ASM("lib/path/pathvol", PATH_setfadetime__FUii);
#ifdef SKIP_ASM
void PATH_setfadetime(unsigned int tracks, int value)
{
    int i;
    if (!inited || pflock || !PATHI_switchproject(-1)) {
        return;
    }
    tracks &= 0x0F000000;
    for (i = 0; i < 4; i++) {
        if (pfstates[i].Map && (pfstates[i].Handle & tracks)) {
            if (PATHI_switchproject((unsigned char)i)) {
                pfstate->Fades[0].Time = value;
            }
        }
    }
    pflock = 0;
    pfstate = 0;
}
#endif

INCLUDE_ASM("lib/path/pathvol", PATH_setfadetype__FUii);
#ifdef SKIP_ASM
void PATH_setfadetype(unsigned int tracks, int value)
{
    int i;
    if (!inited || pflock || !PATHI_switchproject(-1)) {
        return;
    }
    tracks &= 0x0F000000;
    for (i = 0; i < 4; i++) {
        if (pfstates[i].Map && (pfstates[i].Handle & tracks)) {
            if (PATHI_switchproject((unsigned char)i)) {
                pfstate->Fades[0].Type = value;
            }
        }
    }
    pflock = 0;
    pfstate = 0;
}
#endif

INCLUDE_ASM("lib/path/pathvol", PATHI_volume__FP9PATHTRACKSc);
#ifdef SKIP_ASM
void PATHI_volume(PATHTRACK* track, signed char scale)
{
    track->Volume = scale;
    if (track->FadeTo < 0) {
        pathxSND_setvolume(track->Sound, track->Level * scale / 100);
    }
}
#endif

INCLUDE_ASM("lib/path/pathvol", PATHI_fade__FP9PATHTRACKiii);
#ifdef SKIP_ASM
// Starts a volume fade of the track to a level (a percentage of its volume) over a time. The fade type is not used.
void PATHI_fade(PATHTRACK* track, int volume, int milliseconds, int type)
{
    int x;
    track->FadeTo = volume;
    x = (volume * track->Volume) / 100;
    track->FadeType = 0;
    pathxSND_fade(track->Sound, x, milliseconds, 1);
}
#endif

INCLUDE_ASM("lib/path/pathvol", PATHI_setsfxfade__FP9PATHTRACKiii);
#ifdef SKIP_ASM
void PATHI_setsfxfade(PATHTRACK* track, int target, int milliseconds, int type)
{
    track->SfxFadeTo = target;
    if (type >= 0) {
        track->SfxFadeType = type;
    }
}
#endif

INCLUDE_ASM("lib/path/pathvol", PATHI_customvolumefade__FP9PATHTRACKii);
#ifdef SKIP_ASM
// Starts a volume fade on a track from its current volume (PATHI_getplayervolume) to the target.
void PATHI_customvolumefade(PATHTRACK* track, int target, int time)
{
    int current;
    int q;
    track->FadeStart = milliseconds;
    track->FadeType = time;
    current = PATHI_getplayervolume(track->Sound);
    track->FadeFrom = (int)(float)current;
    track->FadeTo = target;
    track->Level = (int)(float)target;
    q = target / 0x7F; // dead, but keeps retail's divide-by-zero trap check
}
#endif

INCLUDE_ASM("lib/path/pathvol", PATHI_customsfxfade__FP9PATHTRACKii);
#ifdef SKIP_ASM
void PATHI_customsfxfade(PATHTRACK* track, int target, int time)
{
    int result;
    track->SfxFadeStart = milliseconds;
    track->SfxFadeType = time;
    result = pathxSND_getfxlevel(track->Sound);
    track->SfxFadeTo = target;
    track->SfxFadeFrom = result;
}
#endif

INCLUDE_ASM("lib/path/pathvol", PATHI_customdrylevelfade__FP9PATHTRACKii);
#ifdef SKIP_ASM
void PATHI_customdrylevelfade(PATHTRACK* track, int target, int time)
{
    int result;
    track->DryFadeStart = milliseconds;
    track->DryFadeType = time;
    result = pathxSND_getdrylevel(track->Sound);
    track->DryFadeTo = target;
    track->DryFadeFrom = result;
}
#endif
