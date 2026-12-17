#include "common.h"
#include "be/be.h"
#include "camera/cameraalgorithms.h"
#include "be/beintoption.h"
#include "be/beintnewrace.h"
#include "be/beintnetwork.h"
#include "be/beintplayer.h"
#include "be/belibrary.h"
#include "bx/memman.h"
#include "bx/bxutil.h"
#include "filesys.h"
#include <string.h>
#include "eamath.h"
#include "ai/rider.h"
#include "path/pathsys.h"
#include "sound/ssxaudio.h"
#include "sound/audiointerface.h"
#include "sound/musicsys.h"
#include "ui/uistate.h"
#include "bx/hashname.h"
#include "ui/uiengine.h"
#include "visualfx/cutscenetransitionman.h"
#include "visualfx/transitionman.h"
#include "visualfx/transitions.h"
#include "scripter/scriptobjgs.h"
#include "scripter/scriptobjcam.h"
#include "scripter/scriptobjtransition.h"
#include "realmem.h"
#include <stdio.h>
#include "asyncfile.h"
#include "inseq/scriptplayermain.h"
#include "main/sectionman.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "main/gamemodeman.h"
#include "scripter/ssxscriptengine.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "ai/computer.h"
#include "ai/player.h"
#include "input/input.h"
#include "input/inputpad.h"
#include "main/bxloadindicator.h"
#include "scripter/scriptentity.h"
#include "inseq/inseq.h"
#include "world/world.h"
#include "world/worldcache.h"
#include "object/instancenode.h"
#include "intersect/bxnash.h"
#include "visualfx/renderstateman.h"


INCLUDE_ASM("scripter/ssxinseq", GetSSXScriptHeader__FP17cScriptPlayerMain);
#ifdef SKIP_ASM
tSSXScriptHeader* GetSSXScriptHeader(cScriptPlayerMain* pPlayer)
{
    return (tSSXScriptHeader*)pPlayer->mpDataHeader;
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXScriptHeader__FPCc);
#ifdef SKIP_ASM
const tSSXScriptHeader* GetSSXScriptHeader(const char* pScriptData)
{
    return reinterpret_cast<const tSSXScriptHeader*>(cScriptPlayerMain::GetHeader(pScriptData));
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXCameraManualHeader__FP19cScriptPlayerEntity);
#ifdef SKIP_ASM
tSSXHeaderCameraManual* GetSSXCameraManualHeader(cScriptPlayerEntity* entity)
{
    return reinterpret_cast<tSSXHeaderCameraManual*>(const_cast<char*>(entity->mpHeader));
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXCameraManualHeader__FP19cScriptPlayerEntityi);
#ifdef SKIP_ASM
// The header of one variation, for one of the typed header getters (PSP DWARF declares this overload).
const char* GetSSXCameraManualHeader(cScriptPlayerEntity* entity, int variation)
{
    return entity->GetHeader(variation);
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXCameraManualHeader__FPCcii);
#ifdef SKIP_ASM
// The header of an entity's variation in raw script data, for one of the typed header getters (PSP DWARF declares this overload).
const char* GetSSXCameraManualHeader(const char* data, int entity, int variation)
{
    return cScriptPlayerEntity::GetHeader(cScriptPlayerMain::GetEntityScriptData(data, entity), variation);
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXCameraManualFrame__FP19cScriptPlayerEntityP21tSSXFrameCameraManual);
#ifdef SKIP_ASM
void GetSSXCameraManualFrame(cScriptPlayerEntity* pPlayer, tSSXFrameCameraManual* pFrame)
{
    pFrame->posX = *static_cast<float*>(pPlayer->GetChannel(0)->GetValue());
    pFrame->posY = *static_cast<float*>(pPlayer->GetChannel(1)->GetValue());
    pFrame->posZ = *static_cast<float*>(pPlayer->GetChannel(2)->GetValue());
    pFrame->targetX = *static_cast<float*>(pPlayer->GetChannel(3)->GetValue());
    pFrame->targetY = *static_cast<float*>(pPlayer->GetChannel(4)->GetValue());
    pFrame->targetZ = *static_cast<float*>(pPlayer->GetChannel(5)->GetValue());
    pFrame->roll = *static_cast<float*>(pPlayer->GetChannel(6)->GetValue());
    pFrame->fov = *static_cast<float*>(pPlayer->GetChannel(7)->GetValue());
    pFrame->jitterFocus = *static_cast<float*>(pPlayer->GetChannel(8)->GetValue());
    pFrame->jitterRoll = *static_cast<float*>(pPlayer->GetChannel(9)->GetValue());
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXCameraTargetHeader__FP19cScriptPlayerEntity);
#ifdef SKIP_ASM
tSSXHeaderCameraTarget* GetSSXCameraTargetHeader(cScriptPlayerEntity* entity)
{
    return reinterpret_cast<tSSXHeaderCameraTarget*>(const_cast<char*>(entity->GetHeader()));
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXCameraTargetHeader__FP19cScriptPlayerEntityi);
#ifdef SKIP_ASM
const char* GetSSXCameraTargetHeader(cScriptPlayerEntity* entity, int variation)
{
    return entity->GetHeader(variation);
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXCameraTargetHeader__FPCcii);
#ifdef SKIP_ASM
// The header of an entity's variation in raw script data, for one of the typed header getters (PSP DWARF declares this overload).
const char* GetSSXCameraTargetHeader(const char* data, int entity, int variation)
{
    return cScriptPlayerEntity::GetHeader(cScriptPlayerMain::GetEntityScriptData(data, entity), variation);
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXCameraTargetFrame__FP19cScriptPlayerEntityP21tSSXFrameCameraTarget);
#ifdef SKIP_ASM
void GetSSXCameraTargetFrame(cScriptPlayerEntity* pPlayer, tSSXFrameCameraTarget* pFrame)
{
    pFrame->targetX = *static_cast<float*>(pPlayer->GetChannel(0)->GetValue());
    pFrame->targetY = *static_cast<float*>(pPlayer->GetChannel(1)->GetValue());
    pFrame->targetZ = *static_cast<float*>(pPlayer->GetChannel(2)->GetValue());
    pFrame->targetDistance = *static_cast<float*>(pPlayer->GetChannel(3)->GetValue());
    pFrame->pitch = *static_cast<float*>(pPlayer->GetChannel(4)->GetValue());
    pFrame->heading = *static_cast<float*>(pPlayer->GetChannel(5)->GetValue());
    pFrame->roll = *static_cast<float*>(pPlayer->GetChannel(6)->GetValue());
    pFrame->fov = *static_cast<float*>(pPlayer->GetChannel(7)->GetValue());
    pFrame->jitterFocus = *static_cast<float*>(pPlayer->GetChannel(8)->GetValue());
    pFrame->jitterRoll = *static_cast<float*>(pPlayer->GetChannel(9)->GetValue());
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXCameraSubjectHeader__FP19cScriptPlayerEntity);
#ifdef SKIP_ASM
tSSXHeaderCameraSubject* GetSSXCameraSubjectHeader(cScriptPlayerEntity* entity)
{
    return reinterpret_cast<tSSXHeaderCameraSubject*>(const_cast<char*>(entity->GetHeader()));
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXCameraSubjectHeader__FP19cScriptPlayerEntityi);
#ifdef SKIP_ASM
const char* GetSSXCameraSubjectHeader(cScriptPlayerEntity* entity, int variation)
{
    return entity->GetHeader(variation);
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXCameraSubjectHeader__FPCcii);
#ifdef SKIP_ASM
// The header of an entity's variation in raw script data, for one of the typed header getters (PSP DWARF declares this overload).
const char* GetSSXCameraSubjectHeader(const char* data, int entity, int variation)
{
    return cScriptPlayerEntity::GetHeader(cScriptPlayerMain::GetEntityScriptData(data, entity), variation);
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXCameraSubjectFrame__FP19cScriptPlayerEntityP22tSSXFrameCameraSubject);
#ifdef SKIP_ASM
void GetSSXCameraSubjectFrame(cScriptPlayerEntity* pPlayer, tSSXFrameCameraSubject* pFrame)
{
    pFrame->posX = *static_cast<float*>(pPlayer->GetChannel(0)->GetValue());
    pFrame->posY = *static_cast<float*>(pPlayer->GetChannel(1)->GetValue());
    pFrame->posZ = *static_cast<float*>(pPlayer->GetChannel(2)->GetValue());
    pFrame->targetLeadDistance = *static_cast<float*>(pPlayer->GetChannel(3)->GetValue());
    pFrame->targetLeadHeight = *static_cast<float*>(pPlayer->GetChannel(4)->GetValue());
    pFrame->roll = *static_cast<float*>(pPlayer->GetChannel(5)->GetValue());
    pFrame->fov = *static_cast<float*>(pPlayer->GetChannel(6)->GetValue());
    pFrame->jitterFocus = *static_cast<float*>(pPlayer->GetChannel(7)->GetValue());
    pFrame->jitterRoll = *static_cast<float*>(pPlayer->GetChannel(8)->GetValue());
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXCameraAlgorithmicHeader__FP19cScriptPlayerEntity);
#ifdef SKIP_ASM
// The camera script header is the start of the entity data.
tSSXHeaderCameraAlgorithmic* GetSSXCameraAlgorithmicHeader(cScriptPlayerEntity* pEntity)
{
    return reinterpret_cast<tSSXHeaderCameraAlgorithmic*>(const_cast<char*>(pEntity->GetHeader()));
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXCameraAlgorithmicHeader__FP19cScriptPlayerEntityi);
#ifdef SKIP_ASM
const char* GetSSXCameraAlgorithmicHeader(cScriptPlayerEntity* entity, int variation)
{
    return entity->GetHeader(variation);
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXCameraAlgorithmicHeader__FPCcii);
#ifdef SKIP_ASM
// The header of an entity's variation in raw script data, for one of the typed header getters (PSP DWARF declares this overload).
const char* GetSSXCameraAlgorithmicHeader(const char* data, int entity, int variation)
{
    return cScriptPlayerEntity::GetHeader(cScriptPlayerMain::GetEntityScriptData(data, entity), variation);
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXCameraAlgorithmicFrame__FP19cScriptPlayerEntityP26tSSXFrameCameraAlgorithmic);
#ifdef SKIP_ASM
void GetSSXCameraAlgorithmicFrame(cScriptPlayerEntity* pPlayer, tSSXFrameCameraAlgorithmic* pFrame)
{
    pFrame->targetLeadDistance = *static_cast<float*>(pPlayer->GetChannel(0)->GetValue());
    pFrame->targetLeadHeight = *static_cast<float*>(pPlayer->GetChannel(1)->GetValue());
    pFrame->optimalTargetDistance = *static_cast<float*>(pPlayer->GetChannel(2)->GetValue());
    pFrame->optimalPitch = *static_cast<float*>(pPlayer->GetChannel(3)->GetValue());
    pFrame->optimalHeading = *static_cast<float*>(pPlayer->GetChannel(4)->GetValue());
    pFrame->roll = *static_cast<float*>(pPlayer->GetChannel(5)->GetValue());
    pFrame->fov = *static_cast<float*>(pPlayer->GetChannel(6)->GetValue());
    pFrame->jitterFocus = *static_cast<float*>(pPlayer->GetChannel(7)->GetValue());
    pFrame->jitterRoll = *static_cast<float*>(pPlayer->GetChannel(8)->GetValue());
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXCameraManagerHeader__FP19cScriptPlayerEntity);
#ifdef SKIP_ASM
tSSXHeaderCameraManager* GetSSXCameraManagerHeader(cScriptPlayerEntity* entity)
{
    return reinterpret_cast<tSSXHeaderCameraManager*>(const_cast<char*>(entity->GetHeader()));
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXCameraManagerHeader__FP19cScriptPlayerEntityi);
#ifdef SKIP_ASM
const char* GetSSXCameraManagerHeader(cScriptPlayerEntity* entity, int variation)
{
    return entity->GetHeader(variation);
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXCameraManagerHeader__FPCcii);
#ifdef SKIP_ASM
// The header of an entity's variation in raw script data, for one of the typed header getters (PSP DWARF declares this overload).
const char* GetSSXCameraManagerHeader(const char* data, int entity, int variation)
{
    return cScriptPlayerEntity::GetHeader(cScriptPlayerMain::GetEntityScriptData(data, entity), variation);
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXCameraManagerFrame__FP19cScriptPlayerEntityP22tSSXFrameCameraManager);
#ifdef SKIP_ASM
// Reads this frame's active cameras from the entity's first channel.
void GetSSXCameraManagerFrame(cScriptPlayerEntity* pPlayer, tSSXFrameCameraManager* pFrame)
{
    pFrame->numActiveCamera = *static_cast<int*>(pPlayer->GetChannel(0)->GetValue());
    pFrame->pActiveCameraList = static_cast<tActiveCamera*>(pPlayer->GetChannel(0)->GetCustom());
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXActorHeader__FP19cScriptPlayerEntity);
#ifdef SKIP_ASM
const tSSXHeaderActor* GetSSXActorHeader(cScriptPlayerEntity* pPlayer)
{
    return reinterpret_cast<const tSSXHeaderActor*>(pPlayer->GetHeader());
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXActorHeader__FP19cScriptPlayerEntityi);
#ifdef SKIP_ASM
tSSXHeaderActor* GetSSXActorHeader(cScriptPlayerEntity* entity, int variation)
{
    return reinterpret_cast<tSSXHeaderActor*>(const_cast<char*>(entity->GetHeader(variation)));
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXActorHeader__FPCcii);
#ifdef SKIP_ASM
// The header of an entity's variation in raw script data, for one of the typed header getters (PSP DWARF declares this overload).
const char* GetSSXActorHeader(const char* data, int entity, int variation)
{
    return cScriptPlayerEntity::GetHeader(cScriptPlayerMain::GetEntityScriptData(data, entity), variation);
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXActorFrame__FP19cScriptPlayerEntityP14tSSXFrameActor);
#ifdef SKIP_ASM
// Reads this frame's actor data: the animation, sound and speech lists from channels 0-2, the position and
// rotation from channels 3-8.
void GetSSXActorFrame(cScriptPlayerEntity* pPlayer, tSSXFrameActor* pFrame)
{
    pFrame->numMainAnim = *static_cast<int*>(pPlayer->GetChannel(0)->GetValue());
    pFrame->pMainAnimList = static_cast<tMainAnim*>(pPlayer->GetChannel(0)->GetCustom());
    pFrame->numSound = *static_cast<int*>(pPlayer->GetChannel(1)->GetValue());
    pFrame->pSoundList = static_cast<tSound*>(pPlayer->GetChannel(1)->GetCustom());
    pFrame->numSpeechEvent = *static_cast<int*>(pPlayer->GetChannel(2)->GetValue());
    pFrame->pSpeechEventArray = static_cast<tSpeechEvent*>(pPlayer->GetChannel(2)->GetCustom());
    pFrame->posX = *static_cast<float*>(pPlayer->GetChannel(3)->GetValue());
    pFrame->posY = *static_cast<float*>(pPlayer->GetChannel(4)->GetValue());
    pFrame->posZ = *static_cast<float*>(pPlayer->GetChannel(5)->GetValue());
    pFrame->rotX = *static_cast<float*>(pPlayer->GetChannel(6)->GetValue());
    pFrame->rotY = *static_cast<float*>(pPlayer->GetChannel(7)->GetValue());
    pFrame->rotZ = *static_cast<float*>(pPlayer->GetChannel(8)->GetValue());
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXGameStateManagerFrame__FP19cScriptPlayerEntityP25tSSXFrameGameStateManager);
#ifdef SKIP_ASM
// Reads this frame's game states from the entity's first channel.
void GetSSXGameStateManagerFrame(cScriptPlayerEntity* pPlayer, tSSXFrameGameStateManager* pFrame)
{
    pFrame->numGameState = *static_cast<int*>(pPlayer->GetChannel(0)->GetValue());
    pFrame->pGameStateList = static_cast<tGameState*>(pPlayer->GetChannel(0)->GetCustom());
}
#endif

INCLUDE_ASM("scripter/ssxinseq", GetSSXGameEventFrame__FP19cScriptPlayerEntityP18tSSXFrameGameEvent);
#ifdef SKIP_ASM
// Reads this frame's game events: world script, music and speech events, sounds and enviro states from channels
// 0-4.
void GetSSXGameEventFrame(cScriptPlayerEntity* pPlayer, tSSXFrameGameEvent* pFrame)
{
    pFrame->numWorldScriptEvent = *static_cast<int*>(pPlayer->GetChannel(0)->GetValue());
    pFrame->pWorldScriptEventArray = static_cast<tWorldScriptEvent*>(pPlayer->GetChannel(0)->GetCustom());
    pFrame->numMusicEvent = *static_cast<int*>(pPlayer->GetChannel(1)->GetValue());
    pFrame->pMusicEventArray = static_cast<tMusicEvent*>(pPlayer->GetChannel(1)->GetCustom());
    pFrame->numSpeechEvent = *static_cast<int*>(pPlayer->GetChannel(2)->GetValue());
    pFrame->pSpeechEventArray = static_cast<tSpeechEvent*>(pPlayer->GetChannel(2)->GetCustom());
    pFrame->numSound = *static_cast<int*>(pPlayer->GetChannel(3)->GetValue());
    pFrame->pSoundList = static_cast<tSound*>(pPlayer->GetChannel(3)->GetCustom());
    pFrame->numEnviroState = *static_cast<int*>(pPlayer->GetChannel(4)->GetValue());
    pFrame->pEnviroStateList = static_cast<tEnviroState*>(pPlayer->GetChannel(4)->GetCustom());
}
#endif
