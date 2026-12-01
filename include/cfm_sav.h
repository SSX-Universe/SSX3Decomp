#ifndef CFM_SAV_H
#define CFM_SAV_H

#include "common.h"
#include "argb.h"
#include "worldpainter/worldpainterquery.h"

// The tunable colours and world painter region types that every unit including this header gets its own
// copy of (file statics, set up by the unit's static initialiser). Names and order from the PSP debug build
// (cfm_sav::*, kWPR_*); the original header's name isn't known. Retail has three colours more than the
// PSP between PtChallenge and SlopeStyle (Unknown0-2; no PSP names).
//
// Only the -DSKIP_ASM objects define them: the normal build takes each unit's initialiser from its asm.
#ifdef SKIP_ASM
namespace cfm_sav {
    static tARGB Render_Halo_SUN_kSunColour = tARGB(1.0f, 1.0f, 1.0f, 0.5f);
    static tARGB Render_Halo_SUN_LENS0_kLens0Colour = tARGB(0.499868f, 1.0f, 1.0f, 0.0f);
    static tARGB Render_Halo_SUN_LENS1_kLens1Colour = tARGB(0.129517f, 1.0f, 1.0f, 0.0f);
    static tARGB Render_Halo_SUN_LENS2_kLens2Colour = tARGB(0.224269f, 0.940231f, 0.542506f, 0.000403f);
    static tARGB Render_Halo_SUN_LENS3_kLens3Colour = tARGB(0.465208f, 0.321705f, 0.994344f, 0.0f);
    static tARGB Render_Halo_SUN_LENS4_kLens4Colour = tARGB(0.177926f, 1.0f, 1.0f, 0.0f);
    static tARGB Render_Halo_SUN_LENS5_kLens5Colour = tARGB(0.441174f, 0.413886f, 0.321126f, 0.439824f);
    static tARGB Render_Halo_SUN_LENS6_kLens6Colour = tARGB(0.500997f, 0.248496f, 1.0f, 1.0f);
    static tARGB Render_Halo_SUN_LENS7_kLens7Colour = tARGB(0.276873f, 0.639562f, 0.134239f, 0.0f);
    static tARGB Render_Halo_SUN_LENS8_kLens8Colour = tARGB(0.893644f, 0.526347f, 0.505145f, 0.86873f);
    static tARGB Render_Irradiance_kAmbientModulate = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
    static tARGB Render_Sky_kSkyColor = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    static tARGB Render_VisualFX_RenderState_ColourScale = tARGB(1.0f, 0.55f, 0.535f, 0.55f);
    static tARGB Render_VisualFX_RenderState_kDefaultGroundColour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
    static tARGB Render_VisualFX_RenderState_kDefaultLightMapColour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
    static tARGB FE_HUD_BigRadio_kBigRadioTextGeneralColour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    static tARGB FE_HUD_BigRadio_kBigRadioTextHeaderColour = tARGB(1.0f, 0.0f, 0.0f, 0.0f);
    static tARGB FE_HUD_BigRadio_kBigRadioTextSongColour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
    static tARGB FE_HUD_Bonus_kBonusIncreaseAnimColour = tARGB(1.0f, 0.5f, 1.0f, 0.5f);
    static tARGB FE_HUD_Bonus_kComboIncreaseAnimColour = tARGB(1.0f, 0.5f, 1.0f, 0.5f);
    static tARGB FE_HUD_Bonus_kEarnBonusConfirmAnimColour = tARGB(1.0f, 0.5f, 1.0f, 0.5f);
    static tARGB FE_HUD_Boost_kBoostBarHighColour = tARGB(1.0f, 0.782812f, 0.061719f, 0.039844f);
    static tARGB FE_HUD_Boost_kBoostBarLowColour = tARGB(1.0f, 1.0f, 0.798826f, 0.0f);
    static tARGB FE_HUD_Boost_kBoostBarMidColour = tARGB(0.988671f, 0.92305f, 0.343117f, 0.0f);
    static tARGB FE_HUD_Boost_kUberPowerGlowColour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
    static tARGB FE_HUD_Boost_kUberGlowColourLevel1 = tARGB(1.0f, 1.0f, 0.797643f, 0.0f);
    static tARGB FE_HUD_Boost_kUberGlowColourLevel2 = tARGB(1.0f, 0.922267f, 0.341797f, 0.0f);
    static tARGB FE_HUD_Boost_kUberGlowColourLevel3 = tARGB(1.0f, 0.784764f, 0.060547f, 0.040625f);
    static tARGB FE_HUD_Boost_kUberGlowColourLevel4 = tARGB(1.0f, 0.8f, 0.45f, 1.0f);
    static tARGB FE_HUD_Collectibles_kGetCollectibleCountChangeColour = tARGB(1.0f, 0.328126f, 1.0f, 0.353906f);
    static tARGB FE_HUD_Finish_kFinishResultsMsgColour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
    static tARGB FE_HUD_GeneralStatus_kRiderStatusValueMsgColour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
    static tARGB FE_HUD_Mail_kMailColourHilite = tARGB(1.0f, 0.861329f, 0.381248f, 0.0f);
    static tARGB FE_HUD_Mail_kMailColourNormal = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
    static tARGB FE_HUD_Mission_kMissionStatusCompleteColour = tARGB(1.0f, 0.324438f, 1.0f, 0.0f);
    static tARGB FE_HUD_Mission_kMissionIDColour = tARGB(1.0f, 1.0f, 1.0f, 1.0f);
    static tARGB FE_HUD_Mission_kMissionStatusIncompleteColour = tARGB(1.0f, 1.0f, 0.0f, 0.0f);
    static tARGB FE_HUD_Net_kMessageBkgdColour = tARGB(0.700706f, 0.0f, 0.0f, 0.0f);
    static tARGB FE_HUD_OppPointDiff_kOppPointDiffAheadColour = tARGB(1.0f, 0.782853f, 0.061406f, 0.041463f);
    static tARGB FE_HUD_OppPointDiff_kOppPointDiffBehindColour = tARGB(1.0f, 0.324876f, 1.0f, 0.352801f);
    static tARGB FE_HUD_OppPointDiff_kOppPointDiffJustBehindColour = tARGB(1.0f, 1.0f, 0.797736f, 0.0f);
    static tARGB FE_HUD_PtChallenge_kPtChallengeSuccessColour = tARGB(1.0f, 0.493749f, 1.0f, 0.491797f);
    // Retail-only tunables: the PSP build has no colours here, so these three have no names.
    static tARGB Unknown0 = tARGB(1.0f, 1.0f, 1.0f, 1.0f); // retail only
    static tARGB Unknown1 = tARGB(1.0f, 0.8f, 1.0f, 0.8f); // retail only
    static tARGB Unknown2 = tARGB(1.0f, 1.0f, 0.0f, 0.0f); // retail only
    static tARGB FE_HUD_SlopeStyle_kSSPlayerRankBoxColour = tARGB(1.0f, 1.0f, 0.0f, 0.0f);
    static tARGB FE_HUD_Time_kTimeExpiryWarningColour = tARGB(1.0f, 1.0f, 0.0f, 0.0f);
    static tARGB FE_HUD_Trick_kLandTrickPointColourPeak = tARGB(1.0f, 0.327342f, 1.0f, 0.353905f);
    static tARGB FE_HUD_Trick_kLandRepeatTrickPointColourPeak = tARGB(1.0f, 1.0f, 0.061f, 0.039f);
    static tARGB FE_HUD_Trick_kTrickColourLevel1 = tARGB(1.0f, 1.0f, 0.799998f, 0.0f);
    static tARGB FE_HUD_Trick_kTrickColourLevel2 = tARGB(1.0f, 0.958984f, 0.614379f, 0.0f);
    static tARGB FE_HUD_Trick_kTrickColourLevel3 = tARGB(1.0f, 0.928515f, 0.339984f, 0.0f);
    static tARGB FE_HUD_Trick_kTrickColourLevel4 = tARGB(1.0f, 0.873825f, 0.249317f, 0.017578f);
    static tARGB FE_HUD_Trick_kTrickColourLevel5 = tARGB(1.0f, 0.784374f, 0.061328f, 0.039453f);
    static tARGB FE_HUD_Trick_kTrickMultAnimColour = tARGB(1.0f, 0.0f, 1.0f, 0.0f);
    static tARGB FE_HUD_WipeoutMeter_kWipeoutRecoverFillColour = tARGB(1.0f, 1.0f, 0.0f, 0.0f);
} // namespace cfm_sav

static tWPNameField kNullNameField;

static tWorldPainterRegionType kWPR_MusicTrigger(0, 0);
static tWorldPainterRegionType kWPR_Mix(1, 1);
static tWorldPainterRegionType kWPR_Ambience(2, 2);
static tWorldPainterRegionType kWPR_Speech(3, 3);
static tWorldPainterRegionType kWPR_Camera(4, 4);
static tWorldPainterRegionType kWPR_Fog(5, 5);
static tWorldPainterRegionType kWPR_LightGlow(6, 6);
static tWorldPainterRegionType kWPR_ScreenTint(7, 7);
static tWorldPainterRegionType kWPR_SkyBox(8, 8);
static tWorldPainterRegionType kWPR_Sun(9, 9);
static tWorldPainterRegionType kWPR_Surface(10, 10);
static tWorldPainterRegionType kWPR_Lighting(11, 11);
static tWorldPainterRegionType kWPR_Weather(12, 12);
static tWorldPainterRegionType kWPR_Danger(13, 13);
#endif

#endif /* CFM_SAV_H */
