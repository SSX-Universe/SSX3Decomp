// fe/hudradar.cpp (July 17 asserts "d:/ssx/code/source/fe/hudradar.cpp" with radarLoc, currRider, riderGraphic,
// pRadarHeader): the radar, its course loading and cHUDRiderPart.
#include "common.h"
#include "fe/radarriderinfo.h"
#include "fe/ovstatehud.h"
#include "util/menu.h"
#include "render/font.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "ui/uiengine.h"
#include "ai/ai.h"
#include <stdio.h>
#include "render/graphicsman.h"
#include "main/gamemodeman.h"
#include "ai/rider.h"
#include "be/berules.h"
#include "confman/cmfe.h"

// The radar's state (.sdata, defined here in address order; the arrays are .bss/.data elsewhere).
tRadarCourse* mpRadarHeader = 0;         // the loaded course header (July 17 assert name); set while the rider table below is in use
tRadarPathNode* gpRadarSegments = 0; // the course's path nodes
tRadarMarker* gpRadarMarkers = 0;    // the course's markers
int gHUDTrackerShown = 0;            // the tracker is shown
int gRadarRidersReset = 1;           // the rider table has been reset and not filled in yet
extern tRadarRiderInfo gRadarRiderInfo[6];
extern tHUDIcon gRadarIcons[11];        // the bar, the viewer, AI riders, humans, the arrow, then the markers
cFont* gpHUDPartFont = 0;            // the shared font the part loads
extern float D_004C8CA0[];              // the arrow icon record's height (the icon table at gRadarIcons, entry 4)
extern char D_004A2690[];               // "%d%%"
int gHUDRiderPartLoaded = 0;
int gHUDRiderPartCount = 0;

void updateRadarRider(int index);
float getRadarRiderLateralPos(int index);
void resetRadarRiders();


INCLUDE_ASM("fe/hudradar", __13cHUDRiderPart);
#ifdef SKIP_ASM
cHUDRiderPart::cHUDRiderPart()
{
    tRect screen(0.0f, 0.0f, 640.0f, 480.0f);
    setRect(screen, screen);
    gHUDRiderPartCount++;
}
#endif

INCLUDE_ASM("fe/hudradar", _$_13cHUDRiderPart);
#ifdef SKIP_ASM
// The last instance to go clears the shared "loaded" flag.
cHUDRiderPart::~cHUDRiderPart()
{
    if (--gHUDRiderPartCount == 0) {
        gHUDRiderPartLoaded = 0;
    }
}
#endif

INCLUDE_ASM("fe/hudradar", layout__13cHUDRiderPartRC5tRectT1);
#ifdef SKIP_ASM

// The first part to be laid out loads the shared icons and the "fefont" font; every call then lays the part out.
void cHUDRiderPart::layout(const tRect& rect, const tRect& area)
{
    if (gHUDRiderPartLoaded == 0) {
        cUIEngine* engine = SSXApp->getGame()->getUI();
        for (int i = 0; i < 11; i++) {
            gRadarIcons[i].Element = engine->mTextureBank.getElementByHashname(gRadarIcons[i].Hash);
        }
        gpHUDPartFont = engine->getFontInterface()->getFontByHashName(GetHashValue32("fefont"));
        gHUDRiderPartLoaded = 1;
    }
    setRect(rect, area);
}
#endif

INCLUDE_ASM("fe/hudradar", setRect__13cHUDRiderPartRC5tRectT1);
#ifdef SKIP_ASM
// Lays the part out in a rectangle: the percentage text at the bottom centre, the bar between the arrow rows, and the
// rectangle itself at 0x20.
void cHUDRiderPart::setRect(const tRect& rect, const tRect& area)
{
    float textHeight;
    if (gHUDRiderPartLoaded != 0) {
        cFont* font = gpHUDPartFont;
        textHeight = (float)font->MaxCharHeight * font->BaseScale.Vector.Y * 0.6667f;
    } else {
        textHeight = 30.0f;
    }
    float arrowHeight = D_004C8CA0[0];
    PercentPos = t2Vector(area.X + area.W * 0.5f, (area.Y + area.H) - textHeight);
    AheadArrowY = area.Y;
    BehindArrowY = area.Y + area.H - textHeight - arrowHeight;
    BarX = area.X + area.W * 0.5f;
    BarTop = area.Y + arrowHeight;
    BarBottom = BehindArrowY;
    ProgressScale = (BehindArrowY - AheadArrowY - arrowHeight) * 0.0001f;
    TrackerRect = area;
    TrackerScale = TrackerRect.H * 0.0001f;
}
#endif

INCLUDE_ASM("fe/hudradar", updateRadarRiders__Fv);
#ifdef SKIP_ASM

// Clears the table of entries for the riders in the AI and the flag that says it is in use (unnamed).
void updateRadarRiders()
{
    if (mpRadarHeader) {
        cAI* ai = SSXApp->Game->AI;
        for (int i = 0; i < ai->NumberOfRidersAllocated; i++) {
            updateRadarRider(i);
            gRadarRiderInfo[i].NeedsReset = 0;
        }
        gRadarRidersReset = 0;
    }
}
#endif

INCLUDE_ASM("fe/hudradar", renderProgress__13cHUDRiderPartP6cRider);
#ifdef SKIP_ASM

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
void cHUDRiderPart::renderProgress(cRider* rider)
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
    tRadarCourse* header = mpRadarHeader;
    if (header == 0) {
        return;
    }
    int me = rider->getAIIndex();
    cAI* ai = SSXApp->Game->AI;
    float myDistance = gRadarRiderInfo[me].Distance;
    float myPos = gRadarRiderInfo[me].LateralPos;
    int numRiders = ai->NumberOfRidersAllocated;
    for (int i = 0; i < 6; i++) {
        if (LastAIIndex != me) {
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
    tBxVertex verts[4];
    for (int i = 0; i < 4; i++) {
        verts[i].r = 0x80;
        verts[i].g = 0x80;
        verts[i].b = 0x80;
        verts[i].a = 0x80;
        verts[i].one = 1.0f;
    }
    cGraphicsMan::TheGraphicsMan->PushView();
    cGraphicsMan::TheGraphicsMan->PushDrawState();
    *cGraphicsMan::TheGraphicsMan->CurrentDrawState() = sDrawState::s_defaultDrawState;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->depthTestMode(GM_DEPTH_ALWAYS);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->alphaTestMode(GM_ATEST_NONE);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->alphaTestRef(20);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->blendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
    cGraphicsMan::TheGraphicsMan->SetView(t4Matrix::Identity);

    float windowStart = myDistance - 5000.0f;
    float windowEnd = windowStart + 10000.0f;
    float done = gRadarRiderInfo[me].Distance / header->CourseLength;
    static tARGB textColour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
    static tARGB shadowColour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    static t2Vector shadowOffset = t2Vector(2.0f, 2.0f);
    char text[16];
    t4Vector corner;
    sprintf(text, D_004A2690, static_cast<int>(done * 100.0f + 0.5f));
    gpHUDPartFont->Color = textColour;
    {
        // setScale(0.6667f, 0.6667f) written through references: retail's stores are not struct stores, so the
        // font pointer is loaded again after them (the PSP setScale goes through t2vect::x() and y()).
        cFont* font = gpHUDPartFont;
        float& scaleX = font->Scale.Vector.X;
        float& scaleY = font->Scale.Vector.Y;
        scaleX = font->BaseScale.Vector.X * 0.6667f;
        scaleY = font->BaseScale.Vector.Y * 0.6667f;
    }
    gpHUDPartFont->ShadowColor = shadowColour;
    gpHUDPartFont->ShadowOffset = shadowOffset;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(10);
    gpHUDPartFont->centertext(PercentPos.Vector.X, PercentPos.Vector.Y, text);
    gpHUDPartFont->setScale(1.0f, 1.0f);

    // Arrows for the riders outside the window: at the top for those ahead, at the bottom (flipped) for those
    // behind.
    tHUDIcon* arrow = &gRadarIcons[4];
    cTextureElement* arrowTexture = arrow->Element;
    for (int i = 0; i < numRiders; i++) {
        float distance = gRadarRiderInfo[i].Distance;
        if (windowStart <= distance && distance <= windowEnd) {
            continue;
        }
        float v0 = arrowTexture->mBottom;
        float v1 = arrowTexture->mTop;
        float y = BehindArrowY;
        float x = BarX + -gRadarRiderInfo[i].RelLateral * 0.0050000004f;
        float halfWidth = arrow->Width * 0.5f;
        if (distance > windowEnd) {
            y = AheadArrowY;
            v0 = arrowTexture->mTop;
            v1 = arrowTexture->mBottom;
        }
        verts[0].u = arrowTexture->mLeft;
        verts[0].v = v0;
        verts[1].u = arrowTexture->mRight;
        verts[1].v = v0;
        verts[2].u = arrowTexture->mLeft;
        verts[2].v = v1;
        verts[3].u = arrowTexture->mRight;
        verts[3].v = v1;
        corner.Vector.X = x - halfWidth;
        corner.Vector.Y = y;
        corner.Vector.Z = 0.0f;
        corner.Vector.W = 1.0f;
        verts[0].p = corner;
        corner.Vector.X = x + halfWidth;
        corner.Vector.Y = y;
        corner.Vector.Z = 0.0f;
        corner.Vector.W = 1.0f;
        verts[1].p = corner;
        corner.Vector.X = x - halfWidth;
        corner.Vector.Y = y + arrow->Height;
        corner.Vector.Z = 0.0f;
        corner.Vector.W = 1.0f;
        verts[2].p = corner;
        corner.Vector.X = x + halfWidth;
        corner.Vector.Y = y + arrow->Height;
        corner.Vector.Z = 0.0f;
        corner.Vector.W = 1.0f;
        verts[3].p = corner;
        cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(10);
        cGraphicsMan::TheGraphicsMan->SetTexture(arrowTexture->mSourceShape, 0);
        cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, verts, 0);
    }

    // The bar, cut short where the window runs past the start or the finish.
    cTextureElement* barTexture = gRadarIcons[0].Element;
    float nearY = BarBottom;
    float farY = BarTop;
    if (header->CourseLength < windowEnd) {
        farY += (windowEnd - header->CourseLength) * ProgressScale;
    }
    if (windowStart < 0.0f) {
        nearY += windowStart * ProgressScale;
    }
    verts[0].u = barTexture->mLeft;
    verts[0].v = barTexture->mTop;
    verts[1].u = barTexture->mRight;
    verts[1].v = barTexture->mTop;
    verts[2].u = barTexture->mLeft;
    verts[2].v = barTexture->mBottom;
    verts[3].u = barTexture->mRight;
    verts[3].v = barTexture->mBottom;
    corner.Vector.X = BarX - cfm_sav::FE_HUD_Radar_kRadarLineHalfThicknessPixel;
    corner.Vector.Y = nearY;
    corner.Vector.Z = 0.0f;
    corner.Vector.W = 1.0f;
    verts[0].p = corner;
    corner.Vector.X = BarX + cfm_sav::FE_HUD_Radar_kRadarLineHalfThicknessPixel;
    corner.Vector.Y = nearY;
    corner.Vector.Z = 0.0f;
    corner.Vector.W = 1.0f;
    verts[1].p = corner;
    corner.Vector.X = BarX - cfm_sav::FE_HUD_Radar_kRadarLineHalfThicknessPixel;
    corner.Vector.Y = farY;
    corner.Vector.Z = 0.0f;
    corner.Vector.W = 1.0f;
    verts[2].p = corner;
    corner.Vector.X = BarX + cfm_sav::FE_HUD_Radar_kRadarLineHalfThicknessPixel;
    corner.Vector.Y = farY;
    corner.Vector.Z = 0.0f;
    corner.Vector.W = 1.0f;
    verts[3].p = corner;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(9);
    cGraphicsMan::TheGraphicsMan->SetTexture(barTexture->mSourceShape, 0);
    cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, verts, 0);

    // The part done, as an untextured red strip.
    float doneY = nearY + (farY - nearY) * done;
    corner.Vector.X = BarX - 2.7497661f;
    corner.Vector.Y = nearY;
    corner.Vector.Z = 0.0f;
    corner.Vector.W = 1.0f;
    verts[0].p = corner;
    corner.Vector.X = BarX + 2.7497661f;
    corner.Vector.Y = nearY;
    corner.Vector.Z = 0.0f;
    corner.Vector.W = 1.0f;
    verts[1].p = corner;
    corner.Vector.X = BarX - 2.7497661f;
    corner.Vector.Y = doneY;
    corner.Vector.Z = 0.0f;
    corner.Vector.W = 1.0f;
    verts[2].p = corner;
    corner.Vector.X = BarX + 2.7497661f;
    corner.Vector.Y = doneY;
    corner.Vector.Z = 0.0f;
    corner.Vector.W = 1.0f;
    verts[3].p = corner;
    for (int i = 0; i < 4; i++) {
        verts[i].r = 0x80;
        verts[i].g = 0;
        verts[i].b = 0;
    }
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(10);
    cGraphicsMan::TheGraphicsMan->SetTexture(-1, 0);
    cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, verts, 0);
    for (int i = 0; i < 4; i++) {
        verts[i].r = 0x80;
        verts[i].g = 0x80;
        verts[i].b = 0x80;
    }

    // The riders in the window (with a 20 pixel margin), clipped to the bar: the viewer, humans and AI riders.
    float margin = 20.0f / ProgressScale;
    float shownStart = windowStart - margin;
    float shownEnd = windowEnd + margin;
    for (int i = 0; i < numRiders; i++) {
        float distance = gRadarRiderInfo[i].Distance;
        if (distance < shownStart) {
            continue;
        }
        if (distance > shownEnd) {
            continue;
        }
        float x = BarX;
        float y = BarBottom - (distance - windowStart) * ProgressScale;
        int layer = 12;
        int icon = 1;
        if (me != i) {
            x -= gRadarRiderInfo[i].RelLateral * 0.0050000004f;
            if (ai->Riders[i]->isHuman()) {
                layer = 13;
                icon = 3;
            } else {
                layer = 14;
                icon = 2;
            }
        }
        tHUDIcon* entry = &gRadarIcons[icon];
        cTextureElement* texture = entry->Element;
        float halfHeight = entry->Height * 0.5f;
        float y0 = y - halfHeight;
        float y1 = y + halfHeight;
        if (BarBottom <= y0) {
            continue;
        }
        if (y1 <= BarTop) {
            continue;
        }
        float v0 = texture->mTop;
        float v1 = texture->mBottom;
        if (y0 < BarTop) {
            v0 = v1 + (v0 - v1) * (y1 - BarTop) / (halfHeight * 2.0f);
            y0 = BarTop;
        } else if (BarBottom < y1) {
            v1 = v0 + (v1 - v0) * (BarBottom - y0) / (halfHeight * 2.0f);
            y1 = BarBottom;
        }
        verts[0].u = texture->mLeft;
        verts[0].v = v0;
        verts[1].u = texture->mRight;
        verts[1].v = v0;
        verts[2].u = texture->mLeft;
        verts[2].v = v1;
        verts[3].u = texture->mRight;
        verts[3].v = v1;
        float halfWidth = entry->Width * 0.5f;
        corner.Vector.X = x - halfWidth;
        corner.Vector.Y = y0;
        corner.Vector.Z = 0.0f;
        corner.Vector.W = 1.0f;
        verts[0].p = corner;
        corner.Vector.X = x + halfWidth;
        corner.Vector.Y = y0;
        corner.Vector.Z = 0.0f;
        corner.Vector.W = 1.0f;
        verts[1].p = corner;
        corner.Vector.X = x - halfWidth;
        corner.Vector.Y = y1;
        corner.Vector.Z = 0.0f;
        corner.Vector.W = 1.0f;
        verts[2].p = corner;
        corner.Vector.X = x + halfWidth;
        corner.Vector.Y = y1;
        corner.Vector.Z = 0.0f;
        corner.Vector.W = 1.0f;
        verts[3].p = corner;
        cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(layer);
        cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
        cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, verts, 0);
    }

    // The course markers in the window.
    if (header->NumMarkers != 0) {
        int showKind1 = 1;
        if (cBERules::getNoCheckPoints() && SSXApp->GameModeMan->isTimed()) {
            showKind1 = 0;
        }
        for (int i = 0; i < header->NumMarkers; i++) {
            float distance = markers[i].Distance;
            if (distance < shownStart) {
                continue;
            }
            if (distance > shownEnd) {
                continue;
            }
            if (markers[i].Kind == 1 && !showKind1) {
                continue;
            }
            tHUDIcon* entry = &gRadarIcons[markers[i].Kind + 5];
            cTextureElement* texture = entry->Element;
            float y = BarBottom - (distance - windowStart) * ProgressScale;
            float halfWidth = entry->Width * 0.5f;
            float halfHeight = entry->Height * 0.5f;
            float y0 = y - halfHeight;
            float y1 = y + halfHeight;
            if (BarBottom <= y0) {
                continue;
            }
            if (y1 <= BarTop) {
                continue;
            }
            float v0 = texture->mTop;
            float v1 = texture->mBottom;
            if (y0 < BarTop) {
                v0 = v1 + (v0 - v1) * (y1 - BarTop) / entry->Height;
                y0 = BarTop;
            } else if (BarBottom < y1) {
                v1 = v0 + (v1 - v0) * (BarBottom - y0) / entry->Height;
                y1 = BarBottom;
            }
            verts[0].u = texture->mLeft;
            verts[0].v = v0;
            verts[1].u = texture->mRight;
            verts[1].v = v0;
            verts[2].u = texture->mLeft;
            verts[2].v = v1;
            verts[3].u = texture->mRight;
            verts[3].v = v1;
            corner.Vector.X = BarX - halfWidth;
            corner.Vector.Y = y0;
            corner.Vector.Z = 0.0f;
            corner.Vector.W = 1.0f;
            verts[0].p = corner;
            corner.Vector.X = BarX + halfWidth;
            corner.Vector.Y = y0;
            corner.Vector.Z = 0.0f;
            corner.Vector.W = 1.0f;
            verts[1].p = corner;
            corner.Vector.X = BarX - halfWidth;
            corner.Vector.Y = y1;
            corner.Vector.Z = 0.0f;
            corner.Vector.W = 1.0f;
            verts[2].p = corner;
            corner.Vector.X = BarX + halfWidth;
            corner.Vector.Y = y1;
            corner.Vector.Z = 0.0f;
            corner.Vector.W = 1.0f;
            verts[3].p = corner;
            cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(11);
            cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
            cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, verts, 0);
        }
    }
    cGraphicsMan::TheGraphicsMan->PopDrawState();
    cGraphicsMan::TheGraphicsMan->PopView();
    LastAIIndex = me;
}
#endif

INCLUDE_ASM("fe/hudradar", renderTracker__13cHUDRiderPartP6cRideri);
#ifdef SKIP_ASM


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
    tRadarCourse* header = mpRadarHeader;
    if (header == 0) {
        return;
    }
    int me = rider->getAIIndex();
    cAI* ai = SSXApp->Game->AI;
    float myDistance = gRadarRiderInfo[me].Distance;
    float myPos = gRadarRiderInfo[me].LateralPos;
    int numRiders = ai->NumberOfRidersAllocated;
    for (int i = 0; i < 6; i++) {
        if (LastAIIndex != me) {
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
    tBxVertex verts[4];
    for (int i = 0; i < 4; i++) {
        verts[i].r = 0x80;
        verts[i].g = 0x80;
        verts[i].b = 0x80;
        verts[i].a = 0x80;
        verts[i].one = 1.0f;
    }
    float x = TrackerRect.X;
    if (right == 0) {
        x += TrackerRect.W;
    }
    cGraphicsMan::TheGraphicsMan->PushView();
    cGraphicsMan::TheGraphicsMan->PushDrawState();
    *cGraphicsMan::TheGraphicsMan->CurrentDrawState() = sDrawState::s_defaultDrawState;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->depthTestMode(GM_DEPTH_ALWAYS);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->alphaTestMode(GM_ATEST_NONE);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->alphaTestRef(20);
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->blendMode(GM_SRCxSRC_ALPHA__DSTxONE_MINUS_SRC_ALPHA);
    cGraphicsMan::TheGraphicsMan->SetView(t4Matrix::Identity);

    // The line.
    cTextureElement* lineTexture = gRadarIcons[0].Element;
    float top = TrackerRect.Y;
    float bottom = top + TrackerRect.H;
    float windowStart = myDistance - 5000.0f;
    float windowEnd = windowStart + 10000.0f;
    t4Vector corner;
    verts[0].u = lineTexture->mLeft;
    verts[0].v = lineTexture->mTop;
    verts[1].u = lineTexture->mRight;
    verts[1].v = lineTexture->mTop;
    verts[2].u = lineTexture->mLeft;
    verts[2].v = lineTexture->mBottom;
    verts[3].u = lineTexture->mRight;
    verts[3].v = lineTexture->mBottom;
    corner.Vector.X = x - 2.7497661f;
    corner.Vector.Y = bottom;
    corner.Vector.Z = 0.0f;
    corner.Vector.W = 1.0f;
    verts[0].p = corner;
    corner.Vector.X = x + 2.7497661f;
    corner.Vector.Y = bottom;
    corner.Vector.Z = 0.0f;
    corner.Vector.W = 1.0f;
    verts[1].p = corner;
    corner.Vector.X = x - 2.7497661f;
    corner.Vector.Y = top;
    corner.Vector.Z = 0.0f;
    corner.Vector.W = 1.0f;
    verts[2].p = corner;
    corner.Vector.X = x + 2.7497661f;
    corner.Vector.Y = top;
    corner.Vector.Z = 0.0f;
    corner.Vector.W = 1.0f;
    verts[3].p = corner;
    cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(9);
    cGraphicsMan::TheGraphicsMan->SetTexture(lineTexture->mSourceShape, 0);
    cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, verts, 0);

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
        float y = bottom - (distance - windowStart) * TrackerScale;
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
            verts[k].a = alpha;
        }
        verts[0].u = u0;
        verts[0].v = texture->mTop;
        verts[1].u = u1;
        verts[1].v = texture->mTop;
        verts[2].u = u0;
        verts[2].v = texture->mBottom;
        verts[3].u = u1;
        verts[3].v = texture->mBottom;
        if (right != 0) {
            corner.Vector.X = x;
            corner.Vector.Y = y0;
            corner.Vector.Z = 0.0f;
            corner.Vector.W = 1.0f;
            verts[0].p = corner;
            corner.Vector.X = x + entry->Width;
            corner.Vector.Y = y0;
            corner.Vector.Z = 0.0f;
            corner.Vector.W = 1.0f;
            verts[1].p = corner;
            corner.Vector.X = x;
            corner.Vector.Y = y1;
            corner.Vector.Z = 0.0f;
            corner.Vector.W = 1.0f;
            verts[2].p = corner;
            corner.Vector.X = x + entry->Width;
            corner.Vector.Y = y1;
            corner.Vector.Z = 0.0f;
            corner.Vector.W = 1.0f;
            verts[3].p = corner;
        } else {
            corner.Vector.X = x - entry->Width;
            corner.Vector.Y = y0;
            corner.Vector.Z = 0.0f;
            corner.Vector.W = 1.0f;
            verts[0].p = corner;
            corner.Vector.X = x;
            corner.Vector.Y = y0;
            corner.Vector.Z = 0.0f;
            corner.Vector.W = 1.0f;
            verts[1].p = corner;
            corner.Vector.X = x - entry->Width;
            corner.Vector.Y = y1;
            corner.Vector.Z = 0.0f;
            corner.Vector.W = 1.0f;
            verts[2].p = corner;
            corner.Vector.X = x;
            corner.Vector.Y = y1;
            corner.Vector.Z = 0.0f;
            corner.Vector.W = 1.0f;
            verts[3].p = corner;
        }
        cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(layer);
        cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
        cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, verts, 0);
    }

    // The course markers in the window, as the half of the icon facing away from the line.
    for (int i = 0; i < 4; i++) {
        verts[i].a = 0x80;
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
            float y = bottom - (distance - windowStart) * TrackerScale;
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
            verts[0].u = u0;
            verts[0].v = texture->mTop;
            verts[1].u = u1;
            verts[1].v = texture->mTop;
            verts[2].u = u0;
            verts[2].v = texture->mBottom;
            verts[3].u = u1;
            verts[3].v = texture->mBottom;
            int alpha = static_cast<int>(fade * 128.0f);
            for (int k = 0; k < 4; k++) {
                verts[k].a = alpha;
            }
            if (right != 0) {
                corner.Vector.X = x;
                corner.Vector.Y = y0;
                corner.Vector.Z = 0.0f;
                corner.Vector.W = 1.0f;
                verts[0].p = corner;
                corner.Vector.X = x + halfWidth;
                corner.Vector.Y = y0;
                corner.Vector.Z = 0.0f;
                corner.Vector.W = 1.0f;
                verts[1].p = corner;
                corner.Vector.X = x;
                corner.Vector.Y = y1;
                corner.Vector.Z = 0.0f;
                corner.Vector.W = 1.0f;
                verts[2].p = corner;
                corner.Vector.X = x + halfWidth;
                corner.Vector.Y = y1;
                corner.Vector.Z = 0.0f;
                corner.Vector.W = 1.0f;
                verts[3].p = corner;
            } else {
                corner.Vector.X = x - halfWidth;
                corner.Vector.Y = y0;
                corner.Vector.Z = 0.0f;
                corner.Vector.W = 1.0f;
                verts[0].p = corner;
                corner.Vector.X = x;
                corner.Vector.Y = y0;
                corner.Vector.Z = 0.0f;
                corner.Vector.W = 1.0f;
                verts[1].p = corner;
                corner.Vector.X = x - halfWidth;
                corner.Vector.Y = y1;
                corner.Vector.Z = 0.0f;
                corner.Vector.W = 1.0f;
                verts[2].p = corner;
                corner.Vector.X = x;
                corner.Vector.Y = y1;
                corner.Vector.Z = 0.0f;
                corner.Vector.W = 1.0f;
                verts[3].p = corner;
            }
            cGraphicsMan::TheGraphicsMan->CurrentDrawState()->setDrawLayer(11);
            cGraphicsMan::TheGraphicsMan->SetTexture(texture->mSourceShape, 0);
            cGraphicsMan::TheGraphicsMan->DrawMenuStrip(4, verts, 0);
        }
    }
    cGraphicsMan::TheGraphicsMan->PopDrawState();
    cGraphicsMan::TheGraphicsMan->PopView();
    LastAIIndex = me;
}
#endif

INCLUDE_ASM("fe/hudradar", resetRadarRider__Fi);
#ifdef SKIP_ASM

void resetRadarRider(int aiIndex) // descriptive name
{
    gRadarRiderInfo[aiIndex].NeedsReset = 1;
}
#endif

INCLUDE_ASM("fe/hudradar", loadRadarCourse__FPc);
#ifdef SKIP_ASM


// Sets up three pointers into a loaded data block (the header's words 1 and 3 are offsets) and calls
// resetRadarRiders; unloadRadarCourse clears them.
void loadRadarCourse(char* data)
{
    char* second = data + ((int*)data)[1];
    char* third = data + ((int*)data)[3];
    mpRadarHeader = (tRadarCourse*)data;
    gpRadarSegments = (tRadarPathNode*)second;
    gpRadarMarkers = (tRadarMarker*)third;
    resetRadarRiders();
}
#endif

INCLUDE_ASM("fe/hudradar", unloadRadarCourse__FPc);
#ifdef SKIP_ASM

// Clears three small-data words next to the one setHUDTrackerShown sets; the argument is unused.
void unloadRadarCourse(char* pRadarData) // parameter name from the July 17 assert "pRadarData == (const char *) mpRadarHeader"
{
    mpRadarHeader = 0;
    gpRadarSegments = 0;
    gpRadarMarkers = 0;
}
#endif


INCLUDE_ASM("fe/hudradar", updateRadarRider__Fi);
#ifdef SKIP_ASM
// Updates the rider's progress along the radar course: its distance (the course length less the distance left, moving
// by at most 138.89 a call unless the slot is reset), its path node and its lateral position; nothing without course
// data or past the race's rider count (devvy: updateRadarRider).
void updateRadarRider(int index)
{
    tRadarCourse* course = mpRadarHeader;
    tRadarPathNode* segments = gpRadarSegments;
    if (course == 0) {
        return;
    }
    cAI* race = SSXApp->Game->AI;
    if (index >= race->NumberOfRidersAllocated) {
        return;
    }
    float travelled = course->CourseLength - race->Riders[index]->getDistanceLeft();
    if (gRadarRiderInfo[index].NeedsReset == 0) {
        float previous = gRadarRiderInfo[index].Distance;
        float change = travelled - previous;
        float limit = 138.88890075683594f;
        if (change > limit) {
            travelled = previous + limit;
        } else if (change < -limit) {
            travelled = previous - limit;
        }
    }
    if (travelled <= 0.0f) {
        gRadarRiderInfo[index].PathNode = 0;
        gRadarRiderInfo[index].Distance = 0.0f;
        gRadarRiderInfo[index].LateralPos = getRadarRiderLateralPos(index);
    } else {
        int last = course->numRadarPathNodes - 1;
        if (segments[last].Distance <= travelled) {
            gRadarRiderInfo[index].PathNode = last;
            gRadarRiderInfo[index].Distance = course->CourseLength;
            gRadarRiderInfo[index].LateralPos = getRadarRiderLateralPos(index);
        } else {
            int node = gRadarRiderInfo[index].PathNode;
            while (segments[node].Distance <= travelled) {
                node++;
            }
            while (travelled < segments[node].Distance) {
                node--;
            }
            gRadarRiderInfo[index].PathNode = node;
            gRadarRiderInfo[index].Distance = travelled;
            gRadarRiderInfo[index].LateralPos = getRadarRiderLateralPos(index);
        }
    }
}
#endif

INCLUDE_ASM("fe/hudradar", getRadarRiderLateralPos__Fi);
#ifdef SKIP_ASM

// Single reads of the node, inlined in the original.
static inline float SubX(tRadarPathNode* node, t4Vector& p)
{
    return p.Vector.X - node->OriginX;
}

static inline float SubY(tRadarPathNode* node, t4Vector& p)
{
    return p.Vector.Y - node->OriginY;
}

static inline float AxisXOf(tRadarPathNode* node)
{
    return node->AxisX;
}

static inline float AxisYOf(tRadarPathNode* node)
{
    return node->AxisY;
}

// The rider's lateral position in its course segment: its position relative to the path node's origin projected on
// the node's axis; clears the slot's flag when the slot's first word is set (devvy: getRadarRiderLateralPos).
float getRadarRiderLateralPos(int index)
{
    tRadarPathNode* nodes = gpRadarSegments;
    cRider* rider = SSXApp->Game->AI->Riders[index];
    t4Vector pos = rider->getPosition();
    float dy = SubY(&nodes[gRadarRiderInfo[index].PathNode], pos);
    float dx = SubX(&nodes[gRadarRiderInfo[index].PathNode], pos);
    float lateral = dy * AxisYOf(&nodes[gRadarRiderInfo[index].PathNode]) + dx * AxisXOf(&nodes[gRadarRiderInfo[index].PathNode]);
    if (gRadarRiderInfo[index].NeedsReset) {
        gRadarRiderInfo[index].RelLateralValid = 0;
    }
    return lateral;
}
#endif

INCLUDE_ASM("fe/hudradar", resetRadarRiders__Fv);
#ifdef SKIP_ASM

// Resets six 0x18-byte entries (first word 1, the rest 0) and sets the flag gRadarRidersReset (devvy: the radar's
// riders-reset flag).
void resetRadarRiders()
{
    int i;
    for (i = 0; i < 6; i++) {
        gRadarRiderInfo[i].Reset();
    }
    gRadarRidersReset = 1;
}
#endif
