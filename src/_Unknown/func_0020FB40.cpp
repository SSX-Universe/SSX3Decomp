#include "common.h"
#include "fe/radarriderinfo.h"
#include "fe/ovstatehud.h"
#include "render/graphicsman.h"
#include "util/menu.h"
#include "ui/uiengine.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "main/gamemodeman.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "be/berules.h"

INCLUDE_ASM("_Unknown/func_0020FB40", renderTracker__13cHUDRiderPartP6cRideri);
#ifdef SKIP_ASM
extern tRadarCourse* gpRadarCourse;
extern tRadarMarker* gpRadarMarkers;
extern int gHUDTrackerShown;
extern int gRadarRidersReset;
extern tRadarRiderInfo gRadarRiderInfo[6];
extern tHUDIcon gRadarIcons[11];

static inline float limitStep(float value, float previous, float limit)
{
    float delta = value - previous;
    if (delta > limit) {
        value = previous + limit;
    } else if (delta < -limit) {
        value = previous - limit;
    }
    return value;
}

// The split-screen tracker: a thin line down one side of the panel's rect (the left edge when right is set,
// icons to its right; else the right edge, icons to its left) covering 10000 units of course centred on the
// viewer, with the riders and the course markers beside it. Icons fade out over the 60 pixels nearest the ends.
void cHUDRiderPart::renderTracker(cRider* rider, int right)
{
    if (gRadarRidersReset != 0) {
        return;
    }
    if (gHUDTrackerShown == 0) {
        return;
    }
    if (rider == 0) {
        return;
    }
    tRadarMarker* markers = gpRadarMarkers;
    tRadarCourse* header = gpRadarCourse;
    if (header == 0) {
        return;
    }
    int me = rider->getAIIndex();
    cAI* ai = SSXApp->Game->AI;
    float myDistance = gRadarRiderInfo[me].Distance;
    float myPos = gRadarRiderInfo[me].LateralPos;
    int numRiders = ai->NumberOfRidersAllocated;
    for (int i = 0; i < 6; i++) {
        if (Unknown34 != me) {
            gRadarRiderInfo[i].RelLateralValid = 0;
        }
        if (i < numRiders) {
            float offset = gRadarRiderInfo[i].LateralPos - myPos;
            if (offset < -2000.0f) {
                offset = -2000.0f;
            } else if (offset > 2000.0f) {
                offset = 2000.0f;
            }
            if (gRadarRiderInfo[i].RelLateralValid != 0) {
                offset = limitStep(offset, gRadarRiderInfo[i].RelLateral, 46.296299f);
            }
            gRadarRiderInfo[i].RelLateral = offset;
            gRadarRiderInfo[i].RelLateralValid = 1;
        }
    }
    tUnknownMenuVertex verts[4];
    for (int i = 0; i < 4; i++) {
        verts[i].R = 0x80;
        verts[i].G = 0x80;
        verts[i].B = 0x80;
        verts[i].A = 0x80;
        verts[i].Uv.z = 1.0f;
    }
    float x = Unknown20.X;
    if (right == 0) {
        x += Unknown20.W;
    }
    cGraphicsMan::TheGraphicsMan->PushView();
    cGraphicsMan::TheGraphicsMan->PushDrawState();
    *cGraphicsMan::TheGraphicsMan->CurrentDrawState() = sDrawState::s_defaultDrawState;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->depthTestMode(2);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->alphaTestMode(0);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->alphaTestRef(20);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->blendMode(5);
    cGraphicsMan::TheGraphicsMan->SetView(t4Matrix::Identity);

    // The line.
    cTextureElement* lineTexture = gRadarIcons[0].Element;
    float top = Unknown20.Y;
    float bottom = top + Unknown20.H;
    float windowStart = myDistance - 5000.0f;
    float windowEnd = windowStart + 10000.0f;
    t4Vector corner;
    verts[0].Uv.x = lineTexture->mLeft;
    verts[0].Uv.y = lineTexture->mTop;
    verts[1].Uv.x = lineTexture->mRight;
    verts[1].Uv.y = lineTexture->mTop;
    verts[2].Uv.x = lineTexture->mLeft;
    verts[2].Uv.y = lineTexture->mBottom;
    verts[3].Uv.x = lineTexture->mRight;
    verts[3].Uv.y = lineTexture->mBottom;
    corner.x = x - 2.7497661f;
    corner.y = bottom;
    corner.z = 0.0f;
    corner.w = 1.0f;
    verts[0].Position = corner;
    corner.x = x + 2.7497661f;
    corner.y = bottom;
    corner.z = 0.0f;
    corner.w = 1.0f;
    verts[1].Position = corner;
    corner.x = x - 2.7497661f;
    corner.y = top;
    corner.z = 0.0f;
    corner.w = 1.0f;
    verts[2].Position = corner;
    corner.x = x + 2.7497661f;
    corner.y = top;
    corner.z = 0.0f;
    corner.w = 1.0f;
    verts[3].Position = corner;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(9);
    cGraphicsMan::TheGraphicsMan->SetTexture(lineTexture->mSourceShape, 0);
    cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, verts, 0);

    // The riders in the window: the viewer, humans and AI riders.
    float topFade = top + 60.0f;
    float bottomFade = bottom - 60.0f;
    for (int i = 0; i < numRiders; i++) {
        float distance = gRadarRiderInfo[i].Distance;
        if (distance < windowStart) {
            continue;
        }
        if (distance > windowEnd) {
            continue;
        }
        int layer = 12;
        int icon = 8;
        float y = bottom - (distance - windowStart) * Unknown30;
        if (me != i) {
            if (ai->Riders[i]->isHuman()) {
                layer = 13;
                icon = 10;
            } else {
                layer = 14;
                icon = 9;
            }
        }
        tHUDIcon* entry = &gRadarIcons[icon];
        cTextureElement* texture = entry->Element;
        float y0 = y - entry->Height * 0.5f;
        float y1 = y + entry->Height * 0.5f;
        if (y0 <= top) {
            continue;
        }
        if (bottom <= y1) {
            continue;
        }
        float fade = 1.0f;
        if (y0 < topFade) {
            fade = 1.0f - (topFade - y0) * 0.016666668f;
        } else if (y1 > bottomFade) {
            fade = 1.0f - (y1 - bottomFade) * 0.016666668f;
        }
        if (fade < 0.0f) {
            fade = 0.0f;
        }
        float u0 = texture->mLeft;
        float u1 = texture->mRight;
        if (right == 0) {
            u0 = texture->mRight;
            u1 = texture->mLeft;
        }
        int alpha = static_cast<int>(fade * 128.0f);
        for (int k = 0; k < 4; k++) {
            verts[k].A = alpha;
        }
        verts[0].Uv.x = u0;
        verts[0].Uv.y = texture->mTop;
        verts[1].Uv.x = u1;
        verts[1].Uv.y = texture->mTop;
        verts[2].Uv.x = u0;
        verts[2].Uv.y = texture->mBottom;
        verts[3].Uv.x = u1;
        verts[3].Uv.y = texture->mBottom;
        if (right != 0) {
            corner.x = x;
            corner.y = y0;
            corner.z = 0.0f;
            corner.w = 1.0f;
            verts[0].Position = corner;
            corner.x = x + entry->Width;
            corner.y = y0;
            corner.z = 0.0f;
            corner.w = 1.0f;
            verts[1].Position = corner;
            corner.x = x;
            corner.y = y1;
            corner.z = 0.0f;
            corner.w = 1.0f;
            verts[2].Position = corner;
            corner.x = x + entry->Width;
            corner.y = y1;
            corner.z = 0.0f;
            corner.w = 1.0f;
            verts[3].Position = corner;
        } else {
            corner.x = x - entry->Width;
            corner.y = y0;
            corner.z = 0.0f;
            corner.w = 1.0f;
            verts[0].Position = corner;
            corner.x = x;
            corner.y = y0;
            corner.z = 0.0f;
            corner.w = 1.0f;
            verts[1].Position = corner;
            corner.x = x - entry->Width;
            corner.y = y1;
            corner.z = 0.0f;
            corner.w = 1.0f;
            verts[2].Position = corner;
            corner.x = x;
            corner.y = y1;
            corner.z = 0.0f;
            corner.w = 1.0f;
            verts[3].Position = corner;
        }
        cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(layer);
        cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
        cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, verts, 0);
    }

    // The course markers in the window, as the half of the icon facing away from the line.
    for (int i = 0; i < 4; i++) {
        verts[i].A = 0x80;
    }
    if (header->NumMarkers != 0) {
        int showKind1 = 1;
        if (cBERules::getNoCheckPoints() && SSXApp->GameModeMan->isTimed()) {
            showKind1 = 0;
        }
        for (int i = 0; i < header->NumMarkers; i++) {
            float distance = markers[i].Distance;
            if (distance < windowStart) {
                continue;
            }
            if (distance > windowEnd) {
                continue;
            }
            if (markers[i].Kind == 1 && !showKind1) {
                continue;
            }
            tHUDIcon* entry = &gRadarIcons[markers[i].Kind + 5];
            cTextureElement* texture = entry->Element;
            float halfWidth = entry->Width * 0.5f;
            float halfHeight = entry->Height * 0.5f;
            float y = bottom - (distance - windowStart) * Unknown30;
            float y0 = y - halfHeight;
            float y1 = y + halfHeight;
            if (y0 <= top) {
                continue;
            }
            if (bottom <= y1) {
                continue;
            }
            float fade = 1.0f;
            if (y0 < topFade) {
                fade = 1.0f - (topFade - y0) * 0.016666668f;
            } else if (y1 > bottomFade) {
                fade = 1.0f - (y1 - bottomFade) * 0.016666668f;
            }
            if (fade < 0.0f) {
                fade = 0.0f;
            }
            float u0 = texture->mLeft;
            float u1 = texture->mRight;
            if (right != 0) {
                u0 = (u0 + u1) * 0.5f;
            } else {
                u1 = (u0 + u1) * 0.5f;
            }
            verts[0].Uv.x = u0;
            verts[0].Uv.y = texture->mTop;
            verts[1].Uv.x = u1;
            verts[1].Uv.y = texture->mTop;
            verts[2].Uv.x = u0;
            verts[2].Uv.y = texture->mBottom;
            verts[3].Uv.x = u1;
            verts[3].Uv.y = texture->mBottom;
            int alpha = static_cast<int>(fade * 128.0f);
            for (int k = 0; k < 4; k++) {
                verts[k].A = alpha;
            }
            if (right != 0) {
                corner.x = x;
                corner.y = y0;
                corner.z = 0.0f;
                corner.w = 1.0f;
                verts[0].Position = corner;
                corner.x = x + halfWidth;
                corner.y = y0;
                corner.z = 0.0f;
                corner.w = 1.0f;
                verts[1].Position = corner;
                corner.x = x;
                corner.y = y1;
                corner.z = 0.0f;
                corner.w = 1.0f;
                verts[2].Position = corner;
                corner.x = x + halfWidth;
                corner.y = y1;
                corner.z = 0.0f;
                corner.w = 1.0f;
                verts[3].Position = corner;
            } else {
                corner.x = x - halfWidth;
                corner.y = y0;
                corner.z = 0.0f;
                corner.w = 1.0f;
                verts[0].Position = corner;
                corner.x = x;
                corner.y = y0;
                corner.z = 0.0f;
                corner.w = 1.0f;
                verts[1].Position = corner;
                corner.x = x - halfWidth;
                corner.y = y1;
                corner.z = 0.0f;
                corner.w = 1.0f;
                verts[2].Position = corner;
                corner.x = x;
                corner.y = y1;
                corner.z = 0.0f;
                corner.w = 1.0f;
                verts[3].Position = corner;
            }
            cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(11);
            cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
            cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, verts, 0);
        }
    }
    cGraphicsMan::TheGraphicsMan->PopDrawState();
    cGraphicsMan::TheGraphicsMan->PopView();
    Unknown34 = me;
}
#endif
