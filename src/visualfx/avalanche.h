#ifndef VISUALFX_AVALANCHE_H
#define VISUALFX_AVALANCHE_H

#include "common.h"

struct tAvalanche;

// One node of an avalanche. Size 0x120; only what decompiled code uses is declared.
struct tAvalancheNode {
    void calculate(tAvalanche* avalanche);

    /* 0x000 */ char Unknown000[0xF4];
    /* 0x0F4 */ tAvalancheNode* m_next;
};

// One avalanche: a list of nodes. Only what decompiled code uses is declared.
struct tAvalanche {
    void calculate();

    /* 0x0 */ int m_id;
    /* 0x4 */ tAvalancheNode* m_nodeList;
    /* 0x8 */ tAvalanche* m_next;
};

// The avalanche effect. Size 0x4, vtable pointer at 0x0 (retail vtable 0x488648; the PSP build derives it from
// cVisualEffect, which slot 4, deferredRender, comes from). Only what decompiled code uses is declared.
class cAvalanche {
public:
    cAvalanche() { init(); }
    virtual ~cAvalanche();
    virtual void update();
    virtual void render();
    virtual void deferredRender();
    virtual void init();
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
