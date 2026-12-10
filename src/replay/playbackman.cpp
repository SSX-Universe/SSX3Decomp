#include "common.h"
#include "bx/memman.h"
#include "asyncfile.h"
#include "thread.h"
#include "synctask.h"
#include "huff.h"
#include "camera/camera.h"
#include "ai/ai.h"
#include "replay/playbackman.h"
#include "bx/bxutil.h"
#include "ai/player.h"
#include "main/game.h"
#include "replay/replay.h"
#include "bx/bigfile.h"
#include "input/input.h"
#include "input/inputpad.h"
#include "main/ssxapp.h"
#include "be/be.h"
#include "be/beintmission.h"
#include <string.h>
#include <stdio.h>

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A3420[] = "cInput";
char D_004A3428[] = "BigFile";
char D_004A3430[] = "|";
#endif

INCLUDE_ASM("replay/playbackman", __12cPlaybackMani);
#ifdef SKIP_ASM
// The directory and path format of the playback file (unnamed; see docs/unnamed_symbols.md).
extern const char* kPlaybackPath;
extern const char* kpPlaybackBigFile;

// Records and plays with its own pad and input, on the first player's input map.
cPlaybackMan::cPlaybackMan(int maxPlaybackFiles)
{
    Game = SSXApp->getGame();
    AI = Game->getAI();
    AsyncFileNum = -1;
    AsyncHandle = -1;
    MaxPlaybackFiles = maxPlaybackFiles;
    SaveFrame = false;
    SaveFrameData = 0;
    CurrentFrame = 0;
    NumPlaybackFiles = 0;
    PlaybackFiles = 0;
    State = 0;
    cInput* playerInput = AI->Players[0]->Input;
    cInputMap* map = playerInput->Map;
    RealInputPad = playerInput->Pad;
    InputPad = new ("cInputPad", 0x20000000, 0) cInputPad;
    Input = new ("cInput", 0x20000000, 0) cInput(InputPad, map);
    char path[256];
    sprintf(path, kpPlaybackBigFile, kPlaybackPath);
    BigFile = new ("BigFile", 0, 0) cBigFile;
    BigFile->open(path, 0);
}
#endif

INCLUDE_ASM("replay/playbackman", _$_12cPlaybackMan);
#ifdef SKIP_ASM
cPlaybackMan::~cPlaybackMan()
{
    delete BigFile;
    delete Input;
    delete InputPad;
    purgeLocation();
}
#endif

INCLUDE_ASM("replay/playbackman", update__12cPlaybackMan);
#ifdef SKIP_ASM
// Once the background load of a playback file is done, keeps a copy of it.
void cPlaybackMan::update()
{
    if (AsyncHandle >= 0) {
        if (ASYNCFILE_getstatus(AsyncHandle) == 1) {
            void* data = 0;
            int size = 0;
            ASYNCFILE_release(AsyncHandle, &data, &size);
            if (data && size > 0) {
                PlaybackFiles[AsyncFileNum].PackData = new ("PlaybackFile", 0x20000000, 0) char[size];
                PlaybackFiles[AsyncFileNum].Size = size;
                MEM_copy(PlaybackFiles[AsyncFileNum].PackData, data, size);
                MEM_free(data);
            }
            AsyncHandle = -1;
        }
    }
}
#endif

INCLUDE_ASM("replay/playbackman", initLocation__12cPlaybackManPCc);
#ifdef SKIP_ASM
// Allocates the location's playback buffers and one file entry per mission slot.
void cPlaybackMan::initLocation(const char* location)
{
    strcpy(Location, location);
    SaveFrame = false;
    AsyncFileNum = -1;
    AsyncHandle = -1;
    SaveFrameData = new ("SaveFrameData", 0, 0) char[0x14000];
    SaveFramePtr.clearFrame();
    SaveFramePtr.setBlock(SaveFrameData, 0);
    CurrentFrame = new ("CurrentFrame", 0, 0) tPlaybackFrame;
    CurrentFrame->reset();
    PlaybackFiles = new ("tPlaybackFile", 0x20000000, 0) tPlaybackFile[MaxPlaybackFiles];
    for (int i = 0; i < MaxPlaybackFiles; i++) {
        PlaybackFiles[i].Id = 0xFFFFFFFF;
        PlaybackFiles[i].PackData = 0;
        PlaybackFiles[i].Size = 0;
    }
    cBEMissionInterface* mission = static_cast<cBEMissionInterface*>(cBE::getBE()->getInterface(kInt_Mission));
    NumPlaybackFiles = mission->getNumberMissions();
    for (int i = 0; i < NumPlaybackFiles; i++) {
        PlaybackFiles[i].Id = mission->getMissionID(i);
    }
}
#endif

INCLUDE_ASM("replay/playbackman", purgeLocation__12cPlaybackMan);
#ifdef SKIP_ASM
// Frees what the location loaded: the playback files, the saved frame data and the current recording.
void cPlaybackMan::purgeLocation()
{
    if (AsyncHandle != -1) {
        ASYNCFILE_cancel(AsyncHandle);
        AsyncHandle = -1;
    }
    if (PlaybackFiles) {
        for (int i = 0; i < NumPlaybackFiles; i++) {
            if (PlaybackFiles[i].PackData) {
                delete[] PlaybackFiles[i].PackData;
                PlaybackFiles[i].PackData = 0;
            }
            PlaybackFiles[i].Size = 0;
        }
        delete[] PlaybackFiles;
        PlaybackFiles = 0;
    }
    if (SaveFrameData) {
        delete[] SaveFrameData;
        SaveFrameData = 0;
    }
    SaveFrame = false;
    if (CurrentFrame) {
        delete CurrentFrame;
        CurrentFrame = 0;
    }
    State = 0;
}
#endif

INCLUDE_ASM("replay/playbackman", isLoaded__12cPlaybackManUi);
#ifdef SKIP_ASM
// For a mission with a file: true once it is in memory, or when no load is under way.
bool cPlaybackMan::isLoaded(unsigned int id)
{
    int index = findFileById(id);
    if (index >= 0) {
        if (PlaybackFiles[index].PackData)
            return true;
        if (AsyncHandle < 0)
            return true;
    }
    return false;
}
#endif

INCLUDE_ASM("replay/playbackman", load__12cPlaybackManUi);
#ifdef SKIP_ASM
// The path format and extension of a playback file (unnamed; see docs/unnamed_symbols.md).
extern const char* kpPlaybackFileFormat;
extern char D_004A3430[];

// Starts loading the mission's playback file in the background, if it isn't already in memory.
bool cPlaybackMan::load(unsigned int id)
{
    int index = findFileById(id);
    if (index >= 0) {
        if (PlaybackFiles[index].PackData)
            return true;
        AsyncFileNum = index;
        AsyncHandle = -1;
        char path[256];
        sprintf(path, kpPlaybackFileFormat, D_004A3430, kPlaybackPath, Location, PlaybackFiles[index].Id);
        AsyncHandle = ASYNCFILE_load(path, 0x100);
        if (AsyncHandle >= 0)
            return true;
        AsyncHandle = -1;
    }
    return false;
}
#endif

INCLUDE_ASM("replay/playbackman", restart__12cPlaybackMan);
#ifdef SKIP_ASM
// Stops, then clears the current recording so it starts again from nothing.
void cPlaybackMan::restart()
{
    stop();
    State = 0;
    SaveFrame = false;
    if (CurrentFrame != 0) {
        CurrentFrame->reset();
    }
}
#endif

INCLUDE_ASM("replay/playbackman", setupPreview__12cPlaybackManUi);
#ifdef SKIP_ASM
// Loads the mission's recording, waiting for it; true when there is input to play back.
bool cPlaybackMan::setupPreview(unsigned int id)
{
    if (State == 0) {
        int index = findFileById(id);
        if (index >= 0 && load(id)) {
            while (!isLoaded(id)) {
                update();
                SYNCTASK_run(0);
                THREAD_yieldticks(1);
            }
            if (setupFile(index) && CurrentFrame->Buffer.IndexMax > 0)
                return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("replay/playbackman", reset__12cPlaybackMan);
#ifdef SKIP_ASM
void cPlaybackMan::reset()
{
    SaveFrame = false;
}
#endif

INCLUDE_ASM("replay/playbackman", saveFrame__12cPlaybackMan);
#ifdef SKIP_ASM
// Saves the replay state, once, to go back to after a playback.
void cPlaybackMan::saveFrame()
{
    if (!SaveFrame) {
        Game->Replay->saveFrame(&SaveFramePtr, tReplayFrameType(1));
        SaveFrame = true;
    }
}
#endif

INCLUDE_ASM("replay/playbackman", restoreFrame__12cPlaybackMan);
#ifdef SKIP_ASM
// Puts the replay back to the state saved before the playback started.
void cPlaybackMan::restoreFrame()
{
    if (SaveFrame) {
        Game->Replay->restoreFrame(&SaveFramePtr);
    }
}
#endif

INCLUDE_ASM("replay/playbackman", startPreview__12cPlaybackMan);
#ifdef SKIP_ASM
// Starts previewing the loaded recording: the mission riders start over, the replay pauses, and the first
// view follows the first mission rider.
void cPlaybackMan::startPreview()
{
    if (State == 0) {
        if (CurrentFrame->Buffer.IndexMax > 0) {
            AI->purgeMissionRiders();
            AI->reinitMissionRiders();
            Game->getReplay()->pauseReplay();
            saveFrame();
            CurrentFrame->Buffer.Index = 0;
            AIsetseed(CurrentFrame->AISeed);
            AI->AITick = CurrentFrame->AITick;
            State = 1;
            cRider* rider = AI->getMissionRider(0);
            Game->getGameView(0)->switchChaseControllerTargetRider(rider);
        }
    }
}
#endif

INCLUDE_ASM("replay/playbackman", stopPreview__12cPlaybackMan);
#ifdef SKIP_ASM
// Ends a mission preview: the mission riders come back, the replay and saved frame are restored, and the
// first view follows the first rider again.
void cPlaybackMan::stopPreview()
{
    if (State == 1) {
        AI->purgeMissionRiders();
        AI->reinitMissionRiders();
        Game->getReplay()->unpauseReplay();
        restoreFrame();
        State = 0;
        cRider* rider = AI->getRider(0);
        Game->getGameView(0)->switchChaseControllerTargetRider(rider);
    }
}
#endif

INCLUDE_ASM("replay/playbackman", startPerform__12cPlaybackMan);
#ifdef SKIP_ASM
void cPlaybackMan::startPerform()
{
    saveFrame();
    CurrentFrame->Buffer.Index = 0;
    State = 2;
}
#endif

INCLUDE_ASM("replay/playbackman", stopPerform__12cPlaybackMan);
#ifdef SKIP_ASM
void cPlaybackMan::stopPerform()
{
    restoreFrame();
    State = 0;
}
#endif

INCLUDE_ASM("replay/playbackman", stop__12cPlaybackMan);
#ifdef SKIP_ASM
// Stops whatever the playback manager is doing.
void cPlaybackMan::stop()
{
    switch (State) {
    case 0:
        break;
    case 1:
        stopPreview();
        break;
    case 2:
        stopPerform();
        break;
    }
}
#endif

INCLUDE_ASM("replay/playbackman", isPauseAI__12cPlaybackMan);
#ifdef SKIP_ASM
bool cPlaybackMan::isPauseAI()
{
    if (State == 1) {
        if (CurrentFrame->Buffer.Index < CurrentFrame->Buffer.IndexMax) {
            unsigned char* data = &CurrentFrame->Buffer.Buffer[CurrentFrame->Buffer.Index];
            int numButtons = *data++;
            float values[24];
            for (int i = 0; i < numButtons; i++) {
                values[i] = *data++ * (1.0f / 255.0f);
            }
            CurrentFrame->Buffer.Index += numButtons + 1;
            InputPad->update(numButtons, values);
            return false;
        }
        return true;
    } else if (State == 3) {
        if (CurrentFrame->Buffer.Index < CurrentFrame->Buffer.Size - 24) {
            int numButtons = RealInputPad->getNumButtons();
            unsigned char* data = &CurrentFrame->Buffer.Buffer[CurrentFrame->Buffer.Index];
            *data++ = numButtons;
            float values[24];
            for (int i = 0; i < numButtons; i++) {
                *data = static_cast<unsigned char>(RealInputPad->getButtonValue(i) * 255.0f);
                values[i] = *data++ * (1.0f / 255.0f);
            }
            CurrentFrame->Buffer.Index += numButtons + 1;
            CurrentFrame->Buffer.IndexMax += numButtons + 1;
            InputPad->update(numButtons, values);
            return false;
        }
        return true;
    }
    return false;
}
#endif

INCLUDE_ASM("replay/playbackman", findFileById__12cPlaybackManUi);
#ifdef SKIP_ASM
int cPlaybackMan::findFileById(unsigned int id)
{
    for (int i = 0; i < NumPlaybackFiles; i++) {
        if (PlaybackFiles[i].Id == id)
            return i;
    }
    return -1;
}
#endif

INCLUDE_ASM("replay/playbackman", setupFile__12cPlaybackMani);
#ifdef SKIP_ASM
// Unpacks a loaded file into the current recording; with none, empties the recording.
bool cPlaybackMan::setupFile(int index)
{
    if (PlaybackFiles[index].PackData) {
        HUFF_decode(PlaybackFiles[index].PackData, 0, CurrentFrame);
        return true;
    }
    CurrentFrame->reset();
    return false;
}
#endif

INCLUDE_RODATA("replay/playbackman", D_00481550);

INCLUDE_RODATA("replay/playbackman", D_00481560);

INCLUDE_RODATA("replay/playbackman", D_00481570);

INCLUDE_RODATA("replay/playbackman", D_00481580);

INCLUDE_RODATA("replay/playbackman", D_00481590);

