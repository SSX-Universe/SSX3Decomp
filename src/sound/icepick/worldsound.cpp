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
#ifdef SKIP_ASM
// Plays the triggers of the instance's audio volumes that contain position.
// center, offset, dist and vol are shared by the cases: retail keeps each in one stack slot or register.
void cWorldSound::TriggerGridAudioNode(const t4Vector& position, int view, tInstanceAudio* audio)
{
    const float* instPos = audio->Instance->m_fmTransform.Unknown00[3];
    t3Vector origin;
    tAudioVolume* volumes[4];
    t3Vector center;
    t3Vector offset;
    float dist;
    float vol;
    origin = t3Vector(instPos[0], instPos[1], instPos[2]);
    tUnknownAudioVolumeData* data = audio->Unknown10;
    char* cursor = data->Unknown08;
    cursor += data->NumUnknown00 * 4;
    int numVolumes = data->NumVolumes;
    int i;
    for (int j = 0; j < numVolumes; j++) {
        volumes[j] = reinterpret_cast<tAudioVolume*>(cursor);
        switch (volumes[j]->m_eType) {
        case kAUDIO_VOLUME_SPHERE:
            cursor += sizeof(tAudioVolumeSphere);
            break;
        case kAUDIO_VOLUME_ELLIPSE:
            cursor += sizeof(tAudioVolumeEllipse);
            break;
        case kAUDIO_VOLUME_CONE:
            cursor += sizeof(tAudioVolumeCone);
            break;
        case kAUDIO_VOLUME_AMBIENT:
            cursor += sizeof(tAudioVolumeAmbient);
            break;
        }
    }

    for (i = 0; i < numVolumes; i++) {
        tAudioVolume* volume = volumes[i];
        switch (volume->m_eType) {
        case kAUDIO_VOLUME_SPHERE: {
            tAudioVolumeSphere* sphere = static_cast<tAudioVolumeSphere*>(volume);
            center = origin + t3Vector(sphere->m_f3pos[0], sphere->m_f3pos[1], sphere->m_f3pos[2]);
            offset = position - t4Vector(center, 0.0f);
            dist = EA::Math::fAbs(~offset);
            if (dist < sphere->m_fRadius) {
                vol = CalculateVolume(sphere->m_fDecayRate, dist / sphere->m_fRadius);
                gWorldTriggerManager->HandleTrigger(reinterpret_cast<int>(audio->Instance), i, view, sphere->m_eTrigger,
                                                    vol, true, center);
            }
            break;
        }
        case kAUDIO_VOLUME_ELLIPSE: {
            tAudioVolumeEllipse* ellipse = static_cast<tAudioVolumeEllipse*>(volume);
            center = origin + t3Vector(ellipse->m_f3pos[0], ellipse->m_f3pos[1], ellipse->m_f3pos[2]);
            offset = position - t4Vector(center, 0.0f);
            t3Vector dir;
            t3Vector side;
            t3Vector up;
            t3Vector zaxis;
            dir = t3Vector(ellipse->m_f3dir[0], ellipse->m_f3dir[1], ellipse->m_f3dir[2]);
            zaxis = t3Vector(0.0f, 0.0f, 1.0f);
            side = zaxis % dir;
            side = side * (1.0f / ~side);
            up = dir % side;
            float a = dir * offset;
            float b = side * offset;
            float c = up * offset;
            float fa;
            float fb;
            float fc;
            if (ellipse->m_f3radius[0] != 0.0f) {
                fa = a * a / (ellipse->m_f3radius[0] * ellipse->m_f3radius[0]);
            } else {
                fa = 0.0f;
            }
            if (ellipse->m_f3radius[1] != 0.0f) {
                fb = b * b / (ellipse->m_f3radius[1] * ellipse->m_f3radius[1]);
            } else {
                fb = 0.0f;
            }
            if (ellipse->m_f3radius[2] != 0.0f) {
                fc = c * c / (ellipse->m_f3radius[2] * ellipse->m_f3radius[2]);
            } else {
                fc = 0.0f;
            }
            dist = fa + fb + fc;
            if (dist < 1.0f) {
                vol = CalculateVolume(ellipse->m_fDecayRate, dist);
                gWorldTriggerManager->HandleTrigger(reinterpret_cast<int>(audio->Instance), i, view,
                                                    ellipse->m_eTrigger, vol, true, center);
            }
            break;
        }
        case kAUDIO_VOLUME_CONE: {
            tAudioVolumeCone* cone = static_cast<tAudioVolumeCone*>(volume);
            center = origin + t3Vector(cone->m_f3pos[0], cone->m_f3pos[1], cone->m_f3pos[2]);
            t3Vector offset = t3Vector(position) - center;
            dist = EA::Math::fAbs(~offset);
            if (dist < cone->m_fRadius) {
                float inv = 1.0f / dist;
                offset.x *= inv;
                offset.y *= inv;
                offset.z *= inv;
                float dot = offset * t3Vector(cone->m_f3dir[0], cone->m_f3dir[1], cone->m_f3dir[2]);
                if (cone->m_fcoscone < dot) {
                    vol = CalculateVolume(cone->m_fDecayRate, dist / cone->m_fRadius);
                    float coneAngle = EA::Math::fACos(cone->m_fcoscone);
                    vol *= CalculateVolume(cone->m_fDropOff, EA::Math::fACos(dot) / coneAngle);
                    gWorldTriggerManager->HandleTrigger(reinterpret_cast<int>(audio->Instance), i, view,
                                                        cone->m_eTrigger, vol, true, center);
                }
            }
            break;
        }
        case kAUDIO_VOLUME_AMBIENT: {
            tAudioVolumeAmbient* ambient = static_cast<tAudioVolumeAmbient*>(volume);
            center = origin + t3Vector(ambient->m_f3pos[0], ambient->m_f3pos[1], ambient->m_f3pos[2]);
            t4Vector offset = position - t4Vector(center, 0.0f);
            dist = EA::Math::fAbs(~offset);
            if (dist < ambient->m_fRadius) {
                if (dist <= 0.9f) {
                    vol = 1.0f;
                } else {
                    vol = 1.0f - dist;
                    vol *= 10.0f;
                }
                gWorldTriggerManager->HandleTrigger(reinterpret_cast<int>(audio->Instance), i, view,
                                                    ambient->m_eTrigger, vol, false, center);
            }
            break;
        }
        }
    }
}
#endif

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
    tAudioVolume* volumes[4];

    for (int i = 0; i < numVolumes; i++) {
        volumes[i] = reinterpret_cast<tAudioVolume*>(cursor);
        switch (volumes[i]->m_eType) {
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
        switch (volumes[0]->m_eType) {
        case 0:
            trigger = volumes[j]->m_eTrigger;
            break;
        case 1:
            trigger = volumes[j]->m_eTrigger;
            break;
        case 2:
            trigger = volumes[j]->m_eTrigger;
            break;
        case 3:
            trigger = volumes[j]->m_eTrigger;
            break;
        default:
            trigger = volumes[j]->m_eTrigger;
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

