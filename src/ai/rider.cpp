#include "common.h"
#include "bx/memman.h"
#include "ai/ridermetrix.h"
#include "visualfx/worldlightman.h"
#include "main/game.h"
#include "main/ssxapp.h"
#include "ai/rider.h"

INCLUDE_ASM("ai/rider", func_0011A0C0);

INCLUDE_ASM("ai/rider", func_0011A0D0);

INCLUDE_ASM("ai/rider", func_0011A0E0);

INCLUDE_ASM("ai/rider", func_0011A110);

INCLUDE_ASM("ai/rider", func_0011A168);

INCLUDE_ASM("ai/rider", func_0011A228);

INCLUDE_ASM("ai/rider", func_0011A7A8);

INCLUDE_ASM("ai/rider", func_0011A8C8);

INCLUDE_ASM("ai/rider", func_0011B1A8);

INCLUDE_ASM("ai/rider", func_0011B2C0);

INCLUDE_ASM("ai/rider", func_0011B3F8);

INCLUDE_ASM("ai/rider", func_0011B678);

INCLUDE_ASM("ai/rider", __6cRider);

INCLUDE_ASM("ai/rider", func_0011B978);

INCLUDE_ASM("ai/rider", cRider_addFocusBox);

INCLUDE_ASM("ai/rider", addRiderMetrix__6cRider);
#ifdef SKIP_ASM
void cRider::addRiderMetrix()
{
    RiderMetrix = new ("RiderMetrix", 0, 0) cRiderMetrix;
    RiderMetrix->linkToRider(this);
}
#endif

INCLUDE_ASM("ai/rider", func_0011BBE8);

INCLUDE_ASM("ai/rider", func_0011BD60);

INCLUDE_ASM("ai/rider", func_0011BE88);

INCLUDE_ASM("ai/rider", func_0011C0E0);

INCLUDE_ASM("ai/rider", func_0011C138);

INCLUDE_ASM("ai/rider", cRider_initOnce);

INCLUDE_ASM("ai/rider", loadRider__6cRider);

INCLUDE_ASM("ai/rider", initAlways__6cRider);

INCLUDE_ASM("ai/rider", isLoaded__6cRider);
#ifdef SKIP_ASM
bool cRider::isLoaded()
{
    // The PSP build tests the same state twice, so this is how the source read.
    if (LoadingState == 7) {
        return true;
    }
    return LoadingState == 7;
}
#endif

INCLUDE_ASM("ai/rider", func_0011D660);

INCLUDE_ASM("ai/rider", func_0011DD98);

INCLUDE_ASM("ai/rider", func_0011DE60);

INCLUDE_ASM("ai/rider", func_0011DF18);

INCLUDE_ASM("ai/rider", func_0011DFE0);

INCLUDE_ASM("ai/rider", cRider_updateOrientationImplicit);

INCLUDE_ASM("ai/rider", func_0011E150);

INCLUDE_ASM("ai/rider", func_0011EB60);

INCLUDE_ASM("ai/rider", func_0011EB98);

INCLUDE_ASM("ai/rider", func_0011F3D8);

INCLUDE_ASM("ai/rider", cRider_doLeanPoseAdjust);

INCLUDE_ASM("ai/rider", func_0011FE78);

INCLUDE_ASM("ai/rider", func_0011FE98);

INCLUDE_ASM("ai/rider", func_0011FEA8);

INCLUDE_ASM("ai/rider", func_0011FEC8);

INCLUDE_ASM("ai/rider", func_0011FEE8);

INCLUDE_ASM("ai/rider", func_0011FEF8);

INCLUDE_ASM("ai/rider", func_0011FF18);

INCLUDE_ASM("ai/rider", getHipPosition__C6cRider);
#ifdef SKIP_ASM
t4Vector cRider::getHipPosition() const
{
    return AnimModel->getSkelPose()[HipSkelIndex].P;
}
#endif

INCLUDE_ASM("ai/rider", func_0011FF70);

INCLUDE_ASM("ai/rider", cRider_getMass);

INCLUDE_ASM("ai/rider", func_00120038);

INCLUDE_ASM("ai/rider", func_00120090);

INCLUDE_ASM("ai/rider", func_001200D0);

INCLUDE_ASM("ai/rider", func_00120378);

INCLUDE_ASM("ai/rider", func_00120D58);

INCLUDE_ASM("ai/rider", func_00120D90);

INCLUDE_ASM("ai/rider", func_00120E30);

INCLUDE_ASM("ai/rider", updateOverlapList__6cRider);
#ifdef SKIP_ASM
void cRider::updateOverlapList()
{
    OverlapList->geteverything(BoundBox);
    updateActiveLights();
}
#endif

INCLUDE_ASM("ai/rider", func_00120E88);

INCLUDE_ASM("ai/rider", func_00120EB8);

INCLUDE_ASM("ai/rider", func_00120ED8);

INCLUDE_ASM("ai/rider", func_00120F20);

INCLUDE_ASM("ai/rider", func_00121068);

INCLUDE_ASM("ai/rider", func_001210B0);

INCLUDE_ASM("ai/rider", func_001211F8);

INCLUDE_ASM("ai/rider", func_001216E0);

INCLUDE_ASM("ai/rider", func_00121700);

INCLUDE_ASM("ai/rider", func_00121728);

INCLUDE_ASM("ai/rider", func_00121750);

INCLUDE_ASM("ai/rider", func_001217F8);

INCLUDE_ASM("ai/rider", func_00121818);

INCLUDE_ASM("ai/rider", func_001218D0);

INCLUDE_ASM("ai/rider", func_00121950);

INCLUDE_ASM("ai/rider", func_00121AA0);

INCLUDE_ASM("ai/rider", func_00121F30);

INCLUDE_ASM("ai/rider", func_00122048);

INCLUDE_ASM("ai/rider", updateActiveLights__6cRider);
#ifdef SKIP_ASM
// Picks the world lights that light the rider, scored from the hip position.
void cRider::updateActiveLights()
{
    t4Vector hip = getHipPosition();
    SSXApp->Game->WorldLightMan->IntersectLights(hip, OverlapList, ActiveLights, 8);
}
#endif

INCLUDE_ASM("ai/rider", func_001220D8);

INCLUDE_ASM("ai/rider", func_00122278);

INCLUDE_ASM("ai/rider", func_00122448);

INCLUDE_ASM("ai/rider", func_001225C0);

INCLUDE_ASM("ai/rider", func_001225F0);

INCLUDE_ASM("ai/rider", func_00122618);

INCLUDE_ASM("ai/rider", func_00122638);

INCLUDE_ASM("ai/rider", func_00122658);

INCLUDE_ASM("ai/rider", func_00122680);

INCLUDE_ASM("ai/rider", func_00122898);

INCLUDE_ASM("ai/rider", func_00122C28);

INCLUDE_ASM("ai/rider", func_00122C88);

INCLUDE_ASM("ai/rider", func_00122C98);

INCLUDE_ASM("ai/rider", func_00122CD0);

INCLUDE_ASM("ai/rider", func_00122CF0);

INCLUDE_ASM("ai/rider", func_00122D78);

INCLUDE_ASM("ai/rider", func_00122E50);

INCLUDE_ASM("ai/rider", func_00122EE8);

INCLUDE_ASM("ai/rider", func_00123128);

INCLUDE_ASM("ai/rider", func_00123168);

INCLUDE_ASM("ai/rider", func_001231A8);

INCLUDE_ASM("ai/rider", func_00123210);

INCLUDE_ASM("ai/rider", func_001234D0);

INCLUDE_ASM("ai/rider", func_001235F8);

INCLUDE_ASM("ai/rider", func_00123640);

INCLUDE_ASM("ai/rider", func_00123B48);

INCLUDE_ASM("ai/rider", func_00123DA8);

INCLUDE_ASM("ai/rider", func_00123E30);

INCLUDE_ASM("ai/rider", func_00123F38);

INCLUDE_ASM("ai/rider", func_001241C0);

INCLUDE_ASM("ai/rider", func_001242B0);

INCLUDE_ASM("ai/rider", func_00124788);

INCLUDE_ASM("ai/rider", func_00125038);

INCLUDE_ASM("ai/rider", func_001250A8);

INCLUDE_ASM("ai/rider", func_00125108);

INCLUDE_ASM("ai/rider", func_00125228);

INCLUDE_ASM("ai/rider", cRider_quitEvent);

INCLUDE_ASM("ai/rider", func_00125448);

INCLUDE_ASM("ai/rider", func_00125958);

INCLUDE_ASM("ai/rider", func_00125970);

INCLUDE_ASM("ai/rider", func_00125AD0__Fv);
#ifdef SKIP_ASM
void func_00125AD0() {}
#endif

