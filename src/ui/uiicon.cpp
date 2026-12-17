#include "common.h"
#include "ui/uiicon.h"
#include "ui/uiscreen.h"
#include "ui/uistate.h"
#include "ui/uiengine.h"
#include "render/graphicsman.h"
#include "util/menu.h"
#include "eamath.h"

INCLUDE_ASM("ui/uiicon", setUIData__7cUIIconP13tUIBaseObject);
#ifdef SKIP_ASM
void cUIIcon::setUIData(tUIBaseObject* pUIBase)
{
    cUIThing::setUIData(pUIBase);
    tUIIcon* icon = static_cast<tUIIcon*>(pUIBase);
    mAttrIcon.mIconFlip = (icon->mIconFlags >> 2) & 1;
    mAttrIcon.mIconRotate = static_cast<unsigned char>(icon->mIconFlags) & 3;
    mpTextureElem = mpScreen->mpState->mpEngine->mTextureBank.getElementByHashname(icon->mTextureID);
    setTileUV(icon->mTiledU * 0.01f, icon->mTiledV * 0.01f);
}
#endif

INCLUDE_ASM("ui/uiicon", SwapFloats__FPfT0);
#ifdef SKIP_ASM
// Swaps two floats (PSP name and signature).
void SwapFloats(float* pA, float* pB)
{
    float temp = *pA;
    *pA = *pB;
    *pB = temp;
}
#endif

// t4vect::z() in the PSP build: a reference to the element.
static inline float& vecZ(t4Vector& v) { return v.Vector.Z; }

INCLUDE_ASM("ui/uiicon", render2D__7cUIIconff);
#ifdef SKIP_ASM
// descriptive: x/y-only t3Matrix * t4Vector, w passed through; no PSP, July 17 or EA name (PSP uses
// t3mat::operator*, which includes z).
static inline t4Vector RotateXY(const t3Matrix& m, const t4Vector& v)
{
    t4Vector r;
    r.Vector.X = m.Matrix.M[0][0] * v.Vector.X + m.Matrix.M[1][0] * v.Vector.Y;
    r.Vector.Y = m.Matrix.M[0][1] * v.Vector.X + m.Matrix.M[1][1] * v.Vector.Y;
    r.Vector.Z = m.Matrix.M[0][2] * v.Vector.X + m.Matrix.M[1][2] * v.Vector.Y;
    r.Vector.W = v.Vector.W;
    return r;
}

// Draws the icon as a textured quad: flipped and turned in quarter turns per its attributes, rotated by mAngle about
// its position and tinted with mColour.
void cUIIcon::render2D(float x, float y)
{
    tBxVertex vertices[4];

    if (mpTextureElem) {
        cGraphicsMan::TheGraphicsMan->SetTexture(mpTextureElem->mSourceShape, 0);
        vertices[0].u = mpTextureElem->mLeft;
        vertices[0].v = mpTextureElem->mTop;
        vertices[1].u = mpTextureElem->mRight;
        vertices[1].v = mpTextureElem->mTop;
        vertices[2].u = mpTextureElem->mLeft;
        vertices[2].v = mpTextureElem->mBottom;
        vertices[3].u = mpTextureElem->mRight;
        vertices[3].v = mpTextureElem->mBottom;
    } else if (mTextureID > 0) {
        cGraphicsMan::TheGraphicsMan->SetTexture(mTextureID, 0);
        vertices[0].u = 0.0f;
        vertices[0].v = 0.0f;
        vertices[1].u = 1.0f;
        vertices[1].v = 0.0f;
        vertices[2].u = 0.0f;
        vertices[2].v = 1.0f;
        vertices[3].u = 1.0f;
        vertices[3].v = 1.0f;
    } else {
        cGraphicsMan::TheGraphicsMan->SetTexture(-1, 0);
    }

    if (mAttrIcon.mIconFlip) {
        SwapFloats(&vertices[0].u, &vertices[1].u);
        SwapFloats(&vertices[0].v, &vertices[1].v);
        SwapFloats(&vertices[2].u, &vertices[3].u);
        SwapFloats(&vertices[2].v, &vertices[3].v);
    }

    for (char i = 0; i < mAttrIcon.mIconRotate; i++) {
        float t = vertices[0].u;
        vertices[0].u = vertices[2].u;
        vertices[2].u = vertices[3].u;
        vertices[3].u = vertices[1].u;
        vertices[1].u = t;
        t = vertices[0].v;
        vertices[0].v = vertices[2].v;
        vertices[2].v = vertices[3].v;
        vertices[3].v = vertices[1].v;
        vertices[1].v = t;
    }

    t3Vector pos(mPosition);
    t3Vector size;
    t3Vector scale;
    getScale(scale);
    getSize(size);
    size.Vector.X *= scale.Vector.X;
    size.Vector.Y *= scale.Vector.Y;
    applyPivot(&pos, size);
    pos.Vector.X += x;
    pos.Vector.Y += y;

    t3Matrix rotation;
    rotation.setIdentity();
    if (mAngle.Vector.X != 0.0f) {
        rotation.rotate(t3Vector(1.0f, 0.0f, 0.0f), mAngle.Vector.X);
    }
    if (mAngle.Vector.Y != 0.0f) {
        rotation.rotate(t3Vector(0.0f, 1.0f, 0.0f), mAngle.Vector.Y);
    }
    if (mAngle.Vector.Z != 0.0f) {
        rotation.rotate(t3Vector(0.0f, 0.0f, 1.0f), mAngle.Vector.Z);
    }

    t3Vector topLeft(pos - mPosition);
    t3Vector bottomRight((pos + size) - mPosition);
    vertices[0].p = RotateXY(rotation, t4Vector(topLeft.Vector.X, topLeft.Vector.Y, 0.0f, 1.0f));
    vertices[1].p = RotateXY(rotation, t4Vector(bottomRight.Vector.X, topLeft.Vector.Y, 0.0f, 1.0f));
    vertices[2].p = RotateXY(rotation, t4Vector(topLeft.Vector.X, bottomRight.Vector.Y, 0.0f, 1.0f));
    vertices[3].p = RotateXY(rotation, t4Vector(bottomRight.Vector.X, bottomRight.Vector.Y, 0.0f, 1.0f));
    vertices[0].p += t4Vector(mPosition, 0.0f);
    vertices[1].p += t4Vector(mPosition, 0.0f);
    vertices[2].p += t4Vector(mPosition, 0.0f);
    vertices[3].p += t4Vector(mPosition, 0.0f);

    for (int i = 0; i < 4; i++) {
        vecZ(vertices[i].p) = 0.0f;
        vertices[i].a = static_cast<int>(mColour.A * 128.0f);
        vertices[i].r = static_cast<int>(mColour.R * 128.0f);
        vertices[i].g = static_cast<int>(mColour.G * 128.0f);
        vertices[i].b = static_cast<int>(mColour.B * 128.0f);
        vertices[i].one = 1.0f;
    }

    cGraphicsMan::TheGraphicsMan->PushDrawState();
    cGraphicsMan::TheGraphicsMan->SetTextureClamp(GM_CLAMP_CLAMPU_CLAMPV);
    cGraphicsMan::TheGraphicsMan->SetDrawLayer(getDrawLayer() + 9);
    cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, vertices, 0);
    cGraphicsMan::TheGraphicsMan->PopDrawState();
}
#endif

INCLUDE_ASM("ui/uiicon", setTextureByHashValue__7cUIIconi);
#ifdef SKIP_ASM
// Points the icon at the texture with the given name hash in the engine's texture bank.
void cUIIcon::setTextureByHashValue(int hashVal)
{
    mpTextureElem = mpScreen->mpState->mpEngine->mTextureBank.getElementByHashname(hashVal);
}
#endif
