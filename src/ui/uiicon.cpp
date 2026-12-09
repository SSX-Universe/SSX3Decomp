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
void cUIIcon::setUIData(tUIBaseObject* data)
{
    cUIThing::setUIData(data);
    tUIIcon* icon = static_cast<tUIIcon*>(data);
    mAttrIcon.mIconFlip = (icon->mIconFlags >> 2) & 1;
    mAttrIcon.mIconRotate = static_cast<unsigned char>(icon->mIconFlags) & 3;
    mpTextureElem = mpScreen->mpState->mpEngine->mTextureBank.getElementByHashname(icon->mTextureID);
    setTileUV(icon->mTiledU * 0.01f, icon->mTiledV * 0.01f);
}
#endif

INCLUDE_ASM("ui/uiicon", func_00398A60__FRfT0);
#ifdef SKIP_ASM
// Swaps two floats.
void func_00398A60(float& a, float& b)
{
    float t = a;
    a = b;
    b = t;
}
#endif

// t4vect::z() in the PSP build: a reference to the element.
static inline float& vecZ(t4Vector& v) { return v.z; }

INCLUDE_ASM("ui/uiicon", render2D__7cUIIconff);
#ifdef SKIP_ASM
// descriptive: x/y-only t3Matrix * t4Vector, w passed through; no PSP, July 17 or EA name (PSP uses
// t3mat::operator*, which includes z).
static inline t4Vector RotateXY(const t3Matrix& m, const t4Vector& v)
{
    t4Vector r;
    r.x = m.m[0][0] * v.x + m.m[1][0] * v.y;
    r.y = m.m[0][1] * v.x + m.m[1][1] * v.y;
    r.z = m.m[0][2] * v.x + m.m[1][2] * v.y;
    r.w = v.w;
    return r;
}

// Draws the icon as a textured quad: flipped and turned in quarter turns per its attributes, rotated by mAngle about
// its position and tinted with mColour.
void cUIIcon::render2D(float x, float y)
{
    tUnknownMenuVertex vertices[4];

    if (mpTextureElem) {
        cGraphicsMan::TheGraphicsMan->SetTexture(mpTextureElem->mSourceShape, 0);
        vertices[0].Uv.x = mpTextureElem->mLeft;
        vertices[0].Uv.y = mpTextureElem->mTop;
        vertices[1].Uv.x = mpTextureElem->mRight;
        vertices[1].Uv.y = mpTextureElem->mTop;
        vertices[2].Uv.x = mpTextureElem->mLeft;
        vertices[2].Uv.y = mpTextureElem->mBottom;
        vertices[3].Uv.x = mpTextureElem->mRight;
        vertices[3].Uv.y = mpTextureElem->mBottom;
    } else if (mTextureID > 0) {
        cGraphicsMan::TheGraphicsMan->SetTexture(mTextureID, 0);
        vertices[0].Uv.x = 0.0f;
        vertices[0].Uv.y = 0.0f;
        vertices[1].Uv.x = 1.0f;
        vertices[1].Uv.y = 0.0f;
        vertices[2].Uv.x = 0.0f;
        vertices[2].Uv.y = 1.0f;
        vertices[3].Uv.x = 1.0f;
        vertices[3].Uv.y = 1.0f;
    } else {
        cGraphicsMan::TheGraphicsMan->SetTexture(-1, 0);
    }

    if (mAttrIcon.mIconFlip) {
        func_00398A60(vertices[0].Uv.x, vertices[1].Uv.x);
        func_00398A60(vertices[0].Uv.y, vertices[1].Uv.y);
        func_00398A60(vertices[2].Uv.x, vertices[3].Uv.x);
        func_00398A60(vertices[2].Uv.y, vertices[3].Uv.y);
    }

    for (char i = 0; i < mAttrIcon.mIconRotate; i++) {
        float t = vertices[0].Uv.x;
        vertices[0].Uv.x = vertices[2].Uv.x;
        vertices[2].Uv.x = vertices[3].Uv.x;
        vertices[3].Uv.x = vertices[1].Uv.x;
        vertices[1].Uv.x = t;
        t = vertices[0].Uv.y;
        vertices[0].Uv.y = vertices[2].Uv.y;
        vertices[2].Uv.y = vertices[3].Uv.y;
        vertices[3].Uv.y = vertices[1].Uv.y;
        vertices[1].Uv.y = t;
    }

    t3Vector pos(mPosition);
    t3Vector size;
    t3Vector scale;
    getScale(scale);
    getSize(size);
    size.x *= scale.x;
    size.y *= scale.y;
    applyPivot(&pos, size);
    pos.x += x;
    pos.y += y;

    t3Matrix rotation;
    rotation.setIdentity();
    if (mAngle.x != 0.0f) {
        rotation.rotate(t3Vector(1.0f, 0.0f, 0.0f), mAngle.x);
    }
    if (mAngle.y != 0.0f) {
        rotation.rotate(t3Vector(0.0f, 1.0f, 0.0f), mAngle.y);
    }
    if (mAngle.z != 0.0f) {
        rotation.rotate(t3Vector(0.0f, 0.0f, 1.0f), mAngle.z);
    }

    t3Vector topLeft(pos - mPosition);
    t3Vector bottomRight((pos + size) - mPosition);
    vertices[0].Position = RotateXY(rotation, t4Vector(topLeft.x, topLeft.y, 0.0f, 1.0f));
    vertices[1].Position = RotateXY(rotation, t4Vector(bottomRight.x, topLeft.y, 0.0f, 1.0f));
    vertices[2].Position = RotateXY(rotation, t4Vector(topLeft.x, bottomRight.y, 0.0f, 1.0f));
    vertices[3].Position = RotateXY(rotation, t4Vector(bottomRight.x, bottomRight.y, 0.0f, 1.0f));
    vertices[0].Position += t4Vector(mPosition, 0.0f);
    vertices[1].Position += t4Vector(mPosition, 0.0f);
    vertices[2].Position += t4Vector(mPosition, 0.0f);
    vertices[3].Position += t4Vector(mPosition, 0.0f);

    for (int i = 0; i < 4; i++) {
        vecZ(vertices[i].Position) = 0.0f;
        vertices[i].A = static_cast<int>(mColour.A * 128.0f);
        vertices[i].R = static_cast<int>(mColour.R * 128.0f);
        vertices[i].G = static_cast<int>(mColour.G * 128.0f);
        vertices[i].B = static_cast<int>(mColour.B * 128.0f);
        vertices[i].Uv.z = 1.0f;
    }

    cGraphicsMan::TheGraphicsMan->PushDrawState();
    cGraphicsMan::TheGraphicsMan->SetTextureClamp(3);
    cGraphicsMan::TheGraphicsMan->SetDrawLayer(getDrawLayer() + 9);
    cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, vertices, 0);
    cGraphicsMan::TheGraphicsMan->PopDrawState();
}
#endif

INCLUDE_ASM("ui/uiicon", setTextureByHashValue__7cUIIconi);
#ifdef SKIP_ASM
// Points the icon at the texture with the given name hash in the engine's texture bank.
void cUIIcon::setTextureByHashValue(int hashValue)
{
    mpTextureElem = mpScreen->mpState->mpEngine->mTextureBank.getElementByHashname(hashValue);
}
#endif
