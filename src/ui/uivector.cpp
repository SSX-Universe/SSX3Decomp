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
#ifdef SKIP_ASM
// The width and height of the vertices' bounding box.
void cUIVector::getSize(t3Vector& size)
{
    if (mpVertexPosition != 0) {
        float minX = 1000.0f;
        float maxX = -1000.0f;
        float minY = 1000.0f;
        float maxY = -1000.0f;
        size = t3Vector::Zero;
        for (unsigned int i = 0; i < mAttrVector.mNumVertices; i++) {
            if (mpVertexPosition[i].x < minX) {
                minX = mpVertexPosition[i].x;
            }
            if (mpVertexPosition[i].x > maxX) {
                maxX = mpVertexPosition[i].x;
            }
            if (mpVertexPosition[i].y < minY) {
                minY = mpVertexPosition[i].y;
            }
            if (mpVertexPosition[i].y > maxY) {
                maxY = mpVertexPosition[i].y;
            }
        }
        size.x = maxX - minX;
        size.y = maxY - minY;
    }
}
#endif

INCLUDE_ASM("ui/uivector", setSize__9cUIVectorRC8t3Vector);
#ifdef SKIP_ASM
// A four-vertex shape is rebuilt as a rectangle of the new size, keeping vertex 0.
void cUIVector::setSize(const t3Vector& size)
{
    if (mAttrVector.mNumVertices == 4) {
        for (signed char i = 1; i < 4; i++) {
            mpVertexPosition[i] = mpVertexPosition[0];
        }
        mpVertexPosition[1].x += size.x;
        mpVertexPosition[3].y += size.y;
        mpVertexPosition[2].x += size.x;
        mpVertexPosition[2].y += size.y;
    }
    mSize = size;
}
#endif

