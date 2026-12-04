#include "common.h"
#include "fe/fe.h"
#include "render/graphicsman.h"

INCLUDE_ASM("fe/feridermanager", __15cFERiderManager);
#ifdef SKIP_ASM
cFERiderManager::cFERiderManager() {}
#endif

INCLUDE_ASM("fe/feridermanager", _$_15cFERiderManager);
#ifdef SKIP_ASM
cFERiderManager::~cFERiderManager()
{
    purge();
}
#endif

INCLUDE_ASM("fe/feridermanager", init__15cFERiderManager);
#ifdef SKIP_ASM
void cFERiderManager::init()
{
    for (int i = 0; i < 2; i++) {
        mRiders[i].setProfileIndex(i);
    }
}
#endif

INCLUDE_ASM("fe/feridermanager", purge__15cFERiderManager);
#ifdef SKIP_ASM
void cFERiderManager::purge()
{
    for (int i = 0; i < 2; i++) {
        mRiders[i].purge();
    }
}
#endif

INCLUDE_ASM("fe/feridermanager", setHumanCharacter__15cFERiderManageriib);
#ifdef SKIP_ASM
void cFERiderManager::setHumanCharacter(int index, int charID, bool loadAll)
{
    mRiders[index].setCharID(charID, loadAll);
}
#endif

INCLUDE_ASM("fe/feridermanager", getHuman__C15cFERiderManageri);
#ifdef SKIP_ASM
const cFERider* cFERiderManager::getHuman(int index) const
{
    return &mRiders[index];
}
#endif

INCLUDE_ASM("fe/feridermanager", getHuman__15cFERiderManageri);
#ifdef SKIP_ASM
cFERider* cFERiderManager::getHuman(int index)
{
    return &mRiders[index];
}
#endif

INCLUDE_ASM("fe/feridermanager", isHumanVisible__15cFERiderManageri);
#ifdef SKIP_ASM
bool cFERiderManager::isHumanVisible(int index)
{
    return mRiders[index].mVisible;
}
#endif

INCLUDE_ASM("fe/feridermanager", setHumanVisible__15cFERiderManagerib);
#ifdef SKIP_ASM
void cFERiderManager::setHumanVisible(int index, bool visible)
{
    mRiders[index].setVisible(visible);
}
#endif

INCLUDE_ASM("fe/feridermanager", render__15cFERiderManager);
#ifdef SKIP_ASM
// 95.68%, see docs/problematic_functions.md.
// Sets the front end's specular and rim textures, then draws each visible rider.
void cFERiderManager::render()
{
    cGraphicsMan* gm = cGraphicsMan::TheGraphicsMan;
    gm->m_SpecularTextureId[eRSCamera0] = 46;
    gm->m_RimTextureId[eRSCamera0] = 47;
    gm->mSpecTexID = gm->m_EffectTexMap[46];
    for (int i = 0; i < 2; i++) {
        if (mRiders[i].mVisible) {
            mRiders[i].render();
        }
    }
}
#endif

INCLUDE_ASM("fe/feridermanager", update__15cFERiderManager);
#ifdef SKIP_ASM
void cFERiderManager::update()
{
    for (int i = 0; i < 2; i++) {
        mRiders[i].func_0019F138();
    }
}
#endif
