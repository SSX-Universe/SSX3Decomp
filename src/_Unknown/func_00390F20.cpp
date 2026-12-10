#include "common.h"
#include "render/screentint.h"
#include "render/graphicsman.h"
#include "util/menu.h"

INCLUDE_ASM("_Unknown/func_00390F20", render__11cScreenTint);
#ifdef SKIP_ASM
// Draws the lightning flash as a quad over the view (the left or right half of the screen with two views).
void cScreenTint::render()
{
    bool lightning = false;
    if (m_LightningEnable && m_lightningBrightness != 0.0f) {
        lightning = true;
    }
    if (lightning) {
        cGraphicsMan* graphics = D_004A5B80;
        graphics->PushDrawState();
        graphics->PushViewport();
        graphics->PushView();
        graphics->IdentityView();
        float width;
        float left;
        if (graphics->mNumViews == 1) {
            width = 640.0f;
            left = 0.0f;
        } else {
            width = 320.0f;
            left = 0.0f;
            if (graphics->mViewIndex != 0) {
                left = width;
            }
        }
        graphics->SetViewportOrthographic(left, 0.0f, width, 480.0f, 0.0f, 1.0f, false, false);
        graphics->SetDrawState(sDrawState::s_defaultDrawState);
        graphics->CurrentDrawState()->setDrawLayer(5);
        graphics->CurrentDrawState()->depthMaskMode(1);
        graphics->CurrentDrawState()->depthTestMode(2);
        graphics->CurrentDrawState()->alphaTestMode(0);
        graphics->CurrentDrawState()->alphaTestRef(20);
        graphics->CurrentDrawState()->blendMode(m_blendMode);
        graphics->SetTexture(-1, 0);

        tUnknownMenuVertex verts[4];
        verts[0].Position = t4Vector(left, 0.0f, 0.0f, 1.0f);
        verts[1].Position = t4Vector(left + width, 0.0f, 0.0f, 1.0f);
        verts[2].Position = t4Vector(left, 480.0f, 0.0f, 1.0f);
        verts[3].Position = t4Vector(left + width, 480.0f, 0.0f, 1.0f);
        if (lightning) {
            int red = static_cast<int>(LightningRedColour() * 255.0f);
            int green = static_cast<int>(LightningGreenColour() * 255.0f);
            int blue = static_cast<int>(LightningBlueColour() * 255.0f);
            int alpha = static_cast<int>(m_lightningBrightness * 255.0f);
            for (int i = 0; i < 4; i++) {
                verts[i].R = red;
                verts[i].G = green;
                verts[i].B = blue;
                verts[i].A = alpha;
                verts[i].Uv.z = 1.0f;
            }
            graphics->UnknownVirtual71(4, verts, 0);
        }
        graphics->PopView();
        graphics->PopViewport();
        graphics->PopDrawState();
    }
}
#endif
