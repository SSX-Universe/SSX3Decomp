# Naming and split pass, 2026-12-07

Names from the vtable tools and the PSP feature tools, each checked against the PSP's per-function source file
table, the July 17 linkonce sections and the function's code.

## Named

| Address | Name | Evidence |
|---|---|---|
| 0x2917B8 | cSSXAudio::GetBoardBank(int) | PSP sound/ssxsfx.cpp; called by BeginChatter, BeginGlide and BeginCarve as on the PSP |
| 0x1874E8, 0x1876A8 | cFEStateMemCard::updateDone, displayStatus | cFEMemCard's vtable slots 33 and 26 |
| 0x341818, 0x341770 | cBoostNode::applyBoost, applyDrag | vtable 0x4914E0 slots 47 and 48, in the PSP declaration order (boostStart and boostEnd, slots 49 and 50, are linkonce in July 17) |
| 0x341A30, 0x341A50 | cBoostNode::signal, writeToReplayFrame | vtable slots 36 and 12; PSP object/boostnode.cpp |
| 0x347B80, 0x347D38 | cFlexBridgeNode::render, writeToReplayFrame | vtable slots; PSP object/flexbridgenode.cpp |
| 0x361558 to 0x361570 | cFlexBridgeNode::getNodeState, hasIntersect, hasBoundBox, getBoundBox | vtable slots; linkonce in July 17 (inline copies, left in `_Unknown`) |
| 0x3615A0 | cFlexRailNode::isFlexRail | vtable slot; PSP object/flexrailnode.h (inline copy) |
| 0x340A10 | cWorldLine::GetIdealParam | vtable slot; linkonce in July 17 (inline copy) |
| 0x398998 | cUIIcon::setUIData | vtable slot; PSP ui/uiicon.cpp |
| 0x3A4EA8, 0x3A5500 | cUIIcon::getType, cUIPair::getType | vtable slots; linkonce in July 17 (inline copies) |
| 0x3B64D8 | SNDBANKI_valid | NASCAR 2005 symbol, FIFA 2005 sbvalid.o directly after sbremove.o as here, PSP library/cmn/sbvalid.c |
| 0x3B65D0 | SNDbankinuse | PSP library/cmn/sbnkuse.c; checks the bank, then looks for a channel of it that isn't over |

Six vtables were named from the constructors that store them: cUnknownMessageMenu (0x4867B0), cCircle_TObj
(0x488080), cWipe_TObj (0x4880A0), cFogParticleMan (0x488308), cFenceNode (0x48FA00), cGridMesh (0x493938).

## Placed

- object/boostnode now runs to 0x341AA0 (applyDrag, applyBoost, signal, writeToReplayFrame).
- object/flexbridgenode now runs to 0x347D90 (render, writeToReplayFrame).
- be/beintplayer now runs to 0x147F10 (the two cBENewPlayerInterface members after setDifficultyLevel).
- ui/uiicon now starts at 0x398998 (setUIData).
- New library units: snd/cmn/sbvalid, snd/cmn/sbhdrsze, snd/cmn/sbnkuse (one function each, all matching).

## Rejected proposals

- The sibling tool's `updateNodes__10cBoostNode` for 0x341818: slot 47 is cBoostNode's own new virtual
  (applyBoost); another hierarchy's slot 47 gave the wrong name. Check a class's own new slots against the PSP
  declaration order before taking a sibling's name.
- `allowPauseMenu__15cFEPopupConfirm` for 0x1D9D18: the function stores its argument at 0x168 and redraws the
  popup, so it is a setter (perhaps setDefaultButton); left unnamed.
- psp_callee_names' step/resolve for cWipeoutMotion's 0x136F30 and 0x137138: step already exists and calls them.
- 0x147F10 (after be/beintplayer) reads a profile's short by character ID; no class evidence, left unplaced.
