#ifndef SOUND_ICEPICK_WORLDSOUND_H
#define SOUND_ICEPICK_WORLDSOUND_H

#include "common.h"
#include "vector.h"
#include "intersect/nash.h"
#include "wscript/wscriptman.h"

struct tInstanceRecord;

// The volume types (PSP eAudioVolumeType).
enum eAudioVolumeType {
    kAUDIO_VOLUME_SPHERE = 0,
    kAUDIO_VOLUME_ELLIPSE = 1,
    kAUDIO_VOLUME_CONE = 2,
    kAUDIO_VOLUME_AMBIENT = 3,
};

// One audio volume record (PSP tAudioVolume, size 4: just m_eType). The records vary in size by type
// (sphere 0x1C, ellipse and cone 0x30, ambient 0x18).
struct tAudioVolume {
    /* 0x0 */ eAudioVolumeType m_eType;
    // The PSP declares this in each derived volume (eAudioTrigger m_eTrigger at 0x4 in all four); kept here
    // because the code reads it through the base pointer. GetAudioVolumeTriggers returns it.
    /* 0x4 */ int m_eTrigger;
};

// The sphere volume (PSP name and layout; the cone and ambient volumes start the same way).
struct tAudioVolumeSphere : public tAudioVolume {
    /* 0x08 */ float m_f3pos[3];
    /* 0x14 */ float m_fRadius;
    /* 0x18 */ float m_fDecayRate;
};

// The ellipse volume (PSP name and layout): radii along m_f3dir and two axes at right angles to it.
struct tAudioVolumeEllipse : public tAudioVolume {
    /* 0x08 */ float m_f3pos[3];
    /* 0x14 */ float m_f3radius[3];
    /* 0x20 */ float m_f3dir[3];
    /* 0x2C */ float m_fDecayRate;
};

// The cone volume (PSP name and layout): inside it when nearer than m_fRadius and within the cone around m_f3dir
// whose cosine is m_fcoscone.
struct tAudioVolumeCone : public tAudioVolume {
    /* 0x08 */ float m_f3pos[3];
    /* 0x14 */ float m_fRadius;
    /* 0x18 */ float m_f3dir[3];
    /* 0x24 */ float m_fDecayRate;
    /* 0x28 */ float m_fcoscone;
    /* 0x2C */ float m_fDropOff;
};

// The ambient volume (PSP name and layout).
struct tAudioVolumeAmbient : public tAudioVolume {
    /* 0x08 */ float m_f3pos[3];
    /* 0x14 */ float m_fRadius;
};

// The data tInstanceAudio points to: a header, NumUnknown00 words, then NumVolumes volume records. No PSP name.
struct tInstanceAudioData {
    /* 0x0 */ int NumUnknown00;
    /* 0x4 */ int NumVolumes;
    /* 0x8 */ char Unknown08[1]; // the words, then the volume records
};

// An instance record's audio (size 0x18 in the PSP build, whose member names are lost). It is a node in the
// collision octree.
struct tInstanceAudio : public nash::Node {
    /* 0x08 */ int Unknown08; // 5 once it is in the octree
    // The instance's resource ID in the file; a pointer (or 0) once resolved.
    union {
        /* 0x0C */ tInstanceRecord* Instance;
        /* 0x0C */ unsigned int InstanceId; // tResourceID::m_uiRID
    };
    // An offset from the start of the audio file until resolved.
    union {
        /* 0x10 */ tInstanceAudioData* m_pAudioData; // PSP name (a tAudioData* there)
        /* 0x10 */ int m_iAudioDataOffset;
    };
    /* 0x14 */ char Unknown14[0x4];
};

// The start of a section's audio file; the instance audio records follow it. No PSP name.
struct tAudioFileHeader {
    /* 0x0 */ char Endian; // 0 for a file this build can read
    /* 0x1 */ char Unknown01[0xB];
    /* 0xC */ int NumInstances;
    /* 0x10 */ tInstanceAudio Instances[1];
};

// The audio instances overlapping a viewport. Size 0x120 (names from the PSP build).
class cAudioOverlapList {
public:
    void update(const t4Vector& position);
    int getnumoverlaps() const { return numoverlaps; }
    tInstanceAudio* getoverlap(int i) { return overlaps[i]; }
    void resetoverlap(int i) { overlaps[i] = 0; }

    cAudioOverlapList()
    {
        numoverlaps = 0;
        lastposition = t4Vector::Zero;
    }

    /* 0x000 */ int numoverlaps;
    /* 0x004 */ tInstanceAudio* overlaps[64];
    /* 0x104 */ char Unknown104[0xC];
    /* 0x110 */ t4Vector lastposition;
};

// Adds the audio instances a point is inside to an overlap list (PSP name; the octree's query callback).
struct AudioOverlapCallback {
    AudioOverlapCallback(cAudioOverlapList* ao) : list(ao) {}
    void operator()(const nash::Cell& cell) const;

    /* 0x0 */ cAudioOverlapList* list;
};

// The octree test for a point (PSP name).
struct PointProximityTest {
    PointProximityTest(const t4Vector& p) : point(&p) {}
    // Outside the key's cell grown by 0.2 of its size, or crossing it (never entirely inside).
    nash::ProximityResult operator()(const nash::CellKey& key) const;

    /* 0x0 */ const t4Vector* point;
};

// The world's audio emitters. On the PS2 the overlap lists start at offset 0 (the PSP build puts 0xF0 bytes of
// file names first). Only the members used by decompiled code are declared.
class cWorldSound {
public:
    cWorldSound(bool dynamic);
    ~cWorldSound();
    bool InitWorldAudioFile(char* pIcePickData, tResourceID RID);
    void PurgeWorldAudioFile(char* pIcePickData, tResourceID RID);
    bool ResolveAudioFile(char* pIcePickData, tResourceID RID);
    bool DesolveAudioFile(char* pIcePickData);
    bool CreateAudioGrid(char* pIcePickData, tInstanceAudio* pInstAudioList, int iNumInstAudio);
    void CalcInstAudioBoundingBox(tInstanceAudio* pInst, t3Vector& t3min, t3Vector& t3max);
    void CalcAudioVolumeBox(tAudioVolume* pAVol, t3Vector& t3min, t3Vector& t3max);
    void AddInstanceToGrid(tInstanceAudio* pInst);
    void RemoveInstanceFromGrid(tInstanceAudio* pInst);
    void RemoveInstanceFromOverlapList(tInstanceAudio* pInst);
    void TriggerWorldAudio(const t4Vector& wpos, int ViewPort);
    void TriggerGridAudioNode(const t4Vector& wpos, int ViewPort, tInstanceAudio* pInstA);
    float CalculateVolume(float DecayRateType, float dist);
    void GetAudioVolumeTriggers(tInstanceRecord* pInst, int& t1, int& t2, int& t3, int& t4);

    /* 0x000 */ cAudioOverlapList m_OverlapLists[2];
    /* 0x240 */ char Unknown240[0x10]; // size 0x250 (cGame::loadTrack allocates it); the PSP has its cLinkMemory links here
};

#endif /* SOUND_ICEPICK_WORLDSOUND_H */
