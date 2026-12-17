#include "common.h"
#include "util/ssxstatsman.h"
#include "bx/memman.h"

cSSXStatsMan* gSSXStatsMan = 0; // PSP name: the instance the constructor registers

INCLUDE_RODATA("util/ssxstatsman", D_00486758);

INCLUDE_ASM("util/ssxstatsman", SSXStatsMan__Fv);
#ifdef SKIP_ASM
cSSXStatsMan* SSXStatsMan()
{
    return gSSXStatsMan;
}
#endif

INCLUDE_ASM("util/ssxstatsman", construct__12cSSXStatsMan);
#ifdef SKIP_ASM
cSSXStatsMan* cSSXStatsMan::construct()
{
    return new ("SSXStatsMan", 0, 0) cSSXStatsMan;
}
#endif

INCLUDE_ASM("util/ssxstatsman", nextCamera__12cSSXStatsMan);
#ifdef SKIP_ASM
void cSSXStatsMan::nextCamera()
{
}
#endif

INCLUDE_ASM("util/ssxstatsman", prevCamera__12cSSXStatsMan);
#ifdef SKIP_ASM
void cSSXStatsMan::prevCamera()
{
}
#endif

INCLUDE_ASM("util/ssxstatsman", playerPosition__12cSSXStatsMan);
#ifdef SKIP_ASM
t4Vector cSSXStatsMan::playerPosition()
{
    return t4Vector::Zero;
}
#endif

INCLUDE_ASM("util/ssxstatsman", playerFacing__12cSSXStatsMan);
#ifdef SKIP_ASM
t4Vector cSSXStatsMan::playerFacing()
{
    return t4Vector::Zero;
}
#endif

INCLUDE_ASM("util/ssxstatsman", cameraPosition__12cSSXStatsMan);
#ifdef SKIP_ASM
t4Vector cSSXStatsMan::cameraPosition()
{
    return t4Vector::Zero;
}
#endif

INCLUDE_ASM("util/ssxstatsman", cameraPitch__12cSSXStatsMan);
#ifdef SKIP_ASM
float cSSXStatsMan::cameraPitch()
{
    return 0.0f;
}
#endif

INCLUDE_ASM("util/ssxstatsman", cameraHeading__12cSSXStatsMan);
#ifdef SKIP_ASM
float cSSXStatsMan::cameraHeading()
{
    return 0.0f;
}
#endif

INCLUDE_ASM("util/ssxstatsman", update__12cSSXStatsMan);
#ifdef SKIP_ASM
void cSSXStatsMan::update()
{
}
#endif

INCLUDE_ASM("util/ssxstatsman", render__12cSSXStatsMan);
#ifdef SKIP_ASM
void cSSXStatsMan::render()
{
}
#endif

INCLUDE_ASM("util/ssxstatsman", __12cSSXStatsMan);
#ifdef SKIP_ASM
// The constructor registers the one stats manager in gSSXStatsMan (PSP name).
cSSXStatsMan::cSSXStatsMan()
{
    gSSXStatsMan = this;
}
#endif

