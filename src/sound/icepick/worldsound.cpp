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
cWorldSound::cWorldSound(bool dynamicMode)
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
bool cWorldSound::InitWorldAudioFile(char* file, tResourceID id)
{
    if (file) {
        ResolveAudioFile(file, id);
    }
    return true;
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", PurgeWorldAudioFile__11cWorldSoundPcG11tResourceID);
#ifdef SKIP_ASM
void cWorldSound::PurgeWorldAudioFile(char* file, tResourceID id)
{
    if (file) {
        DesolveAudioFile(file);
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", ResolveAudioFile__11cWorldSoundPcG11tResourceID);
#ifdef SKIP_ASM
// Turns the file's instance IDs and offsets into pointers and adds its audio to the octree.
bool cWorldSound::ResolveAudioFile(char* file, tResourceID id)
{
    if (!file) {
        return false;
    }
    tAudioFileHeader* header = reinterpret_cast<tAudioFileHeader*>(file);
    if (header->Endian != 0) {
        return false;
    }
    tInstanceAudio* instances = header->Instances;
    int numInstances = header->NumInstances;
    tInstanceAudio* audio = instances;
    for (int i = 0; i < numInstances; i++, audio++) {
        audio->Unknown10 = reinterpret_cast<tInstanceAudioData*>(file + audio->Unknown10Offset);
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
    return CreateAudioGrid(file, instances, numInstances);
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", DesolveAudioFile__11cWorldSoundPc);
#ifdef SKIP_ASM
bool cWorldSound::DesolveAudioFile(char* file)
{
    tAudioFileHeader* header = reinterpret_cast<tAudioFileHeader*>(file);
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
bool cWorldSound::CreateAudioGrid(char* file, tInstanceAudio* instances, int numInstances)
{
    for (int i = 0; i < numInstances; i++) {
        if (instances[i].Instance) {
            AddInstanceToGrid(&instances[i]);
        }
    }
    return true;
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", CalcInstAudioBoundingBox__11cWorldSoundP14tInstanceAudioR8t3VectorT2);
#ifdef SKIP_ASM
// The box around all of the instance's audio volumes, in the world.
void cWorldSound::CalcInstAudioBoundingBox(tInstanceAudio* audio, t3Vector& min, t3Vector& max)
{
    min = t3Vector(10000.0f, 10000.0f, 10000.0f);
    max = t3Vector(-10000.0f, -10000.0f, -10000.0f);

    tInstanceAudioData* data = audio->Unknown10;
    int numUnknown00 = data->NumUnknown00;
    char* words = data->Unknown08;
    char* cursor = words + numUnknown00 * 4;
    for (int i = 0; i < data->NumVolumes; i++) {
        tAudioVolume* volume = reinterpret_cast<tAudioVolume*>(cursor);
        t3Vector volumeMin;
        t3Vector volumeMax;
        CalcAudioVolumeBox(volume, volumeMin, volumeMax);
        if (volumeMin.x < min.x) {
            min.x = volumeMin.x;
        }
        if (volumeMin.y < min.y) {
            min.y = volumeMin.y;
        }
        if (volumeMin.z < min.z) {
            min.z = volumeMin.z;
        }
        if (volumeMax.x > max.x) {
            max.x = volumeMax.x;
        }
        if (volumeMax.y > max.y) {
            max.y = volumeMax.y;
        }
        if (volumeMax.z > max.z) {
            max.z = volumeMax.z;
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

    const float* position = audio->Instance->m_fmTransform.Matrix.M[3];
    min.x += position[0];
    min.y += position[1];
    min.z += position[2];
    max.x += position[0];
    max.y += position[1];
    max.z += position[2];
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", CalcAudioVolumeBox__11cWorldSoundP12tAudioVolumeR8t3VectorT2);
#ifdef SKIP_ASM
// The volume's bounding box: a cube around the sphere, cone and ambient volumes, and for an ellipse the box spanned by
// its radii along its direction and two axes at right angles to it.
void cWorldSound::CalcAudioVolumeBox(tAudioVolume* volume, t3Vector& min, t3Vector& max)
{
    switch (volume->m_eType) {
    case kAUDIO_VOLUME_SPHERE: {
        tAudioVolumeSphere* sphere = static_cast<tAudioVolumeSphere*>(volume);
        min.x = sphere->m_f3pos[0] - sphere->m_fRadius;
        min.y = sphere->m_f3pos[1] - sphere->m_fRadius;
        min.z = sphere->m_f3pos[2] - sphere->m_fRadius;
        max.x = sphere->m_f3pos[0] + sphere->m_fRadius;
        max.y = sphere->m_f3pos[1] + sphere->m_fRadius;
        max.z = sphere->m_f3pos[2] + sphere->m_fRadius;
        break;
    }
    case kAUDIO_VOLUME_ELLIPSE: {
        tAudioVolumeEllipse* ellipse = static_cast<tAudioVolumeEllipse*>(volume);
        t3Vector dir;
        t3Vector side;
        t3Vector up;
        t3Vector zaxis;
        dir = t3Vector(ellipse->m_f3dir[0], ellipse->m_f3dir[1], ellipse->m_f3dir[2]);
        zaxis = t3Vector(0.0f, 0.0f, 1.0f);
        side = zaxis % dir;
        side = side * (1.0f / ~side);
        up = dir % side;
        min = t3Vector(ellipse->m_f3pos[0], ellipse->m_f3pos[1], ellipse->m_f3pos[2]);
        max = t3Vector(ellipse->m_f3pos[0], ellipse->m_f3pos[1], ellipse->m_f3pos[2]);
        min -= dir * ellipse->m_f3radius[0] + side * ellipse->m_f3radius[1] + up * ellipse->m_f3radius[2];
        max += dir * ellipse->m_f3radius[0] + side * ellipse->m_f3radius[1] + up * ellipse->m_f3radius[2];
        break;
    }
    case kAUDIO_VOLUME_CONE: {
        tAudioVolumeSphere* sphere = static_cast<tAudioVolumeSphere*>(volume);
        min.x = sphere->m_f3pos[0] - sphere->m_fRadius;
        min.y = sphere->m_f3pos[1] - sphere->m_fRadius;
        min.z = sphere->m_f3pos[2] - sphere->m_fRadius;
        max.x = sphere->m_f3pos[0] + sphere->m_fRadius;
        max.y = sphere->m_f3pos[1] + sphere->m_fRadius;
        max.z = sphere->m_f3pos[2] + sphere->m_fRadius;
        break;
    }
    case kAUDIO_VOLUME_AMBIENT: {
        tAudioVolumeSphere* sphere = static_cast<tAudioVolumeSphere*>(volume);
        min.x = sphere->m_f3pos[0] - sphere->m_fRadius;
        min.y = sphere->m_f3pos[1] - sphere->m_fRadius;
        min.z = sphere->m_f3pos[2] - sphere->m_fRadius;
        max.x = sphere->m_f3pos[0] + sphere->m_fRadius;
        max.y = sphere->m_f3pos[1] + sphere->m_fRadius;
        max.z = sphere->m_f3pos[2] + sphere->m_fRadius;
        break;
    }
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", AddInstanceToGrid__11cWorldSoundP14tInstanceAudio);
#ifdef SKIP_ASM
void cWorldSound::AddInstanceToGrid(tInstanceAudio* audio)
{
    if (audio == 0 || audio->Instance == 0 || audio->Unknown10->NumVolumes == 0) {
        return;
    }
    t3Vector min;
    t3Vector max;
    CalcInstAudioBoundingBox(audio, min, max);
    cBXNash* bxNash = cAudioInterface::getGame()->getNash();
    audio->Unknown08 = 5;
    bxNash->addnode(nash::kNodeType2, audio, tBoundBox(min, max));
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", RemoveInstanceFromGrid__11cWorldSoundP14tInstanceAudio);
#ifdef SKIP_ASM
void cWorldSound::RemoveInstanceFromGrid(tInstanceAudio* audio)
{
    if (audio && audio->Instance && audio->Unknown10->NumVolumes) {
        t3Vector min;
        t3Vector max;
        CalcInstAudioBoundingBox(audio, min, max);
        cAudioInterface::getGame()->getNash()->remnode(nash::kNodeType2, audio, tBoundBox(min, max));
        RemoveInstanceFromOverlapList(audio);
    }
}
#endif
