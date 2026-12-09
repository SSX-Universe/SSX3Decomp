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
// Sets the front end's specular and rim textures, then draws each visible rider. One byte pointer serves the graphics
// manager and then the riders (DevvyDont's form; the member form swaps two registers).
void cFERiderManager::render()
{
    char* base = (char*)cGraphicsMan::TheGraphicsMan;
    *(int*)(base + 0x24) = 46;
    *(int*)(base + 0x84) = 47;
    *(int*)(base + 0x10A8) = *(int*)(base + 0x1008);
    for (int i = 0; i < 2; i++) {
        base = (char*)&mRiders[i];
        if (*(int*)(base + 0xCC8) != 0) {
            ((cFERider*)base)->render();
        }
    }
}
#endif

INCLUDE_ASM("fe/feridermanager", update__15cFERiderManager);
#ifdef SKIP_ASM
void cFERiderManager::update()
{
    for (int i = 0; i < 2; i++) {
        mRiders[i].update();
    }
}
#endif
