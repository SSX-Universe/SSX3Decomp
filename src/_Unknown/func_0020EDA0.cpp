#include "common.h"
#include <stdio.h>
#include "fe/ovstatehud.h"
#include "render/graphicsman.h"
#include "render/font.h"
#include "util/menu.h"
#include "ui/uiengine.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "main/gamemodeman.h"
#include "ai/ai.h"
#include "ai/rider.h"
#include "be/berules.h"

INCLUDE_ASM("_Unknown/func_0020EDA0", func_0020EDA0__20tUnknownHUDRiderPartP6cRider);
#ifdef SKIP_ASM
// The course data block func_002105D0 sets up (unnamed; devvy: sRadarHeader).
struct tUnknownRadarHeader {
    /* 0x00 */ char Unknown00[0x8];
    /* 0x08 */ int Unknown08;    // the number of course markers
    /* 0x0C */ char Unknown0C[0x4];
    /* 0x10 */ float Unknown10;  // the course length
};
// A course marker (unnamed): its kind (icon 5 + kind; 1 is hidden when checkpoints are off in a timed event) and
// its distance along the course.
struct tUnknownRadarMarker {
    /* 0x0 */ int Unknown00;
    /* 0x4 */ float Unknown04;
};
// One rider's progress (unnamed; func_002108F8 resets the table).
struct tUnknownRadarRider {
    /* 0x00 */ int Unknown00;
    /* 0x04 */ char Unknown04[0x4];
    /* 0x08 */ float Unknown08; // the distance along the course
    /* 0x0C */ float Unknown0C; // the sideways position
    /* 0x10 */ float Unknown10; // the smoothed sideways offset from the viewer
    /* 0x14 */ int Unknown14;   // set once Unknown10 is valid
};
// A tracker icon (unnamed): func_0020EB50 looks the elements up from the hash names.
struct tUnknownRadarIcon {
    /* 0x0 */ unsigned int Unknown00; // hash name
    /* 0x4 */ float Unknown04;        // width
    /* 0x8 */ float Unknown08;        // height
    /* 0xC */ cTextureElement* Unknown0C;
};

extern tUnknownRadarHeader* D_004A2750;
extern tUnknownRadarMarker* D_004A2758;
extern int D_004A275C; // the tracker is shown
extern int D_004A2760; // the rider table has been reset and not filled in yet
extern cFont* D_004A2764;
extern tUnknownRadarRider D_004C8BC8[6];
extern tUnknownRadarIcon D_004C8C58[11]; // the bar, the viewer, AI riders, humans, the arrow, then the markers
extern char D_004A2690[]; // "%d%%"

// Moves value at most limit away from previous.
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

// The window shows 10000 units of course centred on the viewer.
void tUnknownHUDRiderPart::func_0020EDA0(cRider* rider)
{
    if (D_004A2760 != 0) {
        return;
    }
    if (D_004A275C == 0) {
        return;
    }
    if (rider == 0) {
        return;
    }
    tUnknownRadarMarker* markers = D_004A2758;
    tUnknownRadarHeader* header = D_004A2750;
    if (header == 0) {
        return;
    }
    int me = rider->getAIIndex();
    cAI* ai = SSXApp->Game->AI;
    float myDistance = D_004C8BC8[me].Unknown08;
    float myPos = D_004C8BC8[me].Unknown0C;
    int numRiders = ai->NumberOfRidersAllocated;
    for (int i = 0; i < 6; i++) {
        if (Unknown34 != me) {
            D_004C8BC8[i].Unknown14 = 0;
        }
        if (i < numRiders) {
            float offset = D_004C8BC8[i].Unknown0C - myPos;
            if (offset < -2000.0f) {
                offset = -2000.0f;
            } else if (offset > 2000.0f) {
                offset = 2000.0f;
            }
            if (D_004C8BC8[i].Unknown14 != 0) {
                offset = limitStep(offset, D_004C8BC8[i].Unknown10, 46.296299f);
            }
            D_004C8BC8[i].Unknown10 = offset;
            D_004C8BC8[i].Unknown14 = 1;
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
    cGraphicsMan::TheGraphicsMan->PushView();
    cGraphicsMan::TheGraphicsMan->PushDrawState();
    *cGraphicsMan::TheGraphicsMan->CurrentDrawState() = sDrawState::s_defaultDrawState;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->depthTestMode(2);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->alphaTestMode(0);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->alphaTestRef(20);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->blendMode(5);
    cGraphicsMan::TheGraphicsMan->SetView(t4Matrix::Identity);

    float windowStart = myDistance - 5000.0f;
    float windowEnd = windowStart + 10000.0f;
    float done = D_004C8BC8[me].Unknown08 / header->Unknown10;
    static tARGB textColour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
    static tARGB shadowColour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    static t2Vector shadowOffset = t2Vector(2.0f, 2.0f);
    char text[16];
    t4Vector corner;
    sprintf(text, D_004A2690, static_cast<int>(done * 100.0f + 0.5f));
    D_004A2764->Color = textColour;
    {
        // setScale(0.6667f, 0.6667f) written through references: retail's stores are not struct stores, so the
        // font pointer is loaded again after them (the PSP setScale goes through t2vect::x() and y()).
        cFont* font = D_004A2764;
        float& scaleX = font->Scale.x;
        float& scaleY = font->Scale.y;
        scaleX = font->BaseScale.x * 0.6667f;
        scaleY = font->BaseScale.y * 0.6667f;
    }
    D_004A2764->ShadowColor = shadowColour;
    D_004A2764->ShadowOffset = shadowOffset;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(10);
    D_004A2764->centertext(Unknown00.x, Unknown00.y, text);
    D_004A2764->setScale(1.0f, 1.0f);

    // Arrows for the riders outside the window: at the top for those ahead, at the bottom (flipped) for those
    // behind.
    tUnknownRadarIcon* arrow = &D_004C8C58[4];
    cTextureElement* arrowTexture = arrow->Unknown0C;
    for (int i = 0; i < numRiders; i++) {
        float distance = D_004C8BC8[i].Unknown08;
        if (windowStart <= distance && distance <= windowEnd) {
            continue;
        }
        float v0 = arrowTexture->mBottom;
        float v1 = arrowTexture->mTop;
        float y = Unknown0C;
        float x = Unknown10 + -D_004C8BC8[i].Unknown10 * 0.0050000004f;
        float halfWidth = arrow->Unknown04 * 0.5f;
        if (distance > windowEnd) {
            y = Unknown08;
            v0 = arrowTexture->mTop;
            v1 = arrowTexture->mBottom;
        }
        verts[0].Uv.x = arrowTexture->mLeft;
        verts[0].Uv.y = v0;
        verts[1].Uv.x = arrowTexture->mRight;
        verts[1].Uv.y = v0;
        verts[2].Uv.x = arrowTexture->mLeft;
        verts[2].Uv.y = v1;
        verts[3].Uv.x = arrowTexture->mRight;
        verts[3].Uv.y = v1;
        corner.x = x - halfWidth;
        corner.y = y;
        corner.z = 0.0f;
        corner.w = 1.0f;
        verts[0].Position = corner;
        corner.x = x + halfWidth;
        corner.y = y;
        corner.z = 0.0f;
        corner.w = 1.0f;
        verts[1].Position = corner;
        corner.x = x - halfWidth;
        corner.y = y + arrow->Unknown08;
        corner.z = 0.0f;
        corner.w = 1.0f;
        verts[2].Position = corner;
        corner.x = x + halfWidth;
        corner.y = y + arrow->Unknown08;
        corner.z = 0.0f;
        corner.w = 1.0f;
        verts[3].Position = corner;
        cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(10);
        cGraphicsMan::TheGraphicsMan->SetTexture(arrowTexture->mSourceShape, 0);
        cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, verts, 0);
    }

    // The bar, cut short where the window runs past the start or the finish.
    cTextureElement* barTexture = D_004C8C58[0].Unknown0C;
    float nearY = Unknown18;
    float farY = Unknown14;
    if (header->Unknown10 < windowEnd) {
        farY += (windowEnd - header->Unknown10) * Unknown1C;
    }
    if (windowStart < 0.0f) {
        nearY += windowStart * Unknown1C;
    }
    verts[0].Uv.x = barTexture->mLeft;
    verts[0].Uv.y = barTexture->mTop;
    verts[1].Uv.x = barTexture->mRight;
    verts[1].Uv.y = barTexture->mTop;
    verts[2].Uv.x = barTexture->mLeft;
    verts[2].Uv.y = barTexture->mBottom;
    verts[3].Uv.x = barTexture->mRight;
    verts[3].Uv.y = barTexture->mBottom;
    corner.x = Unknown10 - 5.4995322f;
    corner.y = nearY;
    corner.z = 0.0f;
    corner.w = 1.0f;
    verts[0].Position = corner;
    corner.x = Unknown10 + 5.4995322f;
    corner.y = nearY;
    corner.z = 0.0f;
    corner.w = 1.0f;
    verts[1].Position = corner;
    corner.x = Unknown10 - 5.4995322f;
    corner.y = farY;
    corner.z = 0.0f;
    corner.w = 1.0f;
    verts[2].Position = corner;
    corner.x = Unknown10 + 5.4995322f;
    corner.y = farY;
    corner.z = 0.0f;
    corner.w = 1.0f;
    verts[3].Position = corner;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(9);
    cGraphicsMan::TheGraphicsMan->SetTexture(barTexture->mSourceShape, 0);
    cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, verts, 0);

    // The part done, as an untextured red strip.
    float doneY = nearY + (farY - nearY) * done;
    corner.x = Unknown10 - 2.7497661f;
    corner.y = nearY;
    corner.z = 0.0f;
    corner.w = 1.0f;
    verts[0].Position = corner;
    corner.x = Unknown10 + 2.7497661f;
    corner.y = nearY;
    corner.z = 0.0f;
    corner.w = 1.0f;
    verts[1].Position = corner;
    corner.x = Unknown10 - 2.7497661f;
    corner.y = doneY;
    corner.z = 0.0f;
    corner.w = 1.0f;
    verts[2].Position = corner;
    corner.x = Unknown10 + 2.7497661f;
    corner.y = doneY;
    corner.z = 0.0f;
    corner.w = 1.0f;
    verts[3].Position = corner;
    for (int i = 0; i < 4; i++) {
        verts[i].R = 0x80;
        verts[i].G = 0;
        verts[i].B = 0;
    }
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(10);
    cGraphicsMan::TheGraphicsMan->SetTexture(-1, 0);
    cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, verts, 0);
    for (int i = 0; i < 4; i++) {
        verts[i].R = 0x80;
        verts[i].G = 0x80;
        verts[i].B = 0x80;
    }

    // The riders in the window (with a 20 pixel margin), clipped to the bar: the viewer, humans and AI riders.
    float margin = 20.0f / Unknown1C;
    float shownStart = windowStart - margin;
    float shownEnd = windowEnd + margin;
    for (int i = 0; i < numRiders; i++) {
        float distance = D_004C8BC8[i].Unknown08;
        if (distance < shownStart) {
            continue;
        }
        if (distance > shownEnd) {
            continue;
        }
        float x = Unknown10;
        float y = Unknown18 - (distance - windowStart) * Unknown1C;
        int layer = 12;
        int icon = 1;
        if (me != i) {
            x -= D_004C8BC8[i].Unknown10 * 0.0050000004f;
            if (ai->Riders[i]->isHuman()) {
                layer = 13;
                icon = 3;
            } else {
                layer = 14;
                icon = 2;
            }
        }
        tUnknownRadarIcon* entry = &D_004C8C58[icon];
        cTextureElement* texture = entry->Unknown0C;
        float halfHeight = entry->Unknown08 * 0.5f;
        float y0 = y - halfHeight;
        float y1 = y + halfHeight;
        if (Unknown18 <= y0) {
            continue;
        }
        if (y1 <= Unknown14) {
            continue;
        }
        float v0 = texture->mTop;
        float v1 = texture->mBottom;
        if (y0 < Unknown14) {
            v0 = v1 + (v0 - v1) * (y1 - Unknown14) / (halfHeight * 2.0f);
            y0 = Unknown14;
        } else if (Unknown18 < y1) {
            v1 = v0 + (v1 - v0) * (Unknown18 - y0) / (halfHeight * 2.0f);
            y1 = Unknown18;
        }
        verts[0].Uv.x = texture->mLeft;
        verts[0].Uv.y = v0;
        verts[1].Uv.x = texture->mRight;
        verts[1].Uv.y = v0;
        verts[2].Uv.x = texture->mLeft;
        verts[2].Uv.y = v1;
        verts[3].Uv.x = texture->mRight;
        verts[3].Uv.y = v1;
        float halfWidth = entry->Unknown04 * 0.5f;
        corner.x = x - halfWidth;
        corner.y = y0;
        corner.z = 0.0f;
        corner.w = 1.0f;
        verts[0].Position = corner;
        corner.x = x + halfWidth;
        corner.y = y0;
        corner.z = 0.0f;
        corner.w = 1.0f;
        verts[1].Position = corner;
        corner.x = x - halfWidth;
        corner.y = y1;
        corner.z = 0.0f;
        corner.w = 1.0f;
        verts[2].Position = corner;
        corner.x = x + halfWidth;
        corner.y = y1;
        corner.z = 0.0f;
        corner.w = 1.0f;
        verts[3].Position = corner;
        cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(layer);
        cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
        cGraphicsMan::TheGraphicsMan->UnknownVirtual71(4, verts, 0);
    }

    // The course markers in the window.
    if (header->Unknown08 != 0) {
        int showKind1 = 1;
        if (cBERules::getNoCheckPoints() && SSXApp->GameModeMan->isTimed()) {
            showKind1 = 0;
        }
        for (int i = 0; i < header->Unknown08; i++) {
            float distance = markers[i].Unknown04;
            if (distance < shownStart) {
                continue;
            }
            if (distance > shownEnd) {
                continue;
            }
            if (markers[i].Unknown00 == 1 && !showKind1) {
                continue;
            }
            tUnknownRadarIcon* entry = &D_004C8C58[markers[i].Unknown00 + 5];
            cTextureElement* texture = entry->Unknown0C;
            float y = Unknown18 - (distance - windowStart) * Unknown1C;
            float halfWidth = entry->Unknown04 * 0.5f;
            float halfHeight = entry->Unknown08 * 0.5f;
            float y0 = y - halfHeight;
            float y1 = y + halfHeight;
            if (Unknown18 <= y0) {
                continue;
            }
            if (y1 <= Unknown14) {
                continue;
            }
            float v0 = texture->mTop;
            float v1 = texture->mBottom;
            if (y0 < Unknown14) {
                v0 = v1 + (v0 - v1) * (y1 - Unknown14) / entry->Unknown08;
                y0 = Unknown14;
            } else if (Unknown18 < y1) {
                v1 = v0 + (v1 - v0) * (Unknown18 - y0) / entry->Unknown08;
                y1 = Unknown18;
            }
            verts[0].Uv.x = texture->mLeft;
            verts[0].Uv.y = v0;
            verts[1].Uv.x = texture->mRight;
            verts[1].Uv.y = v0;
            verts[2].Uv.x = texture->mLeft;
            verts[2].Uv.y = v1;
            verts[3].Uv.x = texture->mRight;
            verts[3].Uv.y = v1;
            corner.x = Unknown10 - halfWidth;
            corner.y = y0;
            corner.z = 0.0f;
            corner.w = 1.0f;
            verts[0].Position = corner;
            corner.x = Unknown10 + halfWidth;
            corner.y = y0;
            corner.z = 0.0f;
            corner.w = 1.0f;
            verts[1].Position = corner;
            corner.x = Unknown10 - halfWidth;
            corner.y = y1;
            corner.z = 0.0f;
            corner.w = 1.0f;
            verts[2].Position = corner;
            corner.x = Unknown10 + halfWidth;
            corner.y = y1;
            corner.z = 0.0f;
            corner.w = 1.0f;
            verts[3].Position = corner;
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
