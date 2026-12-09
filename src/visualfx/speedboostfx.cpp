#include "common.h"
#include "visualfx/speedboostfx.h"
#include "bx/memman.h"
#include "render/ps2graphicsman.h"
#include "render/powerupfxtoggles.h"
#include "animation/animmodel.h"
#include "path/pathsys.h"
#include "eamath.h"
#include "util/menu.h"
#include "ai/rideranim.h"

INCLUDE_ASM("visualfx/speedboostfx", __13cSpeedBoostFXi);
#ifdef SKIP_ASM
cSpeedBoostFX::cSpeedBoostFX()
{
    mStreamBuf = new ("cSpeedBoostStreamerFX", 0, 0) tSpeedBoostStreamerSeg[20];
    reset();
}
#endif

INCLUDE_ASM("visualfx/speedboostfx", _$_13cSpeedBoostFX);
#ifdef SKIP_ASM
cSpeedBoostFX::~cSpeedBoostFX()
{
    if (mStreamBuf) {
        delete[] mStreamBuf;
    }
    static_cast<cPS2GraphicsMan*>(cGraphicsMan::TheGraphicsMan)->SetScreenBrightness(0.0f);
}
#endif

INCLUDE_ASM("visualfx/speedboostfx", reset__13cSpeedBoostFX);
#ifdef SKIP_ASM
void cSpeedBoostFX::reset()
{
    mAlpha = 0.0f;
    mWidth = 0.0f;
    mVOffset = 0.0f;
    mCurrentTexture = 0x39;
    mSpeedBoostTrailCurrentLength = 0.0f;
    mSpeedBoostTrailNumSegs = 0;
    mSpeedBoostTrailCurrentSeg = 0;
    mLastSide = t4Vector(1.0f, 0.0f, 0.0f, 1.0f);
    mStreamBufLen = 0;
    mStreamBufHead = 0;
    int maxSegments = 0x12;
    if (ViewIndex >= 0) {
        maxSegments = 0x14;
    }
    mMaxStreamerSegments = maxSegments;
    mWasInAir = 0;
}
#endif

INCLUDE_ASM("visualfx/speedboostfx", update__13cSpeedBoostFX);
#ifdef SKIP_ASM
// update (PSP cSpeedBoostFX::update(cRider*, eBoardTrailType)): the trail size and texture follow the boost and
// the uber state, and the streamers run from the hands, behind the hips.
void cSpeedBoostFX::update()
{
    int air = getMotionState() == MS_Air;
    int on = 0;
    if (!air && (0.0f < BoostWarp || 0.0f < SpeedBoostSec)) {
        on = 1;
    }
    if (mWasInAir && !air) {
        mStreamBufLen = 0;
        mSpeedBoostTrailCurrentLength = 0.0f;
        mSpeedBoostTrailNumSegs = 0;
    }
    mWasInAir = air;

    float scroll = 0.002f;
    if (UberState == eUS_UltraUber) {
        mCurrentTexture = 0x3D;
        scroll = 0.01f;
    } else if (0.01f < SpeedBoostSec || cPowerUpFXToggles::m_TestSpeedBoostRibbon) {
        mCurrentTexture = 0x3C;
        scroll = 0.01f;
    } else if (UberState >= eUS_SuperUberMax || cPowerUpFXToggles::m_TestRedRibbon) {
        mCurrentTexture = 0x3B;
        scroll = 0.01f;
    } else if (UberState >= eUS_SuperUberCapable || cPowerUpFXToggles::m_TestOrangeRibbon) {
        mCurrentTexture = 0x3A;
        scroll = 0.005f;
    } else {
        mCurrentTexture = 0x39;
        scroll = 0.002f;
    }

    float speed = ~Velocity;
    if (on) {
        float boost = bracket(0.0f, SpeedBoostSec >? BoostWarp, 1.0f);
        mTrailLength = (boost * 400.0f + 400.0f) * (speed / kph2cps(120.0f));
        mWidth = (UberState == eUS_UltraUber) ? 50.0f : boost * 9.0f + 6.0f;
        mAlpha = 1.0f;
    } else {
        mTrailLength *= 0.95f;
        mAlpha *= 0.95f;
        mWidth *= 0.95f;
    }

    if (cPowerUpFXToggles::m_EnableSpeedBoostStreamers) {
        // A reference bound to the returned copy: retail keeps its address in a register for the two dot
        // products below.
        const t4Vector& side = Transform.getXAxis();
        if (on) {
            int prev = mStreamBufHead++;
            mStreamBufHead %= 20;
            if (mStreamBufLen < mMaxStreamerSegments) {
                mStreamBufLen++;
            }
            mStreamBuf[mStreamBufHead] = mStreamBuf[prev];
            t4Vector spread = side * 1.4f;
            for (int i = 0; i < 20; i++) {
                mStreamBuf[i].l -= spread;
                mStreamBuf[i].r += spread;
            }
        } else {
            mStreamBufLen = rateslide(mStreamBufLen, 0, 1);
        }
        if (mStreamBufLen > 0) {
            // One reference per bone matrix, as in cTrickBoostFX::update (retail recomputes each address with
            // the buffer as the first addu operand).
            const t4Matrix& hipMatrix = AnimModel->SkelMatrices[HipSkelIndex];
            t4Vector hip = hipMatrix.getOffset();
            const t4Matrix& lHandMatrix = AnimModel->SkelMatrices[LHandSkelIndex];
            t4Vector lHand = lHandMatrix.getOffset();
            const t4Matrix& rHandMatrix = AnimModel->SkelMatrices[RHandSkelIndex];
            t4Vector rHand = rHandMatrix.getOffset();
            if (lHand * side < rHand * side) {
                mStreamBuf[mStreamBufHead].l = lHand - hip * 0.7f;
                mStreamBuf[mStreamBufHead].r = rHand - hip * 0.7f;
            } else {
                mStreamBuf[mStreamBufHead].l = rHand - hip * 0.7f;
                mStreamBuf[mStreamBufHead].r = lHand - hip * 0.7f;
            }
            mVOffset -= scroll * (speed * 0.016666668f);
            if (mVOffset < 0.0f) {
                mVOffset += 1.0f;
            }
            if (mVOffset > 1.0f) {
                mVOffset -= 1.0f;
            }
        }
    }
    UpdateSpeedBoostTrail();
}
#endif

INCLUDE_ASM("visualfx/speedboostfx", UpdateSpeedBoostTrail__13cSpeedBoostFX);
#ifdef SKIP_ASM
// The larger of two values, as a macro: retail evaluates each argument where it is used (no PSP counterpart).
#define SPEEDBOOST_MAX(a, b) ((a) > (b) ? (a) : (b))

// Adds this frame's sample to the trail and trims the trail to mTrailLength. While the trail is on and the rider
// moves, the newest of the 30 ring entries gets the distance from the last position and the two board corners
// furthest apart across the motion (the board's ends +-75 along it and +-17.5 across, one end pushed 150 further
// in a press), dropped onto the ground plane 10 below SurfacePos.
void cSpeedBoostFX::UpdateSpeedBoostTrail()
{
    if (0.0f < mTrailLength || 0.0f < mSpeedBoostTrailCurrentLength) {
        if (0.0f < ~Velocity) {
            tSpeedBoostTrailSeg* ring;
            if (mSpeedBoostTrailNumSegs == 30) {
                mSpeedBoostTrailCurrentLength -= mSpeedBoostTrail[(mSpeedBoostTrailCurrentSeg + 29) % 30].mLength;
                ring = mSpeedBoostTrail;
            } else {
                ring = mSpeedBoostTrail;
                mSpeedBoostTrailNumSegs++;
            }
            mSpeedBoostTrailCurrentSeg = (mSpeedBoostTrailCurrentSeg + 29) % 30;
            t4Vector pos = getPosition();
            // One reference per row, as in update (retail recomputes each address with the buffer first).
            const t4Matrix& posMatrix = AnimModel->SkelMatrices[BoardChildSkelIndex];
            t4Vector boardPos = posMatrix.getOffset();
            const t4Matrix& sideMatrix = AnimModel->SkelMatrices[BoardChildSkelIndex];
            t4Vector boardSide = sideMatrix.getZAxis();
            const t4Matrix& fwdMatrix = AnimModel->SkelMatrices[BoardChildSkelIndex];
            t4Vector boardFwd = fwdMatrix.getXAxis();
            if (IsRidingFakie) {
                boardFwd = boardFwd * -1.0f;
            }
            float dist;
            if (mSpeedBoostTrailNumSegs >= 2) {
                dist = ~(pos - mSpeedBoostTrailLastPos);
            } else {
                dist = 0.0f;
            }
            mSpeedBoostTrailLastPos = pos;
            ring[mSpeedBoostTrailCurrentSeg].mLength = 0.0f;
            ring[(mSpeedBoostTrailCurrentSeg + 1) % 30].mLength = dist;
            mSpeedBoostTrailCurrentLength += dist;
            t4Vector noseNeg = boardPos + boardFwd * 75.0f - boardSide * 17.5f;
            t4Vector nosePos = boardPos + boardFwd * 75.0f + boardSide * 17.5f;
            t4Vector tailNeg = boardPos - boardFwd * 75.0f - boardSide * 17.5f;
            t4Vector tailPos = boardPos - boardFwd * 75.0f + boardSide * 17.5f;
            float lean = 0.0f;
            if (PressMode != 0) {
                tAIAnimID anim = RiderAnim->getCurrentAnimID(kSEQR_Body);
                if ((anim >= kAID_NoseChangeFakie && anim <= kAID_NoseBalance) || anim == kAID_TailPivotL ||
                    anim == kAID_TailPivotR) {
                    lean = 1.0f;
                } else {
                    lean = -1.0f;
                }
            }
            if (0.0f < lean) {
                tailNeg += boardFwd * 150.0f * lean;
                tailPos += boardFwd * 150.0f * lean;
            } else if (lean < 0.0f) {
                noseNeg += boardFwd * 150.0f * lean;
                nosePos += boardFwd * 150.0f * lean;
            }
            t4Vector side = Velocity % GroundNormal;
            if (side * mLastSide < 0.0f) {
                side = side * -1.0f;
            }
            mLastSide = side;
            t4Vector noseNegOff = noseNeg - SurfacePos;
            t4Vector nosePosOff = nosePos - SurfacePos;
            t4Vector tailNegOff = tailNeg - SurfacePos;
            t4Vector tailPosOff = tailPos - SurfacePos;
            float noseNegDist = noseNegOff * side;
            float nosePosDist = nosePosOff * side;
            float tailNegDist = tailNegOff * side;
            float tailPosDist = tailPosOff * side;
            float scale = 1.0f / SPEEDBOOST_MAX(EA::Math::fAbs(noseNegDist),
                                                SPEEDBOOST_MAX(EA::Math::fAbs(nosePosDist),
                                                               SPEEDBOOST_MAX(EA::Math::fAbs(tailNegDist),
                                                                              EA::Math::fAbs(tailPosDist))));
            float noseNegNorm = noseNegDist * scale;
            float nosePosNorm = nosePosDist * scale;
            float tailNegNorm = tailNegDist * scale;
            float tailPosNorm = tailPosDist * scale;
            t4Vector left;
            t4Vector right;
            if (noseNegNorm < nosePosNorm && noseNegNorm < tailNegNorm + 0.5f && noseNegNorm < tailPosNorm + 0.5f) {
                left = noseNeg - GroundNormal * (GroundNormal * noseNegOff - 10.0f);
            } else if (nosePosNorm < noseNegNorm && nosePosNorm < tailNegNorm + 0.5f && nosePosNorm < tailPosNorm + 0.5f) {
                left = nosePos - GroundNormal * (GroundNormal * nosePosOff - 10.0f);
            } else if (tailNegNorm < noseNegNorm && tailNegNorm < nosePosNorm && tailNegNorm < tailPosNorm) {
                left = tailNeg - GroundNormal * (GroundNormal * tailNegOff - 10.0f);
            } else {
                left = tailPos - GroundNormal * (GroundNormal * tailPosOff - 10.0f);
            }
            if (nosePosNorm <= noseNegNorm && tailNegNorm - 0.5f <= noseNegNorm && tailPosNorm - 0.5f <= noseNegNorm) {
                right = noseNeg - GroundNormal * (GroundNormal * noseNegOff - 10.0f);
            } else if (noseNegNorm <= nosePosNorm && tailNegNorm - 0.5f <= nosePosNorm && tailPosNorm - 0.5f <= nosePosNorm) {
                right = nosePos - GroundNormal * (GroundNormal * nosePosOff - 10.0f);
            } else if (noseNegNorm <= tailNegNorm && nosePosNorm <= tailNegNorm && tailPosNorm <= tailNegNorm) {
                right = tailNeg - GroundNormal * (GroundNormal * tailNegOff - 10.0f);
            } else {
                right = tailPos - GroundNormal * (GroundNormal * tailPosOff - 10.0f);
            }
            mSpeedBoostTrail[mSpeedBoostTrailCurrentSeg].mLeft = t3Vector(left.x, left.y, left.z);
            mSpeedBoostTrail[mSpeedBoostTrailCurrentSeg].mRight = t3Vector(right.x, right.y, right.z);
        }
    }
    int keep = 0;
    if (1.0f < mTrailLength) {
        keep = 3;
    }
    while (keep < mSpeedBoostTrailNumSegs && mTrailLength < mSpeedBoostTrailCurrentLength) {
        mSpeedBoostTrailCurrentLength -=
            mSpeedBoostTrail[(mSpeedBoostTrailCurrentSeg + mSpeedBoostTrailNumSegs - 1) % 30].mLength;
        mSpeedBoostTrailNumSegs--;
    }
}
#endif

INCLUDE_ASM("visualfx/speedboostfx", render__13cSpeedBoostFX);
#ifdef SKIP_ASM
// render (PSP cSpeedBoostFX::render(cRider*)): the two streamers from the hands, then the trail ribbon.
void cSpeedBoostFX::render()
{
    if (!mStreamBufLen) {
        return;
    }
    if (mTrailLength < 3.0f) {
        return;
    }
    if (mAlpha < 0.05f) {
        return;
    }
    if (!cPowerUpFXToggles::m_EnableSpeedBoostFX) {
        return;
    }
    cGraphicsMan::TheGraphicsMan->PushDrawState();
    cGraphicsMan::TheGraphicsMan->SetDefaultDrawState();
    cGraphicsMan::TheGraphicsMan->SetTexture(cGraphicsMan::TheGraphicsMan->getEffectTexMap(mCurrentTexture), 0);
    cGraphicsMan::TheGraphicsMan->SetTextureClamp(0);
    cGraphicsMan::TheGraphicsMan->SetDepthMask(1);
    cGraphicsMan::TheGraphicsMan->SetPixelTest(0, 0, 0x14);
    cGraphicsMan::TheGraphicsMan->SetAlphaSort(2, 0);
    cGraphicsMan::TheGraphicsMan->SetDrawLayer(7);
    cGraphicsMan::TheGraphicsMan->SetBlendMode(7);
    // The streamers: a strip per hand. The trail below reuses their stack.
    {
        tUnknownMenuVertex left[42];
        tUnknownMenuVertex right[42];
        int numVerts = 0;
        float fadeScale = 1.0f / static_cast<float>((mStreamBufLen - 1) * (mStreamBufLen - 1));
        t4Vector hipOffset = AnimModel->SkelMatrices[HipSkelIndex].getOffset() * 0.7f;
        tARGB colour(1.0f, 1.0f, 1.0f, 1.0f);
        t4Vector l;
        t4Vector r;
        float vStep = 1.0f / static_cast<float>(mStreamBufLen);
        float fade = 0.0f;
        t4Vector halfWidth = Transform.getXAxis() * (mWidth * 0.5f);
        float v = mVOffset;
        int seg = mStreamBufHead;
        int n = 0;
        for (int i = 0; i < mStreamBufLen; i++) {
            if (seg < 0) {
                seg = 19;
            }
            colour.A = mAlpha * (1.0f - fade * fade * fadeScale);
            if (colour.A < 0.0f) {
                colour.A = 0.0f;
            }
            l = mStreamBuf[seg].l + hipOffset;
            r = mStreamBuf[seg].r + hipOffset;
            seg--;
            numVerts += 2;
            fade += 1.0f;
            left[n].Position = l - halfWidth;
            left[n].R = static_cast<int>(colour.R * 255.0f);
            left[n].G = static_cast<int>(colour.G * 255.0f);
            left[n].B = static_cast<int>(colour.B * 255.0f);
            left[n].A = static_cast<int>(colour.A * 128.0f);
            left[n].Uv.x = 0.0f;
            left[n].Uv.y = v;
            left[n].Uv.z = 1.0f;
            right[n].Position = r - halfWidth;
            right[n].R = static_cast<int>(colour.R * 255.0f);
            right[n].G = static_cast<int>(colour.G * 255.0f);
            right[n].B = static_cast<int>(colour.B * 255.0f);
            right[n].A = static_cast<int>(colour.A * 128.0f);
            right[n].Uv.x = 0.0f;
            right[n].Uv.y = v;
            right[n].Uv.z = 1.0f;
            n++;
            left[n].Position = l + halfWidth;
            left[n].R = static_cast<int>(colour.R * 255.0f);
            left[n].G = static_cast<int>(colour.G * 255.0f);
            left[n].B = static_cast<int>(colour.B * 255.0f);
            left[n].A = static_cast<int>(colour.A * 128.0f);
            left[n].Uv.x = 1.0f;
            left[n].Uv.y = v;
            left[n].Uv.z = 1.0f;
            right[n].Position = r + halfWidth;
            right[n].R = static_cast<int>(colour.R * 255.0f);
            right[n].G = static_cast<int>(colour.G * 255.0f);
            right[n].B = static_cast<int>(colour.B * 255.0f);
            right[n].A = static_cast<int>(colour.A * 128.0f);
            right[n].Uv.x = 1.0f;
            right[n].Uv.y = v;
            right[n].Uv.z = 1.0f;
            n++;
            v += vStep;
        }
        if (numVerts >= 4) {
            cGraphicsMan::TheGraphicsMan->UnknownVirtual71(numVerts, left, 0);
            cGraphicsMan::TheGraphicsMan->UnknownVirtual71(numVerts, right, 0);
        }
    }

    if (mSpeedBoostTrailNumSegs >= 2) {
        cPS2GraphicsMan* graphics = static_cast<cPS2GraphicsMan*>(D_004A5B80);
        tUnknownMenuVertex* tv = graphics->func_0037A260(mSpeedBoostTrailNumSegs * 2);
        float length = mTrailLength <? mSpeedBoostTrailCurrentLength;
        float dist = 0.0f;
        for (int k = 0; k < mSpeedBoostTrailNumSegs; k++) {
            dist += mSpeedBoostTrail[k].mLength;
            float t = dist / length;
            float v = mVOffset + t;
            tARGB c(bracket(0.0f, bracket(0.0f, mAlpha * (1.0f - t), 1.0f), 1.0f), 1.0f, 1.0f, 1.0f);
            int idx = (mSpeedBoostTrailCurrentSeg + k) % 30;
            tv[k * 2].Position = t4Vector(mSpeedBoostTrail[idx].mLeft.x, mSpeedBoostTrail[idx].mLeft.y, mSpeedBoostTrail[idx].mLeft.z, 1.0f);
            tv[k * 2].R = static_cast<int>(c.R * 255.0f);
            tv[k * 2].G = static_cast<int>(c.G * 255.0f);
            tv[k * 2].B = static_cast<int>(c.B * 255.0f);
            tv[k * 2].A = static_cast<int>(c.A * 128.0f);
            tv[k * 2].Uv.x = 0.0f;
            tv[k * 2].Uv.y = v;
            tv[k * 2].Uv.z = 1.0f;
            tv[k * 2 + 1].Position = t4Vector(mSpeedBoostTrail[idx].mRight.x, mSpeedBoostTrail[idx].mRight.y, mSpeedBoostTrail[idx].mRight.z, 1.0f);
            tv[k * 2 + 1].R = static_cast<int>(c.R * 255.0f);
            tv[k * 2 + 1].G = static_cast<int>(c.G * 255.0f);
            tv[k * 2 + 1].B = static_cast<int>(c.B * 255.0f);
            tv[k * 2 + 1].A = static_cast<int>(c.A * 128.0f);
            tv[k * 2 + 1].Uv.x = 1.0f;
            tv[k * 2 + 1].Uv.y = v;
            tv[k * 2 + 1].Uv.z = 1.0f;
        }
        graphics->func_0037A430();
    }
    cGraphicsMan::TheGraphicsMan->PopDrawState();
}
#endif

