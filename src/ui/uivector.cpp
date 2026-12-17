#include "common.h"
#include "bx/memman.h"
#include "render/graphicsman.h"
#include "ui/uivector.h"

INCLUDE_ASM("ui/uivector", __9cUIVectorP9cUIScreenP8cUIThing);
#ifdef SKIP_ASM
cUIVector::cUIVector(cUIScreen* pScreen, cUIThing* pParent)
    : cUIThing(pScreen, pParent)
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
#ifdef SKIP_ASM
// Gives every vertex the colour, with its channels truncated to whole steps of 0-255.
void cUIVector::setColour(const tARGB& colour)
{
    tARGB vertexColour = colour;
    mColour = colour;
    if (mpVertexColour != 0) {
        vertexColour.A = static_cast<int>(colour.A * 255.0f);
        vertexColour.R = static_cast<int>(colour.R * 255.0f);
        vertexColour.G = static_cast<int>(colour.G * 255.0f);
        vertexColour.B = static_cast<int>(colour.B * 255.0f);
        for (unsigned int i = 0; i < mAttrVector.mNumVertices; i++) {
            mpVertexColour[i] = vertexColour;
        }
    }
}
#endif

INCLUDE_ASM("ui/uivector", setUIData__9cUIVectorP13tUIBaseObject);
#ifdef SKIP_ASM
// Sets up the shape from its record: the flags, the triangle list after it and the vertex arrays. An unfilled
// shape also gets line vertices.
void cUIVector::setUIData(tUIBaseObject* pUIBase)
{
    cUIThing::setUIData(pUIBase);
    tUIVector* vector = static_cast<tUIVector*>(pUIBase);
    mAttrVector.mFill = vector->mFlags & 1;
    mAttrVector.mLoop = vector->mFlags & 2;
    mAttrVector.mNumTriangles = vector->mNumTriangles;
    if (mAttrVector.mNumTriangles) {
        mpTriangles = reinterpret_cast<unsigned char*>(vector + 1);
    }
    mAttrVector.mNumVertices = vector->mNumVertices;
    if (vector->mNumVertices) {
        mpVertexColour = new ("UIVectorClr", 0x100, 0) tARGB[vector->mNumVertices];
        mpVertexPosition = new ("UIVectorVtx", 0x100, 0) t3Vector[vector->mNumVertices];
        mpVertexPositionRender = new ("UIVectorVtxRdr", 0x100, 0) t3Vector[vector->mNumVertices];
        for (int i = 0; i < vector->mNumVertices; i++) {
            mpVertexPosition[i] = t3Vector::Zero;
        }
    }
    if (!mAttrVector.mFill) {
        mpVertices = new ("UIVectorLine", 0x100, 0) tBxVertex[mAttrVector.mNumVertices];
    }
}
#endif

INCLUDE_RODATA("ui/uivector", D_004940C8);

INCLUDE_RODATA("ui/uivector", D_004940D8);

INCLUDE_RODATA("ui/uivector", D_004940E8);

INCLUDE_RODATA("ui/uivector", D_004940F8);

INCLUDE_ASM("ui/uivector", setChannelData__9cUIVectorUsf);
#ifdef SKIP_ASM
// Channels from 21 up animate the vertices, nine per vertex: position, texture coordinates, then colour.
void cUIVector::setChannelData(unsigned short channel, float data)
{
    if (mpVertexPosition == 0) {
        return;
    }
    if (channel >= 21) {
        channel -= 21;
        unsigned short vertex = channel / 9u;
        if (vertex < mAttrVector.mNumVertices) {
            unsigned short component = channel % 9u;
            switch (component) {
            case 0:
                mpVertexPosition[vertex].Vector.X = data;
                break;
            case 1:
                mpVertexPosition[vertex].Vector.Y = data;
                break;
            case 2:
                mpVertexPosition[vertex].Vector.Z = data;
                break;
            case 3:
                mpUV[vertex].Vector.X = data;
                break;
            case 4:
                mpUV[vertex].Vector.Y = data;
                break;
            case 5:
                mpVertexColour[vertex].A = data;
                break;
            case 6:
                mpVertexColour[vertex].R = data;
                break;
            case 7:
                mpVertexColour[vertex].G = data;
                break;
            case 8:
                mpVertexColour[vertex].B = data;
                break;
            }
        }
    } else {
        cUIThing::setChannelData(channel, data);
    }
}
#endif

INCLUDE_ASM("ui/uivector", setChannelDataKCP__9cUIVectorUiPs);
#ifdef SKIP_ASM
// setChannelData for a keyframe packet's (channel, value) pairs.
void cUIVector::setChannelDataKCP(unsigned int NumChannels, short* pPtr)
{
    if (mpVertexPosition == 0) {
        return;
    }
    for (unsigned int i = 0; i < NumChannels; i++, pPtr += 2) {
        float value = pPtr[1];
        int channel = pPtr[0];
        if (channel >= 21) {
            channel -= 21;
            unsigned short vertex = channel / 9;
            if (vertex < mAttrVector.mNumVertices) {
                switch (channel % 9) {
                case 0:
                    mpVertexPosition[vertex].Vector.X = value;
                    break;
                case 1:
                    mpVertexPosition[vertex].Vector.Y = value;
                    break;
                case 2:
                    mpVertexPosition[vertex].Vector.Z = value;
                    break;
                case 5:
                    mpVertexColour[vertex].A = value;
                    break;
                case 6:
                    mpVertexColour[vertex].R = value;
                    break;
                case 7:
                    mpVertexColour[vertex].G = value;
                    break;
                case 8:
                    mpVertexColour[vertex].B = value;
                    break;
                }
            }
        } else {
            switch (channel) {
            case 0:
                mPosition.Vector.X = value;
                break;
            case 1:
                mPosition.Vector.Y = value;
                break;
            case 9:
                mScale.Vector.X = value * (1.0f / 100.0f);
                break;
            case 10:
                mScale.Vector.Y = value * (1.0f / 100.0f);
                break;
            case 12:
                setPivot(static_cast<unsigned char>(value));
                break;
            case 13:
                mColour.A = value * (1.0f / 255.0f);
                break;
            case 14:
                mColour.R = value * (1.0f / 255.0f);
                break;
            case 15:
                mColour.G = value * (1.0f / 255.0f);
                break;
            case 16:
                mColour.B = value * (1.0f / 255.0f);
                break;
            case 6:
                mSize.Vector.X = value;
                break;
            case 7:
                mSize.Vector.Y = value;
                break;
            }
        }
    }
}
#endif

// The PSP build reaches a vertex position's x and y through t4vect::x() / t4vect::y(), inlined reference accessors.
static inline float& vecX(t4Vector& vec) { return vec.Vector.X; }
static inline float& vecY(t4Vector& vec) { return vec.Vector.Y; }

INCLUDE_ASM("ui/uivector", render2D__9cUIVectorff);
#ifdef SKIP_ASM
// Scales the vertices into the render copy, then draws them at the element's position: a filled shape as its
// indexed triangles, an outline as a line strip.
void cUIVector::render2D(float x, float y)
{
    if (mpVertexPosition == 0) {
        return;
    }
    for (unsigned int i = 0; i < mAttrVector.mNumVertices; i++) {
        mpVertexPositionRender[i] = mpVertexPosition[i];
        mpVertexPositionRender[i].Vector.X *= mScale.Vector.X;
        mpVertexPositionRender[i].Vector.Y *= mScale.Vector.Y;
    }
    // cUIThing::getDrawLayer (only declared): retail loads mAttr's second byte.
    cGraphicsMan::TheGraphicsMan->SetDrawLayer((reinterpret_cast<const unsigned char*>(&mAttr)[1] & 0x1F) + 9);
    cGraphicsMan::TheGraphicsMan->SetTexture(-1, 0);
    if (mAttrVector.mFill) {
        t3Vector offset(mPosition.Vector.X + x, mPosition.Vector.Y + y, 0.0f);
        cGraphicsMan::TheGraphicsMan->RenderIndexedTriList(mAttrVector.mNumTriangles, mAttrVector.mNumVertices,
                                                           mpTriangles, mpVertexPositionRender, 0, mpVertexColour,
                                                           offset);
    } else if (mpVertices != 0) {
        for (unsigned int i = 0; i < mAttrVector.mNumVertices; i++) {
            mpVertices[i].p = t4Vector(mpVertexPositionRender[i], 1.0f);
            vecX(mpVertices[i].p) += mPosition.Vector.X + x;
            vecY(mpVertices[i].p) += mPosition.Vector.Y + y;
            mpVertices[i].one = 1.0f;
            mpVertices[i].u = 0.0f;
            mpVertices[i].v = 0.0f;
            mpVertices[i].a = static_cast<unsigned int>(mpVertexColour[i].A * 0.5f);
            mpVertices[i].r = static_cast<unsigned int>(mpVertexColour[i].R * 0.5f);
            mpVertices[i].g = static_cast<unsigned int>(mpVertexColour[i].G * 0.5f);
            mpVertices[i].b = static_cast<unsigned int>(mpVertexColour[i].B * 0.5f);
        }
        cGraphicsMan::TheGraphicsMan->RenderLineStrip(mAttrVector.mNumVertices,
                                                      reinterpret_cast<const tBxVertex*>(mpVertices), 0);
    }
}
#endif

INCLUDE_ASM("ui/uivector", update__9cUIVectorUs);
#ifdef SKIP_ASM
void cUIVector::update(unsigned short FrameNum)
{
    if (mpAnim != 0) {
        mpAnim->updateThing(this, mAnimPlaybackStatus, FrameNum);
        mpAnim->updateFrame(mAnimPlaybackStatus);
    }
}
#endif

INCLUDE_ASM("ui/uivector", getSize__9cUIVectorR8t3Vector);
#ifdef SKIP_ASM
// The width and height of the vertices' bounding box.
void cUIVector::getSize(t3Vector& Size)
{
    if (mpVertexPosition != 0) {
        float minX = 1000.0f;
        float maxX = -1000.0f;
        float minY = 1000.0f;
        float maxY = -1000.0f;
        Size = t3Vector::Zero;
        for (unsigned int i = 0; i < mAttrVector.mNumVertices; i++) {
            if (mpVertexPosition[i].Vector.X < minX) {
                minX = mpVertexPosition[i].Vector.X;
            }
            if (mpVertexPosition[i].Vector.X > maxX) {
                maxX = mpVertexPosition[i].Vector.X;
            }
            if (mpVertexPosition[i].Vector.Y < minY) {
                minY = mpVertexPosition[i].Vector.Y;
            }
            if (mpVertexPosition[i].Vector.Y > maxY) {
                maxY = mpVertexPosition[i].Vector.Y;
            }
        }
        Size.Vector.X = maxX - minX;
        Size.Vector.Y = maxY - minY;
    }
}
#endif

INCLUDE_ASM("ui/uivector", setSize__9cUIVectorRC8t3Vector);
#ifdef SKIP_ASM
// A four-vertex shape is rebuilt as a rectangle of the new size, keeping vertex 0.
void cUIVector::setSize(const t3Vector& vec)
{
    if (mAttrVector.mNumVertices == 4) {
        for (signed char i = 1; i < 4; i++) {
            mpVertexPosition[i] = mpVertexPosition[0];
        }
        mpVertexPosition[1].Vector.X += vec.Vector.X;
        mpVertexPosition[3].Vector.Y += vec.Vector.Y;
        mpVertexPosition[2].Vector.X += vec.Vector.X;
        mpVertexPosition[2].Vector.Y += vec.Vector.Y;
    }
    mSize = vec;
}
#endif

INCLUDE_ASM("ui/uivector", func_003A3F08__FPCce);
#ifdef SKIP_ASM
// A variadic stub (retail has its debug printing compiled out) that returns its format string.
const char* func_003A3F08(const char* format, ...)
{
    return format;
}
#endif

#include "confman/cfm_sav.h"
#include "ui/uisound.h"
#include "vector.h"

#ifdef SKIP_ASM
// The UI globals this initialiser sets up after cfm_sav.h colours (DevvyDont: the end of all_in_one_ui). No
// source names; the placeholders are the ones the ui units already declare.
cUISoundInterface gUISoundNull;       // the silent default sound interface
t2Vector kDefaultShadowOffset(2.0f, 2.0f); // the text shadow offset (cUIText::render2D, PSP name)
#endif

INCLUDE_ASM("ui/uivector", func_003A3F48__Fii);
#ifdef SKIP_ASM
// The static initialiser and destructor, which GCC builds from the colours and the globals above. Its symbol gets
// this name through config/static_inits.txt (scripts/rename_static_init.py); its stubs func_003A6648 and
// func_003A6668 are other _Unknown files.
#endif

INCLUDE_RODATA("ui/uivector", _vt$9cUIVector);

INCLUDE_RODATA("ui/uivector", _vt$13cUITextScroll);

INCLUDE_RODATA("ui/uivector", _vt$9cUISlider);

INCLUDE_RODATA("ui/uivector", _vt$11cUIProgress);

INCLUDE_RODATA("ui/uivector", _vt$12cUIScrollBar);

INCLUDE_RODATA("ui/uivector", _vt$7cUIText);

INCLUDE_RODATA("ui/uivector", _vt$9cUIScreen);

INCLUDE_RODATA("ui/uivector", _vt$9cUIThread);

INCLUDE_RODATA("ui/uivector", _vt$8cUIState);

INCLUDE_RODATA("ui/uivector", _vt$10cUIListBox);

INCLUDE_RODATA("ui/uivector", _vt$7cUIPair);

INCLUDE_RODATA("ui/uivector", _vt$7cUIMenu);

INCLUDE_RODATA("ui/uivector", _vt$8cUIGroup);

INCLUDE_RODATA("ui/uivector", _vt$7cUIIcon);

INCLUDE_RODATA("ui/uivector", _vt$15cListOpSetFocus);

INCLUDE_RODATA("ui/uivector", D_00494BB8);

INCLUDE_RODATA("ui/uivector", _vt$8cUIThing);

INCLUDE_RODATA("ui/uivector", D_00494C98);

INCLUDE_RODATA("ui/uivector", _vt$9cListNode);

INCLUDE_RODATA("ui/uivector", _vt$13cListOperator);

INCLUDE_RODATA("ui/uivector", _vt$12cUIAnimation);

INCLUDE_RODATA("ui/uivector", D_00494D40);

