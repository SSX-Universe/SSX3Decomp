#include "common.h"
#include "sound/icepick/worldsound.h"
#include "eamath.h"
#include "object/instancenode.h"
#include "intersect/bxnash.h"
#include "main/game.h"
#include "sound/audiointerface.h"
#include "world/world.h"
#include "world/worldcache.h"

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
    tUnknownAudioFileHeader* header = reinterpret_cast<tUnknownAudioFileHeader*>(file);
    if (header->Endian != 0) {
        return false;
    }
    tInstanceAudio* instances = header->Instances;
    int numInstances = header->NumInstances;
    tInstanceAudio* audio = instances;
    for (int i = 0; i < numInstances; i++, audio++) {
        audio->Unknown10 = reinterpret_cast<tUnknownAudioVolumeData*>(file + audio->Unknown10Offset);
        tResourceID instanceId;
        instanceId.m_ID = audio->InstanceId;
        if (instanceId.m_ID != 0xFFFFFFFF) {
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
    tUnknownAudioFileHeader* header = reinterpret_cast<tUnknownAudioFileHeader*>(file);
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

    tUnknownAudioVolumeData* data = audio->Unknown10;
    int numUnknown00 = data->NumUnknown00;
    char* words = data->Unknown08;
    char* cursor = words + numUnknown00 * 4;
    for (int i = 0; i < data->NumVolumes; i++) {
        tUnknownAudioVolume* volume = reinterpret_cast<tUnknownAudioVolume*>(cursor);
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
        switch (volume->Type) {
        case 0:
            cursor += 0x1C;
            break;
        case 1:
            cursor += 0x30;
            break;
        case 2:
            cursor += 0x30;
            break;
        case 3:
            cursor += 0x18;
            break;
        }
    }

    const float* position = audio->Instance->m_fmTransform.Unknown00[3];
    min.x += position[0];
    min.y += position[1];
    min.z += position[2];
    max.x += position[0];
    max.y += position[1];
    max.z += position[2];
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", CalcAudioVolumeBox__11cWorldSoundP19tUnknownAudioVolumeR8t3VectorT2);
#ifdef SKIP_ASM
// The volume's bounding box: a cube around the sphere, cone and ambient volumes, and for an ellipse the box spanned by
// its radii along its direction and two axes at right angles to it.
void cWorldSound::CalcAudioVolumeBox(tUnknownAudioVolume* volume, t3Vector& min, t3Vector& max)
{
    switch (volume->Type) {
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
    if (audio && audio->Instance && audio->Unknown10->NumVolumes) {
        t3Vector min;
        t3Vector max;
        CalcInstAudioBoundingBox(audio, min, max);
        audio->Unknown08 = 5;
        cAudioInterface::getGame()->getNash()->addnode(nash::kNodeType2, audio, tBoundBox(min, max));
    }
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

INCLUDE_ASM("sound/icepick/worldsound", update__17cAudioOverlapListRC8t4Vector);
#ifdef SKIP_ASM
// Rebuilds the list once the position has moved more than 10 units from where it was last built.
void cAudioOverlapList::update(const t4Vector& position)
{
    if (lastposition.w == 0.0f || ~(position - lastposition) > 10.0f) {
        numoverlaps = 0;
        cAudioInterface::getGame()->getNash()->intersect(AudioOverlapCallback(this), PointProximityTest(position));
        lastposition = position;
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", RemoveInstanceFromOverlapList__11cWorldSoundP14tInstanceAudio);
#ifdef SKIP_ASM
void cWorldSound::RemoveInstanceFromOverlapList(tInstanceAudio* audio)
{
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < m_OverlapLists[i].getnumoverlaps(); j++) {
            if (m_OverlapLists[i].getoverlap(j) == audio) {
                m_OverlapLists[i].resetoverlap(j);
            }
        }
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", TriggerWorldAudio__11cWorldSoundRC8t4Vectori);
#ifdef SKIP_ASM
void cWorldSound::TriggerWorldAudio(const t4Vector& position, int view)
{
    m_OverlapLists[view].update(position);
    for (int i = 0; i < m_OverlapLists[view].getnumoverlaps(); i++) {
        if (m_OverlapLists[view].getoverlap(i)) {
            TriggerGridAudioNode(position, view, m_OverlapLists[view].getoverlap(i));
        }
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", TriggerGridAudioNode__11cWorldSoundRC8t4VectoriP14tInstanceAudio);

INCLUDE_ASM("sound/icepick/worldsound", GetAudioVolumeTriggers__11cWorldSoundP15tInstanceRecordRiN32);
#ifdef SKIP_ASM
// Returns the numbers of an instance's (up to four) audio volumes, 0 for those it doesn't have.
void cWorldSound::GetAudioVolumeTriggers(tInstanceRecord* instance, int& trigger0, int& trigger1,
    int& trigger2, int& trigger3)
{
    tUnknownAudioVolumeData* data = instance->m_pInstanceAudio->Unknown10;
    int numVolumes = data->NumVolumes;
    int numUnknown00 = data->NumUnknown00;
    char* cursor = data->Unknown08;
    cursor += numUnknown00 * 4;
    tUnknownAudioVolume* volumes[4];

    for (int i = 0; i < numVolumes; i++) {
        volumes[i] = reinterpret_cast<tUnknownAudioVolume*>(cursor);
        switch (volumes[i]->Type) {
        case 0:
            cursor += 0x1C;
            break;
        case 1:
            cursor += 0x30;
            break;
        case 2:
            cursor += 0x30;
            break;
        case 3:
            cursor += 0x18;
            break;
        }
    }

    trigger0 = 0;
    trigger1 = 0;
    trigger2 = 0;
    trigger3 = 0;

    for (int j = 0; j < numVolumes; j++) {
        int trigger;
        // Retail tests the first volume's type here; every case reads the same word.
        switch (volumes[0]->Type) {
        case 0:
            trigger = volumes[j]->Unknown04;
            break;
        case 1:
            trigger = volumes[j]->Unknown04;
            break;
        case 2:
            trigger = volumes[j]->Unknown04;
            break;
        case 3:
            trigger = volumes[j]->Unknown04;
            break;
        default:
            trigger = volumes[j]->Unknown04;
            break;
        }
        switch (j) {
        case 0:
            trigger0 = trigger;
            break;
        case 1:
            trigger1 = trigger;
            break;
        case 2:
            trigger2 = trigger;
            break;
        case 3:
            trigger3 = trigger;
            break;
        }
    }
}
#endif

INCLUDE_ASM("sound/icepick/worldsound", CalculateVolume__11cWorldSoundff);
#ifdef SKIP_ASM
// The volume at a distance (0 at the centre to 1 at the edge) for a falloff curve.
float cWorldSound::CalculateVolume(float type, float distance)
{
    switch (static_cast<int>(type)) {
    case 0:
        distance = distance * distance;
        distance = 1.0f - distance;
        break;
    case 1:
        distance = distance / (1.5f - distance * 0.5f);
        distance = 1.0f - distance;
        break;
    case 2:
        distance = 1.0f - distance;
        break;
    case 3:
        distance = 1.0f - distance;
        distance = distance / (1.5f - distance * 0.5f);
        break;
    case 4:
        distance = 1.0f - distance;
        distance = distance * distance;
        break;
    case 5:
        if (distance <= 0.7f) {
            distance = 1.0f;
        } else {
            distance = 1.0f - distance;
            distance = distance * (1.0f / (1.0f - 0.7f));
        }
        break;
    default:
        distance = 0.0f;
        break;
    }
    return distance;
}
#endif

