#ifndef OBJECT_CROWDMAN3D_H
#define OBJECT_CROWDMAN3D_H

#include "common.h"
#include "vector.h"
#include "world/chunkresolve.h"
#include "wscript/wscriptman.h"

class cReplayFramePtr;
class cMeshAnimFrame;

// A resource ID that starts out invalid (the section's first member to be constructed).
struct tInvalidResourceID : tResourceID {
    tInvalidResourceID() { m_ID = 0xFFFFFFFF; }
    tInvalidResourceID& operator=(const tResourceID& id)
    {
        m_ID = id.m_ID;
        return *this;
    }
};

// One crowd instance of a block (no source name). Size 0x8.
struct tUnknownCrowd3DInstance {
    tUnknownCrowd3DInstance() { Id.m_ID = 0xFFFFFFFF; }
    /* 0x0 */ tResourceID Id;
    /* 0x4 */ int TextureFrame; // the random flip texture it is drawn with
};

// The part of a block that a replay frame keeps (no source name). Size 0x10C.
struct tUnknownCrowd3DSectionState {
    /* 0x000 */ int NumInstances;
    /* 0x004 */ tInvalidResourceID InstanceId; // the instance whose model and materials the block uses
    /* 0x008 */ unsigned int ModelIndex; // the model resource's index; 0xFFFFFFFF when the block is free
    /* 0x00C */ tUnknownCrowd3DInstance Instances[32];
};

// One of the five blocks the 3D crowd manager keeps: up to 32 instances that share an animated model, and
// the animation state they are drawn with (no source name). Size 0x1F4. Its methods are unnamed (see
// docs/unnamed_symbols.md).
class tUnknownCrowd3DSection : public tUnknownCrowd3DSectionState {
public:
    tUnknownCrowd3DSection() { func_003442E0(); }
    ~tUnknownCrowd3DSection() { func_00344348(); }

    void func_003442E0();                       // empties the block
    void func_00344348();                       // frees the animation data
    void func_00344368(tResourceID id);         // starts the block with its first instance
    void func_003443A8();                       // builds the animation data and the material block
    void func_00344730(int frame);              // sets the flipping materials' texture
    void func_00344800();                       // frees the animation frames and matrices
    void func_00344898(unsigned int section);   // removes the instances of a world section
    void func_003449F0();                       // advances the animation
    void func_00344AA0();                       // builds the mesh matrices
    void func_00344E18();                       // draws the instances
    void func_00344FC0(cReplayFramePtr* data);  // saves to a replay frame
    void func_00344FF8(cReplayFramePtr* data);  // restores from a replay frame

    // Adds an instance to a free slot, hiding it from the normal draw. Does nothing when full.
    void add(tResourceID id);
    // Takes an instance out of the block and shows it again; the last one empties the block.
    void remove(tResourceID id);

    /* 0x10C */ int NumAnimFrames;
    /* 0x110 */ int NumMaterials;
    /* 0x114 */ int NumTextures; // textures in the first flipping material's flip, 0 if none
    /* 0x118 */ tTexFlipMaterialBlockRecord MaterialBlock;
    /* 0x1DC */ float Time;
    /* 0x1E0 */ float AnimTime;
    /* 0x1E4 */ float TimeStep;
    /* 0x1E8 */ t4Matrix* AnimMats; // one per mesh of the model
    /* 0x1EC */ cMeshAnimFrame* AnimFrames; // one per animated mesh
    /* 0x1F0 */ tModelRecord* Model;
};

// The 3D crowd manager. The name is from the July 17 prototype's "!TheCrowdMan3d" assert. Size 0x9C4.
class cCrowdMan3d {
public:
    cCrowdMan3d(); // retail 0x343A68 (cGame::load calls it on its new CrowdMan3d)
    ~cCrowdMan3d();

    void func_00343BC0();                      // empties all blocks
    void func_00343C08(unsigned int section);  // removes the instances of a world section
    void func_00343C60(tResourceID id);        // adds an instance
    void func_00343F38(tResourceID id);        // removes an instance
    void func_003440C8();                      // updates the used blocks
    void func_00344138();                      // draws the used blocks
    void func_003441A8(cReplayFramePtr* data); // saves to a replay frame
    void func_00344240(cReplayFramePtr* data); // restores from a replay frame

    /* 0x000 */ tUnknownCrowd3DSection Sections[5];
};

extern cCrowdMan3d* TheCrowdMan3d;

#endif /* OBJECT_CROWDMAN3D_H */
