#ifndef MAIN_GAMEOBJNODES_H
#define MAIN_GAMEOBJNODES_H

#pragma interface

#include "common.h"
#include "object/objnode.h"
#include "visualfx/aivisualeffectsman.h"
#include "visualfx/visualeffectsman.h"
#include "util/ssxstatsman.h"

// The object nodes that update and render cGame's effect and stats managers (PSP names). cGame::load makes
// each with its manager; their methods are in main/gamerender.

// Updates and renders the SSX stats manager. Size 0x14.
class cSSXStatsObjNode : public cObjNode {
public:
    cSSXStatsObjNode() : cObjNode(4) { SSXStatsMan = cSSXStatsMan::construct(); }
    ~cSSXStatsObjNode();
    void update();
    void render();

    /* 0x10 */ cSSXStatsMan* SSXStatsMan;
};

// Updates and renders the visual effects manager (cGame's VisualEffectsMan). Size 0x14.
class cVisualEffectsObjNode : public cObjNode {
public:
    cVisualEffectsObjNode() : cObjNode(3) { VisualEffectsMan = cVisualEffectsMan::construct(); }
    ~cVisualEffectsObjNode();
    void update();
    void render();

    /* 0x10 */ cVisualEffectsMan* VisualEffectsMan;
};

// Updates and renders the AI visual effects. Size 0x14.
class cAIVisualEffectsObjNode : public cObjNode {
public:
    cAIVisualEffectsObjNode() : cObjNode(6) { aivisualEffectsMan = cAIVisualEffectsMan::construct(); }
    ~cAIVisualEffectsObjNode();
    void update();
    void render();

    /* 0x10 */ cAIVisualEffectsMan* aivisualEffectsMan;
};


// Out-of-line copies in inline/game_244240 (#pragma implementation).

inline cVisualEffectsObjNode::~cVisualEffectsObjNode()
{
    delete VisualEffectsMan;
}

inline void cVisualEffectsObjNode::update()
{
    VisualEffectsMan->update();
}

inline void cVisualEffectsObjNode::render()
{
    VisualEffectsMan->render();
}


inline cAIVisualEffectsObjNode::~cAIVisualEffectsObjNode()
{
    delete aivisualEffectsMan;
}

inline void cAIVisualEffectsObjNode::update()
{
    aivisualEffectsMan->update(); // descriptive name
}

inline void cAIVisualEffectsObjNode::render()
{
    aivisualEffectsMan->render(); // descriptive name
}

inline cSSXStatsObjNode::~cSSXStatsObjNode()
{
    delete SSXStatsMan;
}

inline void cSSXStatsObjNode::update()
{
    SSXStatsMan->update();
}

inline void cSSXStatsObjNode::render()
{
    SSXStatsMan->render();
}

#endif /* MAIN_GAMEOBJNODES_H */
