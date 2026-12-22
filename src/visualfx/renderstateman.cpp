#include "common.h"
#include <string.h>
#include "eamath.h"
#include "visualfx/renderstateman.h"
#include "render/irradiance.h"
#include "main/ssxapp.h"
#include "main/game.h"
#include "world/world.h"
#include "world/worldcache.h"
#include "main/sectionman.h"
#include "ai/ai.h"
#include "ai/airpredictor.h"
#include "ai/rider.h"
#include "render/graphicsman.h"
#include "worldpainter/worldpainterman.h"
#include "worldpainter/worldpainterquery.h"
#include "confman/cmrender.h"

// The render states query the region types of worldpainterquery.h (kWPR_Camera to kWPR_Weather: this unit's copies of
// the header's statics, at 0x004A5560 to 0x004A55A0; PSP names, in the same order as the PSP's m_query uses them).

#ifdef SKIP_ASM
// Retail has it in small data at 0x004A3B54, in a piece the yaml doesn't give to a unit yet.
bool cRenderStateMan::m_initialized = false;
#endif

INCLUDE_ASM("visualfx/renderstateman", purge__15cRenderStateMan);
#ifdef SKIP_ASM
void cRenderStateMan::purge()
{
    if (m_initialized) {
        for (int i = 0; i < kNumRenderStateQueryIds; i++) {
            for (int j = 0; j < 9; j++) {
                delete m_state[i].m_query[j];
            }
        }
    }
    m_initialized = false;
}
#endif

INCLUDE_ASM("visualfx/renderstateman", init__15cRenderStateMan);
#ifdef SKIP_ASM
void cRenderStateMan::init()
{
    cWorldPainterMan* painter = SSXApp->getGame()->getWorld()->m_pWorldPainterMan;
    for (int i = 0; i < kNumRenderStateQueryIds; i++) {
        tWorldPainterQuery* query = painter->getQuery(kWPR_Camera);
        tRenderState& state = m_state[i];
        state.m_query[0] = query;
        state.m_query[1] = painter->getQuery(kWPR_Fog);
        state.m_query[2] = painter->getQuery(kWPR_LightGlow);
        state.m_query[3] = painter->getQuery(kWPR_ScreenTint);
        state.m_query[4] = painter->getQuery(kWPR_SkyBox);
        state.m_query[5] = painter->getQuery(kWPR_Sun);
        state.m_query[6] = painter->getQuery(kWPR_Surface);
        state.m_query[7] = painter->getQuery(kWPR_Lighting);
        state.m_query[8] = painter->getQuery(kWPR_Weather);
        state.m_inTunnel = 0.0f;
        m_state[i].m_colour.set(1.0f, 1.0f, 1.0f, 1.0f);
        m_state[i].m_lightMapColour.set(1.0f, 1.0f, 1.0f, 1.0f);
    }
    m_initialized = true;
}
#endif

INCLUDE_ASM("visualfx/renderstateman", blendToColour__12tRenderStateRC5tARGBT1b);
#ifdef SKIP_ASM
// Moves both colours towards the new ones: all the way when snap is set, otherwise by 0.9.
void tRenderState::blendToColour(const tARGB& baseColour, const tARGB& lightmapColour, bool resetcolour)
{
    float t = 0.9f;
    if (resetcolour) {
        t = 1.0f;
    }
    m_colour = m_colour * (1.0f - t) + baseColour * t;
    m_lightMapColour = m_lightMapColour * (1.0f - t) + lightmapColour * t;
}
#endif

INCLUDE_ASM("visualfx/renderstateman", blendToColour__12tRenderStateRC5tARGBT1f);
#ifdef SKIP_ASM
void tRenderState::blendToColour(const tARGB& baseColour, const tARGB& lightmapColour, float blendRate)
{
    m_colour = m_colour * (1.0f - blendRate) + baseColour * blendRate;
    m_lightMapColour = m_lightMapColour * (1.0f - blendRate) + lightmapColour * blendRate;
}
#endif

INCLUDE_ASM("visualfx/renderstateman", update__15cRenderStateMan19eRenderStateQueryIdfff);
#ifdef SKIP_ASM
// A cRenderStateMan static that only update uses (the name isn't known; see docs/unnamed_symbols.md):
extern float kIrradianceBlend; // the share of the new irradiance blended in each update
// kDefaultGroundColour, kDefaultLightMapColour: the colours an airborne rider starts from (set up by func_002F6B88).
extern tARGB kDefaultGroundColour;
extern tARGB kDefaultLightMapColour;

// Queries the world painter for this view at (x, y, z), then for a player view follows the ground (or landing)
// patch's colour and blends the lighting towards the tunnel or the patch-lit irradiance.
void cRenderStateMan::update(eRenderStateQueryId id, float x, float y, float z)
{
    for (int i = 0; i < 9; i++) {
        // The queries are cWorldPainterQuery objects (see cWorldPainterMan::getQuery).
        static_cast<cWorldPainterQuery*>(m_state[id].m_query[i])->queryPosition(x, y, z);
    }
    if (static_cast<unsigned int>(id) >= eRSCamera0) {
        return;
    }
    if (m_inNIS && id == eRSPlayer0) {
        cSectionMan* sections = SSXApp->getGame()->getSectionMan();
        unsigned int section = sections->getWorldSectionIDFromBELocationID(sections->mBELocationID);
        if (SSXApp->getGame()->getWorld()->m_pWorldCache->m_WorldView.isSectionIDActive(section) &&
            section != m_sectionId) {
            m_sectionId = section;
            cWorldPainterMan::m_iCurrSection = section;
        }
    }
    cRider* rider = SSXApp->getGame()->getAI()->getRider(id);
    float previous = m_state[id].m_inTunnel * 0.9f;
    m_state[id].m_inTunnel = rider->isInTunnel() ? previous + 0.1f : previous;
    tPatchRecord* patch;
    tResourceID rid = rider->PatchRID;
    if (rid != tResourceID::Invalid()) {
        patch = cWorld::getTheWorld()->getPatchResource(rid);
        if (id == eRSPlayer0) {
            m_sectionId = rid.m_bfRID.m_uiSectionID;
            cWorldPainterMan::m_iCurrSection = rid.m_bfRID.m_uiSectionID;
        }
    } else {
        patch = 0;
    }
    const t2Vector& uv = rider->PatchUV;
    if (rider->getMotionState() == MS_Air) {
        tARGB colour = kDefaultGroundColour;
        tARGB lightMapColour = kDefaultLightMapColour;
        float blend = 0.02f;
        if (rider->AirPredictor->isSimDone()) {
            tResourceID landRid = rider->AirPredictor->GuessLandPatchRID;
            float total = rider->AirPredictor->TotalAirTime;
            float left = rider->AirPredictor->getAirTimeLeft();
            if (landRid != tResourceID::Invalid()) {
                float fadeTime = (total * 0.5f >? 2.0f) <? total;
                total -= fadeTime;
                if (fadeTime < left) {
                    blend = bracket(0.0f, (total - (left - fadeTime)) / total, 0.1f);
                } else {
                    tPatchRecord* land = cWorld::getTheWorld()->getPatchResource(landRid);
                    calculatePatchColour(land, rider->AirPredictor->GuessLandPatchUV.Vector.X,
                                         rider->AirPredictor->GuessLandPatchUV.Vector.Y, colour, lightMapColour);
                    if (0.0f < fadeTime) {
                        blend = bracket(0.0f, (fadeTime - left) / fadeTime, 0.1f);
                    } else {
                        blend = 1.0f;
                    }
                }
            }
        }
        m_state[id].blendToColour(colour, lightMapColour, blend);
        m_doColourReset = true;
    } else if (patch == 0 || !cWorld::getTheWorld()->isValid(patch)) {
        m_doColourReset = true;
        m_state[id].blendToColour(tARGB(0.0f, 1.0f, 1.0f, 1.0f), kDefaultLightMapColour, false);
    } else if (rider->getMotionState() == MS_Railslide) {
        m_doColourReset = true;
    } else {
        tARGB colour;
        tARGB lightMapColour;
        calculatePatchColour(patch, uv.Vector.X, uv.Vector.Y, colour, lightMapColour);
        m_state[id].blendToColour(colour, lightMapColour, m_doColourReset);
        m_doColourReset = false;
    }

    bool inTunnel = m_state[id].m_inTunnel > 0.1f;
    if (inTunnel) {
        m_state[id].m_irradiance = static_cast<const cIrradiance&>(TunnelIrradiance(id)) * kIrradianceBlend +
                             m_state[id].m_irradiance * (1.0f - kIrradianceBlend);
    } else {
        cIrradiance light = LightIrradiance(id);
        cIrradiance shadow = ShadowIrradiance(id);
        float lit = calculateIrradianceBlend(m_state[id].m_lightMapColour) * AmbientLightIntensityOffset(id);
        m_state[id].m_irradiance = (light * lit + shadow * (1.0f - lit)) * kIrradianceBlend +
                                   m_state[id].m_irradiance * (1.0f - kIrradianceBlend);
    }
}
#endif

INCLUDE_ASM("visualfx/renderstateman", calculatePatchColour__15cRenderStateManP12tPatchRecordffR5tARGBT4);
#ifdef SKIP_ASM
// ColourScale: a colour the static initialiser sets up (func_002F6B88).
extern tARGB ColourScale;

// Samples a patch's base texture and light map at (u, v) and gives the lit colour and the light map's share of it.
void cRenderStateMan::calculatePatchColour(tPatchRecord* patch, float u, float v, tARGB& colour, tARGB& lightMapColour)
{
    tARGB lightMap(0.0f, 0.0f, 0.0f, 0.0f);
    tARGB base(0.0f, 0.0f, 0.0f, 0.0f);
    if (patch == 0 || !cWorld::getTheWorld()->isValid(patch)) {
        return;
    }
    for (int i = 0; i < 3; i++) {
        if (((patch->m_iFlags >> (i * 3)) & 7) == 5) {
            float mapU = patch->m_fMapScale[0].Vector.X + patch->m_fMapScale[1].Vector.X * bracket(0.0f, u, 1.0f);
            float mapV = patch->m_fMapScale[0].Vector.Y + patch->m_fMapScale[1].Vector.Y * bracket(0.0f, v, 1.0f);
            lightMap = cGraphicsMan::TheGraphicsMan->GetTexel(patch->m_sTextures[i], mapU, mapV, GM_FILTER_LINEAR);
        }
        if (((patch->m_iFlags >> (i * 3)) & 7) == 1) {
            const t2Vector* uv = patch->m_fUV0;
            float x0 = uv[0].Vector.X + (uv[2].Vector.X - uv[0].Vector.X) * u;
            float x1 = uv[1].Vector.X + (uv[3].Vector.X - uv[1].Vector.X) * u;
            float y0 = uv[0].Vector.Y + (uv[1].Vector.Y - uv[0].Vector.Y) * v;
            float y1 = uv[2].Vector.Y + (uv[3].Vector.Y - uv[2].Vector.Y) * v;
            float x = x0 + (x1 - x0) * v + 1000.0f;
            float y = y0 + (y1 - y0) * u + 1000.0f;
            base = cGraphicsMan::TheGraphicsMan->GetTexel(patch->m_sTextures[i], x - static_cast<int>(x),
                                                          y - static_cast<int>(y), GM_FILTER_LINEAR);
        }
    }
    float scale = lightMap.A * 2.0f;
    colour = (base - lightMap) * ColourScale * scale;
    lightMapColour = tARGB(colour.A / base.A, colour.R / base.R, colour.G / base.G, colour.B / base.B);
    colour.A = 0.5f;
    lightMapColour.A = 0.5f;
}
#endif

INCLUDE_ASM("visualfx/renderstateman", calculateIrradianceBlend__15cRenderStateManRC5tARGB);
#ifdef SKIP_ASM
// How far a colour's intensity is between the two blend thresholds, on a curve. The PSP build reads the
// thresholds and the exponent from globals and calls fLog/fExp; here they are constants the compiler folds,
// and the curve is fPow (the exponent is loaded before the logf call).
float cRenderStateMan::calculateIrradianceBlend(const tARGB& colour)
{
    const float threshold0 = 0.1f;
    const float threshold1 = 0.45f;
    const float exponent = cfm_sav::Render_VisualFX_RenderState_IrradianceIntensityPower;
    float intensity = colour.getIntensity();
    float lo, hi;
    if (threshold1 <= threshold0) {
        lo = threshold1;
        hi = threshold0;
    } else {
        lo = threshold0;
        hi = threshold1;
    }
    if (intensity <= lo) {
        return 0.0f;
    }
    if (hi <= intensity) {
        return 1.0f;
    }
    intensity = (intensity - lo) / EA::Math::fAbs(hi - lo);
    return bracket(0.0f, EA::Math::fPow(intensity, exponent), 1.0f);
}
#endif

INCLUDE_ASM("visualfx/renderstateman", getIrradiance__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
cIrradiance& cRenderStateMan::getIrradiance(eRenderStateQueryId id)
{
    return m_state[id].m_irradiance;
}
#endif

INCLUDE_ASM("visualfx/renderstateman", resolveIrradianceName__15cRenderStateManR12tWPNameField);
#ifdef SKIP_ASM
void cRenderStateMan::resolveIrradianceName(tWPNameField& name)
{
    name.m_nameId.m_id[0] = cIrradianceDataBase::TheDataBase.GetIDByName(name.m_nameId.m_name);
    name.m_nameId.m_id[1] = tWPNameField::kResolvedNameFieldId;
}
#endif

INCLUDE_ASM("visualfx/renderstateman", Irradiance__15cRenderStateManRC12tWPNameField);
#ifdef SKIP_ASM
cIrradiance& cRenderStateMan::Irradiance(const tWPNameField& name)
{
    if (name.m_nameId.m_id[1] != tWPNameField::kResolvedNameFieldId) {
        if (name.m_nameId.m_name[0] == '\0') {
            return cIrradianceDataBase::GetTheDataBase().Get();
        }
        resolveIrradianceName(const_cast<tWPNameField&>(name));
    }
    return cIrradianceDataBase::GetTheDataBase().Get(name.m_nameId.m_id[0]);
}
#endif

INCLUDE_ASM("visualfx/renderstateman", SunPitchOffset__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::SunPitchOffset(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[5]->m_data;
    return data->SunPitchOffset();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", SunYawOffset__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::SunYawOffset(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[5]->m_data;
    return data->SunYawOffset();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", SunColorR__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::SunColorR(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[5]->m_data;
    return data->SunColorR();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", SunColorG__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::SunColorG(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[5]->m_data;
    return data->SunColorG();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", SunColorB__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::SunColorB(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[5]->m_data;
    return data->SunColorB();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", SunIntensity__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::SunIntensity(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[5]->m_data;
    return data->SunIntensity();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", SunType__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
int cRenderStateMan::SunType(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[5]->m_data;
    return data->SunType();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", LensIntensity__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::LensIntensity(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[5]->m_data;
    return data->LensIntensity();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", SunRadius__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::SunRadius(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[5]->m_data;
    return data->SunRadius();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", getCustomIrradiance__15cRenderStateMan);
#ifdef SKIP_ASM
cIrradiance& cRenderStateMan::getCustomIrradiance()
{
    return Irradiance(m_customIrradiance);
}
#endif

INCLUDE_ASM("visualfx/renderstateman", LightIrradiance__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
cIrradiance& cRenderStateMan::LightIrradiance(eRenderStateQueryId id)
{
    return Irradiance(LightIrradianceName(id));
}
#endif

INCLUDE_ASM("visualfx/renderstateman", ShadowIrradiance__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
cIrradiance& cRenderStateMan::ShadowIrradiance(eRenderStateQueryId id)
{
    return Irradiance(ShadowIrradianceName(id));
}
#endif

INCLUDE_ASM("visualfx/renderstateman", TunnelIrradiance__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
cIrradiance& cRenderStateMan::TunnelIrradiance(eRenderStateQueryId id)
{
    return Irradiance(TunnelIrradianceName(id));
}
#endif

INCLUDE_ASM("visualfx/renderstateman", ObjectIrradiance__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
cIrradiance& cRenderStateMan::ObjectIrradiance(eRenderStateQueryId id)
{
    return Irradiance(ObjectIrradianceName(id));
}
#endif

INCLUDE_ASM("visualfx/renderstateman", DrawDistance__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::DrawDistance(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[0]->m_data;
    return data->DrawDistance();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", SkyBoxRotation__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::SkyBoxRotation(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[4]->m_data;
    return data->SkyBoxRotation();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", SnowIntensity__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::SnowIntensity(eRenderStateQueryId id)
{
    float result;
    if (isIndoor()) {
        result = 0.0f;
    } else {
        tRenderState& state = m_state[id];
        tWPInGameData* data = state.m_query[8]->m_data;
        result = data->SnowIntensity() * (1.0f - state.m_inTunnel);
    }
    return result;
}
#endif

INCLUDE_ASM("visualfx/renderstateman", FlakeSize__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::FlakeSize(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[8]->m_data;
    return data->FlakeSize();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", WindIntensity__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::WindIntensity(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[8]->m_data;
    return data->WindIntensity() * (1.0f - state.m_inTunnel);
}
#endif

INCLUDE_ASM("visualfx/renderstateman", WindRotation__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::WindRotation(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[8]->m_data;
    return data->WindRotation();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", SnowFlurries__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::SnowFlurries(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[8]->m_data;
    return data->SnowFlurries();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", SnowFluffItensity__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::SnowFluffItensity(eRenderStateQueryId id)
{
    float result;
    if (isIndoor()) {
        result = 0.0f;
    } else {
        tRenderState& state = m_state[id];
        tWPInGameData* data = state.m_query[8]->m_data;
        result = data->SnowFluffItensity();
    }
    return result;
}
#endif

INCLUDE_ASM("visualfx/renderstateman", SnowFluffWindIntensity__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::SnowFluffWindIntensity(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[8]->m_data;
    return data->SnowFluffWindIntensity();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", SnowGravityMultiplier__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::SnowGravityMultiplier(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[8]->m_data;
    return data->SnowGravityMultiplier();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", Temperature__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::Temperature(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[8]->m_data;
    return data->Temperature();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", LightningChance__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::LightningChance(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[8]->m_data;
    return data->LightningChance();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", SnowFlakeColourA__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::SnowFlakeColourA(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[8]->m_data;
    return data->SnowFlakeColourA();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", SnowFlakeColourR__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::SnowFlakeColourR(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[8]->m_data;
    return data->SnowFlakeColourR();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", SnowFlakeColourG__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::SnowFlakeColourG(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[8]->m_data;
    return data->SnowFlakeColourG();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", SnowFlakeColourB__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::SnowFlakeColourB(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[8]->m_data;
    return data->SnowFlakeColourB();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", SnowFluffColourA__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::SnowFluffColourA(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[8]->m_data;
    return data->SnowFluffColourA();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", SnowFluffColourR__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::SnowFluffColourR(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[8]->m_data;
    return data->SnowFluffColourR();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", SnowFluffColourG__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::SnowFluffColourG(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[8]->m_data;
    return data->SnowFluffColourG();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", SnowFluffColourB__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::SnowFluffColourB(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[8]->m_data;
    return data->SnowFluffColourB();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", FogDensity__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::FogDensity(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[1]->m_data;
    return data->FogDensity();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", FogNear__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::FogNear(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[1]->m_data;
    return data->FogNear();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", FogFar__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::FogFar(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[1]->m_data;
    return data->FogFar();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", FogColourR__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::FogColourR(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[1]->m_data;
    return data->FogColourR();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", FogColourG__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::FogColourG(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[1]->m_data;
    return data->FogColourG();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", FogColourB__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::FogColourB(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[1]->m_data;
    return data->FogColourB();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", ScreenTintScaleR__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::ScreenTintScaleR(eRenderStateQueryId id)
{
    float result;
    if (isIndoor()) {
        result = 1.0f;
    } else {
        tRenderState& state = m_state[id];
        tWPInGameData* data = state.m_query[3]->m_data;
        result = data->ScreenTintScaleR();
    }
    return result;
}
#endif

INCLUDE_ASM("visualfx/renderstateman", ScreenTintScaleG__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::ScreenTintScaleG(eRenderStateQueryId id)
{
    float result;
    if (isIndoor()) {
        result = 1.0f;
    } else {
        tRenderState& state = m_state[id];
        tWPInGameData* data = state.m_query[3]->m_data;
        result = data->ScreenTintScaleG();
    }
    return result;
}
#endif

INCLUDE_ASM("visualfx/renderstateman", ScreenTintScaleB__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::ScreenTintScaleB(eRenderStateQueryId id)
{
    float result;
    if (isIndoor()) {
        result = 1.0f;
    } else {
        tRenderState& state = m_state[id];
        tWPInGameData* data = state.m_query[3]->m_data;
        result = data->ScreenTintScaleB();
    }
    return result;
}
#endif

INCLUDE_ASM("visualfx/renderstateman", ScreenTintOffsetR__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::ScreenTintOffsetR(eRenderStateQueryId id)
{
    float result;
    if (isIndoor()) {
        result = 0.0f;
    } else {
        tRenderState& state = m_state[id];
        tWPInGameData* data = state.m_query[3]->m_data;
        result = data->ScreenTintOffsetR();
    }
    return result;
}
#endif

INCLUDE_ASM("visualfx/renderstateman", ScreenTintOffsetG__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::ScreenTintOffsetG(eRenderStateQueryId id)
{
    float result;
    if (isIndoor()) {
        result = 0.0f;
    } else {
        tRenderState& state = m_state[id];
        tWPInGameData* data = state.m_query[3]->m_data;
        result = data->ScreenTintOffsetG();
    }
    return result;
}
#endif

INCLUDE_ASM("visualfx/renderstateman", ScreenTintOffsetB__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::ScreenTintOffsetB(eRenderStateQueryId id)
{
    float result;
    if (isIndoor()) {
        result = 0.0f;
    } else {
        tRenderState& state = m_state[id];
        tWPInGameData* data = state.m_query[3]->m_data;
        result = data->ScreenTintOffsetB();
    }
    return result;
}
#endif

INCLUDE_ASM("visualfx/renderstateman", LightGlowCutoff__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::LightGlowCutoff(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[2]->m_data;
    return data->LightGlowCutoff();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", LightGlowCutoffScale__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::LightGlowCutoffScale(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[2]->m_data;
    return data->LightGlowCutoffScale();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", LightGlowCopyIntensity__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::LightGlowCopyIntensity(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[2]->m_data;
    return data->LightGlowCopyIntensity();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", LightGlowSourceIntensity__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::LightGlowSourceIntensity(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[2]->m_data;
    return data->LightGlowSourceIntensity();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", LightGlowFrameIntensity__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::LightGlowFrameIntensity(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[2]->m_data;
    return data->LightGlowFrameIntensity();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", LightGlowBlend2__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::LightGlowBlend2(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[2]->m_data;
    return data->LightGlowBlend2();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", LightGlowBlend3__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::LightGlowBlend3(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[2]->m_data;
    return data->LightGlowBlend3();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", RimLightIntensityOffset__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::RimLightIntensityOffset(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[7]->m_data;
    return data->RimLightIntensityOffset();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", AmbientLightIntensityOffset__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::AmbientLightIntensityOffset(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[7]->m_data;
    return data->AmbientLightIntensityOffset();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", SnowSparkleDensity__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::SnowSparkleDensity(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[6]->m_data;
    return data->SnowSparkleDensity() * (1.0f - state.m_inTunnel);
}
#endif

INCLUDE_ASM("visualfx/renderstateman", PlayerWindIntensity__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
float cRenderStateMan::PlayerWindIntensity(eRenderStateQueryId id)
{
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[8]->m_data;
    return data->PlayerWindIntensity();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", LightIrradianceName__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
const tWPNameField& cRenderStateMan::LightIrradianceName(eRenderStateQueryId id)
{
    if (m_hasCustomIrradiance) {
        return m_customIrradiance;
    }
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[7]->m_data;
    return data->LightIrradianceName();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", ShadowIrradianceName__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
const tWPNameField& cRenderStateMan::ShadowIrradianceName(eRenderStateQueryId id)
{
    if (m_hasCustomIrradiance) {
        return m_customIrradiance;
    }
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[7]->m_data;
    return data->ShadowIrradianceName();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", TunnelIrradianceName__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
const tWPNameField& cRenderStateMan::TunnelIrradianceName(eRenderStateQueryId id)
{
    if (m_hasCustomIrradiance) {
        return m_customIrradiance;
    }
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[7]->m_data;
    return data->TunnelIrradianceName();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", ObjectIrradianceName__15cRenderStateMan19eRenderStateQueryId);
#ifdef SKIP_ASM
const tWPNameField& cRenderStateMan::ObjectIrradianceName(eRenderStateQueryId id)
{
    if (m_hasCustomIrradiance) {
        return m_customIrradiance;
    }
    tRenderState& state = m_state[id];
    tWPInGameData* data = state.m_query[7]->m_data;
    return data->ObjectIrradianceName();
}
#endif

INCLUDE_ASM("visualfx/renderstateman", writeToReplayFrame__15cRenderStateManP15cReplayFramePtr);
#ifdef SKIP_ASM
// Each player state's in-game query is saved twice, as in the PSP build.
void cRenderStateMan::writeToReplayFrame(cReplayFramePtr* frame)
{
    for (int i = 0; i <= eRSPlayer5; i++) {
        tRenderState& state = m_state[i];
        state.m_query[8]->writeToReplayFrame(frame);
        state.m_query[8]->writeToReplayFrame(frame);
    }
}
#endif

INCLUDE_ASM("visualfx/renderstateman", readFromReplayFrame__15cRenderStateManP15cReplayFramePtr);
#ifdef SKIP_ASM
// Each player state's in-game query is saved twice, as in the PSP build.
void cRenderStateMan::readFromReplayFrame(cReplayFramePtr* frame)
{
    for (int i = 0; i <= eRSPlayer5; i++) {
        tRenderState& state = m_state[i];
        state.m_query[8]->readFromReplayFrame(frame);
        state.m_query[8]->readFromReplayFrame(frame);
    }
}
#endif

INCLUDE_ASM("visualfx/renderstateman", setInNIS__15cRenderStateManb);
#ifdef SKIP_ASM
// The plants only sway during an in-game sequence.
void cRenderStateMan::setInNIS(bool inNIS)
{
    m_inNIS = inNIS;
    cPlants::Enable() = inNIS != 0;
}
#endif

INCLUDE_ASM("visualfx/renderstateman", setCustomIrradiance__15cRenderStateManPCc);
#ifdef SKIP_ASM
void cRenderStateMan::setCustomIrradiance(const char* name)
{
    if (name == 0) {
        m_hasCustomIrradiance = false;
    } else {
        strcpy(m_customIrradiance.m_nameId.m_name, name);
        m_hasCustomIrradiance = true;
    }
}
#endif

#ifdef SKIP_ASM
// .data/.sdata/.rodata at this point of the file in retail (the linked build takes it from the asm piece).
bool cRenderStateMan::m_doColourReset = true;
bool cRenderStateMan::m_inNIS = false;
bool cRenderStateMan::m_indoor = false;
bool cRenderStateMan::m_hasCustomIrradiance = false;
float cRenderStateMan::m_farPlane = 30000.0f;
unsigned int cRenderStateMan::m_sectionId = 0xFFFFFFFF;
#endif
