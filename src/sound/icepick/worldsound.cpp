#include "common.h"
#include "sound/icepick/worldsound.h"
#include "eamath.h"
#include "object/instancenode.h"
#include "intersect/bxnash.h"
#include "main/game.h"
#include "sound/audiointerface.h"
#include "world/world.h"
#include "world/worldcache.h"
#include "sound/icepick/worldtriggermanager.h"

INCLUDE_ASM("sound/icepick/worldsound", __11cWorldSoundb);
#ifdef SKIP_ASM
cWorldSound::cWorldSound(bool dynamic)
{
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", _$_11cWorldSound);
#ifdef SKIP_ASM
cWorldSound::~cWorldSound()
{
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", InitWorldAudioFile__11cWorldSoundPcG11tResourceID);
#ifdef SKIP_ASM
bool cWorldSound::InitWorldAudioFile(char* pIcePickData, tResourceID RID)
{
    if (pIcePickData) {
        ResolveAudioFile(pIcePickData, RID);
    }
    return true;
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", PurgeWorldAudioFile__11cWorldSoundPcG11tResourceID);
#ifdef SKIP_ASM
void cWorldSound::PurgeWorldAudioFile(char* pIcePickData, tResourceID RID)
{
    if (pIcePickData) {
        DesolveAudioFile(pIcePickData);
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", ResolveAudioFile__11cWorldSoundPcG11tResourceID);
#ifdef SKIP_ASM
// Turns the file's instance IDs and offsets into pointers and adds its audio to the octree.
bool cWorldSound::ResolveAudioFile(char* pIcePickData, tResourceID RID)
{
    if (!pIcePickData) {
        return false;
    }
    tAudioFileHeader* header = reinterpret_cast<tAudioFileHeader*>(pIcePickData);
    if (header->Endian != 0) {
        return false;
    }
    tInstanceAudio* instances = header->Instances;
    int numInstances = header->NumInstances;
    tInstanceAudio* audio = instances;
    for (int i = 0; i < numInstances; i++, audio++) {
        audio->m_pAudioData = reinterpret_cast<tInstanceAudioData*>(pIcePickData + audio->m_iAudioDataOffset);
        tResourceID instanceId;
        instanceId.m_uiRID = audio->InstanceId;
        if (instanceId.m_uiRID != 0xFFFFFFFF) {
            audio->Instance = cWorld::getTheWorld()->getInstanceResource(instanceId);
        } else {
            audio->Instance = 0;
        }
        if (audio->Instance) {
            audio->Instance->m_pInstanceAudio = audio;
        }
    }
    return CreateAudioGrid(pIcePickData, instances, numInstances);
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", DesolveAudioFile__11cWorldSoundPc);
#ifdef SKIP_ASM
bool cWorldSound::DesolveAudioFile(char* pIcePickData)
{
    tAudioFileHeader* header = reinterpret_cast<tAudioFileHeader*>(pIcePickData);
    int numInstances = header->NumInstances;
    tInstanceAudio* instances = header->Instances;
    for (int i = 0; i < numInstances; i++) {
        if (instances[i].Instance) {
            RemoveInstanceFromGrid(&instances[i]);
        }
    }
    return true;
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", CreateAudioGrid__11cWorldSoundPcP14tInstanceAudioi);
#ifdef SKIP_ASM
bool cWorldSound::CreateAudioGrid(char* pIcePickData, tInstanceAudio* pInstAudioList, int iNumInstAudio)
{
    for (int i = 0; i < iNumInstAudio; i++) {
        if (pInstAudioList[i].Instance) {
            AddInstanceToGrid(&pInstAudioList[i]);
        }
    }
    return true;
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", CalcInstAudioBoundingBox__11cWorldSoundP14tInstanceAudioR8t3VectorT2);
#ifdef SKIP_ASM
// The box around all of the instance's audio volumes, in the world.
void cWorldSound::CalcInstAudioBoundingBox(tInstanceAudio* pInst, t3Vector& t3min, t3Vector& t3max)
{
    t3min = t3Vector(10000.0f, 10000.0f, 10000.0f);
    t3max = t3Vector(-10000.0f, -10000.0f, -10000.0f);

    tInstanceAudioData* data = pInst->m_pAudioData;
    int numUnknown00 = data->NumUnknown00;
    char* words = data->Unknown08;
    char* cursor = words + numUnknown00 * 4;
    for (int i = 0; i < data->NumVolumes; i++) {
        tAudioVolume* volume = reinterpret_cast<tAudioVolume*>(cursor);
        t3Vector volumeMin;
        t3Vector volumeMax;
        CalcAudioVolumeBox(volume, volumeMin, volumeMax);
        if (volumeMin.Vector.X < t3min.Vector.X) {
            t3min.Vector.X = volumeMin.Vector.X;
        }
        if (volumeMin.Vector.Y < t3min.Vector.Y) {
            t3min.Vector.Y = volumeMin.Vector.Y;
        }
        if (volumeMin.Vector.Z < t3min.Vector.Z) {
            t3min.Vector.Z = volumeMin.Vector.Z;
        }
        if (volumeMax.Vector.X > t3max.Vector.X) {
            t3max.Vector.X = volumeMax.Vector.X;
        }
        if (volumeMax.Vector.Y > t3max.Vector.Y) {
            t3max.Vector.Y = volumeMax.Vector.Y;
        }
        if (volumeMax.Vector.Z > t3max.Vector.Z) {
            t3max.Vector.Z = volumeMax.Vector.Z;
        }
        switch (volume->m_eType) {
        case kAUDIO_VOLUME_SPHERE:
            cursor += 0x1C;
            break;
        case kAUDIO_VOLUME_ELLIPSE:
            cursor += 0x30;
            break;
        case kAUDIO_VOLUME_CONE:
            cursor += 0x30;
            break;
        case kAUDIO_VOLUME_AMBIENT:
            cursor += 0x18;
            break;
        }
    }

    const float* position = pInst->Instance->m_fmTransform.Matrix.M[3];
    t3min.Vector.X += position[0];
    t3min.Vector.Y += position[1];
    t3min.Vector.Z += position[2];
    t3max.Vector.X += position[0];
    t3max.Vector.Y += position[1];
    t3max.Vector.Z += position[2];
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", CalcAudioVolumeBox__11cWorldSoundP12tAudioVolumeR8t3VectorT2);
#ifdef SKIP_ASM
// The volume's bounding box: a cube around the sphere, cone and ambient volumes, and for an ellipse the box spanned by
// its radii along its direction and two axes at right angles to it.
void cWorldSound::CalcAudioVolumeBox(tAudioVolume* pAVol, t3Vector& t3min, t3Vector& t3max)
{
    switch (pAVol->m_eType) {
    case kAUDIO_VOLUME_SPHERE: {
        tAudioVolumeSphere* sphere = static_cast<tAudioVolumeSphere*>(pAVol);
        t3min.Vector.X = sphere->m_f3pos[0] - sphere->m_fRadius;
        t3min.Vector.Y = sphere->m_f3pos[1] - sphere->m_fRadius;
        t3min.Vector.Z = sphere->m_f3pos[2] - sphere->m_fRadius;
        t3max.Vector.X = sphere->m_f3pos[0] + sphere->m_fRadius;
        t3max.Vector.Y = sphere->m_f3pos[1] + sphere->m_fRadius;
        t3max.Vector.Z = sphere->m_f3pos[2] + sphere->m_fRadius;
        break;
    }
    case kAUDIO_VOLUME_ELLIPSE: {
        tAudioVolumeEllipse* ellipse = static_cast<tAudioVolumeEllipse*>(pAVol);
        t3Vector dir;
        t3Vector side;
        t3Vector up;
        t3Vector zaxis;
        dir = t3Vector(ellipse->m_f3dir[0], ellipse->m_f3dir[1], ellipse->m_f3dir[2]);
        zaxis = t3Vector(0.0f, 0.0f, 1.0f);
        side = zaxis % dir;
        side = side * (1.0f / ~side);
        up = dir % side;
        t3min = t3Vector(ellipse->m_f3pos[0], ellipse->m_f3pos[1], ellipse->m_f3pos[2]);
        t3max = t3Vector(ellipse->m_f3pos[0], ellipse->m_f3pos[1], ellipse->m_f3pos[2]);
        t3min -= dir * ellipse->m_f3radius[0] + side * ellipse->m_f3radius[1] + up * ellipse->m_f3radius[2];
        t3max += dir * ellipse->m_f3radius[0] + side * ellipse->m_f3radius[1] + up * ellipse->m_f3radius[2];
        break;
    }
    case kAUDIO_VOLUME_CONE: {
        tAudioVolumeSphere* sphere = static_cast<tAudioVolumeSphere*>(pAVol);
        t3min.Vector.X = sphere->m_f3pos[0] - sphere->m_fRadius;
        t3min.Vector.Y = sphere->m_f3pos[1] - sphere->m_fRadius;
        t3min.Vector.Z = sphere->m_f3pos[2] - sphere->m_fRadius;
        t3max.Vector.X = sphere->m_f3pos[0] + sphere->m_fRadius;
        t3max.Vector.Y = sphere->m_f3pos[1] + sphere->m_fRadius;
        t3max.Vector.Z = sphere->m_f3pos[2] + sphere->m_fRadius;
        break;
    }
    case kAUDIO_VOLUME_AMBIENT: {
        tAudioVolumeSphere* sphere = static_cast<tAudioVolumeSphere*>(pAVol);
        t3min.Vector.X = sphere->m_f3pos[0] - sphere->m_fRadius;
        t3min.Vector.Y = sphere->m_f3pos[1] - sphere->m_fRadius;
        t3min.Vector.Z = sphere->m_f3pos[2] - sphere->m_fRadius;
        t3max.Vector.X = sphere->m_f3pos[0] + sphere->m_fRadius;
        t3max.Vector.Y = sphere->m_f3pos[1] + sphere->m_fRadius;
        t3max.Vector.Z = sphere->m_f3pos[2] + sphere->m_fRadius;
        break;
    }
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", AddInstanceToGrid__11cWorldSoundP14tInstanceAudio);
#ifdef SKIP_ASM
void cWorldSound::AddInstanceToGrid(tInstanceAudio* pInst)
{
    if (pInst == 0 || pInst->Instance == 0 || pInst->m_pAudioData->NumVolumes == 0) {
        return;
    }
    t3Vector min;
    t3Vector max;
    CalcInstAudioBoundingBox(pInst, min, max);
    cBXNash* bxNash = cAudioInterface::getGame()->getNash();
    pInst->Unknown08 = 5;
    bxNash->addnode(nash::kNodeType2, pInst, tBoundBox(min, max));
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", RemoveInstanceFromGrid__11cWorldSoundP14tInstanceAudio);
#ifdef SKIP_ASM
void cWorldSound::RemoveInstanceFromGrid(tInstanceAudio* pInst)
{
    if (pInst && pInst->Instance && pInst->m_pAudioData->NumVolumes) {
        t3Vector min;
        t3Vector max;
        CalcInstAudioBoundingBox(pInst, min, max);
        cAudioInterface::getGame()->getNash()->remnode(nash::kNodeType2, pInst, tBoundBox(min, max));
        RemoveInstanceFromOverlapList(pInst);
    }
}
#endif
