# src/inline audit (2026-12-16)

Checked all 292 units in `src/inline` against `src/inline/README.md`: the name (`<header>_<address of the run's first
function>`), the `#pragma implementation` setup, whether the functions are inline copies, and whether two
neighbouring units emit the same header. Fixed in the same change: 20 renames (16 stale addresses, 4 named after a
class or the wrong header) and one merge (`banksys_2BA448` into `banksys_2B9FB8`).

## Still open: units that hold real (non-inline) code

These define member functions whose header declaration isn't `inline`, so GCC emits them as ordinary global
functions. The README says such a unit belongs to a real source file. Units marked *documented* are the README's
"bodies still in their unit" exceptions (callers only match while the body is out of sight).

| Unit | Non-inline definitions |
|---|---|
| `inline/ai_144068` | cAIStateHandler::OnLoseState |
| `inline/aifwddiff_340970` *documented* | tAIFwdDiff::tAIFwdDiff |
| `inline/animcombo_361D88` | cAnimComboNode::getAnimDir |
| `inline/avalanche_3968E8` | cPathArrow::render, cPathArrow::update |
| `inline/banksys_2B9FB8` | cBankSys::SFX_Begin |
| `inline/banksys_2B9FB8` | cBankSys::SFX_Play2D, cBankSys::SFX_Play2DVol |
| `inline/dangerman_1441A0` | cDangerMan::CalcAppliedDangerLevel, cDangerMan::DeleteTrackedDangerElemRecord |
| `inline/festatenetbase_1DE7B0` | cFEStateNet::cFEStateNet |
| `inline/flagnode_394B68` | cGridMesh::SetScale |
| `inline/focusbox_144368` | FocusCallback::operator |
| `inline/game_244240` | cGame::preUpdateOnline, cGame::updateAI, cGame::updateScreenFade, cGame::updateStreamLoading, cGame::updateUI, cGame::updateVibration, cOVStateManager::allowPauseMenu |
| `inline/graphicsman_393FA8` | cGraphicsMan::GetDTV, cGraphicsMan::GetNumViews, cGraphicsMan::GetScreenXOffset, cGraphicsMan::GetScreenYOffset, cGraphicsMan::GetTexel, cGraphicsMan::GetViewIndex, cGraphicsMan::IsRenderIdle, cGraphicsMan::IsRenderReady, cGraphicsMan::SetAIUpdatesPerRender, cGraphicsMan::SetDTV, cGraphicsMan::SetNu |
| `inline/handplantmotion_141320` | cHandplantMotion::cHandplantMotion |
| `inline/lobbyman_268890` | BuddyMan::~BuddyMan, cChallenger::~cChallenger, tLobbyWordA::getUnknown00, tLobbyWordB::getUnknown00, tNetAccount::tNetAccount |
| `inline/movieplayer_42E278` | AV_MS_TIMER::Update, DECODER::GetCodecIData, DECODER::HasCodec, RCMP_SYSTEM::~RCMP_SYSTEM |
| `inline/nash_328360` | CellKey::iscrossingbox |
| `inline/ovstateautosave_222218` | cOVStateTrophy::cOVStateTrophy, cOVState_AUTOSAVE::cOVState_AUTOSAVE, cOVState_AUTOSAVE::hideActionButtons, cOVState_AUTOSAVE::onWidgetEvent, cOVState_AUTOSAVE::~cOVState_AUTOSAVE |
| `inline/ovstatehud_21CBA0` | cFont::textf, cOVStateHUD1P::cOVStateHUD1P, cOVStateHUD1P::calcElemPosX, cOVStateHUD1P::calcElemPosY, cOVStateHUD1P::renderBar, cOVStateHUD1P::renderBigRadio, cOVStateHUD1P::renderFinishMessage, cOVStateHUD1P::renderGlowStrip, cOVStateHUD1P::renderMissionIndicator, cOVStateHUD1P::renderNISSkipMessag |
| `inline/padcache_327800` | cPadDevice::numActuators, cPadDevice::setActuator |
| `inline/physicsmodifier_360C08` | cPhysicsModifier::getPhysicsType, cPhysicsModifier::isActive, cPhysicsModifier::signal, cPhysicsModifier::update |
| `inline/ps2defermanager_394D50` | cPS2DeferManager::Find, cPS2DeferManager::cPS2DeferManager |
| `inline/ps2graphicsman_3950C0` | cPS2GraphicsMan::AddDMAToWorldNoVif, cPS2GraphicsMan::AppendView, cPS2GraphicsMan::CalcSortZ, cPS2GraphicsMan::ClearProjTextures, cPS2GraphicsMan::DisableFilter, cPS2GraphicsMan::EnableFilter, cPS2GraphicsMan::GS_ID, cPS2GraphicsMan::GS_Revision, cPS2GraphicsMan::GetCurrentFBFormat, cPS2GraphicsMan: |
| `inline/ps2graphicsman_396B40` | cPS2GraphicsMan::InitCharMatrices, cPS2GraphicsMan::SetBlendMatrices |
| `inline/ps2gridmesh_396108` | cPS2TexMan::ClearActiveTextures |
| `inline/ps2lightman_394C68` | cPS2LightMan::GetDynamicLight, cPS2LightMan::GetLightObj, cPS2LightMan::Init, cPS2LightMan::Purge, cPS2LightMan::ResetDynamicLights |
| `inline/railmodifier_360D40` | cRailLink::writeToReplayFrame |
| `inline/setupman_269008` *documented* | cSetupMan::cancelAcknowledged, cSetupMan::clientReady, cSetupMan::clientRowSelected, cSetupMan::clientSettingChanged, cSetupMan::clientUnready, cSetupMan::confirmAcknowledged, cSetupMan::hostCancelled, cSetupMan::hostConfirmed, cSetupMan::hostReady, cSetupMan::hostRowSelected, cSetupMan::hostSelecte |
| `inline/splashfx_2F7F90` | cTransitionMan::GetViewIndex |
| `inline/uiicon_3A4DF0` | tAttrIcon::tAttrIcon |
| `inline/uilistbox_3A65A0` | tAttrText::tAttrText, tAttrTextScroll::tAttrTextScroll |
| `inline/uiscreen_3A5F60` | cUIScrollBar::cUIScrollBar, cUIScrollBar::getType, cUIScrollBar::getValue, cUIScrollBar::setDownArrow, cUIScrollBar::setHideOnEmpty, cUIScrollBar::setHideState, cUIScrollBar::setUpArrow |
| `inline/uitext_3A5D60` | cUIText::cUIText |
| `inline/uitextscroll_3A6250` | cUITextScroll::cUITextScroll |
| `inline/wipeoutcontrol_142228` | cWipeoutControl::cWipeoutControl |
| `inline/worldinttypes_340A08` | cWorldIntersectType::IntersectSubPatch |
| `inline/wscriptcache_3ADC50` *documented* | cWScriptCacheEntry::getGlobalScripts, cWScriptCacheEntry::getMissionScripts, cWScriptCacheEntry::getNumGlobalScripts, cWScriptCacheEntry::getNumMissionScripts, cWScriptCacheEntry::getNumProcessScripts, cWScriptCacheEntry::getProcessScripts, cWScriptCacheEntry::getWScriptScript |
| `inline/wscripttask_30D420` | cWScriptTask::~cWScriptTask |

## Units without `#pragma implementation`

They define their bodies in the unit (or instantiate templates) instead of emitting header inlines.

- `inline/aifwddiff_340970`: none (address-taking or out-of-sight bodies?)
- `inline/bxvector_1DB778`: none (address-taking or out-of-sight bodies?)
- `inline/bxvector_267128`: none (address-taking or out-of-sight bodies?)
- `inline/computer_143FF0`: riderhandler.h never included directly
- `inline/dangerman_1441A0`: none (address-taking or out-of-sight bodies?)
- `inline/flagnode_394B68`: none (address-taking or out-of-sight bodies?)
- `inline/focusbox_144368`: none (address-taking or out-of-sight bodies?)
- `inline/memblockman_3200E8`: none (address-taking or out-of-sight bodies?)
- `inline/nash_328360`: none (address-taking or out-of-sight bodies?)
- `inline/ovstatehud_21CBA0`: ovstateeventresults.h never included directly
- `inline/padcache_327800`: none (address-taking or out-of-sight bodies?)
- `inline/ps2graphicsman_396B40`: none (address-taking or out-of-sight bodies?)
- `inline/ps2sonycodec_42E020`: movieplayer.h never included directly
- `inline/wscriptcache_3ADC50`: none (address-taking or out-of-sight bodies?)
