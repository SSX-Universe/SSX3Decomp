#ifndef VISUALFX_AVALANCHE_H
#define VISUALFX_AVALANCHE_H

#include "common.h"
#include "object/instancenode.h"
#include "render/particle.h"
#include "_Unknown/cVisualEffect.h"

struct tAvalanche;

// One node of an avalanche. Size 0x120; only what decompiled code uses is declared.
struct tActiveAvalancheNode;

struct tAvalancheNode {
    void calculate(tAvalanche* avalanche);
    unsigned short getBaseType() const { return m_baseType; }

    /* 0x000 */ char Unknown000[0xF0]; // m_data, m_start
    /* 0x0F0 */ unsigned short m_baseType;
    /* 0x0F2 */ char Unknown0F2[0x2];
    /* 0x0F4 */ tAvalancheNode* m_next;
    /* 0x0F8 */ tInstanceRecord* m_instance;
    /* 0x0FC */ char Unknown0FC[0x18];
    /* 0x114 */ tActiveAvalancheNode* m_activeNode;
    /* 0x118 */ char Unknown118[0x8];
};

// The moving, emitting state of a node while it plays. Only the members used by decompiled code are declared.
struct tActiveAvalancheNode {
    void end(bool force);

    /* 0x000 */ char Unknown000[0xD0];
    /* 0x0D0 */ cDynamicColourEmitter m_emitter;
    /* 0x2E0 */ tAvalancheNode* m_node;
    /* 0x2E4 */ tActiveAvalancheNode* m_next;
    /* 0x2E8 */ char Unknown2E8[0x8];
};

// A playing avalanche (PSP layout). Only the members used by decompiled code are declared.
struct tActiveAvalanche {
    void buildArray();

    /* 0x0 */ tAvalanche* m_avalanche;
    /* 0x4 */ tActiveAvalancheNode* m_activeNodeList;
    /* 0x8 */ tActiveAvalancheNode** m_activeNodeArray;
};

// A node hitting the ground (names from the PSP build). Size 0x4.
struct tAvalancheGroundCollision {
    /* 0x0 */ unsigned short m_time;
    /* 0x2 */ unsigned short m_nodeId;
};

// One avalanche: a list of nodes. Only what decompiled code uses is declared.
struct tAvalanche {
    void calculate();
    void addGroundCollision(int time, tAvalancheNode* node);

    /* 0x0 */ int m_id;
    /* 0x4 */ tAvalancheNode* m_nodeList;
    /* 0x8 */ tAvalanche* m_next;
    /* 0x00C */ unsigned short m_numCollisions;
    /* 0x00E */ unsigned short m_numGroundCollisions;
    /* 0x010 */ char Unknown010[0x100]; // m_collisions[32]
    /* 0x110 */ tAvalancheGroundCollision m_groundCollisions[64];
};

// The avalanche effect. Size 0x4, vtable pointer at 0x0 (retail vtable 0x488648; slot 4, deferredRender, is
// cVisualEffect's). Only what decompiled code uses is declared.
class cAvalanche : public cVisualEffect {
public:
    cAvalanche() { init(); }
    virtual ~cAvalanche();
    virtual void update();
    virtual void render();
    virtual void init();
    static tActiveAvalancheNode m_activeNodes[64];
    static tAvalanche* m_avalancheList;
    static void calculate();
    static void reset();
    static void resolve(void* data);
    static void resolveDataPointers();
    static void* m_filedata;
    static bool m_fileDataDeleteable;
    static bool m_badCookie;
    static void end();
    static void LoadData();
    static void SaveData();
    static void SaveData(bool, const char*);
};

#endif /* VISUALFX_AVALANCHE_H */
