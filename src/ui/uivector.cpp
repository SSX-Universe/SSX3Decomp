#include "common.h"
#include "ui/uivector.h"

INCLUDE_ASM("ui/uivector", __9cUIVectorP9cUIScreenP8cUIThing);
#ifdef SKIP_ASM
cUIVector::cUIVector(cUIScreen* screen, cUIThing* parent)
    : cUIThing(screen, parent)
{
    mpTriangles = 0;
    mpVertexColour = 0;
    mpVertexPosition = 0;
    mpVertexPositionRender = 0;
    mpUV = 0;
    mpVertices = 0;
}
#endif

INCLUDE_ASM("ui/uivector", _$_9cUIVector);
#ifdef SKIP_ASM
cUIVector::~cUIVector()
{
    delete[] mpVertexColour;
    delete[] mpVertexPosition;
    delete[] mpVertexPositionRender;
    delete[] mpUV;
    delete[] mpVertices;
}
#endif

INCLUDE_ASM("ui/uivector", setColour__9cUIVectorRC5tARGB);

INCLUDE_ASM("ui/uivector", setUIData__9cUIVectorP13tUIBaseObject);

INCLUDE_RODATA("ui/uivector", D_004940C8);

INCLUDE_RODATA("ui/uivector", D_004940D8);

INCLUDE_RODATA("ui/uivector", D_004940E8);

INCLUDE_RODATA("ui/uivector", D_004940F8);

INCLUDE_ASM("ui/uivector", setChannelData__9cUIVectorUsf);

INCLUDE_ASM("ui/uivector", setChannelDataKCP__9cUIVectorUiPs);

INCLUDE_ASM("ui/uivector", render2D__9cUIVectorff);

INCLUDE_ASM("ui/uivector", update__9cUIVectorUs);
#ifdef SKIP_ASM
void cUIVector::update(unsigned short ev)
{
    if (mpAnim != 0) {
        mpAnim->updateThing(this, mAnimPlaybackStatus, ev);
        mpAnim->updateFrame(mAnimPlaybackStatus);
    }
}
#endif

INCLUDE_ASM("ui/uivector", getSize__9cUIVectorR8t3Vector);

INCLUDE_ASM("ui/uivector", setSize__9cUIVectorRC8t3Vector);

