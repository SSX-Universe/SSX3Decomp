# Function matching report

Auto-generated from [objdiff](tools/objdiff) by diffing every unit's `obj/target` against `obj/current`. Regenerate with a dual build (`./configure.py -c -o && ninja`) followed by `python3 scripts/matching_report.py`; see [CONTRIBUTING.md](CONTRIBUTING.md).

Snapshot as of 2026-11-30.

**Status definitions:**
- **Matching**: the C++ compiles to the same instructions as retail, by the rules of `scripts/check_func.py` (it also counts a function whose only differences are the retail alignment nop after it, or the name of a data symbol that hasn't been split out yet).
- **Partial**: has C++ under `#ifdef SKIP_ASM`, but it doesn't match yet. The percentage is objdiff's match score.
- **Not started**: still only an `INCLUDE_ASM` stub.

| | Count | % of total |
|---|---|---|
| Matching | 6,307 | 41.75% |
| Partial | 93 | 0.62% |
| Not started | 8,707 | 57.64% |
| **Total** | **15,107** | |

Code matched: 737,752 of 3,330,556 bytes (22.15%).

## Per-file summary

Only files with at least one Matching or Partial function are listed here; files that are 100% Not Started are omitted from this table (see the full per-file breakdown further down for every file, including those).

| File | Matching | Partial | Not started | Total |
|---|---|---|---|---|
| `scripter/ssxscriptengine` | 164 | 3 | 5 | 172 |
| `util/menu` | 156 | 0 | 17 | 173 |
| `worldpainter/worldpainterquery` | 154 | 0 | 21 | 175 |
| `inseq/inseq` | 124 | 1 | 7 | 132 |
| `main/memcard` | 112 | 2 | 6 | 120 |
| `fe/festaterewards` | 98 | 0 | 22 | 120 |
| `camera/script/scriptcontroller` | 89 | 4 | 9 | 102 |
| `main/gamerender` | 92 | 0 | 4 | 96 |
| `be/beintreward` | 88 | 1 | 12 | 101 |
| `wscript/wscriptman` | 88 | 1 | 20 | 109 |
| `fe/festatenetcreate` | 77 | 2 | 56 | 135 |
| `fe/fepopup` | 74 | 2 | 6 | 82 |
| `util/bxps2memcard` | 75 | 0 | 18 | 93 |
| `sound/ssxSpeech` | 70 | 2 | 30 | 102 |
| `fe/festatenetconfig` | 67 | 0 | 77 | 144 |
| `ai/ridermetrix` | 65 | 0 | 0 | 65 |
| `fe/fememcard` | 64 | 0 | 2 | 66 |
| `visualfx/renderstateman` | 64 | 0 | 11 | 75 |
| `ai/rider` | 58 | 3 | 53 | 114 |
| `sound/musicsys` | 55 | 0 | 30 | 85 |
| `ai/computer` | 53 | 0 | 22 | 75 |
| `object/movenode` | 53 | 0 | 8 | 61 |
| `fe/festatenetaccount` | 49 | 2 | 97 | 148 |
| `sound/streamsys` | 51 | 0 | 6 | 57 |
| `render/graphicsman` | 49 | 0 | 0 | 49 |
| `replay/replay` | 47 | 2 | 6 | 55 |
| `be/beintplayer` | 48 | 0 | 8 | 56 |
| `bx/bxstring` | 48 | 0 | 0 | 48 |
| `main/visualeffectsmenu` | 48 | 0 | 32 | 80 |
| `wscript/wscriptprocess` | 46 | 0 | 0 | 46 |
| `input/inputparse` | 45 | 0 | 0 | 45 |
| `render/ps2graphicsman` | 41 | 4 | 103 | 148 |
| `sound/sndplayopts` | 45 | 0 | 0 | 45 |
| `be/beintmission` | 43 | 0 | 9 | 52 |
| `fe/fefullkeyboard` | 43 | 0 | 5 | 48 |
| `fe/ovstatemap` | 43 | 0 | 16 | 59 |
| `ai/ai` | 40 | 0 | 20 | 60 |
| `be/beintstat` | 40 | 0 | 7 | 47 |
| `main/loadscreens` | 39 | 0 | 6 | 45 |
| `online/sharedloginman` | 39 | 0 | 6 | 45 |
| `camera/trigger/cameratriggervolumes` | 35 | 2 | 15 | 52 |
| `world/worldcache` | 34 | 2 | 4 | 40 |
| `be/beintnewrace` | 35 | 0 | 3 | 38 |
| `sound/bankmonitor` | 35 | 0 | 5 | 40 |
| `ai/rideranim` | 33 | 1 | 3 | 37 |
| `render/particle` | 32 | 1 | 13 | 46 |
| `sound/icepick/worldtriggermanager` | 33 | 0 | 7 | 40 |
| `animation/animsequencer` | 32 | 0 | 6 | 38 |
| `fe/debugfe` | 30 | 2 | 21 | 53 |
| `network/gamecomm` | 31 | 0 | 6 | 37 |
| `object/instancenode` | 30 | 1 | 6 | 37 |
| `scripter/bxscriptengine` | 31 | 0 | 9 | 40 |
| `fe/festatecharsetup` | 30 | 0 | 13 | 43 |
| `main/sectionman` | 27 | 3 | 1 | 31 |
| `path/pathsys` | 29 | 0 | 13 | 42 |
| `fe/ovstatepause` | 28 | 0 | 6 | 34 |
| `object/objnode` | 28 | 0 | 1 | 29 |
| `render/bxps2tex` | 27 | 1 | 20 | 48 |
| `replay/frame` | 28 | 0 | 6 | 34 |
| `sound/ssxAudio` | 28 | 0 | 55 | 83 |
| `ui/uiscreen` | 28 | 0 | 10 | 38 |
| `fe/festateoptions` | 27 | 0 | 33 | 60 |
| `bx/dlmall` | 26 | 0 | 5 | 31 |
| `fe/festatebigradio` | 23 | 3 | 8 | 34 |
| `main/game` | 26 | 0 | 11 | 37 |
| `object/splinemodifier` | 22 | 4 | 3 | 29 |
| `object/modifierblock` | 25 | 0 | 3 | 28 |
| `object/particlenode` | 24 | 0 | 1 | 25 |
| `sound/bankmanager` | 24 | 0 | 7 | 31 |
| `animation/rideranimbase` | 23 | 0 | 10 | 33 |
| `fe/feboltfilemanager` | 23 | 0 | 15 | 38 |
| `fe/festatecharequip` | 23 | 0 | 24 | 47 |
| `visualfx/avalanche` | 23 | 0 | 17 | 40 |
| `replay/replaysaveload` | 22 | 0 | 7 | 29 |
| `sound/speechsys` | 21 | 1 | 20 | 42 |
| `camera/trigger/cameratriggerman` | 21 | 0 | 9 | 30 |
| `object/flexrailnode` | 19 | 2 | 5 | 26 |
| `world/worldview` | 21 | 0 | 7 | 28 |
| `sound/ssxmusic` | 19 | 1 | 20 | 40 |
| `world/chunkresolve` | 19 | 1 | 5 | 25 |
| `be/bedbbolt` | 19 | 0 | 14 | 33 |
| `fe/festateruleselect` | 17 | 2 | 15 | 34 |
| `object/crowdman3d` | 16 | 3 | 2 | 21 |
| `scripter/scriptdbobject` | 18 | 1 | 0 | 19 |
| `sound/crowdsys` | 19 | 0 | 15 | 34 |
| `util/objectinterface` | 19 | 0 | 4 | 23 |
| `movie/ps2/ps2videodriver` | 18 | 0 | 7 | 25 |
| `object/flagnode` | 18 | 0 | 9 | 27 |
| `visualfx/attachedemitterfx` | 18 | 0 | 1 | 19 |
| `be/beintscore` | 17 | 0 | 6 | 23 |
| `luno/lunotable` | 17 | 0 | 10 | 27 |
| `render/font` | 16 | 1 | 4 | 21 |
| `ui/uistate` | 17 | 0 | 3 | 20 |
| `ui/uistatestack` | 15 | 2 | 5 | 22 |
| `camera/race/racealgorithms` | 14 | 2 | 32 | 48 |
| `camera/race/racecontroller` | 16 | 0 | 3 | 19 |
| `fe/festateprofile` | 16 | 0 | 2 | 18 |
| `fe/ovstates` | 15 | 1 | 21 | 37 |
| `network/commsystem` | 16 | 0 | 5 | 21 |
| `scripter/scriptobjcammgr` | 16 | 0 | 1 | 17 |
| `world/world` | 16 | 0 | 3 | 19 |
| `camera/camera` | 15 | 0 | 8 | 23 |
| `camera/trigger/cameratriggerlist` | 15 | 0 | 2 | 17 |
| `object/effectmodifier` | 15 | 0 | 9 | 24 |
| `visualfx/transitionman` | 15 | 0 | 3 | 18 |
| `ai/control/boardpresscontrol` | 14 | 0 | 5 | 19 |
| `ai/control/spincontrol` | 12 | 2 | 5 | 19 |
| `camera/cameracontroller` | 14 | 0 | 2 | 16 |
| `dirtysock/tags` | 14 | 0 | 26 | 40 |
| `movie/movieplayer` | 14 | 0 | 5 | 19 |
| `replay/playbackman` | 14 | 0 | 6 | 20 |
| `sound/monitor` | 14 | 0 | 1 | 15 |
| `ui/uidef` | 14 | 0 | 2 | 16 |
| `ui/uiengine` | 14 | 0 | 3 | 17 |
| `ui/uitext` | 14 | 0 | 1 | 15 |
| `ui/uithing` | 14 | 0 | 4 | 18 |
| `be/beintoption` | 13 | 0 | 3 | 16 |
| `fe/feasyncfile` | 13 | 0 | 1 | 14 |
| `main/gamemode` | 13 | 0 | 3 | 16 |
| `object/parentmodifier` | 11 | 2 | 0 | 13 |
| `util/huffwrite` | 13 | 0 | 0 | 13 |
| `visualfx/splashfx` | 11 | 2 | 6 | 19 |
| `ai/control/wipeoutcontrol` | 12 | 0 | 6 | 18 |
| `object/rollermodifier` | 12 | 0 | 0 | 12 |
| `ui/uilistbox` | 12 | 0 | 5 | 17 |
| `be/beintbagt` | 11 | 0 | 11 | 22 |
| `be/beintecon` | 11 | 0 | 5 | 16 |
| `fe/ovstatehud` | 11 | 0 | 15 | 26 |
| `fe/ovstateprofile` | 11 | 0 | 2 | 13 |
| `main/gamestate` | 11 | 0 | 10 | 21 |
| `main/ssxapp` | 11 | 0 | 6 | 17 |
| `object/animnode` | 10 | 1 | 3 | 14 |
| `replay/frameptr` | 11 | 0 | 4 | 15 |
| `ui/uimenu` | 11 | 0 | 3 | 14 |
| `ai/riderhandler` | 10 | 0 | 8 | 18 |
| `animation/animmodel` | 10 | 0 | 15 | 25 |
| `be/be` | 10 | 0 | 2 | 12 |
| `be/belibrary` | 10 | 0 | 4 | 14 |
| `bx/bxutil` | 10 | 0 | 0 | 10 |
| `fe/felocale` | 10 | 0 | 1 | 11 |
| `object/animobject` | 10 | 0 | 0 | 10 |
| `replay/replaycache` | 10 | 0 | 1 | 11 |
| `ui/uianimation` | 10 | 0 | 2 | 12 |
| `ui/uitextscroll` | 10 | 0 | 4 | 14 |
| `world/streamman` | 10 | 0 | 1 | 11 |
| `worldpainter/worldpainterman` | 10 | 0 | 8 | 18 |
| `be/bedbreward` | 9 | 0 | 4 | 13 |
| `bx/appman` | 9 | 0 | 9 | 18 |
| `bx/math3d` | 7 | 2 | 6 | 15 |
| `object/animcombo` | 8 | 1 | 1 | 10 |
| `scripter/scriptobjcam` | 9 | 0 | 1 | 10 |
| `scripter/videngine` | 9 | 0 | 0 | 9 |
| `ui/uivector` | 9 | 0 | 1 | 10 |
| `ai/control/gatecontrol` | 8 | 0 | 2 | 10 |
| `animation/gameanimmap` | 8 | 0 | 14 | 22 |
| `be/beintbolt` | 8 | 0 | 8 | 16 |
| `be/beintsavefile` | 8 | 0 | 4 | 12 |
| `fe/festatetitle` | 8 | 0 | 0 | 8 |
| `input/padcache` | 8 | 0 | 0 | 8 |
| `object/railmannode` | 7 | 1 | 0 | 8 |
| `scripter/scanimmgr` | 8 | 0 | 0 | 8 |
| `scripter/scriptobj` | 8 | 0 | 0 | 8 |
| `scripter/scsndmgr` | 8 | 0 | 0 | 8 |
| `sound/audiointerface` | 8 | 0 | 1 | 9 |
| `visualfx/cutscenetransitionman` | 8 | 0 | 0 | 8 |
| `wscript/wscriptmission` | 8 | 0 | 0 | 8 |
| `ai/dangerman` | 7 | 0 | 1 | 8 |
| `ai/focusbox` | 7 | 0 | 0 | 7 |
| `ai/motion/wipeoutmotion` | 7 | 0 | 9 | 16 |
| `be/bedbprofile` | 7 | 0 | 8 | 15 |
| `be/beintcharacter` | 7 | 0 | 1 | 8 |
| `camera/script/scriptalgorithms` | 7 | 0 | 4 | 11 |
| `intersect/riderspheretree` | 7 | 0 | 2 | 9 |
| `object/debouncenode` | 7 | 0 | 0 | 7 |
| `object/meshanimnode` | 6 | 1 | 2 | 9 |
| `object/texflipmodifier` | 6 | 1 | 1 | 8 |
| `scripter/datamanager` | 7 | 0 | 3 | 10 |
| `scripter/scriptentity` | 7 | 0 | 0 | 7 |
| `ui/uigroup` | 7 | 0 | 0 | 7 |
| `visualfx/worldlightman` | 7 | 0 | 5 | 12 |
| `ai/airpredictor` | 6 | 0 | 6 | 12 |
| `ai/ridercontrol` | 6 | 0 | 5 | 11 |
| `animation/animdatabase` | 6 | 0 | 4 | 10 |
| `be/beintnetwork` | 6 | 0 | 4 | 10 |
| `bx/hashname` | 6 | 0 | 0 | 6 |
| `bx/memblockman` | 6 | 0 | 0 | 6 |
| `bx/memman` | 6 | 0 | 0 | 6 |
| `fe/festateriderbio` | 6 | 0 | 1 | 7 |
| `fe/ovstaterewardslist` | 6 | 0 | 2 | 8 |
| `input/inputmap` | 6 | 0 | 1 | 7 |
| `intersect/tree` | 5 | 1 | 17 | 23 |
| `main/gamemodehandler` | 6 | 0 | 12 | 18 |
| `object/keyframeanim` | 6 | 0 | 0 | 6 |
| `object/physicsmodifier` | 6 | 0 | 0 | 6 |
| `object/railmodifier` | 6 | 0 | 4 | 10 |
| `object/uvscrollmodifier` | 6 | 0 | 0 | 6 |
| `scripter/scriptobjtransition` | 6 | 0 | 0 | 6 |
| `util/huffread` | 5 | 1 | 0 | 6 |
| `ai/control/railslidecontrol` | 5 | 0 | 4 | 9 |
| `be/beintaggression` | 5 | 0 | 1 | 6 |
| `bx/bigfile` | 5 | 0 | 0 | 5 |
| `bx/cubicspline` | 5 | 0 | 4 | 9 |
| `camera/cameraalgolist` | 5 | 0 | 0 | 5 |
| `camera/cameraalgorithms` | 5 | 0 | 2 | 7 |
| `fe/ovstatelodge` | 5 | 0 | 0 | 5 |
| `fe/ovstatemission` | 5 | 0 | 1 | 6 |
| `main/aivisualeffectsmenu` | 5 | 0 | 7 | 12 |
| `network/dsockchannel` | 5 | 0 | 2 | 7 |
| `object/skybox` | 5 | 0 | 0 | 5 |
| `object/spline3d` | 5 | 0 | 4 | 9 |
| `online/lobbyman` | 4 | 1 | 207 | 212 |
| `render/screentint` | 5 | 0 | 0 | 5 |
| `sound/asyncsys` | 5 | 0 | 3 | 8 |
| `sound/soundsys` | 5 | 0 | 0 | 5 |
| `visualfx/aivisualeffectsman` | 5 | 0 | 0 | 5 |
| `visualfx/crowdrender2d` | 5 | 0 | 3 | 8 |
| `visualfx/snowfall` | 5 | 0 | 6 | 11 |
| `world/wscriptcache` | 5 | 0 | 3 | 8 |
| `ai/control/handplantcontrol` | 3 | 1 | 3 | 7 |
| `ai/motion/groundmotion` | 4 | 0 | 6 | 10 |
| `ai/motion/railslidemotion` | 2 | 2 | 3 | 7 |
| `bx/md5` | 4 | 0 | 0 | 4 |
| `intersect/worldsphtree` | 4 | 0 | 1 | 5 |
| `main/occlude` | 4 | 0 | 0 | 4 |
| `network/commchannel` | 4 | 0 | 0 | 4 |
| `render/ps2bezierman` | 4 | 0 | 15 | 19 |
| `ai/control/cruisecontrol` | 3 | 0 | 1 | 4 |
| `ai/control/prewindcontrol` | 3 | 0 | 2 | 5 |
| `ai/control/resetcontrol` | 3 | 0 | 2 | 5 |
| `ai/motion/handplantmotion` | 2 | 1 | 5 | 8 |
| `be/beprofilelib` | 3 | 0 | 0 | 3 |
| `object/animteeter` | 3 | 0 | 0 | 3 |
| `object/flexbridgenode` | 0 | 3 | 4 | 7 |
| `path/basepath` | 3 | 0 | 0 | 3 |
| `render/irradiance` | 3 | 0 | 1 | 4 |
| `render/ps2lightman` | 3 | 0 | 0 | 3 |
| `scripter/scriptentitycam` | 3 | 0 | 0 | 3 |
| `util/comm/commendian` | 3 | 0 | 0 | 3 |
| `util/consoleconfig` | 3 | 0 | 8 | 11 |
| `visualfx/cheatfx` | 3 | 0 | 10 | 13 |
| `visualfx/lensfx` | 3 | 0 | 2 | 5 |
| `worldpainter/quadtree` | 2 | 1 | 8 | 11 |
| `ai/aistate` | 2 | 0 | 0 | 2 |
| `ai/control/finishlinecontrol` | 2 | 0 | 2 | 4 |
| `ai/control/naturalaircontrol` | 2 | 0 | 3 | 5 |
| `ai/motion/airmotion` | 2 | 0 | 8 | 10 |
| `ai/motion/staticmotion` | 2 | 0 | 0 | 2 |
| `animation/mdfarchive` | 2 | 0 | 4 | 6 |
| `bx/blockman` | 1 | 1 | 1 | 3 |
| `bx/bx` | 2 | 0 | 0 | 2 |
| `camera/race/fromfrontchasealgo` | 2 | 0 | 0 | 2 |
| `camera/trigger/cameratriggeractions` | 2 | 0 | 0 | 2 |
| `fe/festatedebug` | 2 | 0 | 0 | 2 |
| `fe/ovstateautosave` | 2 | 0 | 5 | 7 |
| `input/ps2pad` | 2 | 0 | 5 | 7 |
| `intersect/bxtree` | 1 | 1 | 2 | 4 |
| `intersect/intersect` | 2 | 0 | 9 | 11 |
| `luno/lunovm` | 2 | 0 | 4 | 6 |
| `main/inputsync` | 2 | 0 | 1 | 3 |
| `object/animdelta` | 2 | 0 | 0 | 2 |
| `render/bezierman` | 2 | 0 | 1 | 3 |
| `scripter/scriptobjrider` | 2 | 0 | 1 | 3 |
| `sound/banksys` | 2 | 0 | 0 | 2 |
| `sound/icepick/worldsound` | 2 | 0 | 15 | 17 |
| `sound/ps2soundman` | 2 | 0 | 10 | 12 |
| `util/bxmemcard` | 2 | 0 | 1 | 3 |
| `util/localefile` | 2 | 0 | 2 | 4 |
| `util/ssxstatsman` | 2 | 0 | 0 | 2 |
| `visualfx/boardwakefx` | 2 | 0 | 6 | 8 |
| `visualfx/fxloader` | 2 | 0 | 0 | 2 |
| `visualfx/speedboostfx` | 2 | 0 | 1 | 3 |
| `_Unknown/AddToTail` | 1 | 0 | 0 | 1 |
| `_Unknown/BXFILE_size` | 1 | 0 | 0 | 1 |
| `_Unknown/BuddyMan_invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_35onconnect` | 1 | 0 | 0 | 1 |
| `_Unknown/BuddyMan_invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_36onBuddyAdd` | 1 | 0 | 0 | 1 |
| `_Unknown/BuddyMan_invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_37onBuddySend` | 1 | 0 | 0 | 1 |
| `_Unknown/BuddyMan_invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_39onBuddyDelete` | 1 | 0 | 0 | 1 |
| `_Unknown/BuddyMan_invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_40onrosterupdate` | 1 | 0 | 0 | 1 |
| `_Unknown/BuddyMan_invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_42onReceiveMessage` | 1 | 0 | 0 | 1 |
| `_Unknown/DisableTextWidget` | 1 | 0 | 0 | 1 |
| `_Unknown/GetNumEntries` | 1 | 0 | 0 | 1 |
| `_Unknown/IncBufferIndex` | 1 | 0 | 0 | 1 |
| `_Unknown/IsEmpty` | 1 | 0 | 0 | 1 |
| `_Unknown/IsFull` | 1 | 0 | 0 | 1 |
| `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_35onchatmsg` | 1 | 0 | 0 | 1 |
| `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_35onplaymsg` | 1 | 0 | 0 | 1 |
| `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_39onPlayerFound` | 1 | 0 | 0 | 1 |
| `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_39onRoomCreated` | 1 | 0 | 0 | 1 |
| `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_39onincomingmsg` | 1 | 0 | 0 | 1 |
| `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_40onPingReceived` | 1 | 0 | 0 | 1 |
| `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_40onlobbyconnect` | 1 | 0 | 0 | 1 |
| `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_40onroomselected` | 1 | 0 | 0 | 1 |
| `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_41onNewsRetrieved` | 1 | 0 | 0 | 1 |
| `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_41onaccountedited` | 1 | 0 | 0 | 1 |
| `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_41onconnectionmsg` | 1 | 0 | 0 | 1 |
| `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onaccountcreated` | 1 | 0 | 0 | 1 |
| `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onauthentication` | 1 | 0 | 0 | 1 |
| `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onpersonacreated` | 1 | 0 | 0 | 1 |
| `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onpersonadeleted` | 1 | 0 | 0 | 1 |
| `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onranklistupdate` | 1 | 0 | 0 | 1 |
| `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onroomlistupdate` | 1 | 0 | 0 | 1 |
| `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onuserlistupdate` | 1 | 0 | 0 | 1 |
| `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_43onpersonaselected` | 1 | 0 | 0 | 1 |
| `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_45onRanklistRetrieved` | 1 | 0 | 0 | 1 |
| `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_45onchallengeresponse` | 1 | 0 | 0 | 1 |
| `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_46onQuickMatchResponse` | 1 | 0 | 0 | 1 |
| `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_47onAbuseReportReceived` | 1 | 0 | 0 | 1 |
| `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_49onresultsreportresponse` | 1 | 0 | 0 | 1 |
| `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_50onlostaccountrequestsent` | 1 | 0 | 0 | 1 |
| `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_51onlostpasswordrequestsent` | 1 | 0 | 0 | 1 |
| `_Unknown/MEM_alloc` | 1 | 0 | 0 | 1 |
| `_Unknown/MEM_allocalign` | 1 | 0 | 0 | 1 |
| `_Unknown/MEM_allocaligna` | 1 | 0 | 0 | 1 |
| `_Unknown/MEM_print` | 1 | 0 | 0 | 1 |
| `_Unknown/MEM_printclass` | 1 | 0 | 0 | 1 |
| `_Unknown/RemoveFromHead` | 1 | 0 | 0 | 1 |
| `_Unknown/Reset` | 1 | 0 | 0 | 1 |
| `_Unknown/RpcAlloc` | 1 | 0 | 0 | 1 |
| `_Unknown/USTR_sprintf` | 1 | 0 | 0 | 1 |
| `_Unknown/addnode` | 1 | 0 | 0 | 1 |
| `_Unknown/alloc` | 1 | 0 | 0 | 1 |
| `_Unknown/alloc_003202F8` | 1 | 0 | 0 | 1 |
| `_Unknown/alloc_00320330` | 1 | 0 | 0 | 1 |
| `_Unknown/bxLogPrint` | 1 | 0 | 0 | 1 |
| `_Unknown/cAIFwdDiffCache_Init` | 1 | 0 | 0 | 1 |
| `_Unknown/cAIFwdDiffCache_ctor` | 1 | 0 | 0 | 1 |
| `_Unknown/cAIFwdDiffCache_dtor` | 1 | 0 | 0 | 1 |
| `_Unknown/cAI_incrementEventTimerTick` | 1 | 0 | 0 | 1 |
| `_Unknown/cAnimFrame_getStartTime` | 1 | 0 | 0 | 1 |
| `_Unknown/cAnimFrame_init` | 1 | 0 | 0 | 1 |
| `_Unknown/cAnimFrame_setAnimRecord` | 1 | 0 | 0 | 1 |
| `_Unknown/cAnimNode_getAnimFrame` | 1 | 0 | 0 | 1 |
| `_Unknown/cAnimNode_getAnimMat` | 1 | 0 | 0 | 1 |
| `_Unknown/cAnimNode_getAnimMats` | 1 | 0 | 0 | 1 |
| `_Unknown/cAnimNode_hasAnimMats` | 1 | 0 | 0 | 1 |
| `_Unknown/cAnimNode_updateNode` | 1 | 0 | 0 | 1 |
| `_Unknown/cAnimObjectNode_getAnimSpeed` | 1 | 0 | 0 | 1 |
| `_Unknown/cAnimTeeterNode_updateNode` | 1 | 0 | 0 | 1 |
| `_Unknown/cAnimTeeterNode_writeToReplayFrame` | 1 | 0 | 0 | 1 |
| `_Unknown/cAppMan_getCurrentThreadId` | 1 | 0 | 0 | 1 |
| `_Unknown/cAppMan_wait` | 1 | 0 | 0 | 1 |
| `_Unknown/cAppMan_wakeup` | 1 | 0 | 0 | 1 |
| `_Unknown/cAppModule_gainFocus` | 1 | 0 | 0 | 1 |
| `_Unknown/cAppModule_purge` | 1 | 0 | 0 | 1 |
| `_Unknown/cAsyncSys_ASYNCSYS_GetCurrOperationUserHandle` | 1 | 0 | 0 | 1 |
| `_Unknown/cAvaSplineModifier_setBoundBox` | 1 | 0 | 0 | 1 |
| `_Unknown/cBENewRaceInterface_getCmdLineTrack` | 1 | 0 | 0 | 1 |
| `_Unknown/cBEPostRaceState_getState` | 1 | 0 | 0 | 1 |
| `_Unknown/cBEPreRaceState_getState` | 1 | 0 | 0 | 1 |
| `_Unknown/cBEProfileLib_setLocationVisited` | 1 | 0 | 0 | 1 |
| `_Unknown/cBERaceState_getState` | 1 | 0 | 0 | 1 |
| `_Unknown/cBERules_reset` | 1 | 0 | 0 | 1 |
| `_Unknown/cBXLoadIndicator_DeInit` | 1 | 0 | 0 | 1 |
| `_Unknown/cBXLoadIndicator_ctor` | 1 | 0 | 0 | 1 |
| `_Unknown/cBXString_cBXString` | 1 | 0 | 0 | 1 |
| `_Unknown/cBankMonitorInstance_Update` | 1 | 0 | 0 | 1 |
| `_Unknown/cBankSys_ctor` | 1 | 0 | 0 | 1 |
| `_Unknown/cBezierMan_construct` | 1 | 0 | 0 | 1 |
| `_Unknown/cBoardWakeFX_GetChunkySprayVelocity` | 1 | 0 | 0 | 1 |
| `_Unknown/cBraggingRightsMenu_dtor` | 1 | 0 | 0 | 1 |
| `_Unknown/cCTActionBoundedCam_purge` | 1 | 0 | 0 | 1 |
| `_Unknown/cCTActionSpline_purge` | 1 | 0 | 0 | 1 |
| `_Unknown/cCTBoundObjPoint_limitPoint` | 1 | 0 | 0 | 1 |
| `_Unknown/cCamAnimFrame_ctor` | 1 | 0 | 0 | 1 |
| `_Unknown/cCamAnimFrame_getAngles` | 1 | 0 | 0 | 1 |
| `_Unknown/cCamAnimFrame_getPosition` | 1 | 0 | 0 | 1 |
| `_Unknown/cCrowdSys_CROWD_GetData` | 1 | 0 | 0 | 1 |
| `_Unknown/cDSockChannel_isConnected` | 1 | 0 | 0 | 1 |
| `_Unknown/cDangerMan_DeleteTrackedDangerElemRecord` | 1 | 0 | 0 | 1 |
| `_Unknown/cDebounceNode_dtor` | 1 | 0 | 0 | 1 |
| `_Unknown/cExecutionMan_dtor` | 1 | 0 | 0 | 1 |
| `_Unknown/cExecutionMan_postpause` | 1 | 0 | 0 | 1 |
| `_Unknown/cExecutionMan_prepause` | 1 | 0 | 0 | 1 |
| `_Unknown/cFECustom_getPlayerCtrlMask` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEFlowState_getValue` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEFlowState_setNumStates` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEFlowState_setValue` | 1 | 0 | 0 | 1 |
| `_Unknown/cFELoadHintState_onCreateScreen` | 1 | 0 | 0 | 1 |
| `_Unknown/cFELoadStateInLodge_onCreateScreen` | 1 | 0 | 0 | 1 |
| `_Unknown/cFELoadState_onCreateScreen` | 1 | 0 | 0 | 1 |
| `_Unknown/cFELoadState_onWidgetCreate` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEPopupSelectMultiplayerMode_onCreateScreen` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEPopupSelectMultiplayerMode_onWidgetCreate` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEPopupVideoCalibration_onCreateScreen` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateAudioOptions_dtor` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateBackground_onCreateScreen` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateBonusMaterial_onCreateScreen` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateBuyAttrib_onCreateScreen` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateBuyAttrib_onWidgetCreate` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateBuyAttrib_updateBank` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateBuyAttrib_updateCostPerLevel` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateBuyAttrib_updateExperienceDisplay` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateBuyAttrib_updateLevels` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateBuyAttrib_updateTotalCost` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateCareerStats_onCreateScreen` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateCareerStats_setupMenuFocus` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateEventSelect_onCreateScreen` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateLegal_onCreateScreen` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateLodgeRiderDetail_onCreateScreen` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateLodgeRiderDetail_onWidgetCreate` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateLodge_dtor` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateLodge_onCreateScreen` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateLodge_onPopupEvent` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateLodge_onWidgetCreate` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateLodge_onWidgetEvent` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateLodge_onWidgetMenu` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateMPCircuit_onCreateScreen` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateMainMenu_onWidgetCreate` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateMemCard_onCreateScreen` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateNetHelpPopup_onCreateScreen` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateNetHelpPopup_onWidgetCreate` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateNet_fePathIsOnline` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateProfileSelect_onCreateScreen` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateRequestLine_countBits` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateRequestLine_dtor` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateRequestLine_unselectSong` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateSelectMultiplayerMode_onCreateScreen` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateTitle_dtor` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateTransition_onCreateScreen` | 1 | 0 | 0 | 1 |
| `_Unknown/cFEStateTransition_onScreenEvent` | 1 | 0 | 0 | 1 |
| `_Unknown/cFloatRailNode_getMesh` | 1 | 0 | 0 | 1 |
| `_Unknown/cGFGateState_gainFocus` | 1 | 0 | 0 | 1 |
| `_Unknown/cGFGateState_runScript` | 1 | 0 | 0 | 1 |
| `_Unknown/cGFGateState_update` | 1 | 0 | 0 | 1 |
| `_Unknown/cGFTrackStartState_isPreloadComplete` | 1 | 0 | 0 | 1 |
| `_Unknown/cGFTrackStartState_loseFocus` | 1 | 0 | 0 | 1 |
| `_Unknown/cGFTrackStartState_preloadCancel` | 1 | 0 | 0 | 1 |
| `_Unknown/cGFTrackStartState_update` | 1 | 0 | 0 | 1 |
| `_Unknown/cGMFreestyleHandler_getHeatScore` | 1 | 0 | 0 | 1 |
| `_Unknown/cGMPointHandler_init` | 1 | 0 | 0 | 1 |
| `_Unknown/cGMPointHandler_raceFinish` | 1 | 0 | 0 | 1 |
| `_Unknown/cGMPointHandler_riderCheckpointHit` | 1 | 0 | 0 | 1 |
| `_Unknown/cGMRivalPointHandler_init` | 1 | 0 | 0 | 1 |
| `_Unknown/cGMRivalPointHandler_raceFinish` | 1 | 0 | 0 | 1 |
| `_Unknown/cGMTimeHandler_init` | 1 | 0 | 0 | 1 |
| `_Unknown/cGMTimeHandler_raceFinish` | 1 | 0 | 0 | 1 |
| `_Unknown/cGMTimeHandler_riderCheckpointHit` | 1 | 0 | 0 | 1 |
| `_Unknown/cGameLoadState_onWidgetCreate` | 1 | 0 | 0 | 1 |
| `_Unknown/cGameModeHandler_purge` | 1 | 0 | 0 | 1 |
| `_Unknown/cGameState_gotoNextState` | 1 | 0 | 0 | 1 |
| `_Unknown/cGraphicsMan_AddBlendedMatrix` | 1 | 0 | 0 | 1 |
| `_Unknown/cGraphicsMan_UploadTextures` | 1 | 0 | 0 | 1 |
| `_Unknown/cInstanceNode_decFocusCount` | 1 | 0 | 0 | 1 |
| `_Unknown/cInstanceNode_frameUpdateEvent` | 1 | 0 | 0 | 1 |
| `_Unknown/cInstanceNode_getAnimDir` | 1 | 0 | 0 | 1 |
| `_Unknown/cInstanceNode_getAnimFrame` | 1 | 0 | 0 | 1 |
| `_Unknown/cInstanceNode_getAnimMat` | 1 | 0 | 0 | 1 |
| `_Unknown/cInstanceNode_getAnimMats` | 1 | 0 | 0 | 1 |
| `_Unknown/cInstanceNode_getBoundBox` | 1 | 0 | 0 | 1 |
| `_Unknown/cInstanceNode_getFocusCount` | 1 | 0 | 0 | 1 |
| `_Unknown/cInstanceNode_getInstAnimMats` | 1 | 0 | 0 | 1 |
| `_Unknown/cInstanceNode_getNodeState` | 1 | 0 | 0 | 1 |
| `_Unknown/cInstanceNode_getRootTransform` | 1 | 0 | 0 | 1 |
| `_Unknown/cInstanceNode_getRootTransform_00360980` | 1 | 0 | 0 | 1 |
| `_Unknown/cInstanceNode_getSectionId` | 1 | 0 | 0 | 1 |
| `_Unknown/cInstanceNode_hasAnimMats` | 1 | 0 | 0 | 1 |
| `_Unknown/cInstanceNode_hasBoundBox` | 1 | 0 | 0 | 1 |
| `_Unknown/cInstanceNode_hasFocusCount` | 1 | 0 | 0 | 1 |
| `_Unknown/cInstanceNode_hasIntersect` | 1 | 0 | 0 | 1 |
| `_Unknown/cInstanceNode_incFocusCount` | 1 | 0 | 0 | 1 |
| `_Unknown/cInstanceNode_intersect` | 1 | 0 | 0 | 1 |
| `_Unknown/cInstanceNode_isComplete` | 1 | 0 | 0 | 1 |
| `_Unknown/cInstanceNode_isFlexRail` | 1 | 0 | 0 | 1 |
| `_Unknown/cInstanceNode_isMoveNode` | 1 | 0 | 0 | 1 |
| `_Unknown/cInstanceNode_update` | 1 | 0 | 0 | 1 |
| `_Unknown/cInstanceNode_updateNode` | 1 | 0 | 0 | 1 |
| `_Unknown/cKeyboardPopup_onLoseTransition` | 1 | 0 | 0 | 1 |
| `_Unknown/cLensFxMan_construct` | 1 | 0 | 0 | 1 |
| `_Unknown/cLightMan_ctor` | 1 | 0 | 0 | 1 |
| `_Unknown/cListNode_destroyListNode` | 1 | 0 | 0 | 1 |
| `_Unknown/cListOpOnInput_onListNode` | 1 | 0 | 0 | 1 |
| `_Unknown/cListOpSetFocus_onListNode` | 1 | 0 | 0 | 1 |
| `_Unknown/cMagnetModifier_getRootTransform` | 1 | 0 | 0 | 1 |
| `_Unknown/cMemCard_CreateInstance` | 1 | 0 | 0 | 1 |
| `_Unknown/cMemCard_DeleteInstance` | 1 | 0 | 0 | 1 |
| `_Unknown/cMenuItem_zeroValue` | 1 | 0 | 0 | 1 |
| `_Unknown/cMoveNode_getParentMesh` | 1 | 0 | 0 | 1 |
| `_Unknown/cMoveNode_getTransformModifier` | 1 | 0 | 0 | 1 |
| `_Unknown/cMoveNode_hasMaterialBlock` | 1 | 0 | 0 | 1 |
| `_Unknown/cMoveNode_hasTextureMat` | 1 | 0 | 0 | 1 |
| `_Unknown/cMultiSplineModifier_getBoundBox` | 1 | 0 | 0 | 1 |
| `_Unknown/cMultiSplineModifier_getRadius` | 1 | 0 | 0 | 1 |
| `_Unknown/cMultiSplineModifier_getRootTransform` | 1 | 0 | 0 | 1 |
| `_Unknown/cMultiSplineModifier_getTransformType` | 1 | 0 | 0 | 1 |
| `_Unknown/cMultiSplineModifier_setRadius` | 1 | 0 | 0 | 1 |
| `_Unknown/cMusicSys_MUSIC_GetStreamHandle` | 1 | 0 | 0 | 1 |
| `_Unknown/cMusicSys_MUSIC_SetDelay` | 1 | 0 | 0 | 1 |
| `_Unknown/cMusicSys_MUSIC_SongName` | 1 | 0 | 0 | 1 |
| `_Unknown/cOVState_AUTOSAVE_ctor` | 1 | 0 | 0 | 1 |
| `_Unknown/cOVState_AUTOSAVE_displayOn` | 1 | 0 | 0 | 1 |
| `_Unknown/cOVState_AUTOSAVE_displayStatus` | 1 | 0 | 0 | 1 |
| `_Unknown/cOVState_AUTOSAVE_onCreateScreen` | 1 | 0 | 0 | 1 |
| `_Unknown/cOVState_BIGCHALLENGE_START_dtor` | 1 | 0 | 0 | 1 |
| `_Unknown/cOVState_ENTERLODGE_dtor` | 1 | 0 | 0 | 1 |
| `_Unknown/cOVState_MAP_dtor` | 1 | 0 | 0 | 1 |
| `_Unknown/cOVState_MAP_onMenuGainFocus` | 1 | 0 | 0 | 1 |
| `_Unknown/cOVState_PAUSE_ONLINE_ERROR_dtor` | 1 | 0 | 0 | 1 |
| `_Unknown/cOVState_PAUSE_ONLINE_ERROR_onMenuGainFocus` | 1 | 0 | 0 | 1 |
| `_Unknown/cOVState_PAUSE_OPTIONS_dtor` | 1 | 0 | 0 | 1 |
| `_Unknown/cOVState_REPLAY_dtor` | 1 | 0 | 0 | 1 |
| `_Unknown/cOVState_REWARDS_dtor` | 1 | 0 | 0 | 1 |
| `_Unknown/cOVState_TOPTIMES_dtor` | 1 | 0 | 0 | 1 |
| `_Unknown/cOVState_TOPTIMES_handleNext` | 1 | 0 | 0 | 1 |
| `_Unknown/cOVState_TOPTIMES_onGainFocus` | 1 | 0 | 0 | 1 |
| `_Unknown/cOVState_TOPTIMES_onWidgetEvent` | 1 | 0 | 0 | 1 |
| `_Unknown/cOVState_TOPTIMES_onWidgetMenu` | 1 | 0 | 0 | 1 |
| `_Unknown/cOVState_allowPauseMenu` | 1 | 0 | 0 | 1 |
| `_Unknown/cObjNode_apply` | 1 | 0 | 0 | 1 |
| `_Unknown/cObjNode_compare` | 1 | 0 | 0 | 1 |
| `_Unknown/cObjNode_equal` | 1 | 0 | 0 | 1 |
| `_Unknown/cObjNode_getSectionId` | 1 | 0 | 0 | 1 |
| `_Unknown/cObjNode_getSortIndex` | 1 | 0 | 0 | 1 |
| `_Unknown/cObjNode_hasParent` | 1 | 0 | 0 | 1 |
| `_Unknown/cObjNode_isType` | 1 | 0 | 0 | 1 |
| `_Unknown/cObjNode_readFromReplayFrame` | 1 | 0 | 0 | 1 |
| `_Unknown/cObjNode_renderModel` | 1 | 0 | 0 | 1 |
| `_Unknown/cObjNode_writeToReplayFrame` | 1 | 0 | 0 | 1 |
| `_Unknown/cPS2BezierMan_GetVifCache` | 1 | 0 | 0 | 1 |
| `_Unknown/cPS2BezierMan_ctor` | 1 | 0 | 0 | 1 |
| `_Unknown/cPS2DeferManager_Find` | 1 | 0 | 0 | 1 |
| `_Unknown/cPS2GraphicsMan_GS_ID` | 1 | 0 | 0 | 1 |
| `_Unknown/cPS2GraphicsMan_GS_Revision` | 1 | 0 | 0 | 1 |
| `_Unknown/cPS2GraphicsMan_GetCurrentField` | 1 | 0 | 0 | 1 |
| `_Unknown/cPS2GraphicsMan_PageFlip` | 1 | 0 | 0 | 1 |
| `_Unknown/cPS2GraphicsMan_WaitVSync` | 1 | 0 | 0 | 1 |
| `_Unknown/cPS2GridMesh_SetScale` | 1 | 0 | 0 | 1 |
| `_Unknown/cPS2LensFxMan_ctor` | 1 | 0 | 0 | 1 |
| `_Unknown/cPS2MemCard_GetStatus` | 1 | 0 | 0 | 1 |
| `_Unknown/cPS2MemCard_IsAvailable` | 1 | 0 | 0 | 1 |
| `_Unknown/cPadDevice_clearAllVibrations` | 1 | 0 | 0 | 1 |
| `_Unknown/cParticleNode_dtor` | 1 | 0 | 0 | 1 |
| `_Unknown/cPath_getPathHeading` | 1 | 0 | 0 | 1 |
| `_Unknown/cPlaybackMan_isRecord` | 1 | 0 | 0 | 1 |
| `_Unknown/cPopupInfo_getOffset` | 1 | 0 | 0 | 1 |
| `_Unknown/cPopupInfo_setOffset` | 1 | 0 | 0 | 1 |
| `_Unknown/cPositionModifier_getRootTransform` | 1 | 0 | 0 | 1 |
| `_Unknown/cPositionModifier_setBoundBox` | 1 | 0 | 0 | 1 |
| `_Unknown/cPositionModifier_updateRootTransform` | 1 | 0 | 0 | 1 |
| `_Unknown/cPreStartScreen_dtor` | 1 | 0 | 0 | 1 |
| `_Unknown/cPreStartScreen_load` | 1 | 0 | 0 | 1 |
| `_Unknown/cRailManNode_getSectionId` | 1 | 0 | 0 | 1 |
| `_Unknown/cRealFE_getConnMan` | 1 | 0 | 0 | 1 |
| `_Unknown/cRealFE_getGameConnMan` | 1 | 0 | 0 | 1 |
| `_Unknown/cRiderAnim_ctor` | 1 | 0 | 0 | 1 |
| `_Unknown/cRider_checkForBoardPress` | 1 | 0 | 0 | 1 |
| `_Unknown/cRider_checkForFinishLine` | 1 | 0 | 0 | 1 |
| `_Unknown/cRider_checkForPrewind` | 1 | 0 | 0 | 1 |
| `_Unknown/cRider_getDistanceLeft` | 1 | 0 | 0 | 1 |
| `_Unknown/cRider_getHeading` | 1 | 0 | 0 | 1 |
| `_Unknown/cRider_getRotation` | 1 | 0 | 0 | 1 |
| `_Unknown/cRider_getSide` | 1 | 0 | 0 | 1 |
| `_Unknown/cRider_getTotalPathDistance` | 1 | 0 | 0 | 1 |
| `_Unknown/cRider_isComputer` | 1 | 0 | 0 | 1 |
| `_Unknown/cRider_setupCrouchBrake` | 1 | 0 | 0 | 1 |
| `_Unknown/cRider_setupLean` | 1 | 0 | 0 | 1 |
| `_Unknown/cRider_setupRailBalance` | 1 | 0 | 0 | 1 |
| `_Unknown/cRider_syncCheckSum` | 1 | 0 | 0 | 1 |
| `_Unknown/cRollerModifier_updateRootTransform` | 1 | 0 | 0 | 1 |
| `_Unknown/cRollerModifier_writeToReplayFrame` | 1 | 0 | 0 | 1 |
| `_Unknown/cSSXAudio_BeginAllRiderSound` | 1 | 0 | 0 | 1 |
| `_Unknown/cSSXAudio_BeginRiderSound` | 1 | 0 | 0 | 1 |
| `_Unknown/cSSXAudio_CountdownStart` | 1 | 0 | 0 | 1 |
| `_Unknown/cSSXAudio_EndUberSpin` | 1 | 0 | 0 | 1 |
| `_Unknown/cSSXAudio_KnockdownSFX` | 1 | 0 | 0 | 1 |
| `_Unknown/cSSXAudio_PauseSFX` | 1 | 0 | 0 | 1 |
| `_Unknown/cSSXAudio_ResetLift` | 1 | 0 | 0 | 1 |
| `_Unknown/cSSXAudio_ResetWipeoutRecoverHit` | 1 | 0 | 0 | 1 |
| `_Unknown/cSSXAudio_ResumeSFX` | 1 | 0 | 0 | 1 |
| `_Unknown/cSSXAudio_Surface` | 1 | 0 | 0 | 1 |
| `_Unknown/cSSXAudio_WipeoutSlideEnd` | 1 | 0 | 0 | 1 |
| `_Unknown/cSSXAudio_WipeoutTumbleEnd` | 1 | 0 | 0 | 1 |
| `_Unknown/cScriptObjCameraManager_dtor` | 1 | 0 | 0 | 1 |
| `_Unknown/cScriptObjCamera_GetNumScriptEntities` | 1 | 0 | 0 | 1 |
| `_Unknown/cScriptObjCamera_GetScriptEntity` | 1 | 0 | 0 | 1 |
| `_Unknown/cScriptObjEvent_ctor` | 1 | 0 | 0 | 1 |
| `_Unknown/cScriptObjRider_dtor` | 1 | 0 | 0 | 1 |
| `_Unknown/cSnowFall_writeToReplayFrame` | 1 | 0 | 0 | 1 |
| `_Unknown/cSortObjNode_compare` | 1 | 0 | 0 | 1 |
| `_Unknown/cSortObjNode_equal` | 1 | 0 | 0 | 1 |
| `_Unknown/cSortObjNode_getSortIndex` | 1 | 0 | 0 | 1 |
| `_Unknown/cSortObjNode_init` | 1 | 0 | 0 | 1 |
| `_Unknown/cSplineModifier_getRootTransform` | 1 | 0 | 0 | 1 |
| `_Unknown/cSplineModifier_setBoundBox` | 1 | 0 | 0 | 1 |
| `_Unknown/cSpringRailNode_getMesh` | 1 | 0 | 0 | 1 |
| `_Unknown/cTextMenuItem_settext` | 1 | 0 | 0 | 1 |
| `_Unknown/cTransformModifier_clearComplete` | 1 | 0 | 0 | 1 |
| `_Unknown/cTransformModifier_collide` | 1 | 0 | 0 | 1 |
| `_Unknown/cTransformModifier_getAnimMats` | 1 | 0 | 0 | 1 |
| `_Unknown/cTransformModifier_getMesh` | 1 | 0 | 0 | 1 |
| `_Unknown/cTransformModifier_getParent` | 1 | 0 | 0 | 1 |
| `_Unknown/cTransformModifier_hasIntersect` | 1 | 0 | 0 | 1 |
| `_Unknown/cTransformModifier_intersect` | 1 | 0 | 0 | 1 |
| `_Unknown/cTransformModifier_isComplete` | 1 | 0 | 0 | 1 |
| `_Unknown/cTransformModifier_isRootTransformDirty` | 1 | 0 | 0 | 1 |
| `_Unknown/cTransformModifier_postUpdate` | 1 | 0 | 0 | 1 |
| `_Unknown/cTransformModifier_render` | 1 | 0 | 0 | 1 |
| `_Unknown/cTransformModifier_runCollide` | 1 | 0 | 0 | 1 |
| `_Unknown/cTransformModifier_shouldRebound` | 1 | 0 | 0 | 1 |
| `_Unknown/cTransformModifier_signal` | 1 | 0 | 0 | 1 |
| `_Unknown/cTransformModifier_updateIntersectInfo` | 1 | 0 | 0 | 1 |
| `_Unknown/cTransformModifier_updateOverlapSystem` | 1 | 0 | 0 | 1 |
| `_Unknown/cTypeObjNode_isType` | 1 | 0 | 0 | 1 |
| `_Unknown/cTypeObjNode_shouldRebound` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIAnimation_ctor` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIGroup_traverseFlat` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIGroup_traverseRecurse` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIListBox_getType` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIListBox_setShadow` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIListBox_setUseStaticColour` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIMenu_dtor` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIMenu_getType` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIScreen_isVisible` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIScreen_setFocus` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIScreen_setVisible` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIStateBuyPopup_dtor` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIState_addScreen` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIState_dtor` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIState_hideObjSafe` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIState_onDestroyScreen` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIState_onGainFocus` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIState_onInputAlways` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIState_onMenuGainFocus` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIState_onRender2D` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIState_onUpdate` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIState_showObjSafe` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIState_updateScreens` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIText_dtor` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIText_getType` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIText_setEllipses` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIText_setShadow` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIText_setUnicode` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIText_setUseDisabledColour` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIText_setUseStaticColour` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIThing_getColour` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIThing_getDrawLayer` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIThing_getSize` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIThing_isActive` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIThing_isCached` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIThing_isEnabled` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIThing_isHorizontal` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIThing_onInput` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIThing_render2D` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIThing_render3D` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIThing_setActive` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIThing_setCached` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIThing_setColour` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIThing_setEnabled` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIThing_setScale` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIThing_setSize` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIThing_setStatic` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIThing_setVisible` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIThing_updateLocale` | 1 | 0 | 0 | 1 |
| `_Unknown/cUIVector_getType` | 1 | 0 | 0 | 1 |
| `_Unknown/cVisualEffect_deferredRender` | 1 | 0 | 0 | 1 |
| `_Unknown/cVisualEffectsMan_construct` | 1 | 0 | 0 | 1 |
| `_Unknown/checkActiveNode` | 1 | 0 | 0 | 1 |
| `_Unknown/clear` | 1 | 0 | 0 | 1 |
| `_Unknown/clone` | 1 | 0 | 0 | 1 |
| `_Unknown/clone_002681B0` | 1 | 0 | 0 | 1 |
| `_Unknown/clone_002685E0` | 1 | 0 | 0 | 1 |
| `_Unknown/descend` | 1 | 0 | 0 | 1 |
| `_Unknown/free` | 1 | 0 | 0 | 1 |
| `_Unknown/free_00320498` | 1 | 0 | 0 | 1 |
| `_Unknown/free_003204A8` | 1 | 0 | 0 | 1 |
| `_Unknown/free_003204B8` | 1 | 0 | 0 | 1 |
| `_Unknown/free_003204D0` | 1 | 0 | 0 | 1 |
| `_Unknown/free_003204E8` | 1 | 0 | 0 | 1 |
| `_Unknown/free_00320500` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00113CB8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00113CE0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00113D10` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00113D28` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00113D30` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00113E40` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00113E48` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00113E70` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00113E78` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00116930` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0013F8F8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001406C8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00140708` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00140710` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00140718` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00140720` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00140728` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00140730` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00140C68` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00140C70` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00140C78` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00140C80` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00144068` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0014F100` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BB00` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BB08` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BB10` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BB18` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BB20` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BB48` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BB58` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BB78` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BB88` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BB98` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BBF0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BBF8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BC00` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BC08` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BC10` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BC60` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BC88` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BCB0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BCC0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BCC8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BCD0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BCF8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BD00` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BD08` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BD30` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BEC0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BEE8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BF10` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BF38` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BF60` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BF88` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BF90` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BFA8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BFD0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015BFF8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C018` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C040` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C068` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C090` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C0B8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C0E0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C0F8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C110` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C120` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C130` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C148` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C158` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C170` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C188` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C1B8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C1E0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C1F0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C200` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C250` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C278` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C298` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C2B8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C2D8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C2E8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C2F8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C308` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C318` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C328` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C338` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C358` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C368` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C388` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C398` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C3B8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C3C8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C3D8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C3E8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C3F8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C408` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C418` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C4D0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C4E0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C598` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C5A8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C5B8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C5C8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C600` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C610` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C618` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C678` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C6A0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C6C8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C6D0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C6D8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C6E0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C6E8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C710` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C738` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C7C0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C7D0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C7D8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C7E0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0015C808` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001765F8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00177E28` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00179730` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00186F40` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001A06B0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001A3300` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001A34A0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001A34A8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DA510` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DA528` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DA530` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DAAC8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DABD0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DB2B0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DCC08` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DCC38` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DCC40` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DCC58` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DCCA8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DD580` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DD918` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DDD28` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DDD38` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DDD48` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DDD58` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DDD68` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DDD78` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DDD88` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DDD98` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DDDA8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DDDB8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DDDD8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DDDE0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DDDE8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DDDF0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DDDF8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DDE00` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DDE08` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DDE10` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DDFA8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DE010` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DE078` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DE0E8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DE550` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DE868` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DE870` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DE908` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DE910` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DE940` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DE948` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DF578` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DF5C0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DFAC0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001DFAC8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001E0020` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001E0028` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001E0770` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001E0778` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001E0780` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001E07B0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001E07B8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001E0948` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001E0BA0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001E0C20` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001E0C80` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001E0C88` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001E0E88` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001E0EC0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001E1078` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001E1080` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001E1088` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001E10E8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001E12A8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001E1450` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001E1548` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001E3408` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001E7920` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001E8FC0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_001E92A8` | 0 | 1 | 0 | 1 |
| `_Unknown/func_001F54A8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00212208` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002122E0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002124C8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002212C0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00229E20` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00229F80` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00233B88` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00236AF0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00237948` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002438E0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002438E8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00243B50` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00243C00` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00244230` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00244238` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00244A38` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00245690` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002458B0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00245B50` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00245DB8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00245E30` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00245E78` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00245EC0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00251D00` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00256250` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00258C00` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00266DF8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00267DC8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00270F18` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00283C30` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00283D70` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002847A8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002847B0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002847B8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002847C0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002847E8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002847F0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00284800` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00284808` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00284828` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00284830` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00284838` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00284840` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00284848` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00284878` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00284880` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00291430` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00296308` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00296E18` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00297430` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00297498` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0029AB08` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0029B7E0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0029B960` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0029E560` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0029E568` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0029E570` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002C2200` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002C2208` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002C25B8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002C25F8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002C2640` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002C2688` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002C2868` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002C28A0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002C28C0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002C28F8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002C2918` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002C2AA8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002C2B08` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002C2B28` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002C2B68` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002C2B98` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002C2BB8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002C2D30` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002C2D68` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002C2D88` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002C2E40` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002C4198` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002C41D8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002D2138` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002D2140` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002D37C0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002D37C8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002D37D8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002D3810` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002D38F0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002D3920` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002D3928` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002D3930` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002D3970` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002D3978` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002D3980` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002D39A8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002D39E0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002F7A60` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002F7AB0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002F7AD8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002F7B00` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002F7B28` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002F7B50` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002F7B78` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002F7BA0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002F7C20` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002F7C28` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002F7EA0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002F7EC8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002F7EF0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002F7EF8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002F7FC8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002F7FD0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002F8310` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002F8340` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002F8FF8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_002FA5F8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00316CC8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00317D20` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00317D48` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00317D70` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00317E30` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00317E50` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00317E98` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00317FC0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00319D08` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00319D10` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0031A260` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003200E0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003200E8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00320120` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00320158` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00320190` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003201D8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00320220` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00320270` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00320518` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00320520` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00320528` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00320530` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00320538` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00320540` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00320548` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00327808` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0032B460` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00340A08` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003424D0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00351948` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003584B8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003592D0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003593D0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00359410` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0035CFE0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0035DA00` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0035DA38` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360720` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360730` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360788` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360790` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360938` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003609D0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003609D8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003609F0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003609F8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360A00` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360A08` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360A50` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360A58` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360A60` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360A68` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360AE0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360AE8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360AF0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360AF8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360B30` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360B38` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360B80` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360B88` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360B90` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360BA0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360BB8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360BC0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360BF8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360C00` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360CF0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360CF8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360D00` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360D08` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360D10` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360D20` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360D40` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360D90` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360DA0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360DC8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360DD0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00360DD8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361080` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361150` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361170` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361198` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003614C0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003614C8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003614F8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361578` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361580` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361588` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361590` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003618C8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003618F8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361900` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361908` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361910` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361930` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361938` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003619B8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003619C8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003619D0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003619E0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361A10` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361A20` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361A28` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361A30` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361A48` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361A50` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361A58` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361B48` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361B50` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361B58` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361B78` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361B80` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361B88` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361BD8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361BF0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361D88` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361D90` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00361F90` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00369FF0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00374C90` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00374CA8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00375A00` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0038AE28` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0038AEB0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0038DC20` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0038DC48` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0038DC50` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0038DC58` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0038DC60` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0038DC68` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0038F7F8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00393FA8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003942C0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003942C8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003942D0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003942E0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003945B8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003945C0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003945C8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003945D0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003945D8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003945E0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003945E8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394610` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394618` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394620` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394628` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394630` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394638` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394640` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394648` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394650` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394658` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394660` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394668` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394670` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394680` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394688` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003946E8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394B68` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394B78` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394B80` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394BC0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394BC8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394BD0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394BD8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394BE0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394BE8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394BF0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394BF8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394C00` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394C08` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394C10` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394C48` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394C50` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394C58` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394C60` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394D30` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394D38` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394D40` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00394D48` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00395508` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00395FA0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00396190` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00396198` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003961A0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003968C8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00396918` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00396920` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00396958` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003A4DD8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003A4DE0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003A4DE8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003A5728` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003A5738` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003A5B48` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003ABE40` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003B11E8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003B5470` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003C2438` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003C7AA8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003D16C8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003D16E8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003D3010` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003DE4C8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003E5288` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003F5908` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003FB2F8` | 1 | 0 | 0 | 1 |
| `_Unknown/func_003FD908` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00410408` | 1 | 0 | 0 | 1 |
| `_Unknown/func_00410C10` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0042E0B0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0042E0C0` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0042E308` | 1 | 0 | 0 | 1 |
| `_Unknown/func_0042E318` | 1 | 0 | 0 | 1 |
| `_Unknown/gGenMonsterTrickReqName` | 1 | 0 | 0 | 1 |
| `_Unknown/get_cCTActionBoundedCam` | 1 | 0 | 0 | 1 |
| `_Unknown/get_cCTActionNone` | 1 | 0 | 0 | 1 |
| `_Unknown/get_cCTActionSpline` | 1 | 0 | 0 | 1 |
| `_Unknown/get_cCTActionSwitchCam` | 1 | 0 | 0 | 1 |
| `_Unknown/get_cCTBoundObjBox` | 1 | 0 | 0 | 1 |
| `_Unknown/get_cCTBoundObjEllipse` | 1 | 0 | 0 | 1 |
| `_Unknown/get_cCTBoundObjLine` | 1 | 0 | 0 | 1 |
| `_Unknown/get_cCTBoundObjPoint` | 1 | 0 | 0 | 1 |
| `_Unknown/get_camaction` | 1 | 0 | 0 | 1 |
| `_Unknown/get_data` | 1 | 0 | 0 | 1 |
| `_Unknown/get_string` | 1 | 0 | 0 | 1 |
| `_Unknown/iFILE_perror` | 1 | 0 | 0 | 1 |
| `_Unknown/isJustChanged` | 1 | 0 | 0 | 1 |
| `_Unknown/isSet` | 1 | 0 | 0 | 1 |
| `_Unknown/main` | 1 | 0 | 0 | 1 |
| `_Unknown/makeDead` | 1 | 0 | 0 | 1 |
| `_Unknown/mergesort` | 1 | 0 | 0 | 1 |
| `_Unknown/onCommand` | 1 | 0 | 0 | 1 |
| `_Unknown/onCommand_001DBAD8` | 1 | 0 | 0 | 1 |
| `_Unknown/onCommand_001DBB48` | 1 | 0 | 0 | 1 |
| `_Unknown/onCommand_001DBBC0` | 1 | 0 | 0 | 1 |
| `_Unknown/onCommand_001DBBE8` | 1 | 0 | 0 | 1 |
| `_Unknown/onCommand_001DBC10` | 1 | 0 | 0 | 1 |
| `_Unknown/onCommand_001DBC38` | 1 | 0 | 0 | 1 |
| `_Unknown/remnode` | 1 | 0 | 0 | 1 |
| `_Unknown/sprintf` | 1 | 0 | 0 | 1 |
| `_Unknown/sprintf_002C27C0` | 1 | 0 | 0 | 1 |
| `_Unknown/strcat` | 1 | 0 | 0 | 1 |
| `_Unknown/strcpy` | 1 | 0 | 0 | 1 |
| `_Unknown/strcpy_002C2540` | 1 | 0 | 0 | 1 |
| `_Unknown/strcpy_002C2580` | 1 | 0 | 0 | 1 |
| `_Unknown/strlen` | 1 | 0 | 0 | 1 |
| `_Unknown/tParticleEmitter_ctor` | 1 | 0 | 0 | 1 |
| `_Unknown/usprintf` | 1 | 0 | 0 | 1 |
| `ai/control/bumpcontrol` | 1 | 0 | 0 | 1 |
| `be/bestatepost` | 1 | 0 | 1 | 2 |
| `be/bestatepre` | 1 | 0 | 1 | 2 |
| `be/bestaterace` | 1 | 0 | 1 | 2 |
| `bx/meminfoman` | 1 | 0 | 0 | 1 |
| `fe/fereal` | 1 | 0 | 10 | 11 |
| `fe/ferider` | 1 | 0 | 12 | 13 |
| `fe/fesound` | 1 | 0 | 0 | 1 |
| `fe/festatecharselect` | 1 | 0 | 7 | 8 |
| `fe/festatecredits` | 1 | 0 | 1 | 2 |
| `fe/festatenetmainmenu` | 1 | 0 | 87 | 88 |
| `fe/ovstatehiscorelist` | 1 | 0 | 0 | 1 |
| `fe/ovstatenewrecord` | 1 | 0 | 13 | 14 |
| `fe/ovstatetrophy` | 1 | 0 | 0 | 1 |
| `input/input` | 1 | 0 | 0 | 1 |
| `input/inputpad` | 1 | 0 | 0 | 1 |
| `intersect/aifwddiff` | 1 | 0 | 0 | 1 |
| `main/streampause` | 1 | 0 | 0 | 1 |
| `mem/memblock` | 1 | 0 | 0 | 1 |
| `mem/memfree` | 1 | 0 | 0 | 1 |
| `mem/meminit` | 1 | 0 | 0 | 1 |
| `object/boostmodifier` | 1 | 0 | 6 | 7 |
| `object/floatingnode` | 1 | 0 | 0 | 1 |
| `object/spring` | 1 | 0 | 0 | 1 |
| `render/bxshadow` | 1 | 0 | 0 | 1 |
| `render/lightman` | 1 | 0 | 0 | 1 |
| `render/playerlights` | 1 | 0 | 0 | 1 |
| `scripter/scriptobjevent` | 1 | 0 | 0 | 1 |
| `scripter/scriptobjgs` | 1 | 0 | 0 | 1 |
| `system/cmn/assert` | 1 | 0 | 0 | 1 |
| `ui/uiicon` | 1 | 0 | 0 | 1 |
| `ui/uipair` | 1 | 0 | 0 | 1 |
| `ui/uisound` | 1 | 0 | 0 | 1 |
| `util/surfprop` | 1 | 0 | 1 | 2 |
| `visualfx/boardtrailfx` | 1 | 0 | 2 | 3 |
| `visualfx/transitions` | 1 | 0 | 0 | 1 |
| `world/ps2chunkresolve` | 1 | 0 | 7 | 8 |
| `wscript/wscriptfunc` | 1 | 0 | 84 | 85 |
| `wscript/wscripttask` | 1 | 0 | 0 | 1 |

## Full per-file breakdown

Every unit, including ones with no progress yet. Matching and Partial functions are listed individually with their match percentage; Not Started functions are only counted (there's nothing to report per-function until an implementation is attempted).

### `2ADA70`

0 matching, 0 partial, 107 not started (107 total)

### `2B21F0`

0 matching, 0 partial, 77 not started (77 total)

### `2B6478`

0 matching, 0 partial, 190 not started (190 total)

### `2C3440`

0 matching, 0 partial, 121 not started (121 total)

### `2C8AB0`

0 matching, 0 partial, 181 not started (181 total)

### `2D26D0`

0 matching, 0 partial, 2 not started (2 total)

### `2D26F0`

0 matching, 0 partial, 20 not started (20 total)

### `2D4018`

0 matching, 0 partial, 209 not started (209 total)

### `2DF4D0`

0 matching, 0 partial, 1 not started (1 total)

### `2DF670`

0 matching, 0 partial, 165 not started (165 total)

### `2E6290`

0 matching, 0 partial, 37 not started (37 total)

### `2E7428`

0 matching, 0 partial, 24 not started (24 total)

### `2E86A8`

0 matching, 0 partial, 39 not started (39 total)

### `2EEF50`

0 matching, 0 partial, 20 not started (20 total)

### `2F0088`

0 matching, 0 partial, 3 not started (3 total)

### `2F0C68`

0 matching, 0 partial, 33 not started (33 total)

### `2F4B18`

0 matching, 0 partial, 15 not started (15 total)

### `2F6478`

0 matching, 0 partial, 5 not started (5 total)

### `2F6910`

0 matching, 0 partial, 149 not started (149 total)

### `2FC300`

0 matching, 0 partial, 76 not started (76 total)

### `2FF678`

0 matching, 0 partial, 28 not started (28 total)

### `300390`

0 matching, 0 partial, 53 not started (53 total)

### `303268`

0 matching, 0 partial, 1 not started (1 total)

### `303450`

0 matching, 0 partial, 1 not started (1 total)

### `303708`

0 matching, 0 partial, 26 not started (26 total)

### `303E10`

0 matching, 0 partial, 5 not started (5 total)

### `304E00`

0 matching, 0 partial, 70 not started (70 total)

### `30A940`

0 matching, 0 partial, 28 not started (28 total)

### `30D028`

0 matching, 0 partial, 54 not started (54 total)

### `311410`

0 matching, 0 partial, 16 not started (16 total)

### `311C18`

0 matching, 0 partial, 79 not started (79 total)

### `315818`

0 matching, 0 partial, 71 not started (71 total)

### `31705C`

0 matching, 0 partial, 133 not started (133 total)

### `327408`

0 matching, 0 partial, 63 not started (63 total)

### `32E320`

0 matching, 0 partial, 5 not started (5 total)

### `32F0B8`

0 matching, 0 partial, 1 not started (1 total)

### `32F0C8`

0 matching, 0 partial, 12 not started (12 total)

### `32F310`

0 matching, 0 partial, 1 not started (1 total)

### `32F320`

0 matching, 0 partial, 11 not started (11 total)

### `DBCB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/AddToTail`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCircularBuffer<5, tNISListEntry>::AddToTail(tNISListEntry &)` | Matching | 0.00% | 168 |

### `_Unknown/BXFILE_size`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `BXFILE_size` | Matching | 100.00% | 40 |

### `_Unknown/BuddyMan_invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_35onconnect`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_35onconnect__8BuddyManP12BuddyApiMsgTP12BuddyApiRefTP12BuddyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/BuddyMan_invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_36onBuddyAdd`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_36onBuddyAdd__8BuddyManP12BuddyApiMsgTP12BuddyApiRefTP12BuddyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/BuddyMan_invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_37onBuddySend`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_37onBuddySend__8BuddyManP12BuddyApiMsgTP12BuddyApiRefTP12BuddyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/BuddyMan_invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_39onBuddyDelete`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_39onBuddyDelete__8BuddyManP12BuddyApiMsgTP12BuddyApiRefTP12BuddyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/BuddyMan_invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_40onrosterupdate`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_40onrosterupdate__8BuddyManP12BuddyApiMsgTP12BuddyApiRefTP12BuddyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/BuddyMan_invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_42onReceiveMessage`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_42onReceiveMessage__8BuddyManP12BuddyApiMsgTP12BuddyApiRefTP12BuddyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/ContinueMenu_dtor`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/DisableTextWidget`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `DisableTextWidget(cUIThing*)` | Matching | 97.22% | 144 |

### `_Unknown/FocusCallback___cl`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/GetNumEntries`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCircularBuffer<5, tNISListEntry>::GetNumEntries(void)` | Matching | 0.00% | 72 |

### `_Unknown/IncBufferIndex`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCircularBuffer<5, tNISListEntry>::IncBufferIndex(int)` | Matching | 0.00% | 32 |

### `_Unknown/IsEmpty`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCircularBuffer<5, tNISListEntry>::IsEmpty(void)` | Matching | 0.00% | 32 |

### `_Unknown/IsFull`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCircularBuffer<5, tNISListEntry>::IsFull(void)` | Matching | 0.00% | 8 |

### `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_35onchatmsg`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_35onchatmsg__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_35onplaymsg`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_35onplaymsg__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_39onPlayerFound`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_39onPlayerFound__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_39onRoomCreated`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_39onRoomCreated__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_39onincomingmsg`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_39onincomingmsg__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_40onPingReceived`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_40onPingReceived__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_40onlobbyconnect`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_40onlobbyconnect__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_40onroomselected`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_40onroomselected__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_41onNewsRetrieved`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_41onNewsRetrieved__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_41onaccountedited`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_41onaccountedited__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_41onconnectionmsg`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_41onconnectionmsg__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onaccountcreated`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onaccountcreated__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onauthentication`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onauthentication__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onpersonacreated`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onpersonacreated__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onpersonadeleted`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onpersonadeleted__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onranklistupdate`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onranklistupdate__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onroomlistupdate`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onroomlistupdate__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onuserlistupdate`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onuserlistupdate__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_43onpersonaselected`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_43onpersonaselected__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_45onRanklistRetrieved`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_45onRanklistRetrieved__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_45onchallengeresponse`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_45onchallengeresponse__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_46onQuickMatchResponse`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_46onQuickMatchResponse__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_47onAbuseReportReceived`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_47onAbuseReportReceived__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_49onresultsreportresponse`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_49onresultsreportresponse__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_50onlostaccountrequestsent`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_50onlostaccountrequestsent__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/LobbyMan_invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_51onlostpasswordrequestsent`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_51onlostpasswordrequestsent__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv` | Matching | 0.00% | 40 |

### `_Unknown/MEMCLASS_link`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/MEM_alloc`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MEM_alloc` | Matching | 100.00% | 40 |

### `_Unknown/MEM_allocalign`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MEM_allocalign` | Matching | 87.50% | 32 |

### `_Unknown/MEM_allocaligna`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MEM_allocaligna(const char*, int, int, int, int, bool)` | Matching | 100.00% | 144 |

### `_Unknown/MEM_print`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MEM_print` | Matching | 99.88% | 32 |

### `_Unknown/MEM_printclass`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MEM_printclass` | Matching | 99.00% | 40 |

### `_Unknown/MEM_printclassf`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/MakeDeadFadeFunc`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/MakeDeadFunc`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/MakeDebounceFunc`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/MakeFenceFunc`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/MakeFlagFunc`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/MakeFlexBridgeFunc`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/MakeMeshAnimFunc`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/RemoveFromHead`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCircularBuffer<5, tNISListEntry>::RemoveFromHead(tNISListEntry *)` | Matching | 0.00% | 160 |

### `_Unknown/Reset`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCircularBuffer<5, tNISListEntry>::Reset(void)` | Matching | 0.00% | 16 |

### `_Unknown/RpcAlloc`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `RpcAlloc` | Matching | 99.00% | 40 |

### `_Unknown/USTR_sprintf`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `makeTextPictLine(tTextPictLine*, const unsigned short*, cFont*, const t2Vector&)` | Matching | 95.83% | 96 |

### `_Unknown/___Q26online15AcctLockedEvent`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/___t18AccountDetailsMenu1ZQ217cDebugLobbyScreen7OnLogin`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/___t18AccountDetailsMenu1ZQ217cDebugLobbyScreen8OnCreate`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/___t8ChatMenu1ZQ217cDebugLobbyScreen9OnMessage`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/___t9AbortMenu1ZQ217cDebugLobbyScreen16OnAbortChallenge`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/___t9LobbyMenu1ZQ217cDebugLobbyScreen12OnSelectRoom`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/addnode`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `nash::Cell::addnode(nash::NodeType, nash::Node *, nash::CellKey const &, nash::CellKey const &)` | Matching | 98.96% | 424 |

### `_Unknown/addnode_00328C20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/alloc`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `TMemContainer<TMemBlock<8>, 256>::alloc(unsigned int)` | Matching | 0.00% | 56 |

### `_Unknown/alloc_003202F8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `TMemContainer<TMemBlock<16>, 512>::alloc(unsigned int)` | Matching | 0.00% | 56 |

### `_Unknown/alloc_00320330`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `TMemContainer<TMemBlock<32>, 768>::alloc(unsigned int)` | Matching | 0.00% | 56 |

### `_Unknown/alloc_00320368`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/alloc_003203B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/alloc_00320408`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/alloc_00320448`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/bxLogPrint`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `bxLogPrint` | Matching | 100.00% | 56 |

### `_Unknown/cAIFwdDiffCache_Init`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAIFwdDiffCache::Init(int)` | Matching | 98.50% | 320 |

### `_Unknown/cAIFwdDiffCache_ctor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAIFwdDiffCache::cAIFwdDiffCache(void)` | Matching | 100.00% | 24 |

### `_Unknown/cAIFwdDiffCache_dtor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAIFwdDiffCache::~cAIFwdDiffCache(void)` | Matching | 96.15% | 104 |

### `_Unknown/cAI_getRaceTimeElapsed`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cAI_incrementEventTimerTick`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAI::incrementEventTimerTick` | Matching | 100.00% | 16 |

### `_Unknown/cARGBMenuItem_dtor`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cAnimFrame_getStartTime`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimFrame::getStartTime(void) const` | Matching | 100.00% | 48 |

### `_Unknown/cAnimFrame_init`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimFrame::init` | Matching | 100.00% | 64 |

### `_Unknown/cAnimFrame_setAnimRecord`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimFrame::setAnimRecord(tAnimRecord const *)` | Matching | 100.00% | 56 |

### `_Unknown/cAnimNode_clearFrameEvent`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cAnimNode_getAnimFrame`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimNode::getAnimFrame(void) const` | Matching | 83.33% | 24 |

### `_Unknown/cAnimNode_getAnimMat`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimNode::getAnimMat(int)` | Matching | 95.83% | 96 |

### `_Unknown/cAnimNode_getAnimMats`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimNode::getAnimMats` | Matching | 100.00% | 72 |

### `_Unknown/cAnimNode_hasAnimMats`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimNode::hasAnimMats(void) const` | Matching | 100.00% | 8 |

### `_Unknown/cAnimNode_updateNode`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimNode::updateNode` | Matching | 100.00% | 8 |

### `_Unknown/cAnimObjectNode_getAnimSpeed`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimObjectNode::getAnimSpeed` | Matching | 100.00% | 24 |

### `_Unknown/cAnimTeeterNode_applyForce`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cAnimTeeterNode_updateNode`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimTeeterNode::updateNode` | Matching | 98.91% | 376 |

### `_Unknown/cAnimTeeterNode_writeToReplayFrame`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimTeeterNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 80 |

### `_Unknown/cAppMan_getCurrentThreadId`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAppMan::getCurrentThreadId` | Matching | 93.75% | 64 |

### `_Unknown/cAppMan_wait`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAppMan::wait` | Matching | 91.67% | 48 |

### `_Unknown/cAppMan_wakeup`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAppMan::wakeup` | Matching | 91.67% | 48 |

### `_Unknown/cAppModule_gainFocus`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAppModule::gainFocus` | Matching | 100.00% | 8 |

### `_Unknown/cAppModule_purge`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAppModule::purge` | Matching | 100.00% | 8 |

### `_Unknown/cAsyncSys_ASYNCSYS_GetCurrOperationUserHandle`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAsyncSys::ASYNCSYS_GetCurrOperationUserHandle` | Matching | 94.44% | 72 |

### `_Unknown/cAvaSplineModifier_setBoundBox`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAvaSplineModifier::setBoundBox(tBoundBox const &)` | Matching | 83.33% | 24 |

### `_Unknown/cBENewRaceInterface_getCmdLineTrack`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENewRaceInterface::getCmdLineTrack(void) const` | Matching | 91.58% | 48 |

### `_Unknown/cBENewRaceInterface_setLocationID`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cBEPostRaceState_getState`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEPostRaceState::getState(eBE_State)` | Matching | 99.41% | 88 |

### `_Unknown/cBEPreRaceState_getState`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEPreRaceState::getState(eBE_State)` | Matching | 99.41% | 88 |

### `_Unknown/cBEProfileLib_setLocationVisited`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEProfileLib::setLocationVisited(eBELocationID, bool)` | Matching | 100.00% | 48 |

### `_Unknown/cBERaceState_getState`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBERaceState::getState(eBE_State)` | Matching | 99.41% | 88 |

### `_Unknown/cBERules_reset`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBERules::reset` | Matching | 100.00% | 40 |

### `_Unknown/cBXLoadIndicator_DeInit`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBXLoadIndicator::DeInit` | Matching | 83.33% | 24 |

### `_Unknown/cBXLoadIndicator_Init`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cBXLoadIndicator_ctor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBXLoadIndicator::cBXLoadIndicator(void)` | Matching | 100.00% | 24 |

### `_Unknown/cBXString_cBXString`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `tUnknownLobbyStrings::tUnknownLobbyStrings(void)` | Matching | 94.95% | 80 |

### `_Unknown/cBankMonitorInstance_Update`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBankMonitorInstance::Update(cController *, float)` | Matching | 98.33% | 240 |

### `_Unknown/cBankSys_ctor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBankSys::cBankSys(int, int, eSOUNDDEF_MODE)` | Matching | 98.36% | 416 |

### `_Unknown/cBezierMan_construct`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBezierMan::construct` | Matching | 92.14% | 56 |

### `_Unknown/cBoardWakeFX_GetChunkySprayVelocity`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBoardWakeFX::GetChunkySprayVelocity` | Matching | 100.00% | 48 |

### `_Unknown/cBraggingRightsMenu_dtor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBraggingRightsMenu::~cBraggingRightsMenu(void)` | Matching | 100.00% | 48 |

### `_Unknown/cCTActionBoundedCam_purge`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCTActionBoundedCam::purge` | Matching | 100.00% | 40 |

### `_Unknown/cCTActionSpline_purge`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCTActionSpline::purge` | Matching | 100.00% | 40 |

### `_Unknown/cCTBoundObjPoint_limitPoint`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCTBoundObjPoint::limitPoint(t4Vector &)` | Matching | 100.00% | 56 |

### `_Unknown/cCamAnimFrame_ctor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCamAnimFrame::cCamAnimFrame(void)` | Matching | 99.38% | 64 |

### `_Unknown/cCamAnimFrame_dtor`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cCamAnimFrame_getAngles`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCamAnimFrame::getAngles(t3Vector &) const` | Matching | 93.75% | 64 |

### `_Unknown/cCamAnimFrame_getPosition`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCamAnimFrame::getPosition(t4Vector &) const` | Matching | 100.00% | 56 |

### `_Unknown/cController_BANKMONITOR_Update`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cCrowdSys_CROWD_GetData`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCrowdSys::CROWD_GetData(eCrowdIntensity)` | Matching | 83.33% | 24 |

### `_Unknown/cDSockChannel_isConnected`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cDSockChannel::isConnected(void) const` | Matching | 100.00% | 16 |

### `_Unknown/cDangerMan_DeleteTrackedDangerElemRecord`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cDangerMan::DeleteTrackedDangerElemRecord(cDangerMan::tDangerElemInfo *)` | Matching | 100.00% | 24 |

### `_Unknown/cDebounceNode_dtor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cDebounceNode::~cDebounceNode(void)` | Matching | 100.00% | 40 |

### `_Unknown/cDebugMenuScreen_dtor`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cExecutionMan_dtor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cExecutionMan::~cExecutionMan(void)` | Matching | 100.00% | 48 |

### `_Unknown/cExecutionMan_postpause`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00320958()` | Matching | 100.00% | 8 |

### `_Unknown/cExecutionMan_prepause`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00320950()` | Matching | 100.00% | 8 |

### `_Unknown/cExpandMenuItem_dtor`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cFECustom_cFECustom`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cFECustom_getNextState`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cFECustom_getPlayerCtrlMask`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFECustom::getPlayerCtrlMask(char) const` | Matching | 83.33% | 24 |

### `_Unknown/cFEFlowState_getValue`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEFlowState::getValue(char)` | Matching | 100.00% | 24 |

### `_Unknown/cFEFlowState_setNumStates`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEFlowState::func_001A0648(char)` | Matching | 95.77% | 104 |

### `_Unknown/cFEFlowState_setValue`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEFlowState::setValue(char, char)` | Matching | 100.00% | 24 |

### `_Unknown/cFELoadHintState_onCreateScreen`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFELoadHintState::onCreateScreen` | Matching | 99.25% | 400 |

### `_Unknown/cFELoadStateInLodge_onCreateScreen`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFELoadStateInLodge::onCreateScreen` | Matching | 95.77% | 104 |

### `_Unknown/cFELoadState_InitwidgetMultiP`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cFELoadState_onCreateScreen`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFELoadState::onCreateScreen` | Matching | 99.64% | 224 |

### `_Unknown/cFELoadState_onWidgetCreate`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFELoadState::onWidgetCreate(cUIThing *)` | Matching | 100.00% | 88 |

### `_Unknown/cFELoadState_widgetCreateQP`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cFEPopupScreenPos_onUpdate`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cFEPopupSelectMultiplayerMode_onCreateScreen`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEPopupSelectMultiplayerMode::onCreateScreen` | Matching | 95.42% | 96 |

### `_Unknown/cFEPopupSelectMultiplayerMode_onWidgetCreate`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEPopupSelectMultiplayerMode::onWidgetCreate(cUIThing *)` | Matching | 99.25% | 160 |

### `_Unknown/cFEPopupVideoCalibration_onCreateScreen`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEPopupVideoCalibration::onCreateScreen` | Matching | 97.57% | 216 |

### `_Unknown/cFEStateAudioOptions_dtor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateAudioOptions::~cFEStateAudioOptions(void)` | Matching | 99.00% | 40 |

### `_Unknown/cFEStateBackground_onCreateScreen`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateBackground::onCreateScreen` | Matching | 99.58% | 96 |

### `_Unknown/cFEStateBonusMaterial_onCreateScreen`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateBonusMaterial::onCreateScreen` | Matching | 95.77% | 104 |

### `_Unknown/cFEStateBuyAttrib_onCreateScreen`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateBuyAttrib::onCreateScreen` | Matching | 98.04% | 224 |

### `_Unknown/cFEStateBuyAttrib_onWidgetCreate`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateBuyAttrib::onWidgetCreate(cUIThing *)` | Matching | 98.96% | 192 |

### `_Unknown/cFEStateBuyAttrib_updateBank`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateBuyAttrib::updateBank` | Matching | 99.58% | 96 |

### `_Unknown/cFEStateBuyAttrib_updateCostPerLevel`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateBuyAttrib::updateCostPerLevel` | Matching | 99.83% | 240 |

### `_Unknown/cFEStateBuyAttrib_updateExperienceDisplay`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateBuyAttrib::updateExperienceDisplay` | Matching | 99.79% | 400 |

### `_Unknown/cFEStateBuyAttrib_updateLevels`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateBuyAttrib::updateLevels` | Matching | 98.29% | 280 |

### `_Unknown/cFEStateBuyAttrib_updateTotalCost`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateBuyAttrib::updateTotalCost` | Matching | 99.58% | 96 |

### `_Unknown/cFEStateCareerStats_onCreateScreen`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateCareerStats::onCreateScreen` | Matching | 99.78% | 184 |

### `_Unknown/cFEStateCareerStats_onInputBegin`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cFEStateCareerStats_setupHighlightsList`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cFEStateCareerStats_setupMenuFocus`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateCareerStats::setupMenuFocus(int)` | Matching | 99.68% | 504 |

### `_Unknown/cFEStateCareerStats_setupRidersBest`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cFEStateEventSelect_onCreateScreen`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateEventSelect::onCreateScreen` | Matching | 99.52% | 176 |

### `_Unknown/cFEStateLegal_onCreateScreen`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateLegal::onCreateScreen` | Matching | 99.62% | 104 |

### `_Unknown/cFEStateLodgeRiderDetail_onCreateScreen`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateLodgeRiderDetail::onCreateScreen` | Matching | 97.61% | 184 |

### `_Unknown/cFEStateLodgeRiderDetail_onWidgetCreate`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateLodgeRiderDetail::onWidgetCreate(cUIThing *)` | Matching | 99.11% | 360 |

### `_Unknown/cFEStateLodge_dtor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateLodge::~cFEStateLodge(void)` | Matching | 99.00% | 40 |

### `_Unknown/cFEStateLodge_onCreateScreen`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateLodge::onCreateScreen` | Matching | 99.77% | 176 |

### `_Unknown/cFEStateLodge_onPopupEvent`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateLodge::onPopupEvent(cUIState *, unsigned int)` | Matching | 99.69% | 776 |

### `_Unknown/cFEStateLodge_onWidgetCreate`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateLodge::onWidgetCreate(cUIThing *)` | Matching | 98.13% | 504 |

### `_Unknown/cFEStateLodge_onWidgetEvent`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateLodge::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 99.01% | 656 |

### `_Unknown/cFEStateLodge_onWidgetMenu`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateLodge::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 90.00% | 40 |

### `_Unknown/cFEStateMPCircuit_onCreateScreen`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateMPCircuit::onCreateScreen` | Matching | 97.14% | 168 |

### `_Unknown/cFEStateMainMenu_onCreateScreen`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cFEStateMainMenu_onWidgetCreate`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateMainMenu::onWidgetCreate(cUIThing *)` | Matching | 98.91% | 184 |

### `_Unknown/cFEStateMainMenu_onWidgetEvent`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cFEStateMemCard_onCreateScreen`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateMemCard::onCreateScreen` | Matching | 96.97% | 160 |

### `_Unknown/cFEStateNetHelpPopup_onCreateScreen`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateNetHelpPopup::onCreateScreen` | Matching | 95.77% | 104 |

### `_Unknown/cFEStateNetHelpPopup_onWidgetCreate`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateNetHelpPopup::onWidgetCreate(cUIThing *)` | Matching | 98.90% | 472 |

### `_Unknown/cFEStateNet_fePathIsOnline`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateNet::fePathIsOnline` | Matching | 99.75% | 16 |

### `_Unknown/cFEStateProfileSelect_onCreateScreen`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateProfileSelect::onCreateScreen` | Matching | 95.77% | 104 |

### `_Unknown/cFEStateRequestLine_countBits`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateRequestLine::countBits(unsigned long)` | Matching | 91.67% | 48 |

### `_Unknown/cFEStateRequestLine_dtor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateRequestLine::~cFEStateRequestLine(void)` | Matching | 99.00% | 40 |

### `_Unknown/cFEStateRequestLine_getNumOwnedSongs`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cFEStateRequestLine_getNumSongsInPlaylist`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cFEStateRequestLine_isOnlySongInPlaylist`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cFEStateRequestLine_isSongOwned`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cFEStateRequestLine_isSongSelected`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cFEStateRequestLine_ownSong`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cFEStateRequestLine_selectSong`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cFEStateRequestLine_unselectSong`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateRequestLine::unselectSong(int)` | Matching | 87.50% | 32 |

### `_Unknown/cFEStateSelectMultiplayerMode_onCreateScreen`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateSelectMultiplayerMode::onCreateScreen` | Matching | 95.77% | 104 |

### `_Unknown/cFEStateTitle_dtor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateTitle::~cFEStateTitle(void)` | Matching | 99.00% | 40 |

### `_Unknown/cFEStateTransition_onCreateScreen`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateTransition::onCreateScreen` | Matching | 99.33% | 120 |

### `_Unknown/cFEStateTransition_onScreenEvent`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateTransition::onScreenEvent(cUIScreen *, unsigned int)` | Matching | 99.52% | 168 |

### `_Unknown/cFloatMenuItem_getValue`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cFloatRailNode_getMesh`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFloatRailNode::getMesh(int)` | Matching | 100.00% | 24 |

### `_Unknown/cGFGateState_gainFocus`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGFGateState::gainFocus(int)` | Matching | 99.73% | 280 |

### `_Unknown/cGFGateState_runScript`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGFGateState::runScript(unsigned int)` | Matching | 99.91% | 128 |

### `_Unknown/cGFGateState_update`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGFGateState::update` | Matching | 99.74% | 376 |

### `_Unknown/cGFTrackStartState_gainFocus`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cGFTrackStartState_isPreloadComplete`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGFTrackStartState::isPreloadComplete` | Matching | 100.00% | 16 |

### `_Unknown/cGFTrackStartState_loseFocus`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGFTrackStartState::loseFocus` | Matching | 99.91% | 296 |

### `_Unknown/cGFTrackStartState_preloadCancel`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGFTrackStartState::preloadCancel` | Matching | 93.62% | 64 |

### `_Unknown/cGFTrackStartState_preloadInit`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cGFTrackStartState_preloadUpdate`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cGFTrackStartState_update`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGFTrackStartState::update` | Matching | 99.82% | 112 |

### `_Unknown/cGMFreestyleHandler_getHeatScore`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGMFreestyleHandler::getHeatScore(int, int)` | Matching | 92.79% | 56 |

### `_Unknown/cGMFreestyleHandler_init`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cGMFreestyleHandler_raceFinish`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cGMFreestyleHandler_riderCheckpointHit`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cGMPointHandler_init`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGMPointHandler::init` | Matching | 99.15% | 520 |

### `_Unknown/cGMPointHandler_raceFinish`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGMPointHandler::raceFinish(int)` | Matching | 99.95% | 648 |

### `_Unknown/cGMPointHandler_riderCheckpointHit`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGMPointHandler::riderCheckpointHit(int, int)` | Matching | 97.80% | 184 |

### `_Unknown/cGMRivalPointHandler_init`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGMRivalPointHandler::init` | Matching | 99.92% | 544 |

### `_Unknown/cGMRivalPointHandler_raceFinish`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGMRivalPointHandler::raceFinish(int)` | Matching | 99.43% | 792 |

### `_Unknown/cGMRivalTimeHandler_init`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cGMRivalTimeHandler_raceFinish`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cGMTimeHandler_init`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGMTimeHandler::init` | Matching | 99.93% | 512 |

### `_Unknown/cGMTimeHandler_raceFinish`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGMTimeHandler::raceFinish(int)` | Matching | 98.97% | 400 |

### `_Unknown/cGMTimeHandler_riderCheckpointHit`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGMTimeHandler::riderCheckpointHit(int, int)` | Matching | 97.96% | 200 |

### `_Unknown/cGameComm_gameExit`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cGameLoadState_onWidgetCreate`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGameLoadState::onWidgetCreate(cUIThing *)` | Matching | 100.00% | 104 |

### `_Unknown/cGameModeHandler_purge`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGameModeHandler::purge` | Matching | 97.68% | 176 |

### `_Unknown/cGameState_gotoNextState`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGameState::gotoNextState` | Matching | 91.58% | 48 |

### `_Unknown/cGame_render`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cGraphicsMan_AddBlendedMatrix`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGraphicsMan::AddBlendedMatrix(tMdfBlendedMatrix &)` | Matching | 98.92% | 408 |

### `_Unknown/cGraphicsMan_GetTextureID`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cGraphicsMan_UploadTextures`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGraphicsMan::UploadTextures` | Matching | 100.00% | 40 |

### `_Unknown/cInstanceNode_decFocusCount`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::decFocusCount(tInstanceRecord *)` | Matching | 100.00% | 8 |

### `_Unknown/cInstanceNode_frameUpdateEvent`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::frameUpdateEvent(float)` | Matching | 100.00% | 8 |

### `_Unknown/cInstanceNode_getAnimDir`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::getAnimDir(void) const` | Matching | 100.00% | 8 |

### `_Unknown/cInstanceNode_getAnimFrame`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::getAnimFrame(void) const` | Matching | 75.00% | 16 |

### `_Unknown/cInstanceNode_getAnimMat`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::getAnimMat(int)` | Matching | 100.00% | 8 |

### `_Unknown/cInstanceNode_getAnimMats`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::getAnimMats` | Matching | 100.00% | 8 |

### `_Unknown/cInstanceNode_getBoundBox`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::getBoundBox(void) const` | Matching | 100.00% | 8 |

### `_Unknown/cInstanceNode_getFocusCount`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::getFocusCount(void) const` | Matching | 100.00% | 8 |

### `_Unknown/cInstanceNode_getInstAnimMats`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::getInstAnimMats(tInstanceRecord *)` | Matching | 100.00% | 8 |

### `_Unknown/cInstanceNode_getNodeState`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::getNodeState` | Matching | 100.00% | 8 |

### `_Unknown/cInstanceNode_getRootTransform`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::getRootTransform` | Matching | 75.00% | 16 |

### `_Unknown/cInstanceNode_getRootTransform_00360980`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::getRootTransform(tInstanceRecord *)` | Matching | 75.00% | 16 |

### `_Unknown/cInstanceNode_getSectionId`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::getSectionId` | Matching | 75.00% | 16 |

### `_Unknown/cInstanceNode_hasAnimMats`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::hasAnimMats(void) const` | Matching | 100.00% | 8 |

### `_Unknown/cInstanceNode_hasBoundBox`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::hasBoundBox` | Matching | 100.00% | 8 |

### `_Unknown/cInstanceNode_hasFocusCount`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::hasFocusCount(void) const` | Matching | 100.00% | 8 |

### `_Unknown/cInstanceNode_hasIntersect`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::hasIntersect(void) const` | Matching | 100.00% | 8 |

### `_Unknown/cInstanceNode_incFocusCount`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::incFocusCount(tInstanceRecord *)` | Matching | 100.00% | 8 |

### `_Unknown/cInstanceNode_intersect`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::intersect(cWorldIntersectType &, tIntersectInfo *, int, int)` | Matching | 100.00% | 8 |

### `_Unknown/cInstanceNode_isComplete`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::isComplete` | Matching | 100.00% | 8 |

### `_Unknown/cInstanceNode_isFlexRail`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::isFlexRail(void) const` | Matching | 100.00% | 8 |

### `_Unknown/cInstanceNode_isMoveNode`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::isMoveNode` | Matching | 100.00% | 8 |

### `_Unknown/cInstanceNode_update`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::update` | Matching | 100.00% | 40 |

### `_Unknown/cInstanceNode_updateNode`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::updateNode` | Matching | 100.00% | 8 |

### `_Unknown/cKeyboardPopup_onLoseTransition`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cKeyboardPopup::onLoseTransition` | Matching | 100.00% | 8 |

### `_Unknown/cLensFxMan_construct`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cLensFxMan::construct` | Matching | 92.14% | 56 |

### `_Unknown/cLightMan_ctor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cLightMan::cLightMan(void)` | Matching | 99.83% | 24 |

### `_Unknown/cListNode_ctor`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cListNode_destroyListNode`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cListNode::destroyListNode` | Matching | 87.50% | 32 |

### `_Unknown/cListOpOnInput_onListNode`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cListOpOnInput::onListNode(cListNode *)` | Matching | 100.00% | 64 |

### `_Unknown/cListOpSetFocus_onListNode`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cListOpSetFocus::onListNode(cListNode *)` | Matching | 92.86% | 56 |

### `_Unknown/cList_dtor`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cMagnetModifier_getRootTransform`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMagnetModifier::getRootTransform` | Matching | 94.44% | 72 |

### `_Unknown/cMemCard_CreateInstance`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMemCard::CreateInstance` | Matching | 92.14% | 56 |

### `_Unknown/cMemCard_DeleteInstance`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMemCard::DeleteInstance(cMemCard *)` | Matching | 92.86% | 56 |

### `_Unknown/cMenuItem_zeroValue`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMenuItem::zeroValue` | Matching | 100.00% | 8 |

### `_Unknown/cMoveNode_getMaterialBlock`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cMoveNode_getParentMesh`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMoveNode::getParentMesh(void) const` | Matching | 100.00% | 72 |

### `_Unknown/cMoveNode_getTextureMat`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cMoveNode_getTransformModifier`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMoveNode::getTransformModifier(void) const` | Matching | 87.50% | 32 |

### `_Unknown/cMoveNode_hasMaterialBlock`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMoveNode::hasMaterialBlock(void) const` | Matching | 87.50% | 32 |

### `_Unknown/cMoveNode_hasTextureMat`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMoveNode::hasTextureMat(void) const` | Matching | 87.50% | 32 |

### `_Unknown/cMultiSplineModifier_getBoundBox`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMultiSplineModifier::getBoundBox(void) const` | Matching | 75.00% | 16 |

### `_Unknown/cMultiSplineModifier_getRadius`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMultiSplineModifier::getRadius(void) const` | Matching | 100.00% | 8 |

### `_Unknown/cMultiSplineModifier_getRootTransform`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMultiSplineModifier::getRootTransform` | Matching | 95.00% | 80 |

### `_Unknown/cMultiSplineModifier_getTransformType`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMultiSplineModifier::getTransformType(void) const` | Matching | 100.00% | 8 |

### `_Unknown/cMultiSplineModifier_setRadius`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMultiSplineModifier::setRadius(float)` | Matching | 100.00% | 8 |

### `_Unknown/cMusicSys_MUSIC_GetStreamHandle`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMusicSys::MUSIC_GetStreamHandle` | Matching | 100.00% | 40 |

### `_Unknown/cMusicSys_MUSIC_SetDelay`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMusicSys::MUSIC_SetDelay` | Matching | 100.00% | 32 |

### `_Unknown/cMusicSys_MUSIC_SongName`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMusicSys::MUSIC_SongName` | Matching | 100.00% | 24 |

### `_Unknown/cOVStateHUD1P_ctor`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cOVStateHUD1P_handleEvent`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cOVStateHUD1P_onCreateScreen`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cOVStateHUD1P_onRender2D`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cOVStateHUD1P_onUpdate`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cOVStateHUD1P_renderTime`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cOVState_AUTOSAVE_ctor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState_AUTOSAVE::cOVState_AUTOSAVE(cUIEngine *, int)` | Matching | 100.00% | 96 |

### `_Unknown/cOVState_AUTOSAVE_displayOn`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState_AUTOSAVE::displayOn` | Matching | 99.43% | 360 |

### `_Unknown/cOVState_AUTOSAVE_displayStatus`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState_AUTOSAVE::displayStatus` | Matching | 96.17% | 120 |

### `_Unknown/cOVState_AUTOSAVE_onCreateScreen`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState_AUTOSAVE::onCreateScreen` | Matching | 96.07% | 112 |

### `_Unknown/cOVState_BIGCHALLENGE_START_dtor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState_BIGCHALLENGE_START::~cOVState_BIGCHALLENGE_START(void)` | Matching | 100.00% | 40 |

### `_Unknown/cOVState_ENTERLODGE_dtor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState_ENTERLODGE::~cOVState_ENTERLODGE(void)` | Matching | 100.00% | 40 |

### `_Unknown/cOVState_MAP_dtor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState_MAP::~cOVState_MAP(void)` | Matching | 100.00% | 40 |

### `_Unknown/cOVState_MAP_onMenuGainFocus`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState_MAP::onMenuGainFocus(cUIGroup *)` | Matching | 100.00% | 8 |

### `_Unknown/cOVState_PAUSE_ONLINE_ERROR_dtor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState_PAUSE_ONLINE_ERROR::~cOVState_PAUSE_ONLINE_ERROR(void)` | Matching | 100.00% | 40 |

### `_Unknown/cOVState_PAUSE_ONLINE_ERROR_onMenuGainFocus`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState_PAUSE_ONLINE_ERROR::onMenuGainFocus(cUIGroup *)` | Matching | 100.00% | 8 |

### `_Unknown/cOVState_PAUSE_OPTIONS_dtor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState_PAUSE_OPTIONS::~cOVState_PAUSE_OPTIONS(void)` | Matching | 100.00% | 40 |

### `_Unknown/cOVState_REPLAY_dtor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState_REPLAY::~cOVState_REPLAY(void)` | Matching | 100.00% | 40 |

### `_Unknown/cOVState_REWARDS_dtor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState_REWARDS::~cOVState_REWARDS(void)` | Matching | 100.00% | 40 |

### `_Unknown/cOVState_TOPTIMES_dtor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState_TOPTIMES::~cOVState_TOPTIMES(void)` | Matching | 100.00% | 40 |

### `_Unknown/cOVState_TOPTIMES_handleNext`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState_TOPTIMES::handleNext(cUIThing *)` | Matching | 99.95% | 80 |

### `_Unknown/cOVState_TOPTIMES_onGainFocus`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState_TOPTIMES::onGainFocus(cUIState *)` | Matching | 99.11% | 448 |

### `_Unknown/cOVState_TOPTIMES_onWidgetCreate`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cOVState_TOPTIMES_onWidgetEvent`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState_TOPTIMES::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 93.75% | 64 |

### `_Unknown/cOVState_TOPTIMES_onWidgetMenu`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState_TOPTIMES::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 100.00% | 16 |

### `_Unknown/cOVState_allowPauseMenu`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState::allowPauseMenu` | Matching | 100.00% | 8 |

### `_Unknown/cOVState_dtor`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cOVTemplate_PauseMenu_dtor`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cObjNode_apply`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cObjNode::apply` | Matching | 100.00% | 8 |

### `_Unknown/cObjNode_compare`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cObjNode::compare(cObjNode *) const` | Matching | 100.00% | 8 |

### `_Unknown/cObjNode_ctor`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cObjNode_equal`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cObjNode::equal(cObjNode *) const` | Matching | 100.00% | 8 |

### `_Unknown/cObjNode_getSectionId`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cObjNode::getSectionId` | Matching | 75.00% | 16 |

### `_Unknown/cObjNode_getSortIndex`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cObjNode::getSortIndex(void) const` | Matching | 100.00% | 8 |

### `_Unknown/cObjNode_hasParent`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cObjNode::hasParent(void) const` | Matching | 100.00% | 8 |

### `_Unknown/cObjNode_isType`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cObjNode::isType(int) const` | Matching | 100.00% | 8 |

### `_Unknown/cObjNode_readFromReplayFrame`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cObjNode::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 8 |

### `_Unknown/cObjNode_renderModel`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cObjNode::renderModel(t4Matrix const *, int)` | Matching | 100.00% | 8 |

### `_Unknown/cObjNode_writeToReplayFrame`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cObjNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 8 |

### `_Unknown/cPS2BezierMan_GetVifCache`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2BezierMan::GetVifCache(int, int)` | Matching | 100.00% | 24 |

### `_Unknown/cPS2BezierMan_ctor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2BezierMan::cPS2BezierMan(void)` | Matching | 95.00% | 80 |

### `_Unknown/cPS2DeferManager_Find`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2DeferManager::Find(cDrawStateList const *, cTexKey, unsigned char, int)` | Matching | 97.92% | 192 |

### `_Unknown/cPS2GraphicsMan_GS_ID`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2GraphicsMan::GS_ID` | Matching | 90.00% | 40 |

### `_Unknown/cPS2GraphicsMan_GS_Revision`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2GraphicsMan::GS_Revision` | Matching | 90.00% | 40 |

### `_Unknown/cPS2GraphicsMan_GetCurrentField`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2GraphicsMan::GetCurrentField` | Matching | 90.00% | 40 |

### `_Unknown/cPS2GraphicsMan_PageFlip`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2GraphicsMan::PageFlip(bool)` | Matching | 87.50% | 32 |

### `_Unknown/cPS2GraphicsMan_ResolveCharModel`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cPS2GraphicsMan_WaitVSync`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2GraphicsMan::WaitVSync` | Matching | 100.00% | 104 |

### `_Unknown/cPS2GridMesh_SetScale`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2GridMesh::SetScale(float)` | Matching | 83.17% | 24 |

### `_Unknown/cPS2LensFxMan_ctor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2LensFxMan::cPS2LensFxMan(void)` | Matching | 92.86% | 56 |

### `_Unknown/cPS2MemCard_GetStatus`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2MemCard::GetStatus(unsigned short *)` | Matching | 100.00% | 32 |

### `_Unknown/cPS2MemCard_IsAvailable`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2MemCard::IsInvalid` | Matching | 91.67% | 48 |

### `_Unknown/cPS2VisualEffectsMan_ctor`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cPadDevice_clearAllVibrations`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPadDevice::clearAllVibrations` | Matching | 100.00% | 112 |

### `_Unknown/cParticleNode_dtor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cParticleNode::~cParticleNode(void)` | Matching | 100.00% | 40 |

### `_Unknown/cPath_getPathHeading`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPath::getPathHeading(float)` | Matching | 96.15% | 104 |

### `_Unknown/cPlaybackMan_isRecord`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPlaybackMan::isRecord(void) const` | Matching | 100.00% | 16 |

### `_Unknown/cPopupInfo_getOffset`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPopupInfo::getOffset` | Matching | 100.00% | 32 |

### `_Unknown/cPopupInfo_setOffset`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPopupInfo::setOffset(t3Vector)` | Matching | 93.75% | 64 |

### `_Unknown/cPopupInfo_setPopupEntryBoxInitial`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cPopupInfo_setPopupEntryBoxInitial_001DDB30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cPopupInfo_setPopupEntryBoxInitial_001DDB40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cPopupInfo_setPopupEntryBoxInitial_001DDB50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cPopupInfo_setPopupEntryBoxTitle`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cPopupInfo_setPopupEntryBoxTitle_001DDAE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cPopupInfo_setPopupEntryBoxTitle_001DDAF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cPopupInfo_setPopupEntryBoxTitle_001DDB00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cPopupInfo_setPopupMessage`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cPopupInfo_setPopupMessage_001DDA40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cPopupInfo_setPopupMessage_001DDA50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cPopupInfo_setPopupMessage_001DDA60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cPopupInfo_setPopupPostPending`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cPopupInfo_setPopupPostPending_001DDB80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cPopupInfo_setPopupPostPending_001DDB90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cPopupInfo_setPopupPostPending_001DDBA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cPopupInfo_setPopupTitle`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cPopupInfo_setPopupTitle_001DDA90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cPopupInfo_setPopupTitle_001DDAA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cPopupInfo_setPopupTitle_001DDAB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cPositionModifier_getRootTransform`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPositionModifier::getRootTransform` | Matching | 94.44% | 72 |

### `_Unknown/cPositionModifier_setBoundBox`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPositionModifier::setBoundBox(tBoundBox const &)` | Matching | 83.33% | 24 |

### `_Unknown/cPositionModifier_updateRootTransform`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPositionModifier::updateRootTransform` | Matching | 100.00% | 16 |

### `_Unknown/cPreStartScreen_dtor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPreStartScreen::~cPreStartScreen(void)` | Matching | 100.00% | 48 |

### `_Unknown/cPreStartScreen_load`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPreStartScreen::load` | Matching | 100.00% | 8 |

### `_Unknown/cRailManNode_getSectionId`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRailManNode::getSectionId` | Matching | 75.00% | 16 |

### `_Unknown/cRealFE_getConnMan`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRealFE::getConnMan` | Matching | 100.00% | 16 |

### `_Unknown/cRealFE_getGameConnMan`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRealFE::getGameConnMan` | Matching | 100.00% | 16 |

### `_Unknown/cRiderAnim_ctor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRiderAnim::cRiderAnim(void)` | Matching | 93.75% | 64 |

### `_Unknown/cRider_applyJumpPop`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cRider_checkForBoardPress`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRider::checkForBoardPress(float)` | Matching | 100.00% | 248 |

### `_Unknown/cRider_checkForFinishLine`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRider::checkForFinishLine` | Matching | 100.00% | 56 |

### `_Unknown/cRider_checkForPrewind`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRider::checkForPrewind(bool, bool)` | Matching | 100.00% | 176 |

### `_Unknown/cRider_checkForPunch`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cRider_checkRailBoardCollisions`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cRider_checkTrackPathEvents`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cRider_checkTrackPathSwitch`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cRider_getDistanceLeft`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRider::getDistanceLeft(void) const` | Matching | 100.00% | 8 |

### `_Unknown/cRider_getFront`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cRider_getHeading`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRider::getHeading` | Matching | 97.83% | 192 |

### `_Unknown/cRider_getRotation`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRider::getRotation(void) const` | Matching | 100.00% | 16 |

### `_Unknown/cRider_getSide`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRider::getSide(void) const` | Matching | 100.00% | 16 |

### `_Unknown/cRider_getTotalPathDistance`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRider::getTotalPathDistance(void) const` | Matching | 100.00% | 8 |

### `_Unknown/cRider_getUp`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cRider_initPath`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cRider_isComputer`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRider::isComputer(void) const` | Matching | 75.00% | 16 |

### `_Unknown/cRider_setupBoostWarp`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cRider_setupCrouchBrake`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRider::setupCrouchBrake(float, float)` | Matching | 99.92% | 424 |

### `_Unknown/cRider_setupLean`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRider::setupLean(float)` | Matching | 97.70% | 184 |

### `_Unknown/cRider_setupRailBalance`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRider::setupRailBalance(float)` | Matching | 94.90% | 80 |

### `_Unknown/cRider_switchToResetPath`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cRider_syncCheckSum`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRider::syncCheckSum` | Matching | 100.00% | 64 |

### `_Unknown/cRider_updateAIPath`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cRider_updateTrackPath`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cRollerModifier_Collision`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cRollerModifier_collide`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cRollerModifier_ctor`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cRollerModifier_update`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cRollerModifier_updateRootTransform`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRollerModifier::updateRootTransform` | Matching | 100.00% | 8 |

### `_Unknown/cRollerModifier_writeToReplayFrame`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRollerModifier::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 104 |

### `_Unknown/cSSXApp_dtor`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cSSXAudio_AttachAudioBank`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cSSXAudio_Avalanche`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cSSXAudio_BeginAllRiderSound`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSSXAudio::BeginAllRiderSound` | Matching | 96.67% | 120 |

### `_Unknown/cSSXAudio_BeginCarve`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cSSXAudio_BeginChatter`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cSSXAudio_BeginGlide`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cSSXAudio_BeginRiderSound`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSSXAudio::BeginRiderSound(cRider *)` | Matching | 97.37% | 152 |

### `_Unknown/cSSXAudio_BindingsOff`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cSSXAudio_BindingsOn`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cSSXAudio_CountdownBeep`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cSSXAudio_CountdownStart`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSSXAudio::CountdownStart` | Matching | 100.00% | 8 |

### `_Unknown/cSSXAudio_EndUberSpin`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSSXAudio::EndUberSpin(cRider *)` | Matching | 100.00% | 112 |

### `_Unknown/cSSXAudio_HandPlantSound`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cSSXAudio_KnockdownSFX`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSSXAudio::KnockdownSFX(cRider *)` | Matching | 97.06% | 136 |

### `_Unknown/cSSXAudio_Land`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cSSXAudio_Lift`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cSSXAudio_PauseSFX`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSSXAudio::PauseSFX` | Matching | 100.00% | 72 |

### `_Unknown/cSSXAudio_PlayIconSound`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cSSXAudio_PlayWipeoutRecoverFull`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cSSXAudio_PlayWipeoutRecoverHit`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cSSXAudio_PlayerResetEvent`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cSSXAudio_Punch`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cSSXAudio_ResetLift`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSSXAudio::ResetLift` | Matching | 91.67% | 48 |

### `_Unknown/cSSXAudio_ResetWipeoutRecoverHit`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSSXAudio::ResetWipeoutRecoverHit(cRider *)` | Matching | 83.33% | 24 |

### `_Unknown/cSSXAudio_ResumeSFX`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSSXAudio::ResumeSFX` | Matching | 96.12% | 104 |

### `_Unknown/cSSXAudio_RiderCollision`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cSSXAudio_StopRiderSound`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cSSXAudio_Surface`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSSXAudio::Surface(cRider *)` | Matching | 99.76% | 168 |

### `_Unknown/cSSXAudio_UberRailDeny`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cSSXAudio_UndoBindings`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cSSXAudio_WipeoutHit`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cSSXAudio_WipeoutSlideEnd`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSSXAudio::WipeoutSlideEnd(cRider *)` | Matching | 95.83% | 96 |

### `_Unknown/cSSXAudio_WipeoutSlideStart`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cSSXAudio_WipeoutTumbleEnd`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSSXAudio::WipeoutTumbleEnd(cRider *)` | Matching | 95.83% | 96 |

### `_Unknown/cSSXAudio_WipeoutTumbleStart`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cScreenKeyboard_initScreenKeyboard`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cScriptObjCameraManager_dtor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cScriptObjCameraManager::~cScriptObjCameraManager(void)` | Matching | 98.33% | 48 |

### `_Unknown/cScriptObjCamera_GetNumScriptEntities`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cScriptObjCamera::GetNumScriptEntities` | Matching | 100.00% | 8 |

### `_Unknown/cScriptObjCamera_GetScriptEntity`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cScriptObjCamera::GetScriptEntity(int)` | Matching | 100.00% | 8 |

### `_Unknown/cScriptObjCamera_dtor`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cScriptObjEvent_ctor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cScriptObjEvent::cScriptObjEvent(void)` | Matching | 99.41% | 136 |

### `_Unknown/cScriptObjRider_dtor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cScriptObjRider::~cScriptObjRider(void)` | Matching | 96.15% | 104 |

### `_Unknown/cSndPlayOpts_ctor`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cSnowFall_writeToReplayFrame`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSnowFall::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 8 |

### `_Unknown/cSortObjNode_compare`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSortObjNode::compare(cObjNode *) const` | Matching | 100.00% | 64 |

### `_Unknown/cSortObjNode_equal`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSortObjNode::equal(cObjNode *) const` | Matching | 100.00% | 64 |

### `_Unknown/cSortObjNode_getSortIndex`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSortObjNode::getSortIndex(void) const` | Matching | 100.00% | 8 |

### `_Unknown/cSortObjNode_init`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSortObjNode::init` | Matching | 99.50% | 16 |

### `_Unknown/cSortObjNode_nextNoSortIndex`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cSortObjNode_nextSortIndex`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cSplineModifier_getRootTransform`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSplineModifier::getRootTransform` | Matching | 94.44% | 72 |

### `_Unknown/cSplineModifier_setBoundBox`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSplineModifier::setBoundBox(tBoundBox const &)` | Matching | 83.33% | 24 |

### `_Unknown/cSpringRailNode_getMesh`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSpringRailNode::getMesh(int)` | Matching | 100.00% | 24 |

### `_Unknown/cTextMenuItem_settext`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTextMenuItem::settext(char const *)` | Matching | 100.00% | 40 |

### `_Unknown/cTransformModifier_clearComplete`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransformModifier::clearComplete` | Matching | 100.00% | 8 |

### `_Unknown/cTransformModifier_collide`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransformModifier::collide(tCollideInfo const *, tIntersectInfo const *)` | Matching | 100.00% | 8 |

### `_Unknown/cTransformModifier_getAnimMats`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransformModifier::getAnimMats(tInstanceRecord *)` | Matching | 100.00% | 8 |

### `_Unknown/cTransformModifier_getMesh`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransformModifier::getMesh(void) const` | Matching | 100.00% | 8 |

### `_Unknown/cTransformModifier_getParent`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransformModifier::getParent(void) const` | Matching | 100.00% | 8 |

### `_Unknown/cTransformModifier_hasIntersect`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransformModifier::hasIntersect(void) const` | Matching | 100.00% | 8 |

### `_Unknown/cTransformModifier_intersect`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransformModifier::intersect(cWorldIntersectType &, tIntersectInfo *, int, int)` | Matching | 100.00% | 8 |

### `_Unknown/cTransformModifier_isComplete`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransformModifier::isComplete` | Matching | 100.00% | 8 |

### `_Unknown/cTransformModifier_isRootTransformDirty`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransformModifier::isRootTransformDirty(void) const` | Matching | 100.00% | 8 |

### `_Unknown/cTransformModifier_postUpdate`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransformModifier::postUpdate` | Matching | 100.00% | 8 |

### `_Unknown/cTransformModifier_render`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransformModifier::render` | Matching | 100.00% | 8 |

### `_Unknown/cTransformModifier_runCollide`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransformModifier::runCollide(int)` | Matching | 100.00% | 8 |

### `_Unknown/cTransformModifier_shouldRebound`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransformModifier::shouldRebound` | Matching | 100.00% | 8 |

### `_Unknown/cTransformModifier_signal`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransformModifier::signal(int, float)` | Matching | 100.00% | 8 |

### `_Unknown/cTransformModifier_updateIntersectInfo`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransformModifier::updateIntersectInfo(tIntersectInfo &)` | Matching | 100.00% | 8 |

### `_Unknown/cTransformModifier_updateOverlapSystem`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransformModifier::updateOverlapSystem` | Matching | 100.00% | 8 |

### `_Unknown/cTypeObjNode_isType`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTypeObjNode::isType(int) const` | Matching | 100.00% | 16 |

### `_Unknown/cTypeObjNode_setRootTransformDirty`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cTypeObjNode_shouldRebound`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTypeObjNode::shouldRebound` | Matching | 100.00% | 8 |

### `_Unknown/cUIAnimation_ctor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIAnimation::cUIAnimation(void)` | Matching | 83.33% | 24 |

### `_Unknown/cUIGroup_traverseFlat`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIGroup::traverseFlat(cListOperator *)` | Matching | 100.00% | 48 |

### `_Unknown/cUIGroup_traverseRecurse`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIGroup::traverseRecurse(cListOperator *)` | Matching | 100.00% | 96 |

### `_Unknown/cUIListBox_dtor`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cUIListBox_getType`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIListBox::getType` | Matching | 100.00% | 8 |

### `_Unknown/cUIListBox_setShadow`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIListBox::setShadow(bool)` | Matching | 100.00% | 32 |

### `_Unknown/cUIListBox_setUseStaticColour`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIListBox::setUseStaticColour(bool)` | Matching | 100.00% | 32 |

### `_Unknown/cUIMenu_dtor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIMenu::~cUIMenu(void)` | Matching | 96.67% | 144 |

### `_Unknown/cUIMenu_getType`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIMenu::getType` | Matching | 100.00% | 8 |

### `_Unknown/cUIScreen_isVisible`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIScreen::isVisible(void) const` | Matching | 100.00% | 16 |

### `_Unknown/cUIScreen_setFocus`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIScreen::setFocus(bool)` | Matching | 87.50% | 32 |

### `_Unknown/cUIScreen_setVisible`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIScreen::setVisible(bool)` | Matching | 100.00% | 32 |

### `_Unknown/cUIStateBuyPopup_dtor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIStateBuyPopup::~cUIStateBuyPopup(void)` | Matching | 99.00% | 40 |

### `_Unknown/cUIState_addScreen`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIState::addScreen(cUIScreen *)` | Matching | 87.50% | 32 |

### `_Unknown/cUIState_ctor`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cUIState_ctor_0039E318`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cUIState_dtor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIState::~cUIState(void)` | Matching | 99.76% | 168 |

### `_Unknown/cUIState_hideObjSafe`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIState::hideObjSafe(char *)` | Matching | 97.22% | 144 |

### `_Unknown/cUIState_onDestroyScreen`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIState::onDestroyScreen` | Matching | 87.50% | 32 |

### `_Unknown/cUIState_onGainFocus`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIState::onGainFocus(cUIState *)` | Matching | 100.00% | 72 |

### `_Unknown/cUIState_onInputAlways`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIState::onInputAlways(cUIInput *)` | Matching | 100.00% | 8 |

### `_Unknown/cUIState_onMenuGainFocus`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIState::onMenuGainFocus(cUIGroup *)` | Matching | 100.00% | 48 |

### `_Unknown/cUIState_onRender2D`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIState::onRender2D` | Matching | 100.00% | 160 |

### `_Unknown/cUIState_onUpdate`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIState::onUpdate` | Matching | 98.94% | 376 |

### `_Unknown/cUIState_showObjSafe`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIState::showObjSafe(char *)` | Matching | 97.22% | 144 |

### `_Unknown/cUIState_updateScreens`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIState::updateScreens` | Matching | 95.00% | 80 |

### `_Unknown/cUIText_dtor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIText::~cUIText(void)` | Matching | 100.00% | 72 |

### `_Unknown/cUIText_getType`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIText::getType` | Matching | 100.00% | 8 |

### `_Unknown/cUIText_setEllipses`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIText::setEllipses(bool)` | Matching | 100.00% | 32 |

### `_Unknown/cUIText_setShadow`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIText::setShadow(bool)` | Matching | 100.00% | 32 |

### `_Unknown/cUIText_setUnicode`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIText::setUnicode(bool)` | Matching | 100.00% | 32 |

### `_Unknown/cUIText_setUseDisabledColour`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIText::setUseDisabledColour(bool)` | Matching | 100.00% | 32 |

### `_Unknown/cUIText_setUseStaticColour`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIText::setUseStaticColour(bool)` | Matching | 100.00% | 32 |

### `_Unknown/cUIThing_ctor`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cUIThing_getColour`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIThing::getColour(tARGB &)` | Matching | 100.00% | 40 |

### `_Unknown/cUIThing_getDrawLayer`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIThing::getDrawLayer(void) const` | Matching | 100.00% | 16 |

### `_Unknown/cUIThing_getPivot`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cUIThing_getPosition`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cUIThing_getScale`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cUIThing_getSize`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIThing::getSize(t3Vector &)` | Matching | 100.00% | 32 |

### `_Unknown/cUIThing_isActive`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIThing::isActive(void) const` | Matching | 100.00% | 16 |

### `_Unknown/cUIThing_isCached`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIThing::isCached(void) const` | Matching | 100.00% | 16 |

### `_Unknown/cUIThing_isEnabled`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIThing::isEnabled(void) const` | Matching | 100.00% | 16 |

### `_Unknown/cUIThing_isFocused`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cUIThing_isHorizontal`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIThing::isHorizontal(void) const` | Matching | 100.00% | 16 |

### `_Unknown/cUIThing_isStatic`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cUIThing_isVisible`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cUIThing_onInput`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIThing::onInput(cUIInput const *)` | Matching | 100.00% | 8 |

### `_Unknown/cUIThing_render2D`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIThing::render2D(float, float)` | Matching | 100.00% | 8 |

### `_Unknown/cUIThing_render3D`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIThing::render3D(cUIRenderContext *)` | Matching | 100.00% | 8 |

### `_Unknown/cUIThing_setActive`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIThing::setActive(bool)` | Matching | 100.00% | 32 |

### `_Unknown/cUIThing_setCached`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIThing::setCached(bool)` | Matching | 100.00% | 32 |

### `_Unknown/cUIThing_setColour`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIThing::setColour(tARGB const &)` | Matching | 100.00% | 40 |

### `_Unknown/cUIThing_setDrawLayer`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cUIThing_setEnabled`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIThing::setEnabled(bool)` | Matching | 100.00% | 32 |

### `_Unknown/cUIThing_setFocus`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cUIThing_setOrientation`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cUIThing_setPivot`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cUIThing_setPosition`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cUIThing_setScale`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIThing::setScale(t3Vector const &)` | Matching | 100.00% | 32 |

### `_Unknown/cUIThing_setSize`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIThing::setSize(t3Vector const &)` | Matching | 100.00% | 32 |

### `_Unknown/cUIThing_setStatic`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIThing::setStatic(bool)` | Matching | 100.00% | 32 |

### `_Unknown/cUIThing_setVisible`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIThing::setVisible(bool)` | Matching | 100.00% | 32 |

### `_Unknown/cUIThing_updateLocale`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIThing::updateLocale` | Matching | 100.00% | 8 |

### `_Unknown/cUIVector_getType`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIVector::getType` | Matching | 100.00% | 8 |

### `_Unknown/cVectorMenuItem_dtor`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cVisualEffect_deferredRender`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cVisualEffect::deferredRender` | Matching | 100.00% | 8 |

### `_Unknown/cVisualEffectsMan_construct`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cVisualEffectsMan::construct` | Matching | 92.14% | 56 |

### `_Unknown/cWScriptMission_isMission`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cWScriptMission_isScopeLocal`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/cWScriptProcess_isMission`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/checkActiveNode`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `checkActiveNode(cInstanceNode*, int, void*)` | Matching | 99.70% | 552 |

### `_Unknown/clear`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimSequence::tEventFlags::clear(int)` | Matching | 91.67% | 48 |

### `_Unknown/clone`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `online::Event::clone(void) const` | Matching | 99.00% | 80 |

### `_Unknown/clone_002681B0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `online::NewsEvent::clone(void) const` | Matching | 99.17% | 96 |

### `_Unknown/clone_002685E0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `online::PingEvent::clone(void) const` | Matching | 99.33% | 120 |

### `_Unknown/descend`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `void nash::Cell::descend<OverlapInstancesCallback>(OverlapInstancesCallback const &) const` | Matching | 0.00% | 216 |

### `_Unknown/descend_00340FA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/descend_003410C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/findkey`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/free`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `TMemContainer<TMemBlock<8>, 256>::free(void *)` | Matching | 0.00% | 16 |

### `_Unknown/free_00320498`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `TMemContainer<TMemBlock<16>, 512>::free(void *)` | Matching | 0.00% | 16 |

### `_Unknown/free_003204A8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `TMemContainer<TMemBlock<32>, 768>::free(void *)` | Matching | 0.00% | 16 |

### `_Unknown/free_003204B8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `TMemContainer<TMemBlock<64>, 3200>::free(void *)` | Matching | 0.00% | 24 |

### `_Unknown/free_003204D0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `TMemContainer<TMemBlock<128>, 1200>::free(void *)` | Matching | 0.00% | 24 |

### `_Unknown/free_003204E8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `TMemContainer<TMemBlock<256>, 512>::free(void *)` | Matching | 0.00% | 24 |

### `_Unknown/free_00320500`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `TMemContainer<TMemBlock<512>, 256>::free(void *)` | Matching | 0.00% | 24 |

### `_Unknown/func_00100218`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00100250`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00100348`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00100610`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00100680`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001009E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00100B90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00100F88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00101A28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00101B60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00104D50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00104D68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00104DE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00104E70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00105398`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001057B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00105D98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00106538`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001065B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00106828`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00106F78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00107578`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00107888`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00107E70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00108388`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001086B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00108A48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00108C28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00112588`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001125A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001125B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00112A50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00113C20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00113CB8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00113CB8()` | Matching | 100.00% | 8 |

### `_Unknown/func_00113CC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00113CE0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00113CE0()` | Matching | 100.00% | 8 |

### `_Unknown/func_00113CE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00113CF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00113D10`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00113D10()` | Matching | 100.00% | 8 |

### `_Unknown/func_00113D18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00113D28`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00113D28()` | Matching | 100.00% | 8 |

### `_Unknown/func_00113D30`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00113D30()` | Matching | 100.00% | 8 |

### `_Unknown/func_00113D38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00113D48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00113D80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00113D88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00113DB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00113E18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00113E40`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00113E40()` | Matching | 100.00% | 8 |

### `_Unknown/func_00113E48`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00113E48()` | Matching | 100.00% | 8 |

### `_Unknown/func_00113E50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00113E70`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00113E70()` | Matching | 100.00% | 8 |

### `_Unknown/func_00113E78`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00113E78()` | Matching | 100.00% | 8 |

### `_Unknown/func_00116930`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRider::verifyRailslideModeDEBUG` | Matching | 100.00% | 8 |

### `_Unknown/func_00116938`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00125B18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001276F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00127848`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001278C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001278D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001278E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001278E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00127998`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00128660`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00128680`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00136980`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00136AD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0013C5E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0013C618`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0013C650`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0013F848`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0013F880`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0013F8B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0013F8F8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `void mergesort__<tInstanceRecord **, InstanceCompare>(tInstanceRecord **, tInstanceRecord **, tInstanceRecord **, InstanceCompare const &)` | Matching | 0.00% | 480 |

### `_Unknown/func_0013FB20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140680`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001406B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001406C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001406C8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001406C8()` | Matching | 100.00% | 8 |

### `_Unknown/func_001406D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001406E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001406F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001406F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140700`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140708`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00140708()` | Matching | 100.00% | 8 |

### `_Unknown/func_00140710`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00140710()` | Matching | 100.00% | 8 |

### `_Unknown/func_00140718`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00140718()` | Matching | 100.00% | 8 |

### `_Unknown/func_00140720`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00140720()` | Matching | 100.00% | 8 |

### `_Unknown/func_00140728`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00140728()` | Matching | 100.00% | 8 |

### `_Unknown/func_00140730`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00140730()` | Matching | 100.00% | 8 |

### `_Unknown/func_00140738`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140868`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140870`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140878`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140880`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140888`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140890`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140898`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001408A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001408A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001408B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001408B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001408F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001408F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140910`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140918`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140928`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140958`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140A28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140A30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140A38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140A40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140A48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140A50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140A60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140A70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140A78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140A80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140A88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140A90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140A98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140AA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140AA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140AB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140AB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140AC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140AD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140AF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140B18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140B40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140B48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140B50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140B58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140B60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140B68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140B70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140B78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140B80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140B88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140B90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140B98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140BA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140BB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140BC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140BD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140BE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140C00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140C08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140C18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140C20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140C28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140C30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140C38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140C40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140C48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140C50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140C58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140C60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140C68`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00140C68()` | Matching | 100.00% | 8 |

### `_Unknown/func_00140C70`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00140C70()` | Matching | 100.00% | 8 |

### `_Unknown/func_00140C78`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00140C78()` | Matching | 100.00% | 8 |

### `_Unknown/func_00140C80`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00140C80()` | Matching | 100.00% | 8 |

### `_Unknown/func_00140C88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140C90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140C98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140CA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140CA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140CD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140CD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140CE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140CE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140CF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140D10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140D18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140D20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140D28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140D30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140D38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140D40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140D48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140D50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140D60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140D70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140D78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140D80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00140EE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00141040`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001411A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001411A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001411B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001411B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001411C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00141320`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00141480`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001415C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00141728`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00141888`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001419E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00141B48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00141CA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00141E08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00141F68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001420C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00142228`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00142388`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001424D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00142630`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00142790`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001428F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00142A50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00143FF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00143FF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00144000`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00144008`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00144010`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00144040`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00144068`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00144068()` | Matching | 100.00% | 8 |

### `_Unknown/func_00144070`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00144078`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00144080`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00144088`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00144090`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00144098`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001440A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001440B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001440C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001440D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001440E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001440F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001440F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00144100`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00144108`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00144110`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00144118`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00144130`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00144158`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00144160`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00144168`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00144170`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00144180`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00144190`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00144198`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001441B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00144610`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001446D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001446E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001446E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001446F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001448B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00145818`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00145870`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001458C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00147908`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00147980`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00147A30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00147B20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00147BB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00147C40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00147CB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00147D20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00147E18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00147F10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00149778`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014ABE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014AC30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014AC50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014AC70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014ACB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014ACF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014AD28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014AD50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014ADA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014ADD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014AE28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014AE60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014AEA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014AF10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014AFB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014B0F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014B170`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014B1B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014B218`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014B290`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014DC40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014DC50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014EBB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014EBD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014EBF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014ECA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014F100`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0014F100()` | Matching | 100.00% | 8 |

### `_Unknown/func_0014F108`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014F138`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014F170`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014F1B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014F1E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014F210`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0014F898`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001511E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00151368`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001523E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00152460`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00152528`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001530E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001559A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00155E58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001560A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001561B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001562B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00156390`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001564B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00156510`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001565C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001566E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00156750`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00156950`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00156988`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015A488`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015AEC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015AF40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015AFE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015B028`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015BB00`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBERewardInterface::submit` | Matching | 100.00% | 8 |

### `_Unknown/func_0015BB08`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBERewardInterface::discard` | Matching | 100.00% | 8 |

### `_Unknown/func_0015BB10`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEInterface::writeToReplayFrame(cReplayFramePtr *)` | Matching | 100.00% | 8 |

### `_Unknown/func_0015BB18`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEInterface::readFromReplayFrame(cReplayFramePtr *)` | Matching | 100.00% | 8 |

### `_Unknown/func_0015BB20`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENewRaceInterface::purgeInterface` | Matching | 89.80% | 40 |

### `_Unknown/func_0015BB48`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENewRaceInterface::getNumberRiders(void) const` | Matching | 75.00% | 16 |

### `_Unknown/func_0015BB58`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENewRaceInterface::getNumberHumans(void) const` | Matching | 75.00% | 16 |

### `_Unknown/func_0015BB68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015BB78`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENewRaceInterface::getNumberMission(void) const` | Matching | 75.00% | 16 |

### `_Unknown/func_0015BB88`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENewRaceInterface::setRaceTime(int)` | Matching | 75.00% | 16 |

### `_Unknown/func_0015BB98`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENewRaceInterface::getRaceTime(void) const` | Matching | 75.00% | 16 |

### `_Unknown/func_0015BBA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015BBB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015BBC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015BBF0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENewRaceInterface::setNextLocationID(int)` | Matching | 99.50% | 8 |

### `_Unknown/func_0015BBF8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENewRaceInterface::getNextLocationID` | Matching | 99.50% | 8 |

### `_Unknown/func_0015BC00`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENewRaceInterface::isDebugBAMLocation` | Matching | 99.50% | 8 |

### `_Unknown/func_0015BC08`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENewRaceInterface::setDebugNonBAMLocation` | Matching | 99.50% | 8 |

### `_Unknown/func_0015BC10`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENewRaceInterface::setCmdLineTrack(char const *)` | Matching | 99.88% | 32 |

### `_Unknown/func_0015BC60`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENewRaceInterface::setNewRaceActive(bool)` | Matching | 74.75% | 16 |

### `_Unknown/func_0015BC70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015BC88`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENewPlayerInterface::purgeInterface` | Matching | 89.80% | 40 |

### `_Unknown/func_0015BCB0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENewPlayerInterface::setNewPlayerActive(bool)` | Matching | 74.75% | 16 |

### `_Unknown/func_0015BCC0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0015BCC0()` | Matching | 100.00% | 8 |

### `_Unknown/func_0015BCC8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0015BCC8()` | Matching | 100.00% | 8 |

### `_Unknown/func_0015BCD0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEMissionInterface::purgeInterface` | Matching | 89.80% | 40 |

### `_Unknown/func_0015BCF8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEMissionInterface::func_0015BCF8(void) const` | Matching | 100.00% | 8 |

### `_Unknown/func_0015BD00`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEMissionInterface::func_0015BD00(unsigned int)` | Matching | 100.00% | 8 |

### `_Unknown/func_0015BD08`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEMissionInterface::setMissionActive(bool)` | Matching | 74.75% | 16 |

### `_Unknown/func_0015BD18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015BD30`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::purgeInterface` | Matching | 89.80% | 40 |

### `_Unknown/func_0015BD58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015BE10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015BEC0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::setUseMetricUnits(bool)` | Matching | 100.00% | 40 |

### `_Unknown/func_0015BEE8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::setUseWidescreen(unsigned char)` | Matching | 100.00% | 40 |

### `_Unknown/func_0015BF10`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::setLanguage(unsigned char)` | Matching | 100.00% | 40 |

### `_Unknown/func_0015BF38`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::setBrightness(unsigned char)` | Matching | 100.00% | 40 |

### `_Unknown/func_0015BF60`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::setReplayOption(unsigned char)` | Matching | 100.00% | 40 |

### `_Unknown/func_0015BF88`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::getUseAutoLoad` | Matching | 100.00% | 8 |

### `_Unknown/func_0015BF90`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::getLanguage` | Matching | 83.33% | 24 |

### `_Unknown/func_0015BFA8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::setSoundMode(unsigned char)` | Matching | 90.00% | 40 |

### `_Unknown/func_0015BFD0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::setAudioMix(unsigned char)` | Matching | 100.00% | 40 |

### `_Unknown/func_0015BFF8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::setRadioBigVolume(unsigned char)` | Matching | 100.00% | 32 |

### `_Unknown/func_0015C018`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::setCharacterVolume(unsigned char)` | Matching | 90.00% | 40 |

### `_Unknown/func_0015C040`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::setSFXVolume(unsigned char)` | Matching | 90.00% | 40 |

### `_Unknown/func_0015C068`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::setUseArcadeSFX(bool)` | Matching | 100.00% | 40 |

### `_Unknown/func_0015C090`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::setUseDJSpeechSFX(bool)` | Matching | 100.00% | 40 |

### `_Unknown/func_0015C0B8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::setUseVOIP(bool)` | Matching | 100.00% | 40 |

### `_Unknown/func_0015C0E0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::getSoundMode` | Matching | 83.33% | 24 |

### `_Unknown/func_0015C0F8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::getAudioMix` | Matching | 83.33% | 24 |

### `_Unknown/func_0015C110`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::getRadioBigVolume` | Matching | 100.00% | 16 |

### `_Unknown/func_0015C120`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::getCharacterVolume` | Matching | 100.00% | 16 |

### `_Unknown/func_0015C130`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::getSFXVolume` | Matching | 83.33% | 24 |

### `_Unknown/func_0015C148`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::getUseArcadeSFX` | Matching | 100.00% | 16 |

### `_Unknown/func_0015C158`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::getUseDJSpeechSFX` | Matching | 83.33% | 24 |

### `_Unknown/func_0015C170`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::getUseVOIP` | Matching | 83.33% | 24 |

### `_Unknown/func_0015C188`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::setQuickKeyMessage(int, char const *)` | Matching | 91.67% | 48 |

### `_Unknown/func_0015C1B8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::setHUDDetail(int)` | Matching | 90.00% | 40 |

### `_Unknown/func_0015C1E0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::setVtDelta(int)` | Matching | 75.00% | 16 |

### `_Unknown/func_0015C1F0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::setHzDelta(int)` | Matching | 75.00% | 16 |

### `_Unknown/func_0015C200`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::setOptionActive(bool)` | Matching | 74.75% | 16 |

### `_Unknown/func_0015C210`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015C250`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::purgeInterface` | Matching | 89.80% | 40 |

### `_Unknown/func_0015C278`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::setIsNetworkGame(bool)` | Matching | 75.00% | 16 |

### `_Unknown/func_0015C288`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015C298`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::setIsRankedGame(bool)` | Matching | 75.00% | 16 |

### `_Unknown/func_0015C2A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015C2B8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::setIsHost(bool)` | Matching | 75.00% | 16 |

### `_Unknown/func_0015C2C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015C2D8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::setPort(int)` | Matching | 75.00% | 16 |

### `_Unknown/func_0015C2E8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::getPort(void) const` | Matching | 75.00% | 16 |

### `_Unknown/func_0015C2F8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::setLatency(float)` | Matching | 75.00% | 16 |

### `_Unknown/func_0015C308`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::getLatency(void) const` | Matching | 75.00% | 16 |

### `_Unknown/func_0015C318`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::setPlayerID(int)` | Matching | 75.00% | 16 |

### `_Unknown/func_0015C328`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::getPlayerID(void) const` | Matching | 75.00% | 16 |

### `_Unknown/func_0015C338`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::setHostName(char const *)` | Matching | 100.00% | 32 |

### `_Unknown/func_0015C358`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::getHostName(void) const` | Matching | 75.00% | 16 |

### `_Unknown/func_0015C368`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::setGameName(char const *)` | Matching | 100.00% | 32 |

### `_Unknown/func_0015C388`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::getGameName(void) const` | Matching | 75.00% | 16 |

### `_Unknown/func_0015C398`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::setPassword(char const *)` | Matching | 100.00% | 32 |

### `_Unknown/func_0015C3B8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::getPassword(void) const` | Matching | 75.00% | 16 |

### `_Unknown/func_0015C3C8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::setNetworkActive(bool)` | Matching | 74.75% | 16 |

### `_Unknown/func_0015C3D8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::func_0015C3D8(int)` | Matching | 75.00% | 16 |

### `_Unknown/func_0015C3E8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::func_0015C3E8(void) const` | Matching | 75.00% | 16 |

### `_Unknown/func_0015C3F8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::func_0015C3F8(int)` | Matching | 75.00% | 16 |

### `_Unknown/func_0015C408`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::func_0015C408(void) const` | Matching | 75.00% | 16 |

### `_Unknown/func_0015C418`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::func_0015C418(tUnknownNetworkRecord const &)` | Matching | 97.83% | 184 |

### `_Unknown/func_0015C4D0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::func_0015C4D0(void) const` | Matching | 75.00% | 16 |

### `_Unknown/func_0015C4E0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::func_0015C4E0(tUnknownNetworkRecord const &)` | Matching | 97.83% | 184 |

### `_Unknown/func_0015C598`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::func_0015C598(void) const` | Matching | 75.00% | 16 |

### `_Unknown/func_0015C5A8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::func_0015C5A8` | Matching | 75.00% | 16 |

### `_Unknown/func_0015C5B8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::func_0015C5B8` | Matching | 75.00% | 16 |

### `_Unknown/func_0015C5C8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::setOpponentAttributes(unsigned char const *)` | Matching | 100.00% | 56 |

### `_Unknown/func_0015C600`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::getOpponentAttributes(void) const` | Matching | 75.00% | 16 |

### `_Unknown/func_0015C610`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::getRankedGameCharacterLevel` | Matching | 100.00% | 8 |

### `_Unknown/func_0015C618`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::getOverallOpponentLevel(void) const` | Matching | 100.00% | 72 |

### `_Unknown/func_0015C660`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015C678`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEStatInterface::purgeInterface` | Matching | 89.80% | 40 |

### `_Unknown/func_0015C6A0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEStatInterface::setStatActive(bool)` | Matching | 74.75% | 16 |

### `_Unknown/func_0015C6B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015C6C8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0015C6C8()` | Matching | 100.00% | 8 |

### `_Unknown/func_0015C6D0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0015C6D0()` | Matching | 100.00% | 8 |

### `_Unknown/func_0015C6D8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0015C6D8()` | Matching | 100.00% | 8 |

### `_Unknown/func_0015C6E0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0015C6E0()` | Matching | 100.00% | 8 |

### `_Unknown/func_0015C6E8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEBAGTInterface::purgeInterface` | Matching | 89.80% | 40 |

### `_Unknown/func_0015C710`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEBAGTInterface::setBAGTActive(bool)` | Matching | 74.75% | 16 |

### `_Unknown/func_0015C720`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015C738`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEScoreInterface::purgeInterface` | Matching | 89.80% | 40 |

### `_Unknown/func_0015C760`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015C788`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015C7B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015C7C0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEScoreInterface::setScoreActive(bool)` | Matching | 74.75% | 16 |

### `_Unknown/func_0015C7D0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0015C7D0()` | Matching | 100.00% | 8 |

### `_Unknown/func_0015C7D8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0015C7D8()` | Matching | 100.00% | 8 |

### `_Unknown/func_0015C7E0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEAggressionInterface::purgeInterface` | Matching | 89.80% | 40 |

### `_Unknown/func_0015C808`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEAggressionInterface::setAggressionActive(bool)` | Matching | 74.75% | 16 |

### `_Unknown/func_0015C818`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015C8F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015C910`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015F568`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015F598`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015F5B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015F5F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015F610`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015F628`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015F640`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015F650`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015F668`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015F680`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015F690`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015F6A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015F6B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015F6C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015F6E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015F6F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015F700`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015F710`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015F720`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015F750`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015F760`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015F770`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015F780`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015F908`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015F918`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0015F928`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00160028`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00160130`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00160228`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001603F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00160438`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00160478`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001604A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001604B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001604B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001606D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00160760`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001607A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001607C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001607D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001607E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00160AE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00160B70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00160BB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00160BE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00160BF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00160BF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00160FD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00161060`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00161370`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001613D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001613E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001613F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00161630`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001616A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001616E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00161710`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00161720`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00161728`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00161848`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001622B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0016AD98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0016B150`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0016B180`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0016B7B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0016BC88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0016BCB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0016BCE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0016BD30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0016BDA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0016BDE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0016BE30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0016BE60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0016BE90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0016BEC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0016BEE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0016D238`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0016D260`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0016D320`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0016E1D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0016E560`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0016F068`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0016FBB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00170240`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001707B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00170D20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001765F8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001765F8()` | Matching | 100.00% | 8 |

### `_Unknown/func_00176710`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001767F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00176800`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00176890`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00176A28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00176A48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00176A68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00176AA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00176AD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00176AE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00176B10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00176CE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00176DD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00176DE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00176E10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00176FE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00177068`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001770A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001770D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001770E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00177110`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001772E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00177368`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001774C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00177520`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00177548`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00177558`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00177588`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00177610`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00177650`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00177E28`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00177E28()` | Matching | 100.00% | 8 |

### `_Unknown/func_00177E30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00177E50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00177E90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00177EB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00177EC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00177EF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00177FC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00178208`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001783E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00178520`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00178588`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001785B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001785C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001785F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00178758`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001787E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00178938`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001789E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00178B70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00178B98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00178BA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00178BB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00178E90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00178F18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00178F58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00179730`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00179730()` | Matching | 100.00% | 8 |

### `_Unknown/func_00179738`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00179758`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00179798`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00179FA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0017FDF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0017FE80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0017FEA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0017FEC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0017FEE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0017FF00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0017FF20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0017FF40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0017FF60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0017FF80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0017FFA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0017FFC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0017FFE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00180000`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00180020`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00180040`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00180060`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00180080`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001800A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001800C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001800E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00180100`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00180120`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00180140`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00180160`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00180180`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001801A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001801C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001801E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00180200`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00180220`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00180240`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00180260`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00180280`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001802A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001802C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001802E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00180300`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00180478`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00180498`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001804B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00180508`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001805D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00180618`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00180678`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001806D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00180768`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001807C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001807D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00180840`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001809B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00180A90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00180EF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00181090`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001859D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00185A18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00185A70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00185F40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001863B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001863E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00186478`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001864B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00186610`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00186708`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00186728`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00186748`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00186778`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001867A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00186950`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00186978`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00186998`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001869D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00186A08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00186B18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00186B48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00186BF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00186C98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00186D60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00186F40`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00186F40()` | Matching | 94.90% | 80 |

### `_Unknown/func_00186F90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00187148`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00187180`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001871A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00187230`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00187270`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00187318`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00187360`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001874E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00187580`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001876A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001877B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00187920`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00187A38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00187C10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00187C18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00187CB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0018EA98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0018EB40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00190858`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001912D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00191360`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001946A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00194A60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00194BF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00194DD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001952E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00195328`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00195498`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00195540`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001955B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001955E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00195600`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00195E58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00195EB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00195F70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0019F138`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0019F2D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0019F3E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0019F418`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0019F488`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0019F548`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0019F578`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0019F5E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0019F6A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0019F6C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0019F6F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0019F718`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0019F740`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0019F760`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0019F780`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0019F878`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0019FA78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0019FBE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0019FF00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001A0100`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001A0358`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001A03C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001A0420`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001A0498`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001A04C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001A0508`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001A0538`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001A0548`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001A0558`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001A0570`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001A0598`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001A0608`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001A06B0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEFlowState::purge` | Matching | 93.75% | 64 |

### `_Unknown/func_001A07C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001A16C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001A1CB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001A2E58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001A2F70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001A3050`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001A30F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001A3160`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001A3218`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001A3300`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001A3300()` | Matching | 100.00% | 8 |

### `_Unknown/func_001A3308`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001A33A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001A34A0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateMPCircuit::func_001A34A0(cUIThing *)` | Matching | 100.00% | 8 |

### `_Unknown/func_001A34A8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001A34A8()` | Matching | 100.00% | 8 |

### `_Unknown/func_001A34B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001A34B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001CAFC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001D5038`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001D5078`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001D50E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001D5138`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001D5240`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001D5280`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001D9BD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001D9CA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001D9D18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001D9D48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001D9E20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001D9E68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001D9F30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DA110`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DA238`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DA478`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DA4A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DA510`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateNetHelpPopup::func_001DA510(int, unsigned int, int)` | Matching | 100.00% | 24 |

### `_Unknown/func_001DA528`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateNetHelpPopup::func_001DA528(int)` | Matching | 100.00% | 8 |

### `_Unknown/func_001DA530`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateNetHelpPopup::func_001DA530(int, unsigned int)` | Matching | 100.00% | 16 |

### `_Unknown/func_001DA540`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DA580`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DA5E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DAAC8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `CreatePersonaMenu<cDebugLobbyScreen::OnCreatePersona>::CreatePersonaMenu(cDebugLobbyScreen::OnCreatePersona const &)` | Matching | 0.00% | 264 |

### `_Unknown/func_001DABD0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `DeletePersonaMenu<cDebugLobbyScreen::OnDeletePersona>::DeletePersonaMenu(cDebugLobbyScreen::OnDeletePersona const &)` | Matching | 0.00% | 232 |

### `_Unknown/func_001DAE20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DAF08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DB028`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DB148`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DB2B0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `AbortMenu<cDebugLobbyScreen::OnAbortChallenge>::AbortMenu(cDebugLobbyScreen::OnAbortChallenge const &)` | Matching | 0.00% | 128 |

### `_Unknown/func_001DB330`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DB418`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DB718`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DB778`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DB918`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DBC98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DC900`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DC940`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DC970`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DC978`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DC980`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DC990`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DC9D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DCA40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DCA80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DCAC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DCAF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DCB60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DCB68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DCB70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DCB90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DCBB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DCBB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DCBC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DCBC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DCBD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DCBD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DCC08`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUILocaleInterface::setDisplayMode(char)` | Matching | 100.00% | 48 |

### `_Unknown/func_001DCC38`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUILocaleInterface::setLanguage(char)` | Matching | 100.00% | 8 |

### `_Unknown/func_001DCC40`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUILocaleInterface::tAttrLocale::tAttrLocale(void)` | Matching | 83.33% | 24 |

### `_Unknown/func_001DCC58`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUILocaleInterface::getStringByHash(unsigned int)` | Matching | 100.00% | 8 |

### `_Unknown/func_001DCC60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DCC78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DCCA8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001DCCA8()` | Matching | 100.00% | 8 |

### `_Unknown/func_001DCCB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DCCB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DCCC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DCCC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DCCF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DCEA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DCFC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD060`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD0C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD2F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD440`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD508`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD530`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD560`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD568`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD570`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD578`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD580`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `tAttrScreen::tAttrScreen(void)` | Matching | 100.00% | 24 |

### `_Unknown/func_001DD598`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD5B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD648`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD650`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD658`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD660`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD668`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD670`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD690`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD6A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD6E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD718`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD750`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD778`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD800`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD840`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD868`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD890`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD898`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD8A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD8C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD8F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD918`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001DD918()` | Matching | 100.00% | 8 |

### `_Unknown/func_001DD920`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD928`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD930`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD938`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD940`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD948`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD9B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD9B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD9C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD9C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD9D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD9D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD9E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD9E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD9F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DD9F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDA00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDA08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDA10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDA18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDA20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDA28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDA78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDAC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDB18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDB68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDBB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDBC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDBC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDBD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDC20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDC28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDC30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDC38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDC40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDC48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDCB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDCC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDCC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDCE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDD08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDD28`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEMemCard::isSavePressed` | Matching | 74.75% | 16 |

### `_Unknown/func_001DDD38`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEMemCard::isLoadPressed` | Matching | 74.75% | 16 |

### `_Unknown/func_001DDD48`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEMemCard::isDeletePressed` | Matching | 74.75% | 16 |

### `_Unknown/func_001DDD58`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEMemCard::isCancelPressed` | Matching | 99.75% | 16 |

### `_Unknown/func_001DDD68`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEMemCard::isOWPressed` | Matching | 74.75% | 16 |

### `_Unknown/func_001DDD78`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEMemCard::isDeviceSelected` | Matching | 74.75% | 16 |

### `_Unknown/func_001DDD88`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEMemCard::isNextMCPressed` | Matching | 99.75% | 16 |

### `_Unknown/func_001DDD98`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEMemCard::isPrevMCPressed` | Matching | 99.75% | 16 |

### `_Unknown/func_001DDDA8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEMemCard::isFormatPressed` | Matching | 74.75% | 16 |

### `_Unknown/func_001DDDB8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEMemCard::callbackIsRetryPressed` | Matching | 99.75% | 16 |

### `_Unknown/func_001DDDC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDDD8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEMemCard::onCreateScreen` | Matching | 100.00% | 8 |

### `_Unknown/func_001DDDE0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEMemCard::onMenuGainFocus(cUIGroup *)` | Matching | 100.00% | 8 |

### `_Unknown/func_001DDDE8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEMemCard::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 100.00% | 8 |

### `_Unknown/func_001DDDF0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEMemCard::displayStatus` | Matching | 100.00% | 8 |

### `_Unknown/func_001DDDF8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEMemCard::updateDone` | Matching | 100.00% | 8 |

### `_Unknown/func_001DDE00`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEMemCard::hideActionButtons(bool)` | Matching | 100.00% | 8 |

### `_Unknown/func_001DDE08`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEMemCard::hideDeleteButton(bool)` | Matching | 100.00% | 8 |

### `_Unknown/func_001DDE10`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEMemCard::hideMainButton(bool, bool)` | Matching | 100.00% | 8 |

### `_Unknown/func_001DDE18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDE78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDEB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDEE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDEE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDF20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDF48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDF80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDFA8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateOptionsGame::onLoseFocus(cUIState *)` | Matching | 100.00% | 8 |

### `_Unknown/func_001DDFB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DDFE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE010`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateOptionsSound::onLoseFocus(cUIState *)` | Matching | 100.00% | 8 |

### `_Unknown/func_001DE018`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE050`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE078`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateOptionsHUD::onLoseFocus(cUIState *)` | Matching | 100.00% | 8 |

### `_Unknown/func_001DE080`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE0C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE0E8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateOptionsController::onLoseFocus(cUIState *)` | Matching | 100.00% | 8 |

### `_Unknown/func_001DE0F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE128`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE150`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE178`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE1B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE1F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE218`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE240`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE280`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE288`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE2E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE2E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE308`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE310`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE318`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE320`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE328`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE330`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE338`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE340`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE348`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE350`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE378`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE3A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE3C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE3F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE418`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE440`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE448`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE450`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE458`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE460`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE468`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE470`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE498`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE4B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE4E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE528`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE550`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001DE550()` | Matching | 100.00% | 8 |

### `_Unknown/func_001DE558`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE590`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE5C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE5F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE628`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE668`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE690`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE6F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE728`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE750`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE788`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE7B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE860`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE868`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateNet::func_001DE868(cUIState *)` | Matching | 100.00% | 8 |

### `_Unknown/func_001DE870`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateNet::func_001DE870` | Matching | 100.00% | 8 |

### `_Unknown/func_001DE878`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE890`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE8A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE8A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE8C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE908`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUnknownFEStateNet46B6F8::func_001DE870` | Matching | 100.00% | 8 |

### `_Unknown/func_001DE910`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUnknownFEStateNet46B6F8::updateSkip` | Matching | 100.00% | 8 |

### `_Unknown/func_001DE918`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE940`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001DE940()` | Matching | 100.00% | 8 |

### `_Unknown/func_001DE948`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001DE948()` | Matching | 100.00% | 8 |

### `_Unknown/func_001DE950`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE990`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE9C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE9F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DE9F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DEA20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DEA80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DEAA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DEB50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DEB58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DEB80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DEB88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DEC68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DEDE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DEE10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF028`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF378`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF380`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF3B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF3E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF418`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF470`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF4E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF578`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001DF578()` | Matching | 100.00% | 8 |

### `_Unknown/func_001DF580`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF5C0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateChatRoom::onMenuGainFocus(cUIGroup *)` | Matching | 100.00% | 8 |

### `_Unknown/func_001DF5C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF608`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF630`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF638`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF678`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF6A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF6A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF6E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF710`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF750`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF778`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF780`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF7C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF828`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF878`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF8E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF8E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF8F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF8F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF900`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF960`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF988`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF990`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF998`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF9A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF9A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF9B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF9C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF9C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF9D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DF9D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFA10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFA70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFA78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFA88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFA90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFAA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFAA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFAB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFAC0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001DFAC0()` | Matching | 100.00% | 8 |

### `_Unknown/func_001DFAC8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001DFAC8()` | Matching | 100.00% | 8 |

### `_Unknown/func_001DFAD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFAD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFAE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFAE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFAF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFB28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFB88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFB98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFBB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFBB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFBC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFBF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFC58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFC68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFC80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFC88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFC90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFCC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFD28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFD38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFD50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFD58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFD60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFD98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFDF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFE08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFE20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFE28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFE30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFE68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFEC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFED8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFEF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFEF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFF00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFF38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFF98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFFA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFFC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFFC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001DFFD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0008`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0010`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0018`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0020`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateVideoPlayer::onGainTransition(bool)` | Matching | 100.00% | 8 |

### `_Unknown/func_001E0028`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateVideoPlayer::onLoseTransition` | Matching | 100.00% | 8 |

### `_Unknown/func_001E0030`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0038`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0040`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0048`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0098`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E00D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E00E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0110`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0130`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0178`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E01B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E01D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0210`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0268`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E02A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E02C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E02D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E03F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0470`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E04F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0500`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0508`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0510`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0570`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0578`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E05D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0648`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0740`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0770`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001E0770()` | Matching | 100.00% | 8 |

### `_Unknown/func_001E0778`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001E0778()` | Matching | 100.00% | 8 |

### `_Unknown/func_001E0780`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVSound::~cOVSound(void)` | Matching | 100.00% | 48 |

### `_Unknown/func_001E07B0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001E07B0()` | Matching | 100.00% | 8 |

### `_Unknown/func_001E07B8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001E07B8()` | Matching | 100.00% | 8 |

### `_Unknown/func_001E07C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E07F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0820`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0858`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0880`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E08D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E08D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0918`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0940`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0948`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001E0948()` | Matching | 100.00% | 8 |

### `_Unknown/func_001E0950`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E09A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0A00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0A08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0A50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0AB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0AC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0B00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0B28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0BA0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001E0BA0()` | Matching | 100.00% | 8 |

### `_Unknown/func_001E0BA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0BB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0C10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0C18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0C20`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001E0C20()` | Matching | 100.00% | 8 |

### `_Unknown/func_001E0C28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0C30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0C78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0C80`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateAuthDNASError::updateSkip` | Matching | 100.00% | 8 |

### `_Unknown/func_001E0C88`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateAuthDNASError::func_001DE870` | Matching | 100.00% | 8 |

### `_Unknown/func_001E0C90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0C98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0CA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0CF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0D60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0D68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0DA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0DD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0DD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0E18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0E40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0E48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0E88`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001E0E88()` | Matching | 100.00% | 8 |

### `_Unknown/func_001E0E90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0E98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0EC0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001E0EC0()` | Matching | 100.00% | 8 |

### `_Unknown/func_001E0EC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0EF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0EF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0F30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0F58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0F60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0FB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0FC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E0FF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1040`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1048`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1078`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001E1078()` | Matching | 100.00% | 8 |

### `_Unknown/func_001E1080`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001E1080()` | Matching | 100.00% | 8 |

### `_Unknown/func_001E1088`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001E1088()` | Matching | 100.00% | 8 |

### `_Unknown/func_001E1090`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E10B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E10E8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001E10E8()` | Matching | 100.00% | 8 |

### `_Unknown/func_001E10F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E10F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1100`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1108`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1138`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1140`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1148`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1150`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1158`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1160`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1168`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1170`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1178`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1180`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1188`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1190`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1198`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E11A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E11A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E11B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E11B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E11C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E11C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E11D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E11D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E11E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E11E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E11F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E11F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1200`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1208`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1210`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1218`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1220`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1228`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1230`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1238`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1240`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1248`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1258`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1268`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1278`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1280`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1288`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1290`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1298`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E12A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E12A8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001E12A8()` | Matching | 100.00% | 8 |

### `_Unknown/func_001E12B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E12D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E12F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1450`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001E1450()` | Matching | 100.00% | 8 |

### `_Unknown/func_001E1458`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E14C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1548`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001E1548()` | Matching | 100.00% | 8 |

### `_Unknown/func_001E1550`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1A30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1AD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1C10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1DD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E1EB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E20D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E2220`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E2370`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E2428`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E2518`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E2578`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E25D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E2648`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E2828`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E2A08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E2B38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E2BB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E2C60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E2C80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E2D58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E2D98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E2DC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E2E80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E2EA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E2FE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E3100`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E31B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E3268`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E32C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E3388`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E33E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E3408`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001E3408()` | Matching | 95.45% | 88 |

### `_Unknown/func_001E3460`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E34D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E3510`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E3570`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E35F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E3620`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E3650`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E3680`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E3760`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E38B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E3AC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E3C00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E3D58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E3E30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E3EC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E4168`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E4200`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E4458`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E4578`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E4610`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E4658`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E4758`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E4840`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E4878`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E48B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E4B80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E4C78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E4F70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E50C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E5148`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E51D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E5248`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E52B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E52D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E52F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E5428`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E55D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E5638`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E5780`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E5800`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E58E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E5A18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E5AA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E5B80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E64A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E64C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E65B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E6630`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E6640`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E6668`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E6718`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E7558`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E75D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E7920`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001E7920()` | Matching | 100.00% | 8 |

### `_Unknown/func_001E7928`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E7AA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E7B78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E7B88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E7BB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E8098`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E8160`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E81B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E81D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E8200`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E87B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E8880`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E88D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E88F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E8920`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E8E70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E8E90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E8E98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E8EA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E8ED0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E8F00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E8FC0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001E8FC0()` | Matching | 100.00% | 8 |

### `_Unknown/func_001E8FC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E9130`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E91A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E91D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E91F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E9220`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E9290`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001E92A8`

0 matching, 1 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `splitTextPictLine(tTextPictLine*)` | Partial | 98.03% | 568 |

### `_Unknown/func_001E95A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F10F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F1190`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F1338`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F14B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F16C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F1B30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F1E28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F22E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F25E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F2AA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F2DB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F3188`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F31E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F36C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F36D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F3700`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F3FF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F4108`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F4380`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F43D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F4400`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F4728`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F49D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F49F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F4A38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F4A60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F4A90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F4C30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F5300`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F54A8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001F54A8()` | Matching | 100.00% | 8 |

### `_Unknown/func_001F54B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F55C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F55E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F5618`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F5650`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F5A38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F60E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F6490`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F6840`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F6EE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F6F30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F76B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F7738`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F7770`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F77F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F7800`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001F7958`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001FDB78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001FDB88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001FDBF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001FDC30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001FDE60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001FDF00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001FDF40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001FE4A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001FE5B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001FE648`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001FE6E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001FE8F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001FE968`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001FE9A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001FEC40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001FEC60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001FECA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001FF170`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001FF278`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001FF310`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_001FF3B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00200288`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0020E9A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0020EB08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0020EB50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0020EC18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0020ED20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0020EDA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0020FB40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002105B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002105D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00210608`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00210618`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00210820`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002108F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00210940`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00210B58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00210BD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00210D20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00210DD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00210DF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00210F40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00210FA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00212208`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState_AUTOSAVE::onUpdate` | Matching | 99.98% | 216 |

### `_Unknown/func_002122E0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState_AUTOSAVE::onInputBegin(cUIInput *)` | Matching | 100.00% | 8 |

### `_Unknown/func_002124C8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState_AUTOSAVE::updateDone` | Matching | 100.00% | 64 |

### `_Unknown/func_00212508`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00212680`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002126C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00212728`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00212788`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002127E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021C640`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021C678`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021C708`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021C730`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021C798`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021C7C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021C828`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021C848`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021C898`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021C900`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021C928`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021C950`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021C9C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021C9E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021CA10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021CA38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021CA60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021CA88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021CAA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021CAE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021CB08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021CB40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021CB68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021CB90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021CB98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021ED48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021F338`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021F660`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021F9B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0021FD38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002200C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002204A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00220AD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00220D38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00220D98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00220DD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00220DF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00220E30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00220E58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00220E90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00220EE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00220F48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00220FA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221040`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002210A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221110`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221160`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002211C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221228`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221298`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002212C0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002212C0()` | Matching | 100.00% | 8 |

### `_Unknown/func_002212C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221350`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221408`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221468`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002214D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002214F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221558`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002215F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221658`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002216C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002216F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221758`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002217C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002217F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221858`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002218C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002218F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221958`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002219C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002219F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221A58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221AC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221AF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221B58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221BC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221C18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221C80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221CE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221D88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221DB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221DF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221E18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221E80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221EA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221F10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221F38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221FA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00221FC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00222030`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00222058`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00222098`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002220C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00222100`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00222160`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002221C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002223C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002223E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00222428`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00222448`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00229BA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00229E20`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00229E20(void*, cReplayFramePtr*)` | Matching | 92.86% | 56 |

### `_Unknown/func_00229E58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00229F30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00229F80`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00229F80()` | Matching | 100.00% | 8 |

### `_Unknown/func_00229F88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00229FC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0022A128`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0022A270`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0022A368`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0022A408`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0022A4A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0022A5A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0022A698`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0022A770`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0022A830`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0022ADD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0022C078`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0022C1B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0022C3B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0022C410`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0022C620`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0022C708`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0022C790`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0022C830`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00231B50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002338C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00233930`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002339F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00233A70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00233AD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00233AF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00233B28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00233B60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00233B88`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00233B88()` | Matching | 100.00% | 8 |

### `_Unknown/func_00233B90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00233BB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00233BD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00233BF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00233C10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00233C50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00233CD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00234008`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002340B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00234120`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00234188`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002341D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002343B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00234750`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00234910`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00234990`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00234A30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00234DE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00234E00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00234E20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00234EB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00234ED8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00234EF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00235990`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00235A18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00235AA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00235CC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00235F20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00235F48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00235FD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236058`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236198`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002361C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002361E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236208`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236250`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236418`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236728`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002367C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236868`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002368A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236960`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236AF0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00236AF0()` | Matching | 100.00% | 8 |

### `_Unknown/func_00236AF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236B18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236B38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236B70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236B90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236BB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236C48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236C88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236CD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236D60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236D80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236DA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236E60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236EA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236EC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236EE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236F08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236F40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236F90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236FA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236FC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00236FE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00237030`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00237038`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00237060`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002373B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00237948`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00237948()` | Matching | 100.00% | 8 |

### `_Unknown/func_00237950`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002379C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00237A98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00237B28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00237BE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00238D30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00238DA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00239938`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00239AA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0023C618`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0023C770`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002425C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00242978`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002429B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00242D50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00242D90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00242DF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00242E58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00242EB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00243838`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002438B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002438E0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002438E0()` | Matching | 100.00% | 8 |

### `_Unknown/func_002438E8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002438E8()` | Matching | 100.00% | 8 |

### `_Unknown/func_00243950`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00243958`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00243960`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00243968`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00243970`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00243978`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00243980`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00243990`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002439A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002439A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002439B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002439B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002439C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002439C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002439D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002439D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002439E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002439E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002439F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00243A00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00243A10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00243A38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00243A40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00243A70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00243AB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00243AD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00243AE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00243B18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00243B50`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cStartScreen::~cStartScreen(void)` | Matching | 100.00% | 48 |

### `_Unknown/func_00243B80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00243BB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00243BF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00243C00`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFELoadScreen::~cFELoadScreen(void)` | Matching | 100.00% | 48 |

### `_Unknown/func_00243C30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00243C70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00243F50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00243F80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00243FC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00243FF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00244028`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00244058`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00244060`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00244090`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002440C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002440F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00244128`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00244160`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00244190`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002441C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002441F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00244230`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00244230()` | Matching | 100.00% | 8 |

### `_Unknown/func_00244238`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00244238()` | Matching | 100.00% | 8 |

### `_Unknown/func_00244A38`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00244A38()` | Matching | 100.00% | 8 |

### `_Unknown/func_00244A40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00244B48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00244E60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00245118`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00245140`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00245168`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002451B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00245228`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00245248`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002452D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002453E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002453F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00245418`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002454F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00245600`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00245628`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00245690`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00245690()` | Matching | 100.00% | 8 |

### `_Unknown/func_00245698`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00245708`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00245730`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002458B0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002458B0()` | Matching | 100.00% | 8 |

### `_Unknown/func_002458B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00245928`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00245AE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00245B50`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00245B50()` | Matching | 100.00% | 8 |

### `_Unknown/func_00245B58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00245C60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00245D28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00245DB8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00245DB8()` | Matching | 100.00% | 8 |

### `_Unknown/func_00245DC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00245E30`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGameModeMan::cmpScores(void const *, void const *)` | Matching | 94.44% | 72 |

### `_Unknown/func_00245E78`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGameModeMan::cmpTimes(void const *, void const *)` | Matching | 94.44% | 72 |

### `_Unknown/func_00245EC0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGameModeMan::cmpRanks(void const *, void const *)` | Matching | 93.75% | 64 |

### `_Unknown/func_00245F00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00245F30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00245F50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00246098`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002461E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00246268`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00246278`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002464E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00246CF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00247E20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00247E40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002516F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00251998`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00251A08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00251A80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00251AC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00251B50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00251BB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00251C38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00251CF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00251CF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00251D00`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00251D00()` | Matching | 100.00% | 8 |

### `_Unknown/func_00252248`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002522B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002523A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002523D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002525F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00252648`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00252650`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00252658`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00252660`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00252688`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002526B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00252718`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00252960`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00252A10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00252F80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00252FC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00252FF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00253018`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00253040`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00253070`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002530A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002530D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00253100`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00253170`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00253230`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002532B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00253368`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00256088`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002560B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00256188`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002561B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002561E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00256228`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00256250`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00256250()` | Matching | 100.00% | 8 |

### `_Unknown/func_00256258`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002562D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00256A00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00256A58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00256AA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00256BA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00256BD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00258988`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00258A48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00258BC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00258C00`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGameComm::func_00258C00` | Matching | 100.00% | 80 |

### `_Unknown/func_00258C50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00258CB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00258F20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002668E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00266B80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00266BA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00266D58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00266DF8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00266DF8(void*)` | Matching | 100.00% | 56 |

### `_Unknown/func_00266E30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00266E88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00266ED0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00266F08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00266F38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00266F58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00266F90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00266FC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00267000`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00267068`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002670C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00267128`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002672C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00267468`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00267D88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00267D90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00267DA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00267DA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00267DC8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00267DC8()` | Matching | 100.00% | 8 |

### `_Unknown/func_00267DD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00267DD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00267DE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00267DF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00267DF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00267E10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00267E18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00267E98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00267EC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00267F28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00267F58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00267FB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00267FE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00268048`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002680A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00268158`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00268210`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00268240`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00268308`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00268398`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002683F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00268460`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002684C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00268588`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00268658`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00268688`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002686F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00268720`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00268790`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002687C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002688E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00268950`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002689B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00268A80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00268A88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00268EA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00268EC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00268EF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00269008`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002690C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00269188`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00269240`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00269300`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002693C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00269478`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00269538`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00269608`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002696F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002697D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00269890`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00269948`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00269A18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00269AE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00269B90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00269C40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00269CF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00269DA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00269DC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00269E20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00269E40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00269EA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00269EC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00269ED8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00269F18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0026A000`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0026A068`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0026A070`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0026A090`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0026A0B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0026A138`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0026A428`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0026A638`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0026A920`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0026A970`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00270E68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00270ED8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00270EF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00270F18`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00270F18()` | Matching | 100.00% | 8 |

### `_Unknown/func_00270F20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00270F78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00280458`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00280520`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00280548`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00280560`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00280640`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00280730`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002807B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002808D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002808E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00281000`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00282F00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00282F30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002831B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00283BE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00283C30`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCircularBuffer<5, tNISListEntry>::cCircularBuffer(void)` | Matching | 0.00% | 40 |

### `_Unknown/func_00283D70`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCircularBuffer<5, tNISListEntry>::operator[](int)` | Matching | 0.00% | 48 |

### `_Unknown/func_00283E60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002847A8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002847A8()` | Matching | 100.00% | 8 |

### `_Unknown/func_002847B0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002847B0()` | Matching | 100.00% | 8 |

### `_Unknown/func_002847B8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002847B8()` | Matching | 100.00% | 8 |

### `_Unknown/func_002847C0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002847C0()` | Matching | 100.00% | 8 |

### `_Unknown/func_002847C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002847D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002847D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002847E8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002847E8()` | Matching | 100.00% | 8 |

### `_Unknown/func_002847F0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002847F0()` | Matching | 100.00% | 8 |

### `_Unknown/func_002847F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284800`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00284800()` | Matching | 100.00% | 8 |

### `_Unknown/func_00284808`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00284808()` | Matching | 100.00% | 8 |

### `_Unknown/func_00284810`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284818`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284820`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284828`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00284828()` | Matching | 100.00% | 8 |

### `_Unknown/func_00284830`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00284830()` | Matching | 100.00% | 8 |

### `_Unknown/func_00284838`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00284838()` | Matching | 100.00% | 8 |

### `_Unknown/func_00284840`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00284840()` | Matching | 100.00% | 8 |

### `_Unknown/func_00284848`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00284848()` | Matching | 100.00% | 8 |

### `_Unknown/func_00284850`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284858`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284860`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284868`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284878`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00284878()` | Matching | 100.00% | 8 |

### `_Unknown/func_00284880`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00284880()` | Matching | 100.00% | 8 |

### `_Unknown/func_00284888`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284890`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284898`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002848D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284940`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284948`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002849B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002849C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002849C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002849D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002849E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002849F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002849F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284A48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284A50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284A58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284A60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284A68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284A70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284A78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284A80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284A98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284AA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284AA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284AC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284AD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284AD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284AE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284B50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284B58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284B60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284B68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284B70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284B78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00284B80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00289D60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00289DC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00289DE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0028AAF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0028B0F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0028B230`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0028B240`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0028BF78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0028C2D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0028C430`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0028C8C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0028C8C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0028FC38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0028FC58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0028FEA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00290018`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00290358`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002906B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00290B58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00290C10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00290C40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00290CC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00290F58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00290FD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002910E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002913D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00291430`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00291430()` | Matching | 100.00% | 8 |

### `_Unknown/func_00291438`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002917B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00292B48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00292CB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00292DA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00292EF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00293018`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00293168`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00293290`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00293350`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00293410`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002934D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00293538`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00293740`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00293948`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00293B50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00293B70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00293B90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00293BB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00293DC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00293FC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00294678`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002947B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00294860`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00294880`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00294F78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00295028`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00295208`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00295628`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00295950`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00295CC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00296088`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002961F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00296308`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00296308()` | Matching | 100.00% | 8 |

### `_Unknown/func_00296E18`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSSXAudio::HandleWipeoutSlide(cBankMonitorInstance *, float)` | Matching | 100.00% | 8 |

### `_Unknown/func_00297430`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSSXAudio::HandleWipeoutTumble(cBankMonitorInstance *, float)` | Matching | 100.00% | 8 |

### `_Unknown/func_00297498`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00297498()` | Matching | 100.00% | 8 |

### `_Unknown/func_002974A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00297950`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00297EB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00297F70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00297FA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002980B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002989A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00298D88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00298D90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002992D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00299368`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00299638`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002997B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00299E28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0029A530`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0029A7D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0029AB08`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSSXAudio::BoostBar(cRider *, float, float)` | Matching | 92.86% | 56 |

### `_Unknown/func_0029AB40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0029B0E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0029B430`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0029B738`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0029B7E0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSSXAudio::func_0029B7E0(cRider *)` | Matching | 100.00% | 56 |

### `_Unknown/func_0029B960`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSSXAudio::SwapBankStopped(char *)` | Matching | 100.00% | 8 |

### `_Unknown/func_0029C7B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0029CCA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0029D290`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0029D370`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0029D610`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0029D678`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0029D6D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0029D6E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0029D8E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0029DBB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0029E438`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0029E4A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0029E560`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0029E560()` | Matching | 100.00% | 8 |

### `_Unknown/func_0029E568`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0029E568()` | Matching | 100.00% | 8 |

### `_Unknown/func_0029E570`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0029E570()` | Matching | 100.00% | 8 |

### `_Unknown/func_0029ED18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0029ED90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0029EEE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0029F000`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0029F088`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A4B68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A77A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A77C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A77F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A7890`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A78E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A78F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A79C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A7A20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A7A90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A7B08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A7BF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A7C68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A7CF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A7DA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A7E60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A7EA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A7EF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A7F90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A7FF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A8070`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A80D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A8450`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A86B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A8B28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A97C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002A9988`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AB200`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AB478`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AB828`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AB8E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AB958`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002ADD78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002ADDA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002ADDE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002ADFB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002ADFC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AE000`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AE020`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AE048`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AE100`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AE138`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AE188`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AE1B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AE1F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AE230`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AE290`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AE298`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AE328`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AE3A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AE478`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AE4C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AE690`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AE768`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AE7A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AE9F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AEA38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AEAA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AEB40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AEBD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AEC28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AEC58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AEFA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AF2F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AF370`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AF3B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AF3F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AF428`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AF480`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AF4B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AF4E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AF580`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AF608`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AF6C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AF7A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AF838`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002AF8A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B1758`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B1780`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B1A70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B4AF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B83B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B83F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B8818`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B9138`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B9140`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B9D40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B9D58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B9D70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B9D88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B9D98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B9DA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B9DA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B9DB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B9DE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B9DF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B9E00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B9E08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B9E10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B9E18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B9E20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B9E70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B9E90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B9EB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B9EC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B9EE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B9F08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B9F88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002B9FF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BA208`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BA448`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BA6B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BA920`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BAC30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BAC60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BAC68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BAC70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BAC90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BACB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BACC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BACC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BACD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BACE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BACE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BACF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BACF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BAD00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BAD30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BAD48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BAD50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BAD58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BAD60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BAD68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BAD70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BAD78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BAD80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BAD98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BADA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BADA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BADB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BADB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BADC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BADC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BADD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BAEE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BB6B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BB6E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BB928`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BBBF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BBC38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC4E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC500`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC508`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC510`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC518`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC520`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC528`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC530`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC538`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC540`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC548`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC550`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC558`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC560`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC568`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC570`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC578`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC580`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC588`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC590`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC598`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC5A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC5A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC5B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC5B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC5C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC5C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC5D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC5D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC5E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC5E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC5F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC5F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC600`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC608`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC610`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC618`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC620`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC628`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC630`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC638`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC640`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC648`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC650`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC658`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC660`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC668`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC670`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC678`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC680`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC688`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC690`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC698`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC6A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC6A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC6B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC6B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC6C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC6C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC6D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC6D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC6E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC6E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002BC6F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002C2088`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002C2178`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002C2200`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002C2200()` | Matching | 100.00% | 8 |

### `_Unknown/func_002C2208`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002C2208()` | Matching | 100.00% | 8 |

### `_Unknown/func_002C2210`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002C2268`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002C2338`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002C2430`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002C25B8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002C25B8(unsigned short*, const unsigned short*, int)` | Matching | 93.75% | 64 |

### `_Unknown/func_002C25F8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002C25F8(unsigned short*, const char*, int)` | Matching | 94.44% | 72 |

### `_Unknown/func_002C2640`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002C2640(char*, const unsigned short*, int)` | Matching | 94.44% | 72 |

### `_Unknown/func_002C2688`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002C2688(unsigned short*, const unsigned short*)` | Matching | 100.00% | 72 |

### `_Unknown/func_002C2868`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002C2868(char*)` | Matching | 92.86% | 56 |

### `_Unknown/func_002C28A0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002C28A0()` | Matching | 87.50% | 32 |

### `_Unknown/func_002C28C0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002C28C0(const char*, int, int)` | Matching | 92.14% | 56 |

### `_Unknown/func_002C28F8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002C28F8(void*)` | Matching | 100.00% | 32 |

### `_Unknown/func_002C2918`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002C2918(void*, const void*, int)` | Matching | 100.00% | 40 |

### `_Unknown/func_002C2940`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002C29D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002C2AA8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002C2AA8(void**)` | Matching | 95.83% | 96 |

### `_Unknown/func_002C2B08`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002C2B08(int)` | Matching | 87.50% | 32 |

### `_Unknown/func_002C2B28`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002C2B28()` | Matching | 99.38% | 64 |

### `_Unknown/func_002C2B68`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002C2B68(MUTEX*)` | Matching | 91.67% | 48 |

### `_Unknown/func_002C2B98`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002C2B98(MUTEX*)` | Matching | 87.50% | 32 |

### `_Unknown/func_002C2BB8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002C2BB8(MUTEX*)` | Matching | 87.50% | 32 |

### `_Unknown/func_002C2BD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002C2D30`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002C2D30(const char*, int, int)` | Matching | 92.14% | 56 |

### `_Unknown/func_002C2D68`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002C2D68(void*)` | Matching | 100.00% | 32 |

### `_Unknown/func_002C2D88`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002C2D88(void*, const void*, int)` | Matching | 100.00% | 40 |

### `_Unknown/func_002C2DB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002C2E40`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002C2E40(const unsigned short*)` | Matching | 92.86% | 56 |

### `_Unknown/func_002C2E78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002C4198`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2MemCard::GetDir(unsigned short const *)` | Matching | 100.00% | 64 |

### `_Unknown/func_002C41D8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2MemCard::GetDir(char const *)` | Matching | 92.86% | 56 |

### `_Unknown/func_002D18B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D1928`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D1CF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D1D10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D2058`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D20F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D2100`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D2138`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002D2138()` | Matching | 100.00% | 8 |

### `_Unknown/func_002D2140`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002D2140()` | Matching | 100.00% | 8 |

### `_Unknown/func_002D2148`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D2160`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D2178`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D2190`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D21A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D21C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D21D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D2210`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D2248`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D22A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D2308`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D2368`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D23C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D23E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D2478`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D2628`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D2690`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D26F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D2790`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D2948`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D2988`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3788`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D37B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D37C0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002D37C0()` | Matching | 100.00% | 8 |

### `_Unknown/func_002D37C8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002D37C8()` | Matching | 100.00% | 8 |

### `_Unknown/func_002D37D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D37D8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2MemCard::GetDevice` | Matching | 100.00% | 8 |

### `_Unknown/func_002D3810`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2MemCard::IsAvailable` | Matching | 91.67% | 48 |

### `_Unknown/func_002D3840`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D38F0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2MemCard::IsFormatted` | Matching | 91.67% | 48 |

### `_Unknown/func_002D3920`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2MemCard::IsWrongDevice` | Matching | 100.00% | 8 |

### `_Unknown/func_002D3928`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2MemCard::IsWrongDevice(int)` | Matching | 100.00% | 8 |

### `_Unknown/func_002D3930`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2MemCard::CardChanged` | Matching | 87.50% | 32 |

### `_Unknown/func_002D3970`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2MemCard::GetMaxFiles` | Matching | 100.00% | 8 |

### `_Unknown/func_002D3978`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2MemCard::GetMaxDevices` | Matching | 100.00% | 8 |

### `_Unknown/func_002D3980`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2MemCard::GetDeviceNameRaw(int, unsigned short *, int)` | Matching | 100.00% | 40 |

### `_Unknown/func_002D39A8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2MemCard::HasCustomDeviceName` | Matching | 100.00% | 8 |

### `_Unknown/func_002D39B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D39B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D39D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D39E0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002D39E0()` | Matching | 100.00% | 8 |

### `_Unknown/func_002D39E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D39F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3A00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3A08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3A10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3A18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3A20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3A28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3A38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3A40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3A48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3A58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3A68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3A88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3A90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3A98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3AB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3AC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3AD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3AD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3AE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3B00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3B08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3B10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3B30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3B38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3B58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3B60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3B68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3B70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3B78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3B80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3BA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3BA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3BB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3BD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3BD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3BE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3C00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3C20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3C28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3C30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3C50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3C58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3C60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3C80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3C88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3C98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3CA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3CB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3CE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3D00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3D08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3D18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3D20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3D40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3D70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3D90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3DF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3E18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3EA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3EA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3EC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3F48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3F50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3F70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3F78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D3FD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D4008`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D4030`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D4060`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D4080`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D40C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D48D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D4BE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D4C08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002D5048`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002DA1C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002DAA78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002DABC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002DB478`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002DBF80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002DBF98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002DC168`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002DC190`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002DC7B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002DE398`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002DE4A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002DF1C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002DF3B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002DF448`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002DF4D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002DF920`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002DFE88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E02B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E0EE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E10B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E1120`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E1598`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E1A80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E1F70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E2260`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E23E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E24D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E2550`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E26B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E27E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E2860`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E2868`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E2B00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E30D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E3110`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E3130`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E3338`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E3478`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E3578`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E3668`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E3680`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E37D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E3930`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E39D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E3AF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E66B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E6C08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E7A10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E86F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E87E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002E8938`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002EA480`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002EA538`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002EAAE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002EAC60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002EADC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002EADD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002EB198`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002EB8F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002EB938`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002EBB10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002EBBA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002EBC40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002EBD88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002EBE20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002EBF48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002EC060`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002EC450`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002EC478`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002ECCB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002ECF78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002EF6A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002EF6D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002EF950`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002EFF90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F00A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F0360`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F04B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F04E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F0820`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F0A98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F0CD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F0E88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F0FE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F1148`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F1150`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F1510`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F4330`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F4380`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F43E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F4690`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F4A08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F4DB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F5148`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F6B88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7A50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7A60`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002F7A60()` | Matching | 100.00% | 8 |

### `_Unknown/func_002F7A70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7AB0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002F7AB0()` | Matching | 100.00% | 8 |

### `_Unknown/func_002F7AB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7AD8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002F7AD8()` | Matching | 100.00% | 8 |

### `_Unknown/func_002F7AE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7B00`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002F7B00()` | Matching | 100.00% | 8 |

### `_Unknown/func_002F7B08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7B28`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002F7B28()` | Matching | 100.00% | 8 |

### `_Unknown/func_002F7B30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7B50`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002F7B50()` | Matching | 100.00% | 8 |

### `_Unknown/func_002F7B58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7B78`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002F7B78()` | Matching | 100.00% | 8 |

### `_Unknown/func_002F7B80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7BA0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002F7BA0()` | Matching | 100.00% | 8 |

### `_Unknown/func_002F7BA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7BC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7BD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7BD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7BE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7BF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7C20`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002F7C20()` | Matching | 100.00% | 8 |

### `_Unknown/func_002F7C28`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002F7C28()` | Matching | 100.00% | 8 |

### `_Unknown/func_002F7C38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7C70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7C80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7C90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7CA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7CB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7CC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7CD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7CE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7CF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7D00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7D10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7D20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7D30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7D40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7D50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7D60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7D70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7D80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7D90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7DA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7DB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7DC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7DD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7DE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7DF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7E00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7E10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7E20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7E30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7E40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7E50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7E60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7E70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7E90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7E98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7EA0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002F7EA0()` | Matching | 100.00% | 8 |

### `_Unknown/func_002F7EA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7EC8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002F7EC8()` | Matching | 100.00% | 8 |

### `_Unknown/func_002F7ED0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7EF0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002F7EF0()` | Matching | 100.00% | 8 |

### `_Unknown/func_002F7EF8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002F7EF8()` | Matching | 100.00% | 8 |

### `_Unknown/func_002F7F00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7F30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7F60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7F90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7FC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7FC8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002F7FC8()` | Matching | 100.00% | 8 |

### `_Unknown/func_002F7FD0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002F7FD0()` | Matching | 100.00% | 8 |

### `_Unknown/func_002F7FD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7FE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7FE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7FF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F7FF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F8000`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F8030`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F80D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F8108`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F8138`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F8170`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F8188`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F81B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F81D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F81E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F81F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F8220`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F8250`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F8280`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F82B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F82E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F8310`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cVisualEffectsMan::~cVisualEffectsMan(void)` | Matching | 100.00% | 48 |

### `_Unknown/func_002F8340`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAIVisualEffectsMan::~cAIVisualEffectsMan(void)` | Matching | 0.00% | 48 |

### `_Unknown/func_002F8370`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F8390`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F83B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F8FF8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002F8FF8()` | Matching | 100.00% | 8 |

### `_Unknown/func_002F9000`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F9040`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F9818`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002F9838`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002FA5F8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002FA5F8()` | Matching | 100.00% | 8 |

### `_Unknown/func_002FA600`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002FA640`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002FAE18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002FB060`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002FB270`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002FB498`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002FB6B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002FB8D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002FBAB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002FBCB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002FBEC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002FC0D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_002FD250`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00306CB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00306E68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00307020`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030C820`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030C870`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030C898`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030C8D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D238`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D248`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D250`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D258`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D260`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D268`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D270`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D278`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D280`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D288`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D290`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D298`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D2A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D2A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D2B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D2B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D2C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D2C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D2D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D2D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D2E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D2E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D2F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D2F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D300`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D308`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D318`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D320`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D328`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D330`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D348`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D368`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D388`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D390`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D398`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D3A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D3A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D3B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D3B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D3C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D3D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D3E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D400`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D450`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D460`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D468`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D478`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D498`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D4B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0030D540`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00312C20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00314978`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00314988`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003149D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00314A18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00314A40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00314A60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00314AA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00314D60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00314D98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00314DB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00315A20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00316878`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00316A00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00316C00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00316C60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00316CC8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00316CC8()` | Matching | 100.00% | 8 |

### `_Unknown/func_00317AE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00317B50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00317C48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00317D10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00317D18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00317D20`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `__builtin_new` | Matching | 98.90% | 40 |

### `_Unknown/func_00317D48`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `__builtin_vec_new` | Matching | 99.90% | 40 |

### `_Unknown/func_00317D70`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `operator new(unsigned int, const char*, int, int)` | Matching | 100.00% | 192 |

### `_Unknown/func_00317E30`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `__vn(unsigned int, const char*, int, int)` | Matching | 87.50% | 32 |

### `_Unknown/func_00317E50`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `__builtin_delete` | Matching | 100.00% | 72 |

### `_Unknown/func_00317E98`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `__builtin_vec_delete` | Matching | 100.00% | 72 |

### `_Unknown/func_00317EE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00317F18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00317FC0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00317FC0()` | Matching | 100.00% | 8 |

### `_Unknown/func_00317FC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00319610`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00319660`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00319690`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00319718`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00319790`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003197D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00319800`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00319820`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003198A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00319910`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00319930`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003199D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00319D08`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00319D08()` | Matching | 100.00% | 8 |

### `_Unknown/func_00319D10`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00319D10()` | Matching | 100.00% | 8 |

### `_Unknown/func_00319D18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0031A258`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0031A260`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0031A260()` | Matching | 100.00% | 8 |

### `_Unknown/func_0031A268`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0031A308`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0031A3C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0031A490`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0031A6B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0031A6D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0031A920`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0031A9D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0031AA18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0031AA58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0031AC60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0031ACD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0031AD00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0031AD18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0031AD20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0031B008`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0031D5A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0031E0E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0031E190`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003200E0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003200E0()` | Matching | 100.00% | 8 |

### `_Unknown/func_003200E8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `TMemContainer<TMemBlock<8>, 256>::TMemContainer(void)` | Matching | 0.00% | 56 |

### `_Unknown/func_00320120`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `TMemContainer<TMemBlock<16>, 512>::TMemContainer(void)` | Matching | 0.00% | 56 |

### `_Unknown/func_00320158`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `TMemContainer<TMemBlock<32>, 768>::TMemContainer(void)` | Matching | 0.00% | 56 |

### `_Unknown/func_00320190`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `TMemContainer<TMemBlock<64>, 3200>::TMemContainer(void)` | Matching | 0.00% | 72 |

### `_Unknown/func_003201D8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `TMemContainer<TMemBlock<128>, 1200>::TMemContainer(void)` | Matching | 0.00% | 72 |

### `_Unknown/func_00320220`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `TMemContainer<TMemBlock<256>, 512>::TMemContainer(void)` | Matching | 0.00% | 80 |

### `_Unknown/func_00320270`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `TMemContainer<TMemBlock<512>, 256>::TMemContainer(void)` | Matching | 0.00% | 80 |

### `_Unknown/func_00320518`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `TMemContainer<TMemBlock<8>, 256>::validate(void)` | Matching | 0.00% | 8 |

### `_Unknown/func_00320520`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `TMemContainer<TMemBlock<16>, 512>::validate(void)` | Matching | 0.00% | 8 |

### `_Unknown/func_00320528`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `TMemContainer<TMemBlock<32>, 768>::validate(void)` | Matching | 0.00% | 8 |

### `_Unknown/func_00320530`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `TMemContainer<TMemBlock<64>, 3200>::validate(void)` | Matching | 0.00% | 8 |

### `_Unknown/func_00320538`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `TMemContainer<TMemBlock<128>, 1200>::validate(void)` | Matching | 0.00% | 8 |

### `_Unknown/func_00320540`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `TMemContainer<TMemBlock<256>, 512>::validate(void)` | Matching | 0.00% | 8 |

### `_Unknown/func_00320548`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `TMemContainer<TMemBlock<512>, 256>::validate(void)` | Matching | 0.00% | 8 |

### `_Unknown/func_00320550`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00320960`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00320970`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00320978`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00320980`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00320988`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00320990`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00320998`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003209A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003209A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003209B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003209B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00320A60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00320A90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00320AC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00320AC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00320AD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00320AD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00320B08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00320B28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00320B48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00320C18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00320C48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00320C70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00321010`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00321108`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00321188`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00327800`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00327808`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00327808()` | Matching | 100.00% | 8 |

### `_Unknown/func_003279D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00327AC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00327B30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00327BB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00327C00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00327C68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00328170`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003281D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00328360`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00329590`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00329CE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00329DC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00329F98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032A1C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032AA28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032B2B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032B460`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0032B460()` | Matching | 100.00% | 8 |

### `_Unknown/func_0032B468`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032B620`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032B6A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032B6E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032C0F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032DF28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032E100`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032E288`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032E398`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032E4B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032E688`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032E690`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032E9A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032F650`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032F708`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032F760`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032F840`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032F8B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032F8C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032F8F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032F990`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032FA30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032FAC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032FB48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032FC08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032FD40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032FD98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032FDB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032FE40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032FE78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0032FFA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00330128`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00330250`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00330360`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00330778`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00330788`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00330828`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003308C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00330950`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003378C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00337A48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003388E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0033ED60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003400D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00340A08`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00340A08()` | Matching | 100.00% | 8 |

### `_Unknown/func_00340A10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00340A18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00340B18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00340C20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00340DC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003411B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00341368`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00341388`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00341548`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003415A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003415D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00341770`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00341818`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00341A30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00341A50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003421A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003422E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003424D0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimTeeterNode::getAnimSpeed` | Matching | 100.00% | 104 |

### `_Unknown/func_00343010`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003430D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00343130`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003434E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00343588`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00343718`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00343768`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003437C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00343820`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00343868`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00343A18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00343A68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00346258`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003462A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00346300`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00347268`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003475A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003475D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00347B80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00347D38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034A568`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034A838`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034A8C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034AC10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034C8E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034CAB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034CB80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034CBE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034CC80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034CDE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034CE48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034CF98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034D1E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034D650`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034D6F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034D778`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034D960`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034EC58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034ED88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034EE68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034EF08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034EF40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034F048`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034F120`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034F600`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034F790`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034F930`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0034FA88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003512C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00351330`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00351410`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00351448`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00351480`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00351538`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00351660`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00351800`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00351948`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMeshAnimFrame::transform(t4Matrix const &)` | Matching | 98.00% | 200 |

### `_Unknown/func_00351A10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00351A60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00351A80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00353DA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00353DB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00353E08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00353E80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00353FC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003545D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00355260`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00357750`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00357798`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00357820`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00357848`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00358468`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003584B8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPhysicsModifier::writeToReplayFrame(cBxReplayFrame *)` | Matching | 92.86% | 56 |

### `_Unknown/func_00359228`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00359270`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003592D0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimDeltaNode::updateNode` | Matching | 98.42% | 256 |

### `_Unknown/func_003593D0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimDeltaNode::signal(int, float)` | Matching | 93.69% | 64 |

### `_Unknown/func_00359410`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimDeltaNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 95.00% | 80 |

### `_Unknown/func_0035C5A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0035C698`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0035CFE0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0035CFE0()` | Matching | 100.00% | 8 |

### `_Unknown/func_0035CFE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0035CFF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0035D288`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0035D340`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0035D4A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0035D908`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0035DA00`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRigidBody::writeToReplayFrame(cBxReplayFrame *)` | Matching | 92.86% | 56 |

### `_Unknown/func_0035DA38`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRigidBody::readFromReplayFrame(cBxReplayFrame *)` | Matching | 92.86% | 56 |

### `_Unknown/func_0035DF70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0035E248`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0035E770`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0035ED90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0035FDD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0035FE10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00360720`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cObjNode::update` | Matching | 100.00% | 8 |

### `_Unknown/func_00360730`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cObjNode::render` | Matching | 100.00% | 8 |

### `_Unknown/func_00360788`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTypeObjNode::update` | Matching | 100.00% | 8 |

### `_Unknown/func_00360790`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTypeObjNode::render` | Matching | 100.00% | 8 |

### `_Unknown/func_003607B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003607C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003607D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003607E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003608C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003608D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003608D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003608E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00360938`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::throwMe(t4Vector const &)` | Matching | 100.00% | 8 |

### `_Unknown/func_00360968`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003609D0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::signal(int, float)` | Matching | 100.00% | 8 |

### `_Unknown/func_003609D8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::makeActive` | Matching | 100.00% | 8 |

### `_Unknown/func_003609F0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::onCollide(tCollideInfo const *, tIntersectInfo const *, cBeing *)` | Matching | 100.00% | 8 |

### `_Unknown/func_003609F8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::setDebounce(float)` | Matching | 100.00% | 8 |

### `_Unknown/func_00360A00`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::updateIntersectInfo(tIntersectInfo &)` | Matching | 100.00% | 8 |

### `_Unknown/func_00360A08`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::applyForce(tIntersectInfo const &, t4Vector const &)` | Matching | 100.00% | 8 |

### `_Unknown/func_00360A28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00360A50`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00360A50()` | Matching | 100.00% | 8 |

### `_Unknown/func_00360A58`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00360A58()` | Matching | 100.00% | 8 |

### `_Unknown/func_00360A60`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00360A60()` | Matching | 100.00% | 8 |

### `_Unknown/func_00360A68`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cDeadFadeNode::signal(int, float)` | Matching | 100.00% | 8 |

### `_Unknown/func_00360A70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00360A98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00360AA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00360AA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00360AB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00360AB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00360AE0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00360AE0()` | Matching | 100.00% | 8 |

### `_Unknown/func_00360AE8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00360AE8()` | Matching | 100.00% | 8 |

### `_Unknown/func_00360AF0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00360AF0()` | Matching | 100.00% | 8 |

### `_Unknown/func_00360AF8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00360AF8()` | Matching | 100.00% | 8 |

### `_Unknown/func_00360B00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00360B30`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransformModifier::update` | Matching | 100.00% | 8 |

### `_Unknown/func_00360B38`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransformModifier::updateRootTransform` | Matching | 100.00% | 8 |

### `_Unknown/func_00360B80`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransformModifier::getBoundBox(void) const` | Matching | 100.00% | 8 |

### `_Unknown/func_00360B88`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransformModifier::setBoundBox(tBoundBox const &)` | Matching | 100.00% | 8 |

### `_Unknown/func_00360B90`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransformModifier::getRadius(void) const` | Matching | 75.00% | 16 |

### `_Unknown/func_00360BA0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransformModifier::setRadius(float)` | Matching | 100.00% | 8 |

### `_Unknown/func_00360BB8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransformModifier::getRootTransform` | Matching | 100.00% | 8 |

### `_Unknown/func_00360BC0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransformModifier::getRootTransform(tInstanceRecord *)` | Matching | 100.00% | 8 |

### `_Unknown/func_00360BF8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransformModifier::getTransformType(void) const` | Matching | 100.00% | 8 |

### `_Unknown/func_00360C00`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransformModifier::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 8 |

### `_Unknown/func_00360C78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00360C98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00360CE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00360CF0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00360CF0()` | Matching | 100.00% | 8 |

### `_Unknown/func_00360CF8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00360CF8()` | Matching | 100.00% | 8 |

### `_Unknown/func_00360D00`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00360D00()` | Matching | 100.00% | 8 |

### `_Unknown/func_00360D08`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00360D08()` | Matching | 100.00% | 8 |

### `_Unknown/func_00360D10`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00360D10()` | Matching | 100.00% | 8 |

### `_Unknown/func_00360D18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00360D20`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cParticleModifier::getType` | Matching | 100.00% | 8 |

### `_Unknown/func_00360D28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00360D30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00360D38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00360D40`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRailLink::~cRailLink(void)` | Matching | 100.00% | 80 |

### `_Unknown/func_00360D90`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00360D90()` | Matching | 100.00% | 8 |

### `_Unknown/func_00360D98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00360DA0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMoveNode::apply` | Matching | 100.00% | 40 |

### `_Unknown/func_00360DC8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00360DC8()` | Matching | 100.00% | 8 |

### `_Unknown/func_00360DD0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMoveNode::isMoveNode` | Matching | 100.00% | 8 |

### `_Unknown/func_00360DD8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMoveNode::updateRootTransform` | Matching | 100.00% | 16 |

### `_Unknown/func_00360F20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00360F48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00360F70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00360F98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00360FC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00360FE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361010`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361038`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361080`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimNode::getAnimSpeed` | Matching | 75.00% | 16 |

### `_Unknown/func_00361150`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimObjectNode::getNodeState` | Matching | 100.00% | 8 |

### `_Unknown/func_00361170`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimObjectNode::getAnimDir(void) const` | Matching | 90.00% | 40 |

### `_Unknown/func_00361198`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimObjectNode::isComplete` | Matching | 100.00% | 8 |

### `_Unknown/func_003612F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361370`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003613F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361488`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003614B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003614C0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003614C0()` | Matching | 100.00% | 8 |

### `_Unknown/func_003614C8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003614C8()` | Matching | 100.00% | 8 |

### `_Unknown/func_003614F8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cDebounceNode::onCollide(tCollideInfo const *, tIntersectInfo const *, cBeing *)` | Matching | 100.00% | 8 |

### `_Unknown/func_00361500`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361528`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361530`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361558`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361560`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361568`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361570`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361578`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00361578()` | Matching | 100.00% | 8 |

### `_Unknown/func_00361580`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00361580()` | Matching | 100.00% | 8 |

### `_Unknown/func_00361588`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00361588()` | Matching | 100.00% | 8 |

### `_Unknown/func_00361590`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00361590()` | Matching | 100.00% | 8 |

### `_Unknown/func_00361598`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003615A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003615D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361750`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361760`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361768`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361770`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361778`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003617B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003617B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361800`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361858`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003618C8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPositionModifier::~cPositionModifier(void)` | Matching | 100.00% | 48 |

### `_Unknown/func_003618F8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPositionModifier::update` | Matching | 100.00% | 8 |

### `_Unknown/func_00361900`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPositionModifier::isRootTransformDirty(void) const` | Matching | 100.00% | 8 |

### `_Unknown/func_00361908`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPositionModifier::getTransformType(void) const` | Matching | 100.00% | 8 |

### `_Unknown/func_00361910`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPositionModifier::getBoundBox(void) const` | Matching | 100.00% | 8 |

### `_Unknown/func_00361930`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPositionModifier::getRadius(void) const` | Matching | 100.00% | 8 |

### `_Unknown/func_00361938`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPositionModifier::setRadius(float)` | Matching | 100.00% | 8 |

### `_Unknown/func_00361988`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003619B8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cParentModifier::update` | Matching | 75.00% | 16 |

### `_Unknown/func_003619C8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cParentModifier::getMesh(void) const` | Matching | 100.00% | 8 |

### `_Unknown/func_003619D0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cParentModifier::getTransformType(void) const` | Matching | 100.00% | 8 |

### `_Unknown/func_003619D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003619E0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMagnetModifier::~cMagnetModifier(void)` | Matching | 100.00% | 48 |

### `_Unknown/func_00361A10`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMagnetModifier::isRootTransformDirty(void) const` | Matching | 75.00% | 16 |

### `_Unknown/func_00361A20`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMagnetModifier::hasIntersect(void) const` | Matching | 100.00% | 8 |

### `_Unknown/func_00361A28`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMagnetModifier::getBoundBox(void) const` | Matching | 100.00% | 8 |

### `_Unknown/func_00361A30`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMagnetModifier::setBoundBox(tBoundBox const &)` | Matching | 83.33% | 24 |

### `_Unknown/func_00361A48`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMagnetModifier::getRadius(void) const` | Matching | 100.00% | 8 |

### `_Unknown/func_00361A50`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMagnetModifier::setRadius(float)` | Matching | 100.00% | 8 |

### `_Unknown/func_00361A58`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMagnetModifier::getTransformType(void) const` | Matching | 100.00% | 8 |

### `_Unknown/func_00361AA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361AD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361AF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361B00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361B08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361B10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361B18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361B48`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSplineModifier::isComplete` | Matching | 100.00% | 8 |

### `_Unknown/func_00361B50`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSplineModifier::clearComplete` | Matching | 100.00% | 8 |

### `_Unknown/func_00361B58`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSplineModifier::getBoundBox(void) const` | Matching | 100.00% | 8 |

### `_Unknown/func_00361B78`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSplineModifier::getRadius(void) const` | Matching | 100.00% | 8 |

### `_Unknown/func_00361B80`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSplineModifier::setRadius(float)` | Matching | 100.00% | 8 |

### `_Unknown/func_00361B88`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSplineModifier::isRootTransformDirty(void) const` | Matching | 100.00% | 8 |

### `_Unknown/func_00361BD8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSplineModifier::getTransformType(void) const` | Matching | 100.00% | 8 |

### `_Unknown/func_00361BF0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMultiSplineModifier::setBoundBox(tBoundBox const &)` | Matching | 100.00% | 24 |

### `_Unknown/func_00361C08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361D48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361D88`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimComboNode::getNodeState` | Matching | 100.00% | 8 |

### `_Unknown/func_00361D90`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimComboNode::getAnimDir(void) const` | Matching | 95.00% | 80 |

### `_Unknown/func_00361E10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361E30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361E80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361EB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361F40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361F60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00361F90`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00361F90()` | Matching | 100.00% | 8 |

### `_Unknown/func_00361F98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00362008`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00362058`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003620C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00362120`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00362230`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00362340`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003623A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003623D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00362448`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00362478`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003625C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00362660`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003626D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003627A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00362978`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003629B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00362CC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00362DE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00363490`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00363C20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00364050`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00364240`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003645B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00364B88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00364C90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00364CD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003691B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003691F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003695D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00369610`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00369690`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003696C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00369890`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003698A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00369A78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00369C28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00369CB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00369CF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00369FF0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00369FF0()` | Matching | 100.00% | 8 |

### `_Unknown/func_0036A020`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0036A048`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0036A190`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0036A1B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0036A1C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0036A1E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0036A290`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0036A2C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0036A3B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0036A3E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0036A428`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0036AA60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0036ABA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0036AC00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0036AE20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0036B158`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0036B5E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0036B9D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0036C188`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0036C398`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0036C740`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0036C790`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003718E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00371940`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00371A58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00371B40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00371C28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00371D10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00371DD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003720F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00372198`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00372348`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00372500`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00372520`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003725B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00372660`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003726C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00372AA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00372B20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003747A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00374A88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00374AE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00374B38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00374C90`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBezierMan::cBezierMan(void)` | Matching | 99.83% | 24 |

### `_Unknown/func_00374CA8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBezierMan::~cBezierMan(void)` | Matching | 92.79% | 56 |

### `_Unknown/func_00374CE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00374D00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00375890`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00375918`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00375990`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003759E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00375A00`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00375A00()` | Matching | 100.00% | 8 |

### `_Unknown/func_00375A08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00375A40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00376268`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003762F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038ADB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038AE28`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cLightMan::~cLightMan(void)` | Matching | 92.79% | 56 |

### `_Unknown/func_0038AEB0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2BezierMan::~cPS2BezierMan(void)` | Matching | 100.00% | 72 |

### `_Unknown/func_0038DC20`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0038DC20()` | Matching | 100.00% | 8 |

### `_Unknown/func_0038DC28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038DC48`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0038DC48()` | Matching | 100.00% | 8 |

### `_Unknown/func_0038DC50`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0038DC50()` | Matching | 100.00% | 8 |

### `_Unknown/func_0038DC58`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0038DC58()` | Matching | 100.00% | 8 |

### `_Unknown/func_0038DC60`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0038DC60()` | Matching | 100.00% | 8 |

### `_Unknown/func_0038DC68`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0038DC68()` | Matching | 100.00% | 8 |

### `_Unknown/func_0038DC70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038DEE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038DF38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038DF98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038E008`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038E0A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038E118`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038E200`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038E2E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038E468`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038E5E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038E738`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038E880`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038EA60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038EC40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038ED90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038EE78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038F2A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038F300`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038F460`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038F4F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038F6D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038F708`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038F738`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038F768`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038F7B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038F7F8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0038F7F8()` | Matching | 100.00% | 8 |

### `_Unknown/func_0038F800`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038F820`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038F930`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038F9C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038FC48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0038FED0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00390198`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00390458`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003904A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003905E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00390C20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00390C60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00390EC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00390EF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00390F20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003912A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00391360`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00391418`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00391480`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003914F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00391508`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00392D58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00392D90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00392DE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00392DE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00392DF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00392E60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00392E98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00393008`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00393048`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00393FA8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00393FA8()` | Matching | 100.00% | 8 |

### `_Unknown/func_00393FB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003942C0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003942C0()` | Matching | 100.00% | 8 |

### `_Unknown/func_003942C8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003942C8()` | Matching | 100.00% | 8 |

### `_Unknown/func_003942D0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003942D0()` | Matching | 100.00% | 8 |

### `_Unknown/func_003942D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003942E0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003942E0()` | Matching | 100.00% | 8 |

### `_Unknown/func_003942E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394328`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394358`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394360`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394368`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394398`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003943C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394418`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394470`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003944A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003944F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394530`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394558`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394570`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394588`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394598`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003945B8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003945B8()` | Matching | 100.00% | 8 |

### `_Unknown/func_003945C0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003945C0()` | Matching | 100.00% | 8 |

### `_Unknown/func_003945C8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003945C8()` | Matching | 100.00% | 8 |

### `_Unknown/func_003945D0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003945D0()` | Matching | 100.00% | 8 |

### `_Unknown/func_003945D8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003945D8()` | Matching | 100.00% | 8 |

### `_Unknown/func_003945E0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003945E0()` | Matching | 100.00% | 8 |

### `_Unknown/func_003945E8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003945E8()` | Matching | 100.00% | 8 |

### `_Unknown/func_003945F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003945F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394610`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394610()` | Matching | 100.00% | 8 |

### `_Unknown/func_00394618`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394618()` | Matching | 100.00% | 8 |

### `_Unknown/func_00394620`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394620()` | Matching | 100.00% | 8 |

### `_Unknown/func_00394628`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394628()` | Matching | 100.00% | 8 |

### `_Unknown/func_00394630`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394630()` | Matching | 100.00% | 8 |

### `_Unknown/func_00394638`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394638()` | Matching | 100.00% | 8 |

### `_Unknown/func_00394640`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394640()` | Matching | 100.00% | 8 |

### `_Unknown/func_00394648`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394648()` | Matching | 100.00% | 8 |

### `_Unknown/func_00394650`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394650()` | Matching | 100.00% | 8 |

### `_Unknown/func_00394658`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394658()` | Matching | 100.00% | 8 |

### `_Unknown/func_00394660`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394660()` | Matching | 100.00% | 8 |

### `_Unknown/func_00394668`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394668()` | Matching | 100.00% | 8 |

### `_Unknown/func_00394670`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394670()` | Matching | 100.00% | 8 |

### `_Unknown/func_00394678`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394680`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394680()` | Matching | 100.00% | 8 |

### `_Unknown/func_00394688`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394688()` | Matching | 100.00% | 8 |

### `_Unknown/func_00394690`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394698`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003946A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003946A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003946B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003946C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003946D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003946D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003946E8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003946E8()` | Matching | 100.00% | 8 |

### `_Unknown/func_003946F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394770`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394788`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003947C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003947D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003948B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003948C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003948D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003949A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394A20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394AD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394B38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394B68`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394B68()` | Matching | 100.00% | 8 |

### `_Unknown/func_00394B70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394B78`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394B78()` | Matching | 100.00% | 8 |

### `_Unknown/func_00394B80`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394B80()` | Matching | 100.00% | 8 |

### `_Unknown/func_00394BC0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2BezierMan::SetNearLOD(float)` | Matching | 100.00% | 8 |

### `_Unknown/func_00394BC8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2BezierMan::SetFarLOD(float)` | Matching | 100.00% | 8 |

### `_Unknown/func_00394BD0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2BezierMan::GetNearLOD` | Matching | 100.00% | 8 |

### `_Unknown/func_00394BD8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2BezierMan::GetFarLOD` | Matching | 100.00% | 8 |

### `_Unknown/func_00394BE0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2BezierMan::SetLmapStart(int)` | Matching | 100.00% | 8 |

### `_Unknown/func_00394BE8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2BezierMan::EnableWireMode(bool)` | Matching | 100.00% | 8 |

### `_Unknown/func_00394BF0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2BezierMan::EnableLightMaps(bool)` | Matching | 100.00% | 8 |

### `_Unknown/func_00394BF8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2BezierMan::EnableShadows(bool)` | Matching | 100.00% | 8 |

### `_Unknown/func_00394C00`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2BezierMan::IsWireModeEnabled` | Matching | 100.00% | 8 |

### `_Unknown/func_00394C08`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2BezierMan::IsLightMapsEnabled` | Matching | 100.00% | 8 |

### `_Unknown/func_00394C10`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2BezierMan::IsShadowsEnabled` | Matching | 100.00% | 8 |

### `_Unknown/func_00394C30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394C38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394C40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394C48`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394C48()` | Matching | 100.00% | 8 |

### `_Unknown/func_00394C50`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394C50()` | Matching | 100.00% | 8 |

### `_Unknown/func_00394C58`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394C58()` | Matching | 100.00% | 8 |

### `_Unknown/func_00394C60`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394C60()` | Matching | 100.00% | 8 |

### `_Unknown/func_00394C68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394D10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394D18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394D30`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394D30()` | Matching | 100.00% | 8 |

### `_Unknown/func_00394D38`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394D38()` | Matching | 100.00% | 8 |

### `_Unknown/func_00394D40`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394D40()` | Matching | 100.00% | 8 |

### `_Unknown/func_00394D48`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394D48()` | Matching | 100.00% | 8 |

### `_Unknown/func_00394D50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00394ED0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003950C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395268`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395288`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395318`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395320`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395328`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395330`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395350`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395370`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003953B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003953B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395418`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395420`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395428`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395430`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395448`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395470`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395498`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003954D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395500`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395508`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00395508()` | Matching | 100.00% | 8 |

### `_Unknown/func_00395510`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395518`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395520`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395528`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395530`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395538`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395540`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395548`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395550`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395558`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395560`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395568`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395578`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395580`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003955A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003955B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395658`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003956B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003956D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003956E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003956E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395730`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395750`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395C38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395C68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395C70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395CF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395D28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395D60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395ED8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395F60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395F80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00395FA0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00395FA0()` | Matching | 100.00% | 8 |

### `_Unknown/func_00395FA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396108`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396128`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396160`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396190`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00396190()` | Matching | 100.00% | 8 |

### `_Unknown/func_00396198`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00396198()` | Matching | 100.00% | 8 |

### `_Unknown/func_003961A0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003961A0()` | Matching | 100.00% | 8 |

### `_Unknown/func_003961A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003961D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003961E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003961F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396208`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396218`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396228`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396238`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396248`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396258`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396268`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396278`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396288`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396298`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003962A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003962B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003962C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003962D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003962E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003962F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396308`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396318`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396328`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396338`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396348`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396358`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396368`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396378`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396388`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396398`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003963A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003963B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003963C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003963D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003963E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003963F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396408`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396418`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396428`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396438`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396448`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396458`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396468`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396478`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396488`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396498`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003964A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003964B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003964C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003964F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396508`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396518`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396528`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396538`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396548`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396558`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396568`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396578`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396588`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396598`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003965A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003965B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003965C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003965C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003965D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003965E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003965E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003965F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003965F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396600`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396608`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396610`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396618`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396658`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396698`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003966D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396720`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396770`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003967D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396820`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396838`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396868`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396878`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396888`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396898`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003968A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003968B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003968C8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003968C8()` | Matching | 100.00% | 8 |

### `_Unknown/func_003968D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003968E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396918`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00396918()` | Matching | 100.00% | 8 |

### `_Unknown/func_00396920`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00396920()` | Matching | 100.00% | 8 |

### `_Unknown/func_00396928`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396958`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00396958()` | Matching | 100.00% | 8 |

### `_Unknown/func_00396960`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396970`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396980`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396990`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003969A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003969B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003969C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003969D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003969E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003969F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396A00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396A30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396A40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396A50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396A60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396A70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396A80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396A90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396AA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396AB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396AC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396AD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396AE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396AF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396B00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396B10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396B20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396B30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396B40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396C30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396D30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396D60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396D70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396D80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396D90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396DA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396DB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396DC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396DD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396DE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396DF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396E00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396E10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396E20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396E30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396E40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396E50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396E60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396E70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396E80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396E90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396EA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396EB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396EC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396ED0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396EE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396EF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396F00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396F10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396F20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396F30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396F40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396F50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396F60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396F70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396F80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396F90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396FA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396FB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396FC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00396FD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00397078`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00397088`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00397098`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003970A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003970B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003970C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003970D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003970E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003970F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00397118`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00398618`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00398998`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00398A60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_00398A78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0039A8D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0039BAB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0039BAD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0039BB50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0039BBD8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0039BD38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0039BD68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0039BE10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0039BE70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0039BED8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0039C130`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0039C1C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0039DFB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0039DFE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0039E130`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0039E438`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0039E470`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0039E778`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0039E7F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0039FAE8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_0039FB08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A1030`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A10F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A1148`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A11B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A2068`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A20A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A2220`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A23B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A2A00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A2BC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A3F08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A3F48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4790`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A47A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A47A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A47F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4848`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4850`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4858`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4860`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4940`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4950`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4968`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A49D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4AA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4AC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4AD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4B20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4B50`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4B58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4BC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4BD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4BF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4C00`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4C88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4CD0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4D40`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4DA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4DD8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003A4DD8()` | Matching | 100.00% | 8 |

### `_Unknown/func_003A4DE0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003A4DE0()` | Matching | 100.00% | 8 |

### `_Unknown/func_003A4DE8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003A4DE8()` | Matching | 100.00% | 8 |

### `_Unknown/func_003A4DF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4E38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4E80`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4EA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4EB0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4EC8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4ED8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4EF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4F08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4F28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4F38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4F58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4F60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4F70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4F78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4F88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4FA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4FB8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A4FE0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5028`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5068`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A50F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5100`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5120`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5140`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5160`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5180`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5230`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5338`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5350`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5360`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5380`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5390`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A53B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A53C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A53E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A53E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A53F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A53F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5400`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5408`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5410`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5418`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5420`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5468`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A54B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5500`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5528`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5530`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5580`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5588`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A55D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A56A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A56C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A56F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5728`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIListBox::isWrapping(void) const` | Matching | 100.00% | 16 |

### `_Unknown/func_003A5738`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIListBox::setWrapping(bool)` | Matching | 100.00% | 32 |

### `_Unknown/func_003A5758`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5780`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A57A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A57B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A57B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5800`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5808`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5810`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5818`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5820`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5828`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5830`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5838`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5840`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5848`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5858`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5878`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5888`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A58A8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A58B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A58D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A58E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5908`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5918`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5940`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5950`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5970`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5980`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A59A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A59B0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A59C0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A59E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5A10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5A48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5A58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5A78`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5A88`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5B48`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIThread::~cUIThread(void)` | Matching | 100.00% | 80 |

### `_Unknown/func_003A5B98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5C08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5C98`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5CA8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5CC0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5CF0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5D10`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5D48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5D58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5D60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5DF8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5E18`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5E28`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5E38`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5E48`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5E58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5F08`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5F30`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5F58`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5F60`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A5FA0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6000`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6008`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6010`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6018`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6020`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6028`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6030`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6038`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6088`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A60D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A60E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6120`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6168`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6170`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6178`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6180`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6188`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6190`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A61D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6220`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6228`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6230`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6238`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6240`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6248`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6250`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A62A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6330`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6338`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6358`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6368`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6378`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6398`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A63B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A63E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6400`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6420`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6440`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6460`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6480`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6490`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A64A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A64C8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A64D0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A64D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A64E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A64E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A64F0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A64F8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6548`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A65A0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A65B8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A65D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A65E8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6600`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6618`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6648`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003A6668`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003AA2D8`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/func_003ABE40`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPspChunkResolve::resolveModel(tModelRecord *)` | Matching | 98.21% | 224 |

### `_Unknown/func_003B11E8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003B11E8()` | Matching | 100.00% | 8 |

### `_Unknown/func_003B5470`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003B5470()` | Matching | 100.00% | 8 |

### `_Unknown/func_003C2438`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003C2438()` | Matching | 100.00% | 8 |

### `_Unknown/func_003C7AA8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003C7AA8()` | Matching | 100.00% | 8 |

### `_Unknown/func_003D16C8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003D16C8()` | Matching | 100.00% | 8 |

### `_Unknown/func_003D16E8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003D16E8()` | Matching | 100.00% | 8 |

### `_Unknown/func_003D3010`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003D3010()` | Matching | 100.00% | 8 |

### `_Unknown/func_003DE4C8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003DE4C8()` | Matching | 100.00% | 8 |

### `_Unknown/func_003E5288`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003E5288()` | Matching | 100.00% | 8 |

### `_Unknown/func_003F5908`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `ProtoAriesUpdate` | Matching | 100.00% | 8 |

### `_Unknown/func_003FB2F8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003FB2F8()` | Matching | 100.00% | 8 |

### `_Unknown/func_003FD908`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_003FD908()` | Matching | 100.00% | 8 |

### `_Unknown/func_00410408`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00410408()` | Matching | 100.00% | 8 |

### `_Unknown/func_00410C10`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00410C10()` | Matching | 100.00% | 8 |

### `_Unknown/func_0042E0B0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0042E0B0()` | Matching | 100.00% | 8 |

### `_Unknown/func_0042E0C0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0042E0C0()` | Matching | 100.00% | 8 |

### `_Unknown/func_0042E308`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0042E308()` | Matching | 100.00% | 8 |

### `_Unknown/func_0042E318`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0042E318()` | Matching | 100.00% | 8 |

### `_Unknown/gGenMonsterTrickReqName`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `gGenMonsterTrickReqName(char*, int, int)` | Matching | 99.04% | 416 |

### `_Unknown/gGenTrickName`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/get_cCTActionBoundedCam`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `get_cCTActionBoundedCam(char**, cCTActionBoundedCam&)` | Matching | 100.00% | 184 |

### `_Unknown/get_cCTActionNone`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `get_cCTActionNone(char**, cCTActionNone&)` | Matching | 100.00% | 16 |

### `_Unknown/get_cCTActionSpline`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `get_cCTActionSpline(char**, cCTActionSpline&)` | Matching | 100.00% | 136 |

### `_Unknown/get_cCTActionSwitchCam`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `get_cCTActionSwitchCam(char**, cCTActionSwitchCam&)` | Matching | 95.45% | 88 |

### `_Unknown/get_cCTBoundObjBox`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `get_cCTBoundObjBox(char**, cCTBoundObjBox&)` | Matching | 100.00% | 240 |

### `_Unknown/get_cCTBoundObjEllipse`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `get_cCTBoundObjEllipse(char**, cCTBoundObjEllipse&)` | Matching | 98.33% | 240 |

### `_Unknown/get_cCTBoundObjLine`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `get_cCTBoundObjLine(char**, cCTBoundObjLine&)` | Matching | 100.00% | 272 |

### `_Unknown/get_cCTBoundObjPoint`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `get_cCTBoundObjPoint(char**, cCTBoundObjPoint&)` | Matching | 100.00% | 72 |

### `_Unknown/get_camaction`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `get_camaction(char**, cCTAction*&)` | Matching | 98.72% | 568 |

### `_Unknown/get_camboundobj`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/get_data`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `get_data(char**, tUnknownCommDataArray*&)` | Matching | 98.21% | 224 |

### `_Unknown/get_string`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `get_string(char**, char*&)` | Matching | 99.78% | 184 |

### `_Unknown/iFILE_perror`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `iFILE_perror(FILEOPERATION_def*)` | Matching | 100.00% | 8 |

### `_Unknown/isJustChanged`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimSequence::tEventFlags::isJustChanged(int)` | Matching | 100.00% | 24 |

### `_Unknown/isSet`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimSequence::tEventFlags::isSet(int)` | Matching | 100.00% | 24 |

### `_Unknown/main`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `main` | Matching | 99.68% | 136 |

### `_Unknown/makeDead`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `makeDead(tInstanceRecord*, const tMakeDeadData*)` | Matching | 98.64% | 352 |

### `_Unknown/mergesort`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `void mergesort<tInstanceRecord **, InstanceCompare>(tInstanceRecord **, tInstanceRecord **, tInstanceRecord **, InstanceCompare const &)` | Matching | 0.00% | 72 |

### `_Unknown/movenode_00328808`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/movenode_003291E0`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/onCommand`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `AbortMenu<cDebugLobbyScreen::OnAbortChallenge>::onCommand(cMenuItem *, int)` | Matching | 0.00% | 32 |

### `_Unknown/onCommand_001DBAD8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `ChallengeResponseMenu<cDebugLobbyScreen::OnAcceptChallenge, cDebugLobbyScreen::OnDeclineChallenge>::onCommand(cMenuItem *, int)` | Matching | 0.00% | 72 |

### `_Unknown/onCommand_001DBB20`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/onCommand_001DBB48`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `RoomMenu<cDebugLobbyScreen::OnSelectUser, cDebugLobbyScreen::OnChat>::onCommand(cMenuItem *, int)` | Matching | 0.00% | 72 |

### `_Unknown/onCommand_001DBB90`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/onCommand_001DBBC0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `PersonaMenu<cDebugLobbyScreen::OnSelectPersona, cDebugLobbyScreen::OnCreatePersona, cDebugLobbyScreen::OnDeletePersona>::onCommand(cMenuItem *, int)` | Matching | 0.00% | 40 |

### `_Unknown/onCommand_001DBBE8`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `CreatePersonaMenu<cDebugLobbyScreen::OnCreatePersona>::onCommand(cMenuItem *, int)` | Matching | 0.00% | 40 |

### `_Unknown/onCommand_001DBC10`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `DeletePersonaMenu<cDebugLobbyScreen::OnDeletePersona>::onCommand(cMenuItem *, int)` | Matching | 0.00% | 40 |

### `_Unknown/onCommand_001DBC38`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `AccountDetailsMenu<cDebugLobbyScreen::OnCreate>::onCommand(cMenuItem *, int)` | Matching | 0.00% | 48 |

### `_Unknown/onCommand_001DBC68`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/remnode`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `nash::Cell::remnode(nash::NodeType, nash::Node *, nash::CellKey const &, nash::CellKey const &)` | Matching | 100.00% | 424 |

### `_Unknown/sprintf`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `sprintf(unsigned short*, const unsigned short*, ...)` | Matching | 94.44% | 72 |

### `_Unknown/sprintf_002C27C0`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `sprintf(unsigned short*, const char*, ...)` | Matching | 100.00% | 168 |

### `_Unknown/strcat`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `makeTextPictLine(tTextPictLine*, const char*, cFont*, const t2Vector&)` | Matching | 95.83% | 96 |

### `_Unknown/strcpy`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `strcpy(unsigned short*, const unsigned short*)` | Matching | 92.86% | 56 |

### `_Unknown/strcpy_002C2540`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `strcpy(unsigned short*, const char*)` | Matching | 93.75% | 64 |

### `_Unknown/strcpy_002C2580`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `strcpy(char*, const unsigned short*)` | Matching | 100.00% | 56 |

### `_Unknown/strlen`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `strlen(const unsigned short*)` | Matching | 92.86% | 56 |

### `_Unknown/systemInit`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/t2Vector_ctor`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/t2Vector_ctor_0021CB70`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/tParticleEmitter_ctor`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `tParticleEmitter::tParticleEmitter(void)` | Matching | 100.00% | 8 |

### `_Unknown/updaterooms`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/updateusers`

0 matching, 0 partial, 1 not started (1 total)

### `_Unknown/usprintf`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `usprintf(unsigned short*, const char*, ...)` | Matching | 100.00% | 168 |

### `ai/ai`

40 matching, 0 partial, 20 not started (60 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAI::~cAI(void)` | Matching | 100.00% | 96 |
| `cAI::init` | Matching | 100.00% | 320 |
| `cAI::initAIRiders` | Matching | 100.00% | 64 |
| `cAI::initAIActors(int)` | Matching | 100.00% | 88 |
| `cAI::reinitMissionRiders` | Matching | 100.00% | 48 |
| `cAI::updateAnimation` | Matching | 100.00% | 128 |
| `cAI::isAILoadedAndReady` | Matching | 100.00% | 112 |
| `func_0012A558()` | Matching | 100.00% | 8 |
| `cAI::purgeComputerRiders` | Matching | 100.00% | 152 |
| `cAI::purgeComputerActors` | Matching | 100.00% | 152 |
| `cAI::purgeMissionRiders` | Matching | 100.00% | 152 |
| `cAI::cleanupAfterRace` | Matching | 100.00% | 48 |
| `cAI::syncCheckSum` | Matching | 100.00% | 120 |
| `cAI::applyComputerRulesCustom(cComputer *)` | Matching | 100.00% | 240 |
| `cAI::prepareToPurgeComputerRiders` | Matching | 99.98% | 176 |
| `cAI::prepareToPurgeComputerActors` | Matching | 99.98% | 176 |
| `cAI::swaploadInjectedPathFile(unsigned int, unsigned int, char *)` | Matching | 99.98% | 336 |
| `cAI::finishRemotePlayer` | Matching | 99.96% | 224 |
| `cAI::initComputerRiders` | Matching | 99.92% | 472 |
| `cAI::initComputerActors` | Matching | 99.90% | 392 |
| `cAI::applyPlayerRulesCustom(cPlayer *, int)` | Matching | 99.21% | 512 |
| `cAI::readFromReplayFrame(cReplayFramePtr *)` | Matching | 98.94% | 376 |
| `cAI::commonInit(bool)` | Matching | 98.44% | 256 |
| `cAI::shutdown` | Matching | 98.33% | 240 |
| `cAI::loadAnims` | Matching | 97.42% | 192 |
| `cAI::resetRidersStatTotals` | Matching | 96.88% | 128 |
| `cAI::setRaceRankType(tRaceRankType)` | Matching | 96.67% | 120 |
| `cAI::isReadyToPurgeComputerRiders` | Matching | 96.67% | 120 |
| `cAI::isReadyToPurgeComputerActors` | Matching | 96.67% | 120 |
| `cAI::loadRiders` | Matching | 96.43% | 112 |
| `cAI::updateOverlapList` | Matching | 96.15% | 104 |
| `cAI::restart(tAIState)` | Matching | 95.83% | 96 |
| `cAI::isRaceFinished` | Matching | 95.83% | 96 |
| `cAI::removeInjectedFile(unsigned int)` | Matching | 93.69% | 64 |
| `cAI::initFreeride` | Matching | 92.86% | 56 |
| `cAI::cleanupActors` | Matching | 91.67% | 48 |
| `cAI::setPodiumActorList(eBECharacters *)` | Matching | 91.67% | 48 |
| `cAI::getPodiumActorList(eBECharacters *)` | Matching | 91.67% | 48 |
| `cAI::resolveRace` | Matching | 87.50% | 32 |
| `AITick()` | Matching | 83.17% | 24 |

### `ai/airpredictor`

6 matching, 0 partial, 6 not started (12 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAirPredictor::reset` | Matching | 100.00% | 104 |
| `cAirPredictor::initLaunch(t4Vector const &, t4Vector const &)` | Matching | 100.00% | 48 |
| `func_00113A98()` | Matching | 100.00% | 8 |
| `cAirPredictor::startLaunchIntoAir(t4Vector const &, t4Vector const &, float)` | Matching | 95.83% | 96 |
| `cAirPredictor::cAirPredictor(void)` | Matching | 92.86% | 56 |
| `cAirPredictor::~cAirPredictor(void)` | Matching | 90.00% | 40 |

### `ai/aistate`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAI::forceAIState(tAIState)` | Matching | 96.67% | 216 |
| `cAI::setAIState(tAIState)` | Matching | 92.86% | 56 |

### `ai/computer`

53 matching, 0 partial, 22 not started (75 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cComputer::Init` | Matching | 100.00% | 256 |
| `cComputer::getCruiseCmd(tCruiseCmd &)` | Matching | 100.00% | 272 |
| `cComputer::getWipeoutCmd(tWipeoutCmd &)` | Matching | 100.00% | 64 |
| `cComputer::checkForBoardPress(bool &)` | Matching | 100.00% | 160 |
| `cComputer::shouldRiderWipeout` | Matching | 100.00% | 136 |
| `cComputer::shouldRiderUber` | Matching | 100.00% | 200 |
| `cComputer::chooseGrabMain(float)` | Matching | 100.00% | 264 |
| `cComputer::chooseRandomTweakGrab(float)` | Matching | 100.00% | 584 |
| `cComputer::isFarBehind` | Matching | 100.00% | 88 |
| `cComputer::isFarAhead` | Matching | 100.00% | 88 |
| `cRider::flagEventPunchKnockdown(cRider *)` | Matching | 100.00% | 240 |
| `cRider::flagEventWipeoutRecover(bool)` | Matching | 100.00% | 56 |
| `cComputer::getGateCmd(tGateCmd &)` | Matching | 99.99% | 496 |
| `cComputer::checkForJumpEvent(float &, bool &, bool &, bool &, bool &, bool &)` | Matching | 99.99% | 408 |
| `cComputer::getBoardPressCmd(tBoardPressCmd &)` | Matching | 99.99% | 352 |
| `cComputer::getRailslideCmd(tRailslideCmd &)` | Matching | 99.98% | 528 |
| `cComputer::checkForBlock` | Matching | 99.98% | 480 |
| `cComputer::checkForSpeedZone(float &, bool &)` | Matching | 99.98% | 224 |
| `cRider::flagEventPathEvent(tPathEventNode const *, bool, bool)` | Matching | 99.98% | 408 |
| `cComputer::calculateDifficultyScore(bool, bool, bool)` | Matching | 99.97% | 136 |
| `cComputer::setupWarp` | Matching | 99.96% | 312 |
| `cComputer::setupEndSpin(float)` | Matching | 99.96% | 360 |
| `cComputer::checkForReset` | Matching | 99.96% | 624 |
| `cComputer::checkForPunching(bool &)` | Matching | 99.95% | 704 |
| `cComputer::setupCrouch(tCruiseCmd &)` | Matching | 99.95% | 152 |
| `cComputer::setupRecklessCrouch(tCruiseCmd &)` | Matching | 99.94% | 144 |
| `cComputer::getRival` | Matching | 99.94% | 64 |
| `cComputer::setIndividualRiderDifficulty(int, eBEDifficultyLevel)` | Matching | 99.70% | 608 |
| `cComputer::chooseRandomUberGrab(float)` | Matching | 99.23% | 520 |
| `cComputer::getNaturalAirCmd(tNaturalAirCmd &)` | Matching | 99.11% | 448 |
| `cAI::RefreshGroupAI` | Matching | 99.05% | 424 |
| `cRider::flagEventBoostPowerUp(float, int)` | Matching | 99.00% | 400 |
| `cComputer::chooseRandomGrab(float)` | Matching | 98.75% | 320 |
| `cComputer::getControlCmd(tControlCmd &)` | Matching | 98.68% | 304 |
| `cComputer::setupPrewindState(bool, bool, bool, bool)` | Matching | 98.44% | 256 |
| `cRider::flagEventBump(cRider *)` | Matching | 97.92% | 192 |
| `cRider::flagEventBumpKnockdown(cRider *)` | Matching | 97.92% | 192 |
| `cRider::flagEventPunch(cRider *)` | Matching | 97.92% | 192 |
| `cComputer::updateRiderPathDifficulty(int, int)` | Matching | 97.62% | 168 |
| `cComputer::shouldRiderTweak` | Matching | 97.37% | 152 |
| `cComputer::shouldRiderGrab` | Matching | 97.37% | 152 |
| `cRider::flagEventPathCheckpoint(tPathCheckpoint const *)` | Matching | 96.88% | 128 |
| `cComputer::readFromReplayFrame(cReplayFramePtr *)` | Matching | 96.67% | 120 |
| `cRider::flagEventReaction(eReactionType, float)` | Matching | 96.43% | 112 |
| `cRider::flagEventMissionSuccess(int, int)` | Matching | 95.83% | 96 |
| `cRider::flagEventAddCollectible(int, int)` | Matching | 95.83% | 96 |
| `cComputer::writeToReplayFrame(cReplayFramePtr *)` | Matching | 95.00% | 80 |
| `cComputer::myOpponentIndex` | Matching | 93.75% | 64 |
| `cComputer::resetCounters` | Matching | 91.67% | 48 |
| `cComputer::checkForAttack(int)` | Matching | 90.00% | 40 |
| `cComputer::initRiderDifficulty` | Matching | 87.50% | 32 |
| `cRider::flagEventMissionStart` | Matching | 87.50% | 32 |
| `cAI::InitGroupAI` | Matching | 87.50% | 32 |

### `ai/control/boardpresscontrol`

14 matching, 0 partial, 5 not started (19 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBoardPressControl::gainFocus(eControlState)` | Matching | 100.00% | 32 |
| `cBoardPressControl::checkForFakie` | Matching | 100.00% | 264 |
| `cBoardPressControl::blendOutOfPivot` | Matching | 100.00% | 368 |
| `cBoardPressControl::handleIntoState(tBoardPressCmd const &)` | Matching | 99.97% | 440 |
| `cBoardPressControl::checkAirMotion` | Matching | 99.25% | 560 |
| `cBoardPressControl::handleExitState(tBoardPressCmd const &)` | Matching | 99.12% | 464 |
| `cBoardPressControl::checkForExit(tBoardPressCmd const &)` | Matching | 98.72% | 328 |
| `cBoardPressControl::changeFakieBoardPress` | Matching | 98.67% | 304 |
| `cBoardPressControl::checkForOllie(tBoardPressCmd const &)` | Matching | 98.60% | 288 |
| `cBoardPressControl::handleBalanceState(tBoardPressCmd const &)` | Matching | 98.32% | 240 |
| `cBoardPressControl::autoCompletePivot` | Matching | 96.78% | 128 |
| `cBoardPressControl::forceExit` | Matching | 95.83% | 96 |
| `cBoardPressControl::loseFocus(eControlState)` | Matching | 91.50% | 48 |
| `cBoardPressControl::handleIntoAirState(tBoardPressCmd const &)` | Matching | 75.00% | 16 |

### `ai/control/bumpcontrol`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBumpControl::update(tBumpCmd const &)` | Matching | 99.21% | 520 |

### `ai/control/cruisecontrol`

3 matching, 0 partial, 1 not started (4 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCruiseControl::loseFocus(eControlState)` | Matching | 97.19% | 144 |
| `cCruiseControl::func_00131CC0` | Matching | 94.44% | 72 |
| `cCruiseControl::gainFocus(eControlState)` | Matching | 83.33% | 24 |

### `ai/control/finishlinecontrol`

2 matching, 0 partial, 2 not started (4 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFinishLineControl::update(tFinishLineCmd const &)` | Matching | 99.96% | 840 |
| `cFinishLineControl::gainFocus(eControlState)` | Matching | 97.68% | 176 |

### `ai/control/gatecontrol`

8 matching, 0 partial, 2 not started (10 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGateControl::doGetupFromSit(tGateCmd const &)` | Matching | 99.98% | 256 |
| `cGateControl::doSit(tGateCmd const &)` | Matching | 99.96% | 112 |
| `cGateControl::isForceLaunch` | Matching | 99.94% | 72 |
| `cGateControl::isLaunchAllowed` | Matching | 99.90% | 80 |
| `cGateControl::doGateRock(tGateCmd const &)` | Matching | 99.07% | 472 |
| `cGateControl::gainFocus(eControlState)` | Matching | 98.77% | 328 |
| `cGateControl::doGateLaunch(tGateCmd const &)` | Matching | 98.76% | 336 |
| `cGateControl::update(tGateCmd const &)` | Matching | 97.92% | 192 |

### `ai/control/handplantcontrol`

3 matching, 1 partial, 3 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cHandplantControl::init(float, tIntersectInfo const &, bool)` | Matching | 99.97% | 128 |
| `cHandplantControl::gainFocus(eControlState)` | Matching | 98.41% | 256 |
| `cHandplantControl::playHandplantAnim(eHandplantMode, cHandplantControlState::eHandplantType)` | Partial | 96.56% | 256 |
| `cHandplantControl::loseFocus(eControlState)` | Matching | 87.38% | 32 |

### `ai/control/naturalaircontrol`

2 matching, 0 partial, 3 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cNaturalAirControl::loseFocus(eControlState)` | Matching | 99.97% | 136 |
| `cNaturalAirControl::gainFocus(eControlState)` | Matching | 99.93% | 272 |

### `ai/control/prewindcontrol`

3 matching, 0 partial, 2 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPrewindControl::loseFocus(eControlState)` | Matching | 100.00% | 8 |
| `cPrewindControl::getFlipSpinInputAng(bool &) const` | Matching | 99.93% | 280 |
| `cPrewindControl::gainFocus(eControlState)` | Matching | 99.92% | 48 |

### `ai/control/railslidecontrol`

5 matching, 0 partial, 4 not started (9 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRailslideControl::checkAirMotion(tRailslideCmd const &)` | Matching | 99.98% | 208 |
| `cRailslideControl::gainFocus(eControlState)` | Matching | 99.90% | 40 |
| `cRailslideControl::checkForUberGrind(int)` | Matching | 97.62% | 168 |
| `cRailslideControl::playGainFocusAnim(bool)` | Matching | 97.62% | 168 |
| `cRailslideControl::loseFocus(eControlState)` | Matching | 83.17% | 24 |

### `ai/control/resetcontrol`

3 matching, 0 partial, 2 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cResetControl::gainFocus(eControlState)` | Matching | 99.99% | 360 |
| `cResetControl::update(tResetCmd const &)` | Matching | 99.98% | 496 |
| `cResetControl::shouldTransition` | Matching | 90.00% | 40 |

### `ai/control/spincontrol`

12 matching, 2 partial, 5 not started (19 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSpinControl::isGrabHeld(void) const` | Matching | 100.00% | 64 |
| `cSpinControl::isTweakHeld(void) const` | Matching | 100.00% | 64 |
| `cSpinControl::isUberHeld(void) const` | Matching | 100.00% | 64 |
| `cSpinControl::checkChangeFakieAir` | Matching | 99.94% | 208 |
| `cSpinControl::gainFocus(eControlState)` | Matching | 99.11% | 480 |
| `cSpinControl::getFlipSpinAng(bool &) const` | Matching | 98.79% | 344 |
| `cSpinControl::calcFlipAxisWeight(void) const` | Matching | 98.53% | 296 |
| `cSpinControl::loseFocus(eControlState)` | Matching | 98.51% | 288 |
| `cSpinControl::predictSpinSec(float &, float &)` | Matching | 98.39% | 256 |
| `cSpinControl::predictFlipSec(float &, float &)` | Matching | 98.39% | 256 |
| `cSpinControl::getOffAxisScale(void) const` | Partial | 98.08% | 144 |
| `cSpinControl::initDesSpin(float, float)` | Matching | 97.64% | 176 |
| `cSpinControl::getInvertScale(void) const` | Partial | 93.92% | 104 |
| `cSpinControl::getFlipSpinInputAng(bool &) const` | Matching | 92.79% | 56 |

### `ai/control/ubergrindcontrol`

0 matching, 0 partial, 4 not started (4 total)

### `ai/control/wipeoutcontrol`

12 matching, 0 partial, 6 not started (18 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cWipeoutControl::updateRecover` | Matching | 100.00% | 400 |
| `cWipeoutControl::loseFocus(eControlState)` | Matching | 100.00% | 120 |
| `cWipeoutControl::playWipeoutAirAnim` | Matching | 99.83% | 232 |
| `cWipeoutControl::playWipeoutGroundAnim` | Matching | 99.83% | 232 |
| `cWipeoutControl::playWipeoutAirRecoverAnim` | Matching | 99.80% | 200 |
| `cWipeoutControl::playWipeoutGroundRecoverAnim` | Matching | 99.80% | 200 |
| `cWipeoutControl::playWipeoutHitTransitionAnim` | Matching | 99.20% | 552 |
| `cWipeoutControl::update(tWipeoutCmd const &)` | Matching | 98.95% | 440 |
| `cWipeoutControl::chooseTumbleAnimRate` | Matching | 98.88% | 360 |
| `cWipeoutControl::gainFocus(eControlState)` | Matching | 98.68% | 312 |
| `cWipeoutControl::updateStuck` | Matching | 97.73% | 176 |
| `cWipeoutControl::playWipeoutGroundImpactAnim` | Matching | 97.71% | 192 |

### `ai/dangerman`

7 matching, 0 partial, 1 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cDangerMan::RemoveDangerVolume(tResourceID &)` | Matching | 100.00% | 160 |
| `cDangerMan::AddDangerElem(tResourceID const &, float, float)` | Matching | 99.99% | 352 |
| `cDangerMan::Reset` | Matching | 97.50% | 160 |
| `cDangerMan::cDangerMan(cAI *)` | Matching | 97.37% | 152 |
| `cDangerMan::RemoveDangerElem(tResourceID const &)` | Matching | 96.67% | 120 |
| `cDangerMan::AddDangerVolume(tResourceID &, int)` | Matching | 96.43% | 112 |
| `cDangerMan::GetRiderDangerLevel(int) const` | Matching | 83.33% | 24 |

### `ai/focusbox`

7 matching, 0 partial, 0 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFocusMan::purgesection(unsigned int)` | Matching | 100.00% | 80 |
| `cFocusMan::addbox(cFocusBox *)` | Matching | 100.00% | 72 |
| `cFocusMan::writeToReplayFrame(cReplayFramePtr *)` | Matching | 100.00% | 248 |
| `cFocusMan::readFromReplayFrame(cReplayFramePtr *)` | Matching | 98.65% | 296 |
| `cFocusMan::removebox(cFocusBox *)` | Matching | 97.06% | 136 |
| `cFocusMan::reset` | Matching | 95.45% | 88 |
| `cFocusMan::addfocusinstance(tInstanceRecord *)` | Matching | 94.44% | 72 |

### `ai/motion/airmotion`

2 matching, 0 partial, 8 not started (10 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAirMotion::loseFocus(eMotionState)` | Matching | 100.00% | 8 |
| `cAirMotion::gainFocus(eMotionState)` | Matching | 99.93% | 56 |

### `ai/motion/groundmotion`

4 matching, 0 partial, 6 not started (10 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGroundMotion::getSnowForce(tSurfData const *, float, float, float)` | Matching | 99.98% | 208 |
| `cGroundMotion::getDigForce(tSurfData const *, float, float, float)` | Matching | 99.97% | 400 |
| `cGroundMotion::loseFocus(eMotionState)` | Matching | 99.93% | 120 |
| `cGroundMotion::gainFocus(eMotionState)` | Matching | 99.92% | 208 |

### `ai/motion/handplantmotion`

2 matching, 1 partial, 5 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cHandplantMotion::resolve` | Matching | 100.00% | 32 |
| `cHandplantMotion::loseFocus(eMotionState)` | Partial | 98.33% | 48 |
| `cHandplantMotion::gainFocus(eMotionState)` | Matching | 95.45% | 88 |

### `ai/motion/railslidemotion`

2 matching, 2 partial, 3 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRailslideMotion::gainFocus(eMotionState)` | Matching | 99.97% | 160 |
| `cRailslideMotion::setCrookedAngle(t4Vector const &)` | Partial | 98.11% | 360 |
| `cRailslideMotion::getRailUpNorm(t4Vector const &)` | Partial | 97.34% | 552 |
| `cRailslideMotion::loseFocus(eMotionState)` | Matching | 93.69% | 64 |

### `ai/motion/staticmotion`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cStaticMotion::resolve` | Matching | 100.00% | 8 |
| `cStaticMotion::step` | Matching | 87.50% | 32 |

### `ai/motion/wipeoutmotion`

7 matching, 0 partial, 9 not started (16 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cWipeoutMotion::step` | Matching | 100.00% | 72 |
| `cWipeoutMotion::resolve` | Matching | 100.00% | 72 |
| `cWipeoutMotion::loseFocus(eMotionState)` | Matching | 100.00% | 8 |
| `cWipeoutMotion::throwRider(t4Vector const &, t4Vector const &)` | Matching | 99.98% | 184 |
| `cWipeoutMotion::stepAirMotion` | Matching | 99.94% | 272 |
| `cWipeoutMotion::gainFocus(eMotionState)` | Matching | 98.27% | 256 |
| `cWipeoutMotion::func_00136D40(t4Vector const &, t4Vector const &, tPose const &)` | Matching | 97.50% | 160 |

### `ai/player`

0 matching, 0 partial, 2 not started (2 total)

### `ai/rider`

58 matching, 3 partial, 53 not started (114 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRiderMetrix::evMissionStart` | Matching | 100.00% | 48 |
| `cRiderMetrix::evMissionSuccess(int, int)` | Matching | 100.00% | 88 |
| `cRiderMetrix::checkForMonsterTrick(tTrickNameDef &)` | Matching | 100.00% | 280 |
| `cRider::initOnce(bool)` | Matching | 100.00% | 104 |
| `cRider::isLoaded` | Matching | 100.00% | 32 |
| `cRider::initBoost` | Matching | 100.00% | 56 |
| `cRider::updateSplitMiscFX` | Matching | 100.00% | 48 |
| `cRider::updateSplitPaused` | Matching | 100.00% | 72 |
| `cRider::updateSplit2` | Matching | 100.00% | 72 |
| `cRider::updateSplit6` | Matching | 100.00% | 40 |
| `cRider::updateSplit7` | Matching | 100.00% | 40 |
| `cRider::renderShadow` | Matching | 100.00% | 40 |
| `cRider::getEventStartPos` | Matching | 100.00% | 96 |
| `cRider::resetForMission` | Matching | 100.00% | 72 |
| `cRider::OnInSeqUpdate(cScriptPlayerEntity *, int, float, float, int)` | Matching | 100.00% | 136 |
| `cRider::setUbersAllowed(int)` | Matching | 100.00% | 24 |
| `cRider::updateTestSurface` | Matching | 100.00% | 8 |
| `cRider::estimateFinishTick` | Matching | 99.98% | 216 |
| `cRider::getMass(void) const` | Matching | 99.97% | 160 |
| `cRider::applyBoost(t4Vector const &)` | Matching | 99.96% | 96 |
| `cRider::updateSplit11` | Matching | 99.94% | 128 |
| `cRider::cancelRiderTransitions` | Matching | 99.93% | 112 |
| `cRiderMetrix::buildTrickName(tTrickNameDef &, bool, bool, int, int)` | Matching | 99.82% | 2272 |
| `cRiderMetrix::earnNameAndPoints(bool, bool, int, int, bool)` | Matching | 99.70% | 1408 |
| `cRider::addRiderMetrix` | Matching | 99.50% | 80 |
| `cRider::getMissionInt(eMissionQuery) const` | Matching | 99.24% | 576 |
| `cRider::updateFinishTest` | Matching | 99.03% | 424 |
| `cRiderMetrix::losePoints` | Matching | 98.61% | 288 |
| `cRiderMetrix::earnName(bool, bool, int, int)` | Matching | 97.90% | 192 |
| `cRider::putAtStartpoint(int, tPathStartType)` | Matching | 97.83% | 184 |
| `cRider::updateSplit10` | Matching | 97.80% | 184 |
| `cRider::updateSplit8` | Matching | 97.62% | 168 |
| `cRider::updateLegIK` | Matching | 97.38% | 160 |
| `cRider::estimateFinishScore` | Matching | 97.37% | 152 |
| `cRider::updateDangerLevel` | Matching | 97.03% | 136 |
| `cRider::quitEvent` | Matching | 96.67% | 120 |
| `cRider::isGroundNormalValid(void) const` | Matching | 96.15% | 104 |
| `cRider::isSafeToDelete` | Matching | 95.41% | 88 |
| `cRider::getGrabAnimSpeedScale(void) const` | Matching | 95.41% | 88 |
| `cRider::addFocusBox` | Matching | 94.95% | 88 |
| `cRider::updateActiveLights` | Matching | 94.95% | 80 |
| `cRider::getIdentity(void) const` | Matching | 93.75% | 64 |
| `cRider::updateTimeWarp(float)` | Matching | 93.69% | 64 |
| `cRider::updateAnimation(float)` | Matching | 92.86% | 56 |
| `cRider::updateOverlapList` | Matching | 92.86% | 56 |
| `cRider::isInVertZone` | Matching | 92.79% | 56 |
| `cRider::EulerToQuat(tQuaternion &, float, float, float)` | Partial | 90.07% | 240 |
| `cRider::getHipPosition(void) const` | Matching | 90.00% | 40 |
| `cRider::flushActiveLights` | Matching | 90.00% | 40 |
| `cRider::setMotionState(eMotionState)` | Matching | 87.50% | 32 |
| `cRider::setControlState(eControlState)` | Matching | 87.50% | 32 |
| `cRider::getControlStateName(void) const` | Matching | 87.50% | 32 |
| `cRider::updateFocus` | Matching | 87.50% | 32 |
| `cRider::updateSplit5` | Matching | 87.50% | 32 |
| `cRider::updateSplit9` | Matching | 87.50% | 32 |
| `cRider::isVertZoneApplicable` | Matching | 87.50% | 32 |
| `cRider::rotateOrientation(t4Vector const &, float)` | Partial | 85.39% | 184 |
| `cRiderMetrix::evDangerLevelChange(int)` | Matching | 75.00% | 16 |
| `cRider::getMotionState(void) const` | Matching | 75.00% | 16 |
| `cRider::getControlState(void) const` | Matching | 75.00% | 16 |
| `cRider::renderLights` | Partial | 74.58% | 48 |

### `ai/rideranim`

33 matching, 1 partial, 3 not started (37 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRiderAnim::onUpdateASYNC_CRUISE3(cAnimSequencer *, cAnimSequence *, float)` | Matching | 100.00% | 104 |
| `cRiderAnim::onUpdateASYNC_CRUISE5(cAnimSequencer *, cAnimSequence *, float)` | Matching | 100.00% | 192 |
| `cRiderAnim::onUpdateASYNC_RAIL(cAnimSequencer *, cAnimSequence *, float)` | Matching | 100.00% | 112 |
| `cRiderAnim::onUpdateASYNC_BRAKE(cAnimSequencer *, cAnimSequence *, float)` | Matching | 100.00% | 56 |
| `cRiderAnim::onUpdateASYNC_AIR_CYC(cAnimSequencer *, cAnimSequence *, float)` | Matching | 100.00% | 32 |
| `cRiderAnim::onUpdateASYNC_HANDPLANT(cAnimSequencer *, cAnimSequence *, float)` | Matching | 100.00% | 80 |
| `cRiderAnim::onUpdateASYNC_BP_BAL(cAnimSequencer *, cAnimSequence *, float)` | Matching | 100.00% | 120 |
| `cRiderAnim::onExpireINTO_PRESS(cAnimSequencer *, cAnimSequence *)` | Matching | 100.00% | 64 |
| `cRiderAnim::onExpireBLENDTO_RAIL(cAnimSequencer *, cAnimSequence *)` | Matching | 100.00% | 72 |
| `cRiderAnim::onUpdateASYNC_BP_PIVOT(cAnimSequencer *, cAnimSequence *, float)` | Matching | 99.98% | 208 |
| `cRiderAnim::onUpdateASYNC_BP_INTO(cAnimSequencer *, cAnimSequence *, float)` | Matching | 99.98% | 200 |
| `cRiderAnim::onUpdateASYNC_PREWIND(cAnimSequencer *, cAnimSequence *, float)` | Matching | 99.97% | 160 |
| `cRiderAnim::update3Cycle(cAnimSequencer *, cAnimSequence *, float, tGameAnimDataID, tGameAnimDataID, tGameAnimDataID, float)` | Matching | 99.97% | 352 |
| `cRiderAnim::update5Cycle(cAnimSequencer *, cAnimSequence *, float, tGameAnimDataID, tGameAnimDataID, tGameAnimDataID, tGameAnimDataID, tGameAnimDataID, float)` | Matching | 99.97% | 464 |
| `cRiderAnim::updatePosNegSlider(cAnimSequencer *, cAnimSequence *, float, tGameAnimDataID, tGameAnimDataID, float)` | Matching | 99.95% | 232 |
| `cRiderAnim::updateIntoCycle(cAnimSequencer *, cAnimSequence *, float, tGameAnimDataID, tGameAnimDataID)` | Matching | 99.93% | 280 |
| `cRiderAnim::onExpireINTO_SPIN_CYC(cAnimSequencer *, cAnimSequence *)` | Matching | 99.83% | 232 |
| `cRiderAnim::onUpdateASYNC_GATEROCK(cAnimSequencer *, cAnimSequence *, float)` | Matching | 97.03% | 136 |
| `cRiderAnim::onUpdateASYNC_AIR_ADJ(cAnimSequencer *, cAnimSequence *, float)` | Partial | 96.90% | 448 |
| `cRiderAnim::onUpdateFWD(cAnimSequencer *, cAnimSequence *, float)` | Matching | 96.84% | 128 |
| `cRiderAnim::onUpdateHOLD_LAST(cAnimSequencer *, cAnimSequence *, float)` | Matching | 96.84% | 128 |
| `cRiderAnim::onUpdateCYCLE(cAnimSequencer *, cAnimSequence *, float)` | Matching | 96.84% | 128 |
| `cRiderAnim::onUpdateASYNC_UBERGRIND(cAnimSequencer *, cAnimSequence *, float)` | Matching | 96.67% | 120 |
| `cRiderAnim::mapAIDToGAD(tAIAnimID) const` | Matching | 93.69% | 64 |
| `cRiderAnim::onExpireBLENDTO_AIR(cAnimSequencer *, cAnimSequence *)` | Matching | 91.67% | 48 |
| `cRiderAnim::triggerAnimSound(unsigned short)` | Matching | 91.58% | 48 |
| `cRiderAnim::onExpireNOP(cAnimSequencer *, cAnimSequence *)` | Matching | 90.00% | 40 |
| `cRiderAnim::onExpireINTO_AIR(cAnimSequencer *, cAnimSequence *)` | Matching | 87.50% | 32 |
| `cRiderAnim::onExpireINTO_CRUISE(cAnimSequencer *, cAnimSequence *)` | Matching | 87.50% | 32 |
| `cRiderAnim::onExpireINTO_FL_STAND(cAnimSequencer *, cAnimSequence *)` | Matching | 87.50% | 32 |
| `cRiderAnim::onExpireINTO_RSFS(cAnimSequencer *, cAnimSequence *)` | Matching | 87.50% | 32 |
| `cRiderAnim::onExpireBLENDTO_CRUISE(cAnimSequencer *, cAnimSequence *)` | Matching | 87.50% | 32 |
| `cRiderAnim::onExpireBLENDTO_GEAR_CYC(cAnimSequencer *, cAnimSequence *)` | Matching | 87.50% | 32 |
| `cRiderAnim::linkToRider(cRider *)` | Matching | 83.33% | 24 |

### `ai/ridercontrol`

6 matching, 0 partial, 5 not started (11 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRider::doChangeFakie` | Matching | 99.98% | 496 |
| `cRider::snapAxisIncrement(float &, float &, float, float)` | Matching | 99.17% | 504 |
| `cRider::checkForReaction` | Matching | 99.11% | 496 |
| `cRider::checkForReset(bool, eAutoReset)` | Matching | 97.70% | 176 |
| `cRider::getStartGateKneeOffset` | Matching | 95.45% | 88 |
| `cRider::getStartGateHorizOffset` | Matching | 95.00% | 80 |

### `ai/riderhandler`

10 matching, 0 partial, 8 not started (18 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRiderHandler::_setMotionState(eMotionState)` | Matching | 100.00% | 64 |
| `cRiderHandler::loseMotionState(eMotionState)` | Matching | 100.00% | 136 |
| `cRiderHandler::gainMotionState(eMotionState)` | Matching | 100.00% | 136 |
| `cRiderHandler::_setControlState(eControlState)` | Matching | 100.00% | 64 |
| `cRiderHandler::updateControl(tControlCmd const &)` | Matching | 99.85% | 264 |
| `cRiderHandler::gainControlState(eControlState)` | Matching | 99.84% | 248 |
| `cRiderHandler::loseControlState(eControlState)` | Matching | 99.78% | 184 |
| `cRiderHandler::stepMotion` | Matching | 99.74% | 152 |
| `cRiderHandler::resolveMotion` | Matching | 99.74% | 152 |
| `cRiderHandler::_getControlStateName(void) const` | Matching | 99.17% | 48 |

### `ai/ridermetrix`

65 matching, 0 partial, 0 not started (65 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cHUDFX::cHUDFX(void)` | Matching | 100.00% | 16 |
| `cHUDFX::set(eHUDFXID, char const *, float, int)` | Matching | 100.00% | 96 |
| `cRiderMetrix::~cRiderMetrix(void)` | Matching | 100.00% | 80 |
| `cRiderMetrix::resetHUDfx` | Matching | 100.00% | 72 |
| `cRiderMetrix::reset` | Matching | 100.00% | 120 |
| `cRiderMetrix::resetTotals` | Matching | 100.00% | 64 |
| `cRiderMetrix::cancelComboChainReset` | Matching | 100.00% | 16 |
| `cRiderMetrix::delayComboChainReset(float)` | Matching | 100.00% | 16 |
| `cRiderMetrix::resetCurTrick` | Matching | 100.00% | 200 |
| `cRiderMetrix::getCurTrickPower(void) const` | Matching | 100.00% | 8 |
| `cRiderMetrix::removeHUDfx(eHUDFXID)` | Matching | 100.00% | 120 |
| `cRiderMetrix::evFinishRace` | Matching | 100.00% | 32 |
| `cRiderMetrix::evSplitTime(int)` | Matching | 100.00% | 48 |
| `cRiderMetrix::evSplitPoints(int)` | Matching | 100.00% | 48 |
| `cRiderMetrix::evUberGrindStart(eTrickNameUberGrind, int)` | Matching | 100.00% | 32 |
| `cRiderMetrix::evPressStart(int)` | Matching | 100.00% | 64 |
| `cRiderMetrix::evWipeout(bool)` | Matching | 100.00% | 168 |
| `cRiderMetrix::evHandplantEnd` | Matching | 100.00% | 96 |
| `cRiderMetrix::earnComboChain` | Matching | 99.99% | 288 |
| `cRiderMetrix::evLand(bool, bool, int, int)` | Matching | 99.98% | 248 |
| `cRiderMetrix::evAddCash(eRiderMetrixCashSource, int)` | Matching | 99.98% | 400 |
| `cRiderMetrix::evGrabHold(eTrickNameGrab)` | Matching | 99.96% | 208 |
| `cHUDFX::update` | Matching | 99.95% | 80 |
| `cRiderMetrix::evWipeoutRecover(bool)` | Matching | 99.94% | 64 |
| `cRiderMetrix::evReset(bool)` | Matching | 99.93% | 120 |
| `cRiderMetrix::updateStaticHUD` | Matching | 99.86% | 4120 |
| `cRiderMetrix::update` | Matching | 99.55% | 952 |
| `cHUDFX::set(eHUDFXID, int, float, int)` | Matching | 99.44% | 144 |
| `cRiderMetrix::addToHistory(tTrickNameDef const *)` | Matching | 98.61% | 288 |
| `cRiderMetrix::updateBonusLevelAndCalcPoints(int &, float, tHoldBonusDB const *, eHUDFXID)` | Matching | 98.44% | 256 |
| `cRiderMetrix::evAddPoints(int)` | Matching | 98.42% | 256 |
| `cRiderMetrix::evCheckpoint(int)` | Matching | 98.26% | 232 |
| `cRiderMetrix::linkToRider(cRider *)` | Matching | 97.96% | 216 |
| `cRiderMetrix::evReleaseGrab(eTrickNameGrab)` | Matching | 97.92% | 192 |
| `cRiderMetrix::evTakeoff(bool, bool)` | Matching | 97.92% | 192 |
| `cRiderMetrix::addToComboChain(int)` | Matching | 97.90% | 192 |
| `cRiderMetrix::hasActiveHUDfx(eHUDFXID)` | Matching | 97.73% | 176 |
| `cRiderMetrix::evLateSpin(bool)` | Matching | 97.62% | 168 |
| `cRiderMetrix::addHUDfx(eHUDFXID, char const *, float, int)` | Matching | 97.50% | 160 |
| `cRiderMetrix::addHUDfx(eHUDFXID, int, float, int)` | Matching | 97.50% | 160 |
| `cRiderMetrix::evUberGrindEnd(int)` | Matching | 97.50% | 160 |
| `cRiderMetrix::evPressEnd` | Matching | 97.50% | 160 |
| `cRiderMetrix::allocHUDfx(eHUDFXID)` | Matching | 97.22% | 144 |
| `cRiderMetrix::addGrab(eTrickNameGrab)` | Matching | 97.06% | 136 |
| `cHUDFX::setAsync(eHUDFXID, int, float, int)` | Matching | 97.00% | 160 |
| `cRiderMetrix::evCollectMultiplier(float)` | Matching | 96.67% | 120 |
| `cHUDFX::setAsync(eHUDFXID, char const *, float, int)` | Matching | 96.43% | 112 |
| `cRiderMetrix::addTrick(tTrickNameDef const *, bool)` | Matching | 96.39% | 112 |
| `cRiderMetrix::calcTrickLevel(int) const` | Matching | 95.45% | 88 |
| `cRiderMetrix::getCurTrickPointsWithMult(void) const` | Matching | 94.95% | 80 |
| `cRiderMetrix::cRiderMetrix(void)` | Matching | 94.44% | 72 |
| `cRiderMetrix::evFrag` | Matching | 94.44% | 72 |
| `cRiderMetrix::getCurTrickPoints(void) const` | Matching | 94.39% | 72 |
| `cRiderMetrix::evHandplantStart(eTrickNameHandplant)` | Matching | 94.39% | 72 |
| `cHUDFX::copyDispStr(char const *)` | Matching | 93.75% | 64 |
| `cRiderMetrix::resetComboChain` | Matching | 93.75% | 64 |
| `cRiderMetrix::getCurTrickStyleSubPoints(void) const` | Matching | 93.69% | 64 |
| `cRiderMetrix::evSpin(float)` | Matching | 93.69% | 64 |
| `cRiderMetrix::evFlip(float)` | Matching | 93.69% | 64 |
| `cRiderMetrix::writeToReplayFrame(cBxReplayFrame *)` | Matching | 92.86% | 56 |
| `cRiderMetrix::readFromReplayFrame(cBxReplayFrame *)` | Matching | 92.86% | 56 |
| `cRiderMetrix::evAutoResetSurface` | Matching | 92.86% | 56 |
| `cRiderMetrix::evPressPivot(int)` | Matching | 91.58% | 48 |
| `cRiderMetrix::setInitialPointsTotal(int)` | Matching | 87.50% | 32 |
| `cRiderMetrix::evRailSpin(float, int)` | Matching | 87.50% | 32 |

### `animation/animdatabase`

6 matching, 0 partial, 4 not started (10 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimDataBase::purgeChanCache` | Matching | 100.00% | 272 |
| `cAdfDataSource::cAdfDataSource(char const *)` | Matching | 100.00% | 64 |
| `cAdfDataSource::~cAdfDataSource(void)` | Matching | 100.00% | 80 |
| `gGenCacheBucket(int, int)` | Matching | 98.49% | 304 |
| `cAdfDataSource::populateFromData(void *)` | Matching | 92.86% | 56 |
| `cAdfDataSource::cAdfDataSource(void *)` | Matching | 91.67% | 48 |

### `animation/animmodel`

10 matching, 0 partial, 15 not started (25 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimModel::init(int, int)` | Matching | 100.00% | 120 |
| `cAnimModel::applyOffset(t4Vector const &)` | Matching | 100.00% | 272 |
| `cAnimModel::getBoneSkelIndex(int, char const *)` | Matching | 100.00% | 160 |
| `cAnimModel::getGraftMask(int, char const *)` | Matching | 99.91% | 448 |
| `cAnimModel::func_0030EA80(int, int)` | Matching | 98.21% | 224 |
| `cAnimModel::buildSkelMatrices` | Matching | 96.15% | 104 |
| `cAnimModel::isPartEnabled(int, int) const` | Matching | 95.45% | 88 |
| `cAnimModel::addAnimMinPart(int)` | Matching | 92.86% | 56 |
| `cAnimModel::setScale(float, float)` | Matching | 91.67% | 48 |
| `cAnimModel::addTextureFile(void const *)` | Matching | 87.50% | 32 |

### `animation/animsequencer`

32 matching, 0 partial, 6 not started (38 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimSequence::updateSubAnim(int, float)` | Matching | 100.00% | 592 |
| `cAnimSequence::updateWeight(float)` | Matching | 100.00% | 104 |
| `cAnimSequence::checkTriggersAtTime(float)` | Matching | 100.00% | 112 |
| `cAnimSequence::fadeWeight(float, float)` | Matching | 100.00% | 16 |
| `cAnimSequence::fadeOutAndExpire(float)` | Matching | 100.00% | 80 |
| `cAnimSequence::addTrigger(float, int)` | Matching | 100.00% | 104 |
| `cAnimSequence::addEndTrigger(int)` | Matching | 100.00% | 96 |
| `cAnimSequence::removeAllTriggers` | Matching | 100.00% | 72 |
| `cAnimSequence::getNetWeight(int)` | Matching | 100.00% | 96 |
| `cAnimSequencer::playAndHold(int, tAnimID, float)` | Matching | 100.00% | 112 |
| `cAnimSequencer::playAndLoop(int, tAnimID, float)` | Matching | 100.00% | 112 |
| `cAnimSequencer::expire(cAnimSequence *)` | Matching | 100.00% | 112 |
| `cAnimSequencer::expireAll` | Matching | 100.00% | 104 |
| `cAnimSequencer::fadeOutAndExpireAll(float)` | Matching | 100.00% | 72 |
| `cAnimSequencer::removeAllEndTriggers(int)` | Matching | 100.00% | 72 |
| `cAnimSequence::setSubAnim(int, tAnimID)` | Matching | 99.95% | 160 |
| `cAnimSequence::readFromReplayFrame(cBxReplayFrame *)` | Matching | 99.40% | 664 |
| `cAnimSequence::writeToReplayFrame(cBxReplayFrame *)` | Matching | 99.38% | 640 |
| `cAnimSequencer::getAnimBlendFrames(tAnimBlendFrame *, int)` | Matching | 98.44% | 256 |
| `cAnimSequencer::readFromReplayFrame(cBxReplayFrame *)` | Matching | 98.39% | 248 |
| `cAnimSequence::checkTriggers(float, float)` | Matching | 98.08% | 208 |
| `cAnimSequence::cAnimSequence(int)` | Matching | 97.62% | 168 |
| `cAnimSequencer::writeToReplayFrame(cBxReplayFrame *)` | Matching | 97.22% | 144 |
| `cAnimSequencer::newSequence(int)` | Matching | 96.43% | 112 |
| `cAnimSequence::setEndTriggers` | Matching | 96.15% | 104 |
| `cAnimSequence::removeEndTrigger(int)` | Matching | 95.83% | 96 |
| `cAnimSequencer::appendSequence(cAnimSequence *)` | Matching | 95.83% | 96 |
| `cAnimSequencer::getSequence(int)` | Matching | 90.00% | 40 |
| `cAnimSequence::setSubAnimTime(int, float)` | Matching | 87.50% | 32 |
| `cAnimSequence::setSubAnimWeight(int, float)` | Matching | 83.33% | 24 |
| `cAnimSequence::setSubAnimType(int, cAnimSequence::eSequenceType)` | Matching | 83.33% | 24 |
| `cAnimSequencer::init` | Matching | 75.00% | 16 |

### `animation/dcmpmain`

0 matching, 0 partial, 1 not started (1 total)

### `animation/gameanimmap`

8 matching, 0 partial, 14 not started (22 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGameAnimMap::setMap(unsigned int, tAnimID)` | Matching | 100.00% | 64 |
| `cGameAnimMap::func_00315070(tAnimID)` | Matching | 100.00% | 64 |
| `cGameAnimMap::func_003150B0` | Matching | 100.00% | 8 |
| `tUnknownAnimFlags::func_003159E8(int) const` | Matching | 100.00% | 24 |
| `cGameAnimMap::remSource(cAdfDataSource *)` | Matching | 97.03% | 136 |
| `cGameAnimMap::lookupGAD(unsigned int)` | Matching | 96.15% | 104 |
| `tUnknownAnimFlags::func_003159B8(int)` | Matching | 91.67% | 48 |
| `cRiderAnimBase::setOrientationOffset(tPose const &)` | Matching | 83.33% | 24 |

### `animation/mdfarchive`

2 matching, 0 partial, 4 not started (6 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMdfArchive::getModelPart(char const *) const` | Matching | 100.00% | 152 |
| `cMdfArchive::getModelPartByIndex(int) const` | Matching | 100.00% | 176 |

### `animation/rideranimbase`

23 matching, 0 partial, 10 not started (33 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAIAnimEventMap::getAnimPlayAttr(tAIAnimID)` | Matching | 100.00% | 24 |
| `cAIAnimEventMap::mapAIDToGAD(tAIAnimID, unsigned int) const` | Matching | 100.00% | 336 |
| `cRiderAnimBase::reset` | Matching | 100.00% | 152 |
| `cRiderAnimBase::getCurrentAnimCategory(tAIAnimSequencerID) const` | Matching | 100.00% | 56 |
| `cRiderAnimBase::getCurrentAnimSequence(tAIAnimSequencerID)` | Matching | 100.00% | 40 |
| `cRiderAnimBase::changeHeadingOffset(float)` | Matching | 100.00% | 168 |
| `cRiderAnimBase::getCurrentAnimID(tAIAnimSequencerID) const` | Matching | 100.00% | 16 |
| `cRiderAnimBase::playInto(cAnimSequencer *, cAnimSequence *, tAIAnimID)` | Matching | 100.00% | 184 |
| `cRiderAnimBase::playBlendIn(cAnimSequencer *, cAnimSequence *, tAIAnimID)` | Matching | 100.00% | 80 |
| `cRiderAnimBase::getAIAnimEventTime(tAIAnimID, int) const` | Matching | 99.94% | 200 |
| `cRiderAnimBase::initAIAnimEventMap` | Matching | 99.21% | 56 |
| `cAIAnimEventMap::initMaps` | Matching | 98.68% | 304 |
| `cRiderAnimBase::getAIAnimFrame(tAIAnimID, float, tAnimID)` | Matching | 98.66% | 304 |
| `cRiderAnimBase::expireAnimation` | Matching | 98.48% | 264 |
| `cRiderAnimBase::play(tAIAnimID, bool, float)` | Matching | 98.35% | 248 |
| `cRiderAnimBase::updateAnimation(float, bool)` | Matching | 98.08% | 208 |
| `cRiderAnimBase::setupAnimation(bool)` | Matching | 98.00% | 200 |
| `cRiderAnimBase::playFromAnimID(tAIAnimID, tAnimID, float)` | Matching | 97.92% | 192 |
| `cRiderAnimBase::getAIAnimDuration(tAIAnimID) const` | Matching | 97.14% | 144 |
| `cRiderAnimBase::blendOutAll(tAIAnimSequencerID, float)` | Matching | 96.67% | 120 |
| `cRiderAnimBase::cRiderAnimBase(void)` | Matching | 96.47% | 136 |
| `cRiderAnimBase::getCurrentAnimFramePercent(tAIAnimSequencerID) const` | Matching | 92.86% | 56 |
| `cRiderAnimBase::isCurrentAnimEndFlag(tAIAnimSequencerID) const` | Matching | 91.67% | 48 |

### `apt/aptfe`

0 matching, 0 partial, 1 not started (1 total)

### `be/be`

10 matching, 0 partial, 2 not started (12 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBE::getDataSize` | Matching | 100.00% | 8 |
| `cBE::writeToData(void *)` | Matching | 100.00% | 112 |
| `cBE::getInterface(eBE_Interface)` | Matching | 99.94% | 64 |
| `cBE::getBE` | Matching | 99.64% | 200 |
| `cBE::writeToReplayFrame(cReplayFramePtr *)` | Matching | 97.47% | 160 |
| `cBE::readFromReplayFrame(cReplayFramePtr *)` | Matching | 97.47% | 160 |
| `cBE::purgeBE` | Matching | 97.11% | 144 |
| `cBE::setState(int)` | Matching | 96.81% | 128 |
| `cBE::newProfile(char)` | Matching | 93.69% | 64 |
| `cBE::readFromData(void *)` | Matching | 87.50% | 32 |

### `be/bedbbolt`

19 matching, 0 partial, 14 not started (33 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUnknownBoltDB::func_0014D448(int, int)` | Matching | 100.00% | 128 |
| `cUnknownBoltDB::func_0014D908(tUnknownCharBolt *, int)` | Matching | 100.00% | 128 |
| `cUnknownBoltDB::func_0014D988(int)` | Matching | 100.00% | 16 |
| `cUnknownBoltDB::func_0014DA08(int)` | Matching | 100.00% | 16 |
| `cUnknownBoltDB::func_0014DA18(int)` | Matching | 100.00% | 16 |
| `cUnknownBoltDB::func_0014DA28(int, int)` | Matching | 100.00% | 120 |
| `cUnknownBoltDB::func_0014DAC0(int, int, int *)` | Matching | 100.00% | 128 |
| `cUnknownBoltDB::func_0014DC00(int)` | Matching | 100.00% | 16 |
| `cUnknownBoltDB::func_0014DC10(int)` | Matching | 100.00% | 48 |
| `cUnknownBoltDB::func_0014D4C8(int, int)` | Matching | 97.22% | 144 |
| `cUnknownBoltDB::func_0014C2B0` | Matching | 96.43% | 112 |
| `cUnknownBoltDB::func_0014C548(int, int, int)` | Matching | 94.44% | 72 |
| `cUnknownBoltDB::func_0014C590(int, int, int)` | Matching | 94.44% | 72 |
| `cUnknownBoltDB::func_0014C5D8(int, int, int)` | Matching | 94.44% | 72 |
| `cUnknownBoltDB::~cUnknownBoltDB(void)` | Matching | 94.44% | 72 |
| `cUnknownBoltDB::cUnknownBoltDB(void)` | Matching | 92.86% | 56 |
| `cUnknownBoltDB::func_0014D998(int)` | Matching | 92.86% | 56 |
| `cUnknownBoltDB::func_0014D9D0(int)` | Matching | 92.86% | 56 |
| `cUnknownBoltDB::func_0014DAA0(int, int)` | Matching | 87.50% | 32 |

### `be/bedbprofile`

7 matching, 0 partial, 8 not started (15 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEProfileLib::func_00151BD0` | Matching | 100.00% | 80 |
| `cBEProfileLib::func_00151C48(int, bool)` | Matching | 100.00% | 72 |
| `cBEProfileLib::func_00152340(int)` | Matching | 100.00% | 40 |
| `cBECharProfileDB::getScoreStats(eBELocationID, eBEGameEvent)` | Matching | 95.00% | 80 |
| `cBEProfileLib::func_001515B8` | Matching | 94.44% | 72 |
| `cBEProfileLib::func_00152368(int, int)` | Matching | 91.67% | 48 |
| `cBEProfileLib::func_00151C20(int)` | Matching | 90.00% | 40 |

### `be/bedbreward`

9 matching, 0 partial, 4 not started (13 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEUserAwards::coutBits(int, unsigned char const *) const` | Matching | 100.00% | 104 |
| `cBEUserAwards::getNumAwards(int, int) const` | Matching | 100.00% | 24 |
| `cBEUserAwards::func_0015A768(int) const` | Matching | 100.00% | 16 |
| `cBERewardDB::cBERewardDB(void)` | Matching | 100.00% | 88 |
| `cBEUserAwards::getTotalNumAwards(void) const` | Matching | 95.83% | 96 |
| `cBERewardDB::~cBERewardDB(void)` | Matching | 94.44% | 72 |
| `cBEUserAwards::setBit(int, unsigned char *) const` | Matching | 93.75% | 64 |
| `cBEUserAwards::clear` | Matching | 92.86% | 56 |
| `cBEUserAwards::isBitSet(int, unsigned char const *) const` | Matching | 92.86% | 56 |

### `be/beintaggression`

5 matching, 0 partial, 1 not started (6 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00155AA0()` | Matching | 100.00% | 8 |
| `func_00155AA8()` | Matching | 100.00% | 8 |
| `cBEAggressionInterface::getAggression(int, int)` | Matching | 100.00% | 160 |
| `cBEAggressionInterface::applyAggression(int, int, eBEAggBehaviors)` | Matching | 99.35% | 616 |
| `cBEAggressionInterface::getThis` | Matching | 94.35% | 80 |

### `be/beintbagt`

11 matching, 0 partial, 11 not started (22 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEBAGTInterface::getGrabPoints(eTrickNameGrab) const` | Matching | 100.00% | 24 |
| `cBEBAGTInterface::getGrabPointsPerSec(eTrickNameGrab) const` | Matching | 100.00% | 24 |
| `cBEBAGTInterface::getThis` | Matching | 99.42% | 96 |
| `cBEBAGTInterface::submit` | Matching | 98.80% | 368 |
| `cBEBAGTInterface::discard` | Matching | 98.80% | 368 |
| `cBEBAGTInterface::getGrabAnim(int, int) const` | Matching | 87.50% | 32 |
| `cBEBAGTInterface::func_001500F8(int, int) const` | Matching | 87.50% | 32 |
| `cBEBAGTInterface::func_00150118(int, int) const` | Matching | 87.50% | 32 |
| `cBEBAGTInterface::getTweakAnim(int, int) const` | Matching | 87.50% | 32 |
| `cBEBAGTInterface::func_00150158(int, int) const` | Matching | 87.50% | 32 |
| `cBEBAGTInterface::func_00150178(int, int) const` | Matching | 87.50% | 32 |

### `be/beintbolt`

8 matching, 0 partial, 8 not started (16 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEBoltInterface::func_0014B2F8(int)` | Matching | 100.00% | 128 |
| `cBEBoltInterface::func_0014BD78` | Matching | 100.00% | 32 |
| `cBEBoltInterface::func_0014BD98` | Matching | 100.00% | 32 |
| `cBEBoltInterface::func_0014B700(int)` | Matching | 95.00% | 168 |
| `cBEBoltInterface::func_0014BDC8(int, int, int)` | Matching | 92.86% | 56 |
| `cBEBoltInterface::func_0014BE00(int, int, int)` | Matching | 92.86% | 56 |
| `cBEBoltInterface::func_0014BE38(int, int, int)` | Matching | 92.86% | 56 |
| `cBEBoltInterface::func_0014BDB8` | Matching | 75.00% | 16 |

### `be/beintcharacter`

7 matching, 0 partial, 1 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBECharacterInterface::getName(int)` | Matching | 100.00% | 48 |
| `cBECharacterInterface::getIsGoofyFoot(int) const` | Matching | 100.00% | 56 |
| `cBECharacterInterface::getScale(int) const` | Matching | 99.79% | 344 |
| `cBECharacterInterface::getShortName(int)` | Matching | 99.29% | 112 |
| `cBECharacterInterface::func_0014EEC8(int, int)` | Matching | 99.29% | 56 |
| `cBECharacterInterface::getThis` | Matching | 94.35% | 80 |
| `cBECharacterInterface::getWeight(int)` | Matching | 93.75% | 64 |

### `be/beintecon`

11 matching, 0 partial, 5 not started (16 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEEconInterface::getMoney(int, eBECharacters) const` | Matching | 100.00% | 56 |
| `cBEEconInterface::getMoney(int) const` | Matching | 100.00% | 96 |
| `cBEEconInterface::getTotalMoneyEarned(int, eBECharacters) const` | Matching | 100.00% | 56 |
| `cBEEconInterface::getTotalMoneyEarned(int) const` | Matching | 100.00% | 96 |
| `cBEEconInterface::func_00150A90(int, int, int)` | Matching | 100.00% | 80 |
| `cBEEconInterface::func_00150AE0(int, int)` | Matching | 100.00% | 104 |
| `cBEEconInterface::reduceMoney(int, eBECharacters, unsigned int)` | Matching | 100.00% | 64 |
| `cBEEconInterface::getThis` | Matching | 94.35% | 80 |
| `cBEEconInterface::func_00150A58(int, int, int)` | Matching | 92.86% | 56 |
| `cBEEconInterface::getCollectableCash(eBEPeakID) const` | Matching | 92.86% | 56 |
| `cBEEconInterface::getMissionCash(int) const` | Matching | 92.86% | 56 |

### `be/beintmission`

43 matching, 0 partial, 9 not started (52 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEMissionInterface::getTotalCollectForPeak(eBEPeakID) const` | Matching | 100.00% | 104 |
| `cBEMissionInterface::getCurrentCollectForMnt(int, unsigned int) const` | Matching | 100.00% | 160 |
| `cBEMissionInterface::getCurrentCollectForSection(int, eBELocationID) const` | Matching | 100.00% | 160 |
| `cBEMissionInterface::func_00153688(int, eBECharacters, eBEPeakID) const` | Matching | 100.00% | 128 |
| `cBEMissionInterface::isMissionCompleted(unsigned int) const` | Matching | 100.00% | 88 |
| `cBEMissionInterface::isMissionReady(unsigned int) const` | Matching | 100.00% | 88 |
| `cBEMissionInterface::isMissionAvailable(unsigned int) const` | Matching | 100.00% | 88 |
| `cBEMissionInterface::isMissionShowIcon(unsigned int) const` | Matching | 100.00% | 88 |
| `cBEMissionInterface::setIsReady(unsigned int, bool)` | Matching | 100.00% | 112 |
| `cBEMissionInterface::setIsAvailable(unsigned int, bool)` | Matching | 100.00% | 112 |
| `cBEMissionInterface::setIsCompleted(unsigned int, bool)` | Matching | 100.00% | 112 |
| `cBEMissionInterface::setIsShowIcon(unsigned int, bool)` | Matching | 100.00% | 112 |
| `cBEMissionInterface::getMissionIdx(unsigned int) const` | Matching | 100.00% | 56 |
| `cBEMissionInterface::getNumberCompletedMissionsOnTrack(eBELocationID, eBEMedalID) const` | Matching | 100.00% | 136 |
| `cBEMissionInterface::getNumberCompletedMissionsOnPeak(eBEPeakID) const` | Matching | 100.00% | 240 |
| `cBEMissionInterface::getMissionIDOnTrack(int, eBELocationID) const` | Matching | 100.00% | 72 |
| `cBEMissionInterface::getPictureFileName(eBELocationID) const` | Matching | 100.00% | 64 |
| `func_001547D8()` | Matching | 100.00% | 8 |
| `func_001547E0()` | Matching | 100.00% | 8 |
| `cBEMissionInterface::getMissionName(unsigned int)` | Matching | 99.95% | 80 |
| `cBEMissionInterface::getMissionNameID(unsigned int)` | Matching | 99.95% | 80 |
| `cBEMissionInterface::getMissionLongDesc(unsigned int)` | Matching | 99.95% | 80 |
| `cBEMissionInterface::isBitSet(int, int, unsigned int) const` | Matching | 99.79% | 192 |
| `cBEMissionInterface::getNumberCompletedMissionsOnPeakByChar(int, eBECharacters, eBEPeakID) const` | Matching | 99.76% | 184 |
| `cBEMissionInterface::getPictureDBRecord(eBELocationID) const` | Matching | 98.28% | 232 |
| `cBEMissionInterface::writeToReplayFrame(cReplayFramePtr *)` | Matching | 97.50% | 176 |
| `cBEMissionInterface::readFromReplayFrame(cReplayFramePtr *)` | Matching | 97.50% | 176 |
| `cBEMissionInterface::getCurrentCollectByType(int, unsigned int) const` | Matching | 97.06% | 136 |
| `cBEMissionInterface::getNumberMissionsOnPeak(eBEPeakID) const` | Matching | 96.67% | 120 |
| `cBEMissionInterface::setIsLocked(unsigned int, bool)` | Matching | 96.43% | 112 |
| `cBEMissionInterface::isMissionLocked(unsigned int) const` | Matching | 95.45% | 88 |
| `cBEMissionInterface::getThis` | Matching | 94.85% | 80 |
| `cBEMissionInterface::isSessionPoint(int, eBELocationID) const` | Matching | 94.44% | 72 |
| `cBEMissionInterface::getTotalCollectForSection(eBELocationID) const` | Matching | 93.75% | 64 |
| `cBEMissionInterface::getNumberMissionsOnTrack(eBELocationID) const` | Matching | 93.75% | 64 |
| `cBEMissionInterface::getLocationID(unsigned int) const` | Matching | 92.86% | 56 |
| `cBEMissionInterface::getPoints(unsigned int) const` | Matching | 92.86% | 56 |
| `cBEMissionInterface::getDiffLevel(unsigned int) const` | Matching | 92.86% | 56 |
| `cBEMissionInterface::getNextMissionID(unsigned int) const` | Matching | 92.86% | 56 |
| `cBEMissionInterface::getNumberSessionsOnTrack(eBELocationID) const` | Matching | 92.86% | 56 |
| `cBEMissionInterface::func_001547A0(unsigned int) const` | Matching | 92.86% | 56 |
| `cBEMissionInterface::getNumberMissions(void) const` | Matching | 90.00% | 40 |
| `cBEMissionInterface::getMissionID(int) const` | Matching | 90.00% | 40 |

### `be/beintnetwork`

6 matching, 0 partial, 4 not started (10 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENetworkInterface::getSyncDataSize(void) const` | Matching | 100.00% | 8 |
| `cBENetworkInterface::submit` | Matching | 98.00% | 200 |
| `cBENetworkInterface::discard` | Matching | 98.00% | 200 |
| `cBENetworkInterface::postInitBE` | Matching | 96.67% | 120 |
| `cBENetworkInterface::getThis` | Matching | 94.35% | 80 |
| `cBENetworkInterface::copyProfile(int, int)` | Matching | 92.86% | 56 |

### `be/beintnewrace`

35 matching, 0 partial, 3 not started (38 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENewRaceInterface::getSectionFile(int) const` | Matching | 100.00% | 24 |
| `cBENewRaceInterface::setGamePath(eBEGamePath)` | Matching | 100.00% | 224 |
| `cBENewRaceInterface::getEventName(void) const` | Matching | 100.00% | 32 |
| `cBENewRaceInterface::getEventName(int) const` | Matching | 100.00% | 24 |
| `cBENewRaceInterface::getModeName(void) const` | Matching | 100.00% | 32 |
| `cBENewRaceInterface::getModeName(int) const` | Matching | 100.00% | 24 |
| `cBENewRaceInterface::getRival(void) const` | Matching | 100.00% | 200 |
| `cBENewRaceInterface::getTimeLimit(int) const` | Matching | 99.98% | 216 |
| `cBENewRaceInterface::setGameMode(eBEGameMode)` | Matching | 99.49% | 792 |
| `cBENewRaceInterface::getLocation(void) const` | Matching | 99.38% | 32 |
| `cBENewRaceInterface::setGameEvent(eBEGameEvent)` | Matching | 98.84% | 344 |
| `cBENewRaceInterface::getLocationName(void) const` | Matching | 98.75% | 32 |
| `cBENewRaceInterface::getLocationShortName(void) const` | Matching | 98.75% | 32 |
| `cBENewRaceInterface::getPathName(void) const` | Matching | 98.75% | 32 |
| `cBENewRaceInterface::getLocationBigFile(int) const` | Matching | 98.33% | 24 |
| `cBENewRaceInterface::getLocationFile(int) const` | Matching | 98.33% | 24 |
| `cBENewRaceInterface::getLocationName(int) const` | Matching | 98.33% | 24 |
| `cBENewRaceInterface::submit` | Matching | 97.92% | 192 |
| `cBENewRaceInterface::discard` | Matching | 97.92% | 192 |
| `cBENewRaceInterface::setDebugLocationFile(char const *)` | Matching | 97.25% | 160 |
| `cBENewRaceInterface::setNumberHumans(int)` | Matching | 95.00% | 80 |
| `cBENewRaceInterface::setNumberAI(unsigned int)` | Matching | 95.00% | 88 |
| `cBENewRaceInterface::getThis` | Matching | 94.35% | 80 |
| `cBENewRaceInterface::getLocationIDFromScript(int) const` | Matching | 92.86% | 56 |
| `cBENewRaceInterface::getPeakSplitTimePoints(eBEGameEvent, int, int) const` | Matching | 92.86% | 56 |
| `cBENewRaceInterface::getPeakGoal(eBEGameEvent, int) const` | Matching | 91.67% | 48 |
| `cBENewRaceInterface::getPeakTimeLimit(eBEGameEvent, int) const` | Matching | 91.67% | 48 |
| `cBENewRaceInterface::setNumberMission(int)` | Matching | 90.00% | 40 |
| `cBENewRaceInterface::getLocationPeak(void) const` | Matching | 90.00% | 40 |
| `cBENewRaceInterface::assignPlayer(int, int)` | Matching | 90.00% | 40 |
| `cBENewRaceInterface::getLocationPeak(int) const` | Matching | 87.50% | 32 |
| `cBENewRaceInterface::getLocationType(int) const` | Matching | 87.50% | 32 |
| `cBENewRaceInterface::getLocationDifficulty(int) const` | Matching | 87.50% | 32 |
| `cBENewRaceInterface::getSectionType(int) const` | Matching | 87.50% | 32 |
| `cBENewRaceInterface::getLocationID(void) const` | Matching | 75.00% | 16 |

### `be/beintoption`

13 matching, 0 partial, 3 not started (16 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEOptionInterface::getDefaultQuickKeyMessageHashValue(int)` | Matching | 100.00% | 48 |
| `cBERules::getAIStartDelaySecs` | Matching | 100.00% | 40 |
| `cBERules::getMaxDelaySecs` | Matching | 100.00% | 40 |
| `cBEOptionInterface::defaultSound` | Matching | 99.97% | 160 |
| `cBEOptionInterface::defaultGame` | Matching | 98.45% | 264 |
| `cBEOptionInterface::submit` | Matching | 97.83% | 184 |
| `cBEOptionInterface::discard` | Matching | 97.83% | 184 |
| `cBEOptionInterface::getThis` | Matching | 94.86% | 88 |
| `cBEOptionInterface::defaultHUD` | Matching | 94.39% | 72 |
| `cBEOptionInterface::revert` | Matching | 93.75% | 64 |
| `cBEOptionInterface::getQuickKeyMessage(int)` | Matching | 93.75% | 64 |
| `cBERules::getPlayerStartDelaySecs(int)` | Matching | 93.75% | 64 |
| `cBEOptionInterface::defaultCtrl` | Matching | 91.58% | 48 |

### `be/beintplayer`

48 matching, 0 partial, 8 not started (56 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBENewPlayerInterface::cBENewPlayerInterface(void)` | Matching | 100.00% | 64 |
| `cBENewPlayerInterface::isFirstTimeWC(int) const` | Matching | 100.00% | 120 |
| `cBENewPlayerInterface::setFirstTimeOnTrack(bool, int, eBELocationID) const` | Matching | 100.00% | 152 |
| `cBENewPlayerInterface::isPeakLocked(int, eBECharacters, eBEPeakID) const` | Matching | 100.00% | 120 |
| `cBENewPlayerInterface::isPeakLocked(int, eBEPeakID) const` | Matching | 100.00% | 104 |
| `cBENewPlayerInterface::isRivalChallengePlayed(int, eBEPeakID, bool) const` | Matching | 100.00% | 464 |
| `cBENewPlayerInterface::setRivalChallengePlayed(int, eBEPeakID, bool, bool)` | Matching | 100.00% | 432 |
| `cBENewPlayerInterface::getLastHub(int) const` | Matching | 100.00% | 120 |
| `cBENewPlayerInterface::func_00146F40(int, char const *)` | Matching | 100.00% | 72 |
| `cBENewPlayerInterface::setRiderCheatCharID(int, int)` | Matching | 100.00% | 64 |
| `cBENewPlayerInterface::setPlayerCharID(int, int)` | Matching | 100.00% | 64 |
| `cBENewPlayerInterface::func_00147528(int, bool)` | Matching | 100.00% | 88 |
| `cBENewPlayerInterface::func_001475C0(int, bool)` | Matching | 100.00% | 88 |
| `cBENewPlayerInterface::setControllerMapping(int, int)` | Matching | 100.00% | 64 |
| `cBENewPlayerInterface::func_001476D8(int, int)` | Matching | 100.00% | 64 |
| `cBENewPlayerInterface::func_00147758(int, int)` | Matching | 100.00% | 64 |
| `cBENewPlayerInterface::getPlayerID(int)` | Matching | 100.00% | 24 |
| `cBENewPlayerInterface::func_001477B0(int)` | Matching | 100.00% | 56 |
| `cBENewPlayerInterface::resetFromMissionMan(int)` | Matching | 100.00% | 112 |
| `cBENewPlayerInterface::getHumanRider(bool)` | Matching | 99.76% | 168 |
| `cBENewPlayerInterface::isRivalEventLocked(int, eBECharacters, eBEPeakID, bool)` | Matching | 99.14% | 464 |
| `cBENewPlayerInterface::submit` | Matching | 98.20% | 224 |
| `cBENewPlayerInterface::discard` | Matching | 97.83% | 184 |
| `cBENewPlayerInterface::getPlayerName(int) const` | Matching | 97.48% | 176 |
| `cBENewPlayerInterface::isFirstTimeOnTrack(int, eBELocationID) const` | Matching | 97.37% | 152 |
| `cBENewPlayerInterface::ingameSubmit` | Matching | 97.06% | 136 |
| `cBENewPlayerInterface::setIsFirstTimeWC(int, bool)` | Matching | 97.06% | 136 |
| `cBENewPlayerInterface::setLastHub(int, eBELocationID)` | Matching | 97.06% | 136 |
| `cBENewPlayerInterface::setRiderCtrlID(int, int)` | Matching | 96.43% | 112 |
| `cBENewPlayerInterface::setToMissionMan(int)` | Matching | 96.43% | 112 |
| `cBENewPlayerInterface::defaultCtrl` | Matching | 95.83% | 96 |
| `cBENewPlayerInterface::setRiderCharID(int, int)` | Matching | 95.83% | 96 |
| `cBENewPlayerInterface::setPlayerCtrlID(int, int)` | Matching | 95.00% | 80 |
| `cBENewPlayerInterface::func_001474E8(int)` | Matching | 93.75% | 64 |
| `cBENewPlayerInterface::func_00147580(int)` | Matching | 93.75% | 64 |
| `cBENewPlayerInterface::getControllerMapping(int) const` | Matching | 93.75% | 64 |
| `cBENewPlayerInterface::func_00147698(int)` | Matching | 93.75% | 64 |
| `cBENewPlayerInterface::func_00147718(int)` | Matching | 93.75% | 64 |
| `cBENewPlayerInterface::isMissionMan(int)` | Matching | 93.75% | 64 |
| `cBENewPlayerInterface::getThis` | Matching | 93.72% | 72 |
| `cBENewPlayerInterface::setPlayerName(int, char const *)` | Matching | 92.86% | 56 |
| `cBENewPlayerInterface::getRiderCtrlID(int) const` | Matching | 92.86% | 56 |
| `cBENewPlayerInterface::getRiderCharID(int) const` | Matching | 92.86% | 56 |
| `cBENewPlayerInterface::getRiderCheatCharID(int) const` | Matching | 92.86% | 56 |
| `cBENewPlayerInterface::getPlayerCtrlID(int) const` | Matching | 87.50% | 32 |
| `cBENewPlayerInterface::getPlayerCharID(int) const` | Matching | 87.50% | 32 |
| `cBENewPlayerInterface::setPlayerCheatCharID(int, int)` | Matching | 87.50% | 32 |
| `cBENewPlayerInterface::getPlayerCheatCharID(int) const` | Matching | 87.50% | 32 |

### `be/beintreward`

88 matching, 1 partial, 12 not started (101 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBERewardInterface::isRewardsLoaded(void) const` | Matching | 100.00% | 40 |
| `cBERewardInterface::getMedal(int, int) const` | Matching | 100.00% | 72 |
| `cBERewardInterface::getPeakPass(int, int) const` | Matching | 100.00% | 72 |
| `cBERewardInterface::getTrophies(void) const` | Matching | 100.00% | 32 |
| `cBERewardInterface::getMedals(void) const` | Matching | 100.00% | 32 |
| `cBERewardInterface::getPeakPasses(void) const` | Matching | 100.00% | 32 |
| `cBERewardInterface::getPosters(void) const` | Matching | 100.00% | 32 |
| `cBERewardInterface::getTradingCards(void) const` | Matching | 100.00% | 32 |
| `cBERewardInterface::getConceptArts(void) const` | Matching | 100.00% | 32 |
| `cBERewardInterface::getToys(void) const` | Matching | 100.00% | 32 |
| `cBERewardInterface::getVideos(void) const` | Matching | 100.00% | 32 |
| `cBERewardInterface::getTotalNumPosters(void) const` | Matching | 100.00% | 32 |
| `cBERewardInterface::getTotalNumTradingCards(void) const` | Matching | 100.00% | 32 |
| `cBERewardInterface::getTotalNumConceptArts(void) const` | Matching | 100.00% | 32 |
| `cBERewardInterface::getTotalNumToys(void) const` | Matching | 100.00% | 32 |
| `cBERewardInterface::getTotalNumVideos(void) const` | Matching | 100.00% | 32 |
| `cBERewardInterface::getTotalNumCheatChars(void) const` | Matching | 100.00% | 32 |
| `cBERewardInterface::countOwnedRewards(int, char const *) const` | Matching | 100.00% | 96 |
| `cBERewardInterface::getNumOwnedCheatChars(int, int) const` | Matching | 100.00% | 64 |
| `cBERewardInterface::isMountainConquered(int, int) const` | Matching | 100.00% | 192 |
| `cBERewardInterface::isPeakConquered(int, int, int) const` | Matching | 100.00% | 344 |
| `cBERewardInterface::isPeakLocked(int, int) const` | Matching | 100.00% | 104 |
| `cBERewardInterface::isPeakLocked(int, int, int) const` | Matching | 100.00% | 128 |
| `cBERewardInterface::isPosterOwned(int, int, int) const` | Matching | 100.00% | 64 |
| `cBERewardInterface::isTradingCardOwned(int, int, int) const` | Matching | 100.00% | 64 |
| `cBERewardInterface::isConceptArtOwned(int, int, int) const` | Matching | 100.00% | 64 |
| `cBERewardInterface::isToyOwned(int, int, int) const` | Matching | 100.00% | 64 |
| `cBERewardInterface::isVideoOwned(int, int, int) const` | Matching | 100.00% | 64 |
| `cBERewardInterface::isCheatCharOwned(int, int, int) const` | Matching | 100.00% | 64 |
| `cBERewardInterface::buyVideo(int, int, int, bool) const` | Matching | 100.00% | 232 |
| `cBERewardInterface::buyCheatChar(int, int, int, bool) const` | Matching | 100.00% | 232 |
| `cBERewardInterface::getRadioMode(int, int) const` | Matching | 100.00% | 40 |
| `cBERewardInterface::getOwnedSongList(int, int) const` | Matching | 100.00% | 40 |
| `cBERewardInterface::getPlayList(int, int) const` | Matching | 100.00% | 40 |
| `cBERewardInterface::getNumOwnedSongs(int, int) const` | Matching | 100.00% | 64 |
| `cBERewardInterface::getNumSongsInPlayList(int, int) const` | Matching | 100.00% | 64 |
| `cBERewardInterface::setRadioMode(int, int, int) const` | Matching | 100.00% | 40 |
| `cBERewardInterface::setOwnedSongList(int, int, unsigned long) const` | Matching | 100.00% | 40 |
| `cBERewardInterface::setPlayList(int, int, unsigned long) const` | Matching | 100.00% | 40 |
| `cBERewardInterface::getCollectibleMedalTarget(int, eBEMedalID)` | Matching | 100.00% | 32 |
| `cBERewardInterface::getChallengesMedalTarget(int, eBEMedalID)` | Matching | 100.00% | 32 |
| `cBERewardInterface::getEarningsTarget(int)` | Matching | 100.00% | 24 |
| `cBERewardInterface::getCollectiblesMedal(int, int, int) const` | Matching | 100.00% | 160 |
| `cBERewardInterface::getBigChallengesMedal(int, int, int) const` | Matching | 100.00% | 160 |
| `cBERewardInterface::getEarningsMedal(int, int, int) const` | Matching | 100.00% | 128 |
| `cBERewardInterface::calculateEarningMedal(int, unsigned int) const` | Matching | 100.00% | 40 |
| `cBERewardInterface::calculateNextCollectiblesLevel(int, int, int) const` | Matching | 100.00% | 216 |
| `cBERewardInterface::calculateNextBigChallengesLevel(int, int, int) const` | Matching | 100.00% | 216 |
| `cBERewardInterface::getTotalNumUserAwards(void) const` | Matching | 100.00% | 32 |
| `cBERewardInterface::awardUserTrophy(int, int, eBEPeakID, eBETrophyID) const` | Matching | 100.00% | 120 |
| `cBERewardInterface::awardUserCash(int, unsigned int) const` | Matching | 100.00% | 104 |
| `cBERewardInterface::func_00159C68(int, int) const` | Matching | 100.00% | 104 |
| `cBERewardInterface::isAwardReceived(int, int, int) const` | Matching | 100.00% | 64 |
| `cBERewardInterface::buyReward(int, int, int, int, bool) const` | Matching | 99.77% | 176 |
| `cBERewardInterface::isTrophyOwned(int, int, int, int) const` | Matching | 98.91% | 368 |
| `cBERewardInterface::buyPoster(int, int, int, bool) const` | Matching | 98.65% | 296 |
| `cBERewardInterface::buyTradingCard(int, int, int, bool) const` | Matching | 98.65% | 296 |
| `cBERewardInterface::buyConceptArt(int, int, int, bool) const` | Matching | 98.65% | 296 |
| `cBERewardInterface::buyToy(int, int, int, bool) const` | Matching | 98.65% | 296 |
| `cBERewardInterface::clearUserAwards(void) const` | Matching | 98.30% | 240 |
| `cBERewardInterface::buySong(int, int, int, bool) const` | Matching | 97.92% | 192 |
| `cBERewardInterface::isRewardOwned(int, int, int, int) const` | Matching | 97.50% | 176 |
| `cBERewardInterface::calculateNextEarningsLevel(int, int) const` | Matching | 97.50% | 160 |
| `cBERewardInterface::getNumOwnedRewards(int, int, int) const` | Matching | 97.38% | 168 |
| `cBERewardInterface::getTotalNumRewards(int) const` | Matching | 97.25% | 160 |
| `cBERewardInterface::isPeakCompleted(int, int, int) const` | Matching | 97.22% | 144 |
| `cBERewardInterface::isMountainCompleted(int, int) const` | Matching | 96.88% | 128 |
| `cBERewardInterface::getNumOwnedPosters(int, int) const` | Matching | 95.83% | 96 |
| `cBERewardInterface::getNumOwnedTradingCards(int, int) const` | Matching | 95.83% | 96 |
| `cBERewardInterface::getNumOwnedConceptArts(int, int) const` | Matching | 95.83% | 96 |
| `cBERewardInterface::getNumOwnedToys(int, int) const` | Matching | 95.83% | 96 |
| `cBERewardInterface::getNumOwnedVideos(int, int) const` | Matching | 95.83% | 96 |
| `cBERewardInterface::getTrophy(int, int) const` | Matching | 95.00% | 80 |
| `cBERewardInterface::getTrackMedal(int, int, int, int) const` | Matching | 95.00% | 80 |
| `cBERewardInterface::getTrackHighScore(int, int, int, int) const` | Matching | 95.00% | 80 |
| `cBERewardInterface::calculateCollectibleMedal(int, int) const` | Matching | 94.44% | 72 |
| `cBERewardInterface::calculateBigChallengeMedal(int, int) const` | Matching | 94.44% | 72 |
| `cBERewardInterface::markRewardOwned(int, char *) const` | Matching | 93.75% | 64 |
| `cBERewardInterface::func_00157EA0(int, int, int) const` | Matching | 93.75% | 64 |
| `cBERewardInterface::setBit(int, unsigned char *) const` | Matching | 93.75% | 64 |
| `cBERewardInterface::getThis` | Partial | 93.00% | 80 |
| `cBERewardInterface::isRewardOwned(int, char const *) const` | Matching | 92.86% | 56 |
| `cBERewardInterface::isBitSet(int, unsigned char const *) const` | Matching | 92.86% | 56 |
| `cBERewardInterface::isBetterMedal(eBEMedalID, eBEMedalID) const` | Matching | 91.67% | 48 |
| `cBERewardInterface::loadRewards` | Matching | 90.00% | 40 |
| `cBERewardInterface::getTrackPeakID(int) const` | Matching | 87.50% | 32 |
| `cBERewardInterface::getUserAwards(void) const` | Matching | 75.00% | 16 |
| `cBERewardInterface::getAwardedCash(void) const` | Matching | 75.00% | 16 |
| `cBERewardInterface::getDB` | Matching | 75.00% | 16 |

### `be/beintsavefile`

8 matching, 0 partial, 4 not started (12 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBESaveInterface::getSaveGameSize` | Matching | 100.00% | 8 |
| `cBESaveInterface::getSaveProfileSize` | Matching | 100.00% | 8 |
| `cBESaveInterface::releaseBuffer` | Matching | 99.80% | 40 |
| `cBESaveInterface::purgeInterface` | Matching | 99.71% | 56 |
| `cBESaveInterface::getThis` | Matching | 99.30% | 80 |
| `cBESaveInterface::getReplayBuffer` | Matching | 93.67% | 72 |
| `cBESaveInterface::getGameReplayBuffer` | Matching | 91.58% | 48 |
| `cBESaveInterface::releaseReplayBuffer` | Matching | 91.42% | 48 |

### `be/beintscore`

17 matching, 0 partial, 6 not started (23 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEScoreInterface::submit` | Matching | 100.00% | 8 |
| `cBEScoreInterface::processRiderStats(int, tRiderStats const *)` | Matching | 100.00% | 96 |
| `cBEScoreInterface::func_001550E8(int, int, int)` | Matching | 100.00% | 72 |
| `cBEScoreInterface::func_00155130(int)` | Matching | 100.00% | 96 |
| `cBEScoreInterface::writeToReplayFrame(cReplayFramePtr *)` | Matching | 100.00% | 8 |
| `cBEScoreInterface::readFromReplayFrame(cReplayFramePtr *)` | Matching | 100.00% | 8 |
| `cBEScoreInterface::getBestMedalOnTrack(int, eBELocationID, eBEGameEvent)` | Matching | 97.73% | 176 |
| `cBEScoreInterface::processHighlight(cBECharProfileDB *, eBEChallengeType, int)` | Matching | 97.22% | 144 |
| `cBEScoreInterface::func_00155190(int)` | Matching | 96.63% | 120 |
| `cBEScoreInterface::discard` | Matching | 96.43% | 112 |
| `cBEScoreInterface::func_00155208(int)` | Matching | 96.12% | 104 |
| `cBEScoreInterface::convertRankToMedal(int)` | Matching | 95.45% | 88 |
| `cBEScoreInterface::getThis` | Matching | 95.29% | 96 |
| `cBEScoreInterface::getCurrentHighlightLevel(int)` | Matching | 94.44% | 72 |
| `cBEScoreInterface::cBEScoreInterface(void)` | Matching | 92.86% | 56 |
| `cBEScoreInterface::func_001552F8(int, int)` | Matching | 91.67% | 48 |
| `cBEScoreInterface::func_00155270(int)` | Matching | 83.33% | 24 |

### `be/beintstat`

40 matching, 0 partial, 7 not started (47 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEStatInterface::func_00148328(int) const` | Matching | 100.00% | 120 |
| `cBEStatInterface::getSpeed(int) const` | Matching | 100.00% | 96 |
| `cBEStatInterface::getAccel(int) const` | Matching | 100.00% | 96 |
| `cBEStatInterface::getTrick(int) const` | Matching | 100.00% | 96 |
| `cBEStatInterface::getEdging(int) const` | Matching | 100.00% | 96 |
| `cBEStatInterface::getSpin(int) const` | Matching | 100.00% | 96 |
| `cBEStatInterface::getToughness(int) const` | Matching | 100.00% | 96 |
| `cBEStatInterface::getStability(int) const` | Matching | 100.00% | 96 |
| `cBEStatInterface::setHumanSpeed(int, int, int)` | Matching | 100.00% | 40 |
| `cBEStatInterface::getHumanSpeed(int, int) const` | Matching | 100.00% | 40 |
| `cBEStatInterface::setHumanAccel(int, int, int)` | Matching | 100.00% | 40 |
| `cBEStatInterface::getHumanAccel(int, int) const` | Matching | 100.00% | 40 |
| `cBEStatInterface::setHumanTrick(int, int, int)` | Matching | 100.00% | 40 |
| `cBEStatInterface::getHumanTrick(int, int) const` | Matching | 100.00% | 40 |
| `cBEStatInterface::setHumanEdging(int, int, int)` | Matching | 100.00% | 40 |
| `cBEStatInterface::getHumanEdging(int, int) const` | Matching | 100.00% | 40 |
| `cBEStatInterface::setHumanSpin(int, int, int)` | Matching | 100.00% | 40 |
| `cBEStatInterface::getHumanSpin(int, int) const` | Matching | 100.00% | 40 |
| `cBEStatInterface::setHumanToughness(int, int, int)` | Matching | 100.00% | 40 |
| `cBEStatInterface::getHumanToughness(int, int) const` | Matching | 100.00% | 40 |
| `cBEStatInterface::setHumanStability(int, int, int)` | Matching | 100.00% | 40 |
| `cBEStatInterface::getHumanStability(int, int) const` | Matching | 100.00% | 40 |
| `cBEStatInterface::submit` | Matching | 99.38% | 192 |
| `cBEStatInterface::discard` | Matching | 99.38% | 192 |
| `cBEStatInterface::getStatLevel(int) const` | Matching | 98.84% | 344 |
| `cBEStatInterface::getBrakingAttrib(int, int) const` | Matching | 98.28% | 232 |
| `cBEStatInterface::getEdgingAttrib(int, int) const` | Matching | 98.28% | 232 |
| `cBEStatInterface::getCollisionAttrib(int, int) const` | Matching | 98.28% | 232 |
| `cBEStatInterface::getSpinAttrib(int, int) const` | Matching | 98.28% | 232 |
| `cBEStatInterface::getTrickAttrib(int, int) const` | Matching | 98.28% | 232 |
| `cBEStatInterface::setStatLevel(int, int)` | Matching | 97.62% | 168 |
| `cBEStatInterface::setSpeed(int, int)` | Matching | 96.43% | 112 |
| `cBEStatInterface::setAccel(int, int)` | Matching | 96.43% | 112 |
| `cBEStatInterface::setTrick(int, int)` | Matching | 96.43% | 112 |
| `cBEStatInterface::setEdging(int, int)` | Matching | 96.43% | 112 |
| `cBEStatInterface::setSpin(int, int)` | Matching | 96.43% | 112 |
| `cBEStatInterface::setToughness(int, int)` | Matching | 96.43% | 112 |
| `cBEStatInterface::setStability(int, int)` | Matching | 96.43% | 112 |
| `cBEStatInterface::func_001482D0(int) const` | Matching | 95.45% | 88 |
| `cBEStatInterface::getThis` | Matching | 94.88% | 96 |

### `be/belibrary`

10 matching, 0 partial, 4 not started (14 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_0014A078()` | Matching | 100.00% | 8 |
| `cBELibrary::getCharacterID(int)` | Matching | 100.00% | 48 |
| `cBELibrary::getCheatCharacterID(int)` | Matching | 100.00% | 48 |
| `cBELibrary::getRiderIndex(int)` | Matching | 100.00% | 80 |
| `func_0014A180()` | Matching | 100.00% | 8 |
| `cBELibrary::newProfile(char)` | Matching | 99.86% | 304 |
| `cBELibrary::cBELibrary(void)` | Matching | 98.78% | 328 |
| `cBELibrary::~cBELibrary(void)` | Matching | 97.75% | 224 |
| `cBELibrary::getScoreType(eBELocationID, eBEGameEvent)` | Matching | 96.67% | 120 |
| `cBELibrary::getProfileIndex(int)` | Matching | 95.00% | 80 |

### `be/beprofilelib`

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEProfileLib::func_001567B8(int)` | Matching | 100.00% | 88 |
| `cBEProfileLib::func_00156810` | Matching | 100.00% | 72 |
| `cBEProfileLib::copy(cBEProfileLib const *)` | Matching | 99.97% | 248 |

### `be/bestatepost`

1 matching, 0 partial, 1 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEPostRaceState::cBEPostRaceState(void)` | Matching | 0.00% | 24 |

### `be/bestatepre`

1 matching, 0 partial, 1 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBEPreRaceState::cBEPreRaceState(void)` | Matching | 0.00% | 24 |

### `be/bestaterace`

1 matching, 0 partial, 1 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBERaceState::cBERaceState(void)` | Matching | 0.00% | 24 |

### `bx/appman`

9 matching, 0 partial, 9 not started (18 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAppMan::setNextModule(cAppModule *)` | Matching | 100.00% | 8 |
| `cAppMan::checkHalt` | Matching | 100.00% | 32 |
| `cAppMan::loadexecpurge` | Matching | 100.00% | 88 |
| `cExecutionMan::checkHalt(bool)` | Matching | 100.00% | 88 |
| `cAppMan::timerFunction` | Matching | 97.83% | 184 |
| `cAppMan::cAppMan(void)` | Matching | 95.36% | 88 |
| `cAppMan::~cAppMan(void)` | Matching | 92.79% | 56 |
| `cExecutionMan::cExecutionMan(void)` | Matching | 87.50% | 32 |
| `cExecutionMan::getTheExecutionMan` | Matching | 74.75% | 16 |

### `bx/bigfile`

5 matching, 0 partial, 0 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBigFile::open(char const *, int)` | Matching | 99.91% | 136 |
| `cBigFile::~cBigFile(void)` | Matching | 94.44% | 72 |
| `cBigFile::close` | Matching | 94.44% | 72 |
| `cBigFile::cBigFile(char const *, int)` | Matching | 92.86% | 56 |
| `cBigFile::cBigFile(void)` | Matching | 83.33% | 24 |

### `bx/blockman`

1 matching, 1 partial, 1 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBlockMan::func_00316A48(int, tUnknownBlockPoolDesc const *, int)` | Partial | 96.42% | 408 |
| `cBlockMan::func_00316A20(int)` | Matching | 90.00% | 40 |

### `bx/bx`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `BXFILE_exists` | Matching | 100.00% | 40 |
| `BXFILE_sizez(const char*)` | Matching | 92.86% | 56 |

### `bx/bxstring`

48 matching, 0 partial, 0 not started (48 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBXString::allocBeforeWrite(int)` | Matching | 100.00% | 96 |
| `cBXString::operator=(char const *)` | Matching | 100.00% | 88 |
| `cBXString::concatInPlace(int, char const *)` | Matching | 100.00% | 224 |
| `cBXString::operator+=(char const *)` | Matching | 100.00% | 88 |
| `cBXString::operator+=(cBXString const &)` | Matching | 100.00% | 48 |
| `cBXString::getBuffer(int)` | Matching | 100.00% | 184 |
| `cBXString::getBufferSetLength(int)` | Matching | 100.00% | 72 |
| `cBXString::find(char, int) const` | Matching | 100.00% | 72 |
| `cBXString::find(char const *, int) const` | Matching | 100.00% | 64 |
| `cBXString::makeUpper` | Matching | 100.00% | 104 |
| `cBXString::makeLower` | Matching | 100.00% | 104 |
| `cBXString::replace(char, char)` | Matching | 100.00% | 112 |
| `cBXString::allocCopy(cBXString &, int, int, int) const` | Matching | 99.97% | 120 |
| `cBXString::cBXString(char const *)` | Matching | 99.97% | 120 |
| `cBXString::cBXString(cBXString const &)` | Matching | 99.95% | 88 |
| `cBXString::vprintf(char const *, char *)` | Matching | 99.89% | 744 |
| `cBXString::~cBXString(void)` | Matching | 99.67% | 120 |
| `cBXString::unlockBuffer` | Matching | 98.75% | 32 |
| `operator+(const cBXString&, const char*)` | Matching | 97.47% | 160 |
| `cBXString::trimLeft` | Matching | 97.37% | 152 |
| `cBXString::mid(int, int) const` | Matching | 97.34% | 152 |
| `cBXString::operator=(cBXString const &)` | Matching | 97.25% | 160 |
| `operator+(const char*, const cBXString&)` | Matching | 97.19% | 144 |
| `cBXString::concatCopy(int, char const *, int, char const *)` | Matching | 97.06% | 136 |
| `cBXString::trimRight` | Matching | 97.06% | 136 |
| `cBXString::cBXString(char const *, unsigned int)` | Matching | 97.03% | 136 |
| `cBXString::freeExtra` | Matching | 96.88% | 128 |
| `cBXString::right(int) const` | Matching | 96.84% | 128 |
| `cBXString::left(int) const` | Matching | 96.63% | 120 |
| `cBXString::allocBuffer(int)` | Matching | 96.30% | 120 |
| `cBXString::copyBeforeWrite` | Matching | 96.15% | 104 |
| `operator+(cBXString const &, cBXString const &)` | Matching | 96.12% | 104 |
| `operator+(const cBXString&, char)` | Matching | 96.12% | 104 |
| `operator+(char, const cBXString&)` | Matching | 96.12% | 104 |
| `cBXString::cBXString(char, int)` | Matching | 96.12% | 104 |
| `cBXString::assignCopy(int, char const *)` | Matching | 96.07% | 112 |
| `cBXString::releaseBuffer(int)` | Matching | 95.89% | 112 |
| `cBXString::release` | Matching | 95.69% | 104 |
| `cBXString::setAt(int, char)` | Matching | 95.00% | 80 |
| `cBXString::spanIncluding(char const *) const` | Matching | 95.00% | 80 |
| `cBXString::spanExcluding(char const *) const` | Matching | 95.00% | 80 |
| `cBXString::reverseFind(char) const` | Matching | 94.44% | 72 |
| `cBXString::printf(char const *, ...)` | Matching | 94.44% | 72 |
| `cBXString::findOneOf(char const *) const` | Matching | 93.75% | 64 |
| `cBXString::operator+=(char)` | Matching | 92.86% | 56 |
| `cBXString::lockBuffer` | Matching | 92.86% | 56 |
| `cBXString::operator=(char)` | Matching | 92.86% | 56 |
| `cBXString::mid(int) const` | Matching | 92.86% | 56 |

### `bx/bxutil`

10 matching, 0 partial, 0 not started (10 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `BXrand()` | Matching | 100.00% | 32 |
| `AIrand()` | Matching | 100.00% | 32 |
| `AIfrand(float, float)` | Matching | 100.00% | 96 |
| `AIsetseed(unsigned int*)` | Matching | 100.00% | 40 |
| `cRandom::random` | Matching | 100.00% | 224 |
| `cRandom::seed(unsigned int)` | Matching | 97.73% | 176 |
| `AIrangernd(float, float)` | Matching | 95.00% | 80 |
| `BXsrand(unsigned int)` | Matching | 90.00% | 40 |
| `AIgetseed(unsigned int*)` | Matching | 90.00% | 40 |
| `cRandom::init` | Matching | 90.00% | 40 |

### `bx/cubicspline`

5 matching, 0 partial, 4 not started (9 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCubicSplineInterpolant::purge` | Matching | 100.00% | 80 |
| `cCubicSplineInterpolant::initCommon(int)` | Matching | 99.75% | 160 |
| `cCubicSplineInterpolant::initAsClamped(int, float, float)` | Matching | 95.45% | 88 |
| `cCubicSplineInterpolant::~cCubicSplineInterpolant(void)` | Matching | 94.44% | 72 |
| `cCubicSplineInterpolant::initAsNatural(int)` | Matching | 92.86% | 56 |

### `bx/dlmall`

26 matching, 0 partial, 5 not started (31 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `largebin_index(unsigned int)` | Matching | 100.00% | 136 |
| `cDynamicMemMan::dlfree(void *)` | Matching | 100.00% | 392 |
| `cDynamicMemMan::malloc_consolidate(malloc_state *)` | Matching | 100.00% | 304 |
| `cDynamicMemMan::dlmemalignhdr(unsigned int, unsigned int, unsigned int)` | Matching | 100.00% | 560 |
| `cDynamicMemMan::dlindependent_calloc(unsigned int, unsigned int, void **)` | Matching | 100.00% | 40 |
| `cDynamicMemMan::dlindependent_comalloc(unsigned int, unsigned int *, void **)` | Matching | 100.00% | 32 |
| `cDynamicMemMan::dlvalloc(unsigned int)` | Matching | 100.00% | 88 |
| `cDynamicMemMan::dlmalloc_trim(unsigned int)` | Matching | 100.00% | 80 |
| `cDynamicMemMan::dlmalloc_usable_size(void *)` | Matching | 100.00% | 104 |
| `func_0031FE28()` | Matching | 100.00% | 8 |
| `cDynamicMemMan::dlmallopt(int, int)` | Matching | 100.00% | 240 |
| `cDynamicMemMan::cDynamicMemMan(void)` | Matching | 100.00% | 24 |
| `cDynamicMemMan::dlmorecore(long)` | Matching | 100.00% | 96 |
| `cDynamicMemMan::iCOMALLOc(unsigned int, unsigned int *, int, void **)` | Matching | 99.32% | 592 |
| `cDynamicMemMan::dlmemalign(unsigned int, unsigned int)` | Matching | 99.26% | 544 |
| `cDynamicMemMan::dlmallinfo` | Matching | 99.23% | 520 |
| `cDynamicMemMan::sYSTRIm(unsigned int, malloc_state *)` | Matching | 98.75% | 320 |
| `cDynamicMemMan::dlcalloc(unsigned int, unsigned int)` | Matching | 98.15% | 216 |
| `malloc_init_state(malloc_state*)` | Matching | 96.67% | 120 |
| `cDynamicMemMan::init(void *, unsigned int)` | Matching | 96.67% | 120 |
| `cDynamicMemMan::dlpvalloc(unsigned int)` | Matching | 96.15% | 104 |
| `cDynamicMemMan::~cDynamicMemMan(void)` | Matching | 90.00% | 40 |
| `cDynamicMemMan::dlcfree(void *)` | Matching | 87.50% | 32 |
| `cDynamicMemMan::allocAlign(unsigned int, unsigned int)` | Matching | 87.50% | 32 |
| `cDynamicMemMan::allocAlignHdr(unsigned int, unsigned int, unsigned int)` | Matching | 87.50% | 32 |
| `cDynamicMemMan::free(void *)` | Matching | 87.50% | 32 |

### `bx/hashname`

6 matching, 0 partial, 0 not started (6 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `tHashName32::getHashValue(char const *)` | Matching | 100.00% | 88 |
| `GetHashValue32(const char*)` | Matching | 100.00% | 32 |
| `tHashName64::getHashValue(char const *)` | Matching | 100.00% | 96 |
| `GetHashValue64(const char*)` | Matching | 100.00% | 32 |
| `GetHashValue128(const char*)` | Matching | 100.00% | 48 |
| `tHashName128::getHashValue(char const *)` | Matching | 97.06% | 136 |

### `bx/math3d`

7 matching, 2 partial, 6 not started (15 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `det2x2(float, float, float, float)` | Matching | 100.00% | 16 |
| `det3x3(float, float, float, float, float, float, float, float, float)` | Matching | 100.00% | 224 |
| `EA::Math::fSinCos(float, float &, float &)` | Matching | 99.91% | 272 |
| `EA::Math::fSin(float)` | Matching | 99.84% | 224 |
| `adjoint(t4mat*)` | Matching | 99.58% | 952 |
| `det4x4(t4mat*)` | Matching | 99.02% | 408 |
| `EA::Math::fCos(float)` | Matching | 98.12% | 232 |
| `EA::Math::fATan(float)` | Partial | 96.84% | 296 |
| `EA::Math::fASin(float)` | Partial | 96.31% | 256 |

### `bx/md5`

4 matching, 0 partial, 0 not started (4 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `md5_process` | Matching | 99.90% | 4120 |
| `md5_append` | Matching | 98.65% | 296 |
| `md5_finish` | Matching | 98.15% | 216 |
| `md5_init` | Matching | 93.75% | 64 |

### `bx/memblockman`

6 matching, 0 partial, 0 not started (6 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMemBlockMan::initialize` | Matching | 99.89% | 296 |
| `cMemBlockMan::isMemBlock(void const *)` | Matching | 99.83% | 168 |
| `cMemBlockMan::free(void *)` | Matching | 98.51% | 288 |
| `cMemBlockMan::alloc(unsigned int, unsigned int)` | Matching | 98.50% | 288 |
| `cMemBlockMan::blockSize(void const *)` | Matching | 97.94% | 208 |
| `cMemBlockMan::validate` | Matching | 95.09% | 88 |

### `bx/meminfoman`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `memlog2(int)` | Matching | 97.06% | 136 |

### `bx/memman`

6 matching, 0 partial, 0 not started (6 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMemMan::internalAlloc(unsigned int, unsigned int, unsigned int, unsigned int)` | Matching | 100.00% | 184 |
| `cMemMan::internalFree(void *)` | Matching | 100.00% | 80 |
| `cMemMan::initialize(void *, unsigned int)` | Matching | 99.88% | 96 |
| `func_00319BD8(void*, unsigned int)` | Matching | 98.33% | 240 |
| `cMemMan::internalBlockSize(void const *)` | Matching | 93.75% | 64 |
| `cMemMan::validate` | Matching | 93.75% | 64 |

### `bx/ps2main`

0 matching, 0 partial, 8 not started (8 total)

### `camera/camera`

15 matching, 0 partial, 8 not started (23 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCamera::~cCamera(void)` | Matching | 100.00% | 216 |
| `cCamera::update` | Matching | 100.00% | 64 |
| `cCamera::switchChaseControllerTargetRider(cRider *)` | Matching | 100.00% | 56 |
| `cCamera::shakeCamera(eCamShakeType, float, float)` | Matching | 99.98% | 256 |
| `cCamera::onRestart` | Matching | 99.98% | 192 |
| `cCamera::applyCameraShake` | Matching | 99.96% | 520 |
| `cCamera::resetChaseControllerSwitches` | Matching | 99.95% | 88 |
| `cCamera::updateStreamFocus` | Matching | 99.92% | 304 |
| `cCamera::init(float, float, float, int)` | Matching | 99.82% | 312 |
| `cCamera::cCamera(int)` | Matching | 98.57% | 280 |
| `cSimpleCamera::init(float, float, float, int)` | Matching | 96.88% | 128 |
| `cSimpleCamera::cSimpleCamera(void)` | Matching | 96.15% | 104 |
| `cCamera::setCurrentController(eCamControllerType)` | Matching | 95.45% | 88 |
| `cCamera::snapResultAlgorithm` | Matching | 87.50% | 32 |
| `cCamera::invalidateSafePosition` | Matching | 87.38% | 32 |

### `camera/cameraalgolist`

5 matching, 0 partial, 0 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCameraAlgoList::cCameraAlgoList(void)` | Matching | 100.00% | 16 |
| `cCameraAlgoList::removeAll` | Matching | 100.00% | 152 |
| `cCameraAlgoList::insert(cCameraAlgorithm *, float, bool)` | Matching | 99.80% | 200 |
| `cCameraAlgoList::remove(cCameraAlgoListNode *)` | Matching | 97.83% | 184 |
| `cCameraAlgoList::~cCameraAlgoList(void)` | Matching | 94.44% | 72 |

### `camera/cameraalgorithms`

5 matching, 0 partial, 2 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cManualCameraAlgorithm::snap(int)` | Matching | 100.00% | 8 |
| `cBasicCameraAlgorithm::cBasicCameraAlgorithm(void)` | Matching | 99.97% | 128 |
| `cCameraJitterer::cCameraJitterer(void)` | Matching | 99.86% | 56 |
| `cManualCameraAlgorithm::cManualCameraAlgorithm(void)` | Matching | 93.75% | 64 |
| `cEditorCameraAlgorithm::cEditorCameraAlgorithm(void)` | Matching | 93.75% | 64 |

### `camera/cameracontroller`

14 matching, 0 partial, 2 not started (16 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cManualCameraController::setCurrentAlgorithmType(eCamAlgoType)` | Matching | 100.00% | 80 |
| `cCameraController::cCameraController(cCamera *)` | Matching | 99.64% | 112 |
| `cManualCameraController::cManualCameraController(cCamera *)` | Matching | 99.44% | 144 |
| `cManualCameraController::~cManualCameraController(void)` | Matching | 97.06% | 136 |
| `cCameraController::snap(int)` | Matching | 96.88% | 128 |
| `cCameraController::snapCurrent` | Matching | 96.43% | 112 |
| `cCameraController::~cCameraController(void)` | Matching | 95.83% | 96 |
| `cManualCameraController::addAlgorithm(cCameraAlgorithm *, bool)` | Matching | 95.45% | 88 |
| `cManualCameraController::snap(int)` | Matching | 95.00% | 80 |
| `cManualCameraController::snapCurrent` | Matching | 93.75% | 64 |
| `cManualCameraController::update` | Matching | 92.86% | 56 |
| `cChaseCameraController::shouldDoExtraGroundTest` | Matching | 91.67% | 48 |
| `cChaseCameraController::createChaseAlgorithmCut(eCamAlgoType, cCTAction *)` | Matching | 90.00% | 40 |
| `cCameraController::clearAlgorithms` | Matching | 87.50% | 32 |

### `camera/race/fromfrontchasealgo`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cDEFAULT_3ChaseAlgorithm::~cDEFAULT_3ChaseAlgorithm(void)` | Matching | 100.00% | 40 |
| `cDEFAULT_3ChaseAlgorithm::cDEFAULT_3ChaseAlgorithm(void)` | Matching | 93.75% | 64 |

### `camera/race/racealgorithms`

14 matching, 2 partial, 32 not started (48 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cChaseAlgorithm::setTarget(cRiderCameraTarget *)` | Matching | 100.00% | 8 |
| `cLookAtChaseAlgorithm::~cLookAtChaseAlgorithm(void)` | Matching | 100.00% | 144 |
| `func_00162560()` | Matching | 100.00% | 8 |
| `func_001635C0()` | Matching | 100.00% | 8 |
| `cLookAtChaseAlgorithm::getPose` | Matching | 100.00% | 24 |
| `cLookAtChaseAlgorithm::setupCameraShake(float, float, float)` | Matching | 99.99% | 648 |
| `cLookAtChaseAlgorithm::setupHandplantBlend(cChaseSetup &)` | Matching | 99.97% | 136 |
| `cLookAtChaseAlgorithm::updateFOVWithSpeed(cChaseSetup const &, float, float, float, float)` | Matching | 99.92% | 160 |
| `cLookAtChaseAlgorithm::setupHalfPipeCam(cChaseSetup &)` | Matching | 98.84% | 352 |
| `cLookAtChaseAlgorithm::updateRotation(float)` | Partial | 98.48% | 368 |
| `cLookAtChaseAlgorithm::updateAlgorithm(bool)` | Matching | 96.67% | 120 |
| `cLookAtChaseAlgorithm::doRaceCamFinalPhase(bool)` | Matching | 96.67% | 120 |
| `cLookAtChaseAlgorithm::snapCurrent` | Matching | 96.15% | 104 |
| `cLookAtChaseAlgorithm::updatePitchBlending(float, float, float, float)` | Partial | 95.44% | 656 |
| `cLookAtChaseAlgorithm::updateDebugCam` | Matching | 87.50% | 32 |
| `cLookAtChaseAlgorithm::updateCamTarget(cChaseSetup const &)` | Matching | 75.00% | 16 |

### `camera/race/racecontroller`

16 matching, 0 partial, 3 not started (19 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cChaseCameraController::setTarget(cRiderCameraTarget *)` | Matching | 100.00% | 64 |
| `cChaseCameraController::addAlgorithm(cCameraAlgorithm *, float)` | Matching | 100.00% | 152 |
| `cChaseCameraController::switchCamera_ReplayToggle(eCamAlgoType)` | Matching | 100.00% | 192 |
| `cChaseCameraController::switchCamera_Volume(eCamAlgoType, cCTAction *, float)` | Matching | 100.00% | 112 |
| `cChaseCameraController::switchCamera_Chapter` | Matching | 100.00% | 104 |
| `cChaseCameraController::switchCamera_SoftReset` | Matching | 100.00% | 56 |
| `cChaseCameraController::switchCamera_HardReset(int)` | Matching | 99.95% | 88 |
| `cChaseCameraController::processInput` | Matching | 98.47% | 264 |
| `cChaseCameraController::switchCamera_Slow` | Matching | 96.32% | 112 |
| `cChaseCameraController::cChaseCameraController(int, cCamera *)` | Matching | 96.15% | 104 |
| `cChaseCameraController::switchCamera_UserChange(eCamAlgoType)` | Matching | 95.79% | 96 |
| `cChaseCameraController::~cChaseCameraController(void)` | Matching | 95.00% | 80 |
| `cChaseCameraController::switchCamera_EndReplay` | Matching | 95.00% | 80 |
| `cChaseCameraController::switchCamera_EndSlow` | Matching | 93.69% | 64 |
| `cChaseCameraController::switchCamera_Restart` | Matching | 92.86% | 56 |
| `cChaseCameraController::getRider` | Matching | 75.00% | 16 |

### `camera/script/scriptalgorithms`

7 matching, 0 partial, 4 not started (11 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cScriptPointAlgorithm::cScriptPointAlgorithm(void)` | Matching | 100.00% | 96 |
| `cScriptPointAlgorithm::snap(int)` | Matching | 100.00% | 40 |
| `cScriptTargetAlgorithm::cScriptTargetAlgorithm(void)` | Matching | 100.00% | 96 |
| `cScriptTargetAlgorithm::snap(int)` | Matching | 100.00% | 40 |
| `cScriptRelativeAlgorithm::cScriptRelativeAlgorithm(void)` | Matching | 100.00% | 96 |
| `cScriptPointAlgorithm::snapCurrent` | Matching | 91.67% | 48 |
| `cScriptTargetAlgorithm::snapCurrent` | Matching | 91.67% | 48 |

### `camera/script/scriptcontroller`

89 matching, 4 partial, 9 not started (102 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBasicCameraAlgorithm::snap(int)` | Matching | 100.00% | 8 |
| `cBasicCameraAlgorithm::snapCurrent` | Matching | 100.00% | 8 |
| `cBasicCameraAlgorithm::update` | Matching | 100.00% | 8 |
| `cCameraAlgorithm::getTargetPos` | Matching | 100.00% | 24 |
| `cBasicCameraAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData *)` | Matching | 100.00% | 8 |
| `cBasicCameraAlgorithm::doRaceCamFinalPhase(bool)` | Matching | 100.00% | 8 |
| `cCameraAlgorithm::updateAlgorithm(bool)` | Matching | 100.00% | 40 |
| `cCameraAlgorithm::notifyMoveZ(bool)` | Matching | 100.00% | 8 |
| `cCameraAlgorithm::shouldSnapOnUpdate` | Matching | 100.00% | 8 |
| `cBasicCameraAlgorithm::~cBasicCameraAlgorithm(void)` | Matching | 100.00% | 48 |
| `cBasicCameraAlgorithm::setPitch(float)` | Matching | 100.00% | 8 |
| `cBasicCameraAlgorithm::setHeading(float)` | Matching | 100.00% | 8 |
| `cBasicCameraAlgorithm::getPosition` | Matching | 100.00% | 16 |
| `cBasicCameraAlgorithm::getPitch` | Matching | 100.00% | 8 |
| `cBasicCameraAlgorithm::getHeading` | Matching | 100.00% | 8 |
| `cChaseAlgorithm::getTargetPos` | Matching | 100.00% | 16 |
| `cLookAtChaseAlgorithm::shouldSnapOnUpdate` | Matching | 100.00% | 8 |
| `func_00167FB8()` | Matching | 100.00% | 8 |
| `cCameraAlgorithm::setAlgorithmType(eCamAlgoType)` | Matching | 100.00% | 8 |
| `cCameraAlgorithm::getAlgorithmType` | Matching | 100.00% | 8 |
| `func_00167FF8()` | Matching | 100.00% | 8 |
| `func_00168000()` | Matching | 100.00% | 8 |
| `func_00168008()` | Matching | 100.00% | 8 |
| `func_00168010()` | Matching | 100.00% | 8 |
| `cSimpleCamera::getFOV` | Matching | 100.00% | 8 |
| `cSimpleCamera::getNear` | Matching | 100.00% | 8 |
| `cSimpleCamera::getFar` | Matching | 100.00% | 8 |
| `cSimpleCamera::getCamMat` | Matching | 100.00% | 8 |
| `cSimpleCamera::getPosition` | Matching | 100.00% | 8 |
| `cSimpleCamera::getPose` | Matching | 100.00% | 8 |
| `cSimpleCamera::getDirection` | Matching | 100.00% | 8 |
| `cSimpleCamera::setFOV(float)` | Matching | 100.00% | 8 |
| `cSimpleCamera::setMinNear(float)` | Matching | 100.00% | 8 |
| `cSimpleCamera::setMaxFOV(float)` | Matching | 100.00% | 8 |
| `cCamera::getCurrentController` | Matching | 100.00% | 8 |
| `cCamera::getManualController` | Matching | 100.00% | 8 |
| `cCamera::getScriptController` | Matching | 100.00% | 8 |
| `cCamera::getStreamFocusID` | Matching | 100.00% | 8 |
| `cLazyChaseAlgorithm::~cLazyChaseAlgorithm(void)` | Matching | 100.00% | 40 |
| `cLazyChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData *)` | Matching | 100.00% | 8 |
| `cLookBackChaseAlgorithm::~cLookBackChaseAlgorithm(void)` | Matching | 100.00% | 40 |
| `cLookBackChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData *)` | Matching | 100.00% | 8 |
| `cMidRightChaseAlgorithm::~cMidRightChaseAlgorithm(void)` | Matching | 100.00% | 40 |
| `cMidLeftChaseAlgorithm::~cMidLeftChaseAlgorithm(void)` | Matching | 100.00% | 40 |
| `cScriptCameraController::removeCamera(cScriptObjCamera *)` | Matching | 100.00% | 104 |
| `cScriptCameraController::update` | Matching | 100.00% | 176 |
| `cScriptAlgorithm::setScriptObj(cScriptObjCamera *)` | Matching | 100.00% | 8 |
| `cScriptAlgorithm::getScriptObj` | Matching | 100.00% | 8 |
| `cScriptManualAlgorithm::cScriptManualAlgorithm(void)` | Matching | 100.00% | 96 |
| `cLookBackChaseAlgorithm::snap(int)` | Matching | 99.97% | 136 |
| `cMidRightChaseAlgorithm::snap(int)` | Matching | 99.97% | 136 |
| `cMidLeftChaseAlgorithm::snap(int)` | Matching | 99.97% | 136 |
| `cScriptCameraController::cScriptCameraController(int, cCamera *)` | Matching | 99.66% | 232 |
| `cMidRightChaseAlgorithm::update` | Matching | 99.64% | 480 |
| `cMidLeftChaseAlgorithm::update` | Matching | 99.64% | 480 |
| `cScriptCameraController::addCamera(cScriptObjCamera *)` | Matching | 98.29% | 328 |
| `cScriptCameraController::~cScriptCameraController(void)` | Matching | 97.92% | 192 |
| `cLookAtChaseAlgorithm::verify` | Partial | 97.78% | 328 |
| `cScriptAlgorithm::cScriptAlgorithm(void)` | Matching | 97.17% | 144 |
| `cLazyChaseAlgorithm::update` | Partial | 94.52% | 464 |
| `cLazyChaseAlgorithm::cLazyChaseAlgorithm(void)` | Matching | 93.75% | 64 |
| `cLookBackChaseAlgorithm::cLookBackChaseAlgorithm(void)` | Matching | 93.75% | 64 |
| `cMidRightChaseAlgorithm::cMidRightChaseAlgorithm(void)` | Matching | 93.75% | 64 |
| `cMidLeftChaseAlgorithm::cMidLeftChaseAlgorithm(void)` | Matching | 93.75% | 64 |
| `cLookBackChaseAlgorithm::update` | Partial | 93.56% | 624 |
| `cLazyChaseAlgorithm::snap(int)` | Partial | 93.34% | 328 |
| `cMidRightChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData *)` | Matching | 91.33% | 48 |
| `cMidLeftChaseAlgorithm::getRaceCamFinalPhaseData(cRaceCamFinalPhaseData *)` | Matching | 91.33% | 48 |
| `cScriptCameraController::addAlgorithm(cCameraAlgorithm *, bool)` | Matching | 90.00% | 40 |
| `cSimpleCamera::update` | Matching | 87.50% | 32 |
| `cSimpleCamera::setPose(tPose const &)` | Matching | 83.33% | 24 |
| `cBasicCameraAlgorithm::setPosition(t4Vector const &)` | Matching | 75.00% | 16 |
| `cLazyChaseAlgorithm::getRestDrop` | Matching | 75.00% | 16 |
| `cLookBackChaseAlgorithm::getRestDrop` | Matching | 75.00% | 16 |
| `cCameraAlgorithm::getDefaultView` | Matching | 74.75% | 16 |
| `cMidRightChaseAlgorithm::getRestDrop` | Matching | 74.75% | 16 |
| `cMidLeftChaseAlgorithm::getRestDrop` | Matching | 74.75% | 16 |
| `cCameraController::getType` | Matching | 0.00% | 8 |
| `cCameraController::getBlendType` | Matching | 0.00% | 8 |
| `cCameraController::getAlgorithmList` | Matching | 0.00% | 8 |
| `cChaseCameraController::getLatestAlgoType` | Matching | 0.00% | 8 |
| `cChaseCameraController::getTarget` | Matching | 0.00% | 8 |
| `cChaseCameraController::getPreferredChaseAlgorithm` | Matching | 0.00% | 8 |
| `cManualCameraController::getManualAlgo` | Matching | 0.00% | 8 |
| `cManualCameraController::getEditorAlgo` | Matching | 0.00% | 8 |
| `cSimpleCamera::~cSimpleCamera(void)` | Matching | 0.00% | 48 |
| `cSimpleCamera::setPosition(t4Vector const &)` | Matching | 0.00% | 16 |
| `cSimpleCamera::setOrientation(t4Vector const &)` | Matching | 0.00% | 16 |
| `cSimpleCamera::setMaxFar(float)` | Matching | 0.00% | 8 |
| `cCamera::getChaseController` | Matching | 0.00% | 8 |
| `cCamera::isStreamReady` | Matching | 0.00% | 8 |
| `cRiderCameraTarget::setRider(cRider *)` | Matching | 0.00% | 8 |
| `cRiderCameraTarget::getRider` | Matching | 0.00% | 8 |

### `camera/trigger/cameratriggeractions`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCTBoundObjBox::cCTBoundObjBox(void)` | Matching | 100.00% | 136 |
| `cCTBoundObjEllipse::cCTBoundObjEllipse(void)` | Matching | 97.06% | 136 |

### `camera/trigger/cameratriggerlist`

15 matching, 0 partial, 2 not started (17 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCameraTriggerList::init` | Matching | 100.00% | 32 |
| `cCameraTriggerList::insert(tCameraTrigger *, int)` | Matching | 100.00% | 80 |
| `cCameraTriggerList::initHeader` | Matching | 100.00% | 24 |
| `readVolume(char**, cCTVolume*&, int)` | Matching | 100.00% | 40 |
| `readBoundObj(char**, cCTBoundObj*&, int)` | Matching | 100.00% | 40 |
| `cCameraTriggerList::reset` | Matching | 98.84% | 344 |
| `cCameraTriggerList::loadFromBuffer(char *)` | Matching | 98.64% | 352 |
| `cCameraTriggerList::loadFromFile(char const *)` | Matching | 97.61% | 184 |
| `readTrigger(char**, tCameraTrigger*&, int)` | Matching | 97.50% | 160 |
| `readAction(char**, cCTAction*&, int)` | Matching | 97.22% | 144 |
| `cCameraTriggerList::readHeader(char **, int)` | Matching | 95.45% | 88 |
| `cCameraTriggerList::purge` | Matching | 93.75% | 64 |
| `cCameraTriggerList::~cCameraTriggerList(void)` | Matching | 90.00% | 40 |
| `cCameraTriggerList::readCookie(char **)` | Matching | 90.00% | 40 |
| `tCameraTrigger::~tCameraTrigger(void)` | Matching | 90.00% | 40 |

### `camera/trigger/cameratriggerman`

21 matching, 0 partial, 9 not started (30 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cActiveTriggerList::purge` | Matching | 100.00% | 80 |
| `cActiveTriggerList::find(tCameraTrigger *)` | Matching | 100.00% | 48 |
| `cCameraTriggerMan::~cCameraTriggerMan(void)` | Matching | 100.00% | 144 |
| `cCameraTriggerMan::initOnRestart` | Matching | 100.00% | 72 |
| `cCameraTriggerMan::cleanupOnExit` | Matching | 100.00% | 88 |
| `func_0016CA08()` | Matching | 100.00% | 8 |
| `func_0016CA10()` | Matching | 100.00% | 8 |
| `cCameraTriggerMan::loadTriggers(char const *)` | Matching | 100.00% | 104 |
| `cCameraTriggerMan::streamIn(char *)` | Matching | 100.00% | 120 |
| `gCamTriggerMan_resolve(tResourceID, char *)` | Matching | 100.00% | 40 |
| `func_0016CF40()` | Matching | 100.00% | 8 |
| `cCameraTriggerMan::purge` | Matching | 99.99% | 488 |
| `cActiveTriggerList::add(tCameraTrigger *)` | Matching | 99.58% | 96 |
| `cCameraTriggerMan::init` | Matching | 95.00% | 80 |
| `cActiveTriggerList::~cActiveTriggerList(void)` | Matching | 94.44% | 72 |
| `cActiveTriggerList::clearFlags` | Matching | 92.86% | 56 |
| `cActiveTriggerList::find(unsigned int)` | Matching | 92.86% | 56 |
| `cCameraTriggerMan::resolve(tResourceID, char *)` | Matching | 90.00% | 40 |
| `cCameraTriggerMan::setInGameTriggers` | Matching | 87.50% | 32 |
| `cCameraTriggerMan::setReplayTriggers` | Matching | 87.50% | 32 |
| `cCameraTriggerStack::init` | Matching | 75.00% | 16 |

### `camera/trigger/cameratriggervolumes`

35 matching, 2 partial, 15 not started (52 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCTVolumeEllipse::boundBox` | Matching | 100.00% | 184 |
| `cCTVolumeBox::boundBox` | Matching | 100.00% | 184 |
| `get_cCTVolumeBox(char**, cCTVolumeBox&)` | Matching | 100.00% | 240 |
| `cTriggerAlgorithm::~cTriggerAlgorithm(void)` | Matching | 100.00% | 48 |
| `func_001762A0()` | Matching | 100.00% | 8 |
| `func_001762A8()` | Matching | 100.00% | 8 |
| `func_001762B0()` | Matching | 100.00% | 8 |
| `func_001762E0()` | Matching | 100.00% | 8 |
| `func_001762E8()` | Matching | 100.00% | 8 |
| `func_00176318()` | Matching | 100.00% | 8 |
| `cScriptAlgorithm::getTargetPos` | Matching | 100.00% | 16 |
| `cScriptManualAlgorithm::~cScriptManualAlgorithm(void)` | Matching | 100.00% | 48 |
| `cScriptPointAlgorithm::~cScriptPointAlgorithm(void)` | Matching | 100.00% | 48 |
| `cScriptTargetAlgorithm::~cScriptTargetAlgorithm(void)` | Matching | 100.00% | 48 |
| `cScriptRelativeAlgorithm::~cScriptRelativeAlgorithm(void)` | Matching | 100.00% | 48 |
| `get_camvolume(char**, cCTVolume*&)` | Matching | 99.82% | 456 |
| `cCTVolume::getBoundaryPointClosestTo(t4Vector const &, float)` | Partial | 99.10% | 536 |
| `cBoundedAlgorithm::~cBoundedAlgorithm(void)` | Matching | 99.00% | 40 |
| `get_cCTVolumeEllipse(char**, cCTVolumeEllipse&)` | Matching | 98.33% | 240 |
| `cTriggerAlgorithm::cTriggerAlgorithm(void)` | Matching | 97.43% | 176 |
| `cTriggerAlgorithm::snapCurrent` | Matching | 96.15% | 104 |
| `cBoundedAlgorithm::snapCurrent` | Matching | 96.15% | 104 |
| `get_camspline(char**, cCTSpline*&)` | Partial | 95.67% | 592 |
| `func_001731C0(const t3Vector&)` | Matching | 94.44% | 72 |
| `cBoundedAlgorithm::cBoundedAlgorithm(void)` | Matching | 93.89% | 72 |
| `func_00174808(int, ...)` | Matching | 93.75% | 64 |
| `cScriptAlgorithm::~cScriptAlgorithm(void)` | Matching | 0.00% | 48 |
| `cBoundedAlgorithm::setBoundAction(cCTActionBoundedCam *)` | Matching | 0.00% | 8 |
| `cBoundedAlgorithm::getBoundAction` | Matching | 0.00% | 8 |
| `cCTObject::pos` | Matching | 0.00% | 8 |
| `cCTObject::heading` | Matching | 0.00% | 8 |
| `cCTObject::pitch` | Matching | 0.00% | 8 |
| `cCTObject::roll` | Matching | 0.00% | 8 |
| `cCTObject::scale` | Matching | 0.00% | 8 |
| `cCTVolume::cCTVolume(void)` | Matching | 0.00% | 128 |
| `cCTVolumeEllipse::cCTVolumeEllipse(void)` | Matching | 0.00% | 136 |
| `cCTVolumeBox::cCTVolumeBox(void)` | Matching | 0.00% | 136 |

### `dirtysock/cryptmd5`

0 matching, 0 partial, 4 not started (4 total)

### `dirtysock/cryptssc2`

0 matching, 0 partial, 4 not started (4 total)

### `dirtysock/lobbycheat`

0 matching, 0 partial, 4 not started (4 total)

### `dirtysock/lobbyhasher`

0 matching, 0 partial, 18 not started (18 total)

### `dirtysock/lobbyutf8`

0 matching, 0 partial, 11 not started (11 total)

### `dirtysock/protoname-e`

0 matching, 0 partial, 5 not started (5 total)

### `dirtysock/protoping-e`

0 matching, 0 partial, 5 not started (5 total)

### `dirtysock/rpc-e`

0 matching, 0 partial, 15 not started (15 total)

### `dirtysock/tags`

14 matching, 0 partial, 26 not started (40 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `_TagFieldNametag` | Matching | 100.00% | 72 |
| `TagFieldFind2` | Matching | 100.00% | 120 |
| `TagFieldDupl` | Matching | 100.00% | 72 |
| `TagFieldSetBulk` | Matching | 100.00% | 192 |
| `TagFieldSetToken` | Matching | 100.00% | 136 |
| `TagFieldGetFlags` | Matching | 100.00% | 72 |
| `TagFieldGetAddress` | Matching | 100.00% | 120 |
| `TagFieldSetBinary` | Matching | 97.92% | 192 |
| `TagFieldSetFlags` | Matching | 97.12% | 160 |
| `TagFieldGetToken` | Matching | 97.06% | 136 |
| `TagFieldGetNumber` | Matching | 96.88% | 128 |
| `TagFieldSetCopy` | Matching | 96.67% | 120 |
| `TagFieldSkip` | Matching | 95.42% | 96 |
| `TagFieldDivider` | Matching | 74.50% | 16 |

### `fe/debugfe`

30 matching, 2 partial, 21 not started (53 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTrackFileMan::getNextWCBAMStartLocation(int)` | Matching | 100.00% | 144 |
| `cTrackFileMan::legalTrackMode(int, eBEGameMode)` | Matching | 100.00% | 200 |
| `cTrackFileMan::getNextLocation(int, eBEGameMode)` | Matching | 100.00% | 168 |
| `cTrackFileMan::checkLocation(int, cWorld::tWorldSectionScan *, char const *)` | Matching | 100.00% | 592 |
| `cBackgroundMan::cBackgroundMan(void)` | Matching | 100.00% | 24 |
| `cDebugLobbyScreen::func_0017E368` | Matching | 100.00% | 80 |
| `cDebugFE::~cDebugFE(void)` | Matching | 100.00% | 48 |
| `cDebugFE::loseFocus` | Matching | 100.00% | 32 |
| `cDebugMenuScreen::setGamePath(int)` | Matching | 99.97% | 160 |
| `cDebugLobbyScreen::func_0017E1C0(char const *)` | Matching | 99.96% | 104 |
| `cDebugLobbyScreen::func_0017E228(int)` | Matching | 99.96% | 104 |
| `cDebugLobbyScreen::func_0017E290(int)` | Matching | 99.96% | 104 |
| `cDebugLobbyScreen::func_0017E4F0` | Matching | 99.96% | 104 |
| `cDebugLobbyScreen::func_0017E490` | Matching | 99.96% | 96 |
| `cDebugLobbyScreen::func_0017E118(char const *, char const *)` | Matching | 99.93% | 168 |
| `cDebugLobbyScreen::update` | Matching | 99.92% | 104 |
| `cDebugMenuScreen::getMaxAIRiders(eBEGamePath, eBEGameMode, eBEGameEvent)` | Matching | 99.44% | 72 |
| `cTrackFileMan::scanLocations` | Matching | 99.05% | 504 |
| `cDebugFE::load` | Partial | 98.48% | 504 |
| `cBackgroundMan::loadImages` | Matching | 98.32% | 312 |
| `cDebugFE::purge` | Matching | 97.94% | 200 |
| `cBackgroundMan::~cBackgroundMan(void)` | Matching | 97.80% | 184 |
| `cTrackFileMan::getPrevLocation(int, eBEGameMode)` | Matching | 97.73% | 176 |
| `cTrackFileMan::getPrevWCBAMStartLocation(int)` | Matching | 97.50% | 160 |
| `cDebugLobbyScreen::func_0017E418(char const *)` | Matching | 96.63% | 120 |
| `cDebugLobbyScreen::func_0017E2F8(char const *)` | Matching | 96.39% | 112 |
| `cDebugLobbyScreen::func_0017E558` | Matching | 96.39% | 112 |
| `cTrackFileMan::testWCBAMStartLocation(eBELocationID)` | Matching | 95.83% | 96 |
| `cDebugLobbyScreen::func_0017E3B8` | Matching | 95.83% | 96 |
| `cDebugFE::update` | Matching | 95.41% | 88 |
| `cBackgroundMan::func_0017AC98(int)` | Matching | 91.67% | 48 |
| `cDebugFE::render` | Partial | 91.24% | 512 |

### `fe/fe`

0 matching, 0 partial, 2 not started (2 total)

### `fe/feasyncfile`

13 matching, 0 partial, 1 not started (14 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEAsyncManager::FlushFEAsyncTextures` | Matching | 99.97% | 136 |
| `cFEAsyncManager::Update` | Matching | 99.88% | 512 |
| `cFEAsyncManager::LoadDataFile(int)` | Matching | 99.83% | 240 |
| `cFEAsyncManager::~cFEAsyncManager(void)` | Matching | 99.58% | 96 |
| `cFEAsyncManager::LoadLocationPic(eBELocationID, int, bool)` | Matching | 99.40% | 200 |
| `cFEAsyncManager::Init` | Matching | 99.25% | 80 |
| `cFEAsyncManager::UnloadFEAsyncFile(int)` | Matching | 98.42% | 256 |
| `cFEAsyncManager::Load1PeakPic(int, int, bool)` | Matching | 96.67% | 144 |
| `cFEAsyncManager::Load3PeakPic(int, bool)` | Matching | 96.22% | 128 |
| `cFEAsyncManager::GetFreeAsyncFile` | Matching | 95.83% | 96 |
| `cFEAsyncManager::cFEAsyncManager(void)` | Matching | 95.00% | 88 |
| `cFEAsyncManager::GetFileStatus(int)` | Matching | 83.33% | 24 |
| `cFEAsyncManager::SetFileStatus(int, int)` | Matching | 83.33% | 24 |

### `fe/feboltfilemanager`

23 matching, 0 partial, 15 not started (38 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBoltFileIndexManager::func_0019C880` | Matching | 100.00% | 80 |
| `cBoltFileIndexManager::func_0019C920(tUnknownBoltIndexNode *)` | Matching | 100.00% | 24 |
| `cBoltFileIndexManager::func_0019CA70(tUnknownBoltIndexNode *)` | Matching | 100.00% | 200 |
| `cBoltFileIndexManager::cBoltFileIndexManager(void)` | Matching | 100.00% | 40 |
| `cBoltFileIndexManager::func_0019CB60` | Matching | 100.00% | 128 |
| `tUnknownBoltFileManager::func_0019E2B0(int, int)` | Matching | 100.00% | 64 |
| `tUnknownBoltFileManager::func_0019E2F0(int, int)` | Matching | 100.00% | 64 |
| `tUnknownBoltFileManager::func_0019E330(int, int)` | Matching | 100.00% | 80 |
| `tUnknownBoltFileManager::func_0019CE68` | Matching | 99.96% | 216 |
| `tUnknownBoltFileManager::~tUnknownBoltFileManager(void)` | Matching | 99.94% | 72 |
| `cBoltFileIndexManager::func_0019C938(int, int, bool)` | Matching | 98.72% | 312 |
| `cBoltFileIndexManager::func_0019CC30(int, int, int)` | Matching | 97.83% | 184 |
| `cBoltFileIndexManager::func_0019CD38(int, int, int)` | Matching | 97.83% | 184 |
| `tUnknownBoltFileManager::func_0019D3B0(int)` | Matching | 96.67% | 120 |
| `cBoltFileIndexManager::func_0019CBE0(int, int)` | Matching | 95.00% | 80 |
| `cBoltFileIndexManager::func_0019CCE8(int, int)` | Matching | 95.00% | 80 |
| `tUnknownBoltFileManager::func_0019E1C0(int)` | Matching | 94.44% | 72 |
| `tUnknownBoltFileManager::func_0019E268(int, int)` | Matching | 94.44% | 72 |
| `tUnknownBoltFileManager::func_0019E208(int, int)` | Matching | 91.67% | 48 |
| `tUnknownBoltFileManager::func_0019E238(int, int)` | Matching | 91.67% | 48 |
| `tUnknownBoltFileManager::tUnknownBoltFileManager(void)` | Matching | 91.58% | 48 |
| `cBoltFileIndexManager::func_0019C8D0(tUnknownBoltIndexNode *)` | Matching | 90.00% | 40 |
| `cBoltFileIndexManager::func_0019C8F8(tUnknownBoltIndexNode *)` | Matching | 90.00% | 40 |

### `fe/fefullkeyboard`

43 matching, 0 partial, 5 not started (48 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cKeyboardPopup::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 100.00% | 56 |
| `cKeyboardPopup::handleEvent(int, void *)` | Matching | 100.00% | 72 |
| `cKeyboardPopup::kbMoveRight(bool)` | Matching | 100.00% | 416 |
| `cKeyboardPopup::kbMoveUp(bool)` | Matching | 100.00% | 448 |
| `cKeyboardPopup::kbMoveDown(bool)` | Matching | 100.00% | 448 |
| `cKeyboardPopup::handleMovementUpFromNumberRow(bool)` | Matching | 100.00% | 368 |
| `cKeyboardPopup::skipRowToTop` | Matching | 100.00% | 80 |
| `cKeyboardPopup::skipRowToBottom(int)` | Matching | 100.00% | 96 |
| `cKeyboardPopup::moveUpRows` | Matching | 100.00% | 80 |
| `cKeyboardPopup::moveDownRows` | Matching | 100.00% | 80 |
| `cKeyboardPopup::AddCharacterEdit` | Matching | 100.00% | 128 |
| `cKeyboardPopup::setMaxCharacters(int)` | Matching | 100.00% | 40 |
| `cKeyboardPopup::setMinCharacters(int)` | Matching | 100.00% | 40 |
| `cKeyboardPopup::setDisableShiftNumbers(bool)` | Matching | 100.00% | 96 |
| `cKeyboardPopup::setIncludeQuickKeyRow(bool)` | Matching | 100.00% | 96 |
| `cKeyboardPopup::checkAndFixConflict` | Matching | 100.00% | 64 |
| `cKeyboardPopup::allowSelection(int, bool *)` | Matching | 100.00% | 128 |
| `cKeyboardPopup::cKeyboardPopup(cUIEngine *, cUIState *, bool, unsigned char)` | Matching | 99.97% | 264 |
| `cKeyboardPopup::updateCursor` | Matching | 99.84% | 616 |
| `cKeyboardPopup::setStatic(unsigned short const *)` | Matching | 99.55% | 176 |
| `cKeyboardPopup::redrawScreen` | Matching | 99.40% | 664 |
| `cKeyboardPopup::SetNameForKey(cUIText *, int)` | Matching | 99.13% | 504 |
| `cKeyboardPopup::kbMoveLeft(bool)` | Matching | 98.81% | 336 |
| `cKeyboardPopup::getObjName(int, char *, bool)` | Matching | 98.81% | 536 |
| `cKeyboardPopup::fillSelectableKeys` | Matching | 98.61% | 288 |
| `cKeyboardPopup::setInputText(char const *)` | Matching | 98.28% | 232 |
| `cKeyboardPopup::handleMovementUpFromQuickKeyRow(bool)` | Matching | 98.15% | 216 |
| `cKeyboardPopup::handleMovementDownToLast(bool)` | Matching | 98.08% | 208 |
| `cKeyboardPopup::handleMovementDownFromLast(bool)` | Matching | 98.00% | 200 |
| `cKeyboardPopup::AddAsciiEdit(char)` | Matching | 98.00% | 200 |
| `cKeyboardPopup::onWidgetCreate(cUIThing *)` | Matching | 97.83% | 264 |
| `cKeyboardPopup::handleMovementDownFromQuickKeyRow(bool)` | Matching | 97.50% | 160 |
| `cKeyboardPopup::handleMovementUpFromLast(bool)` | Matching | 97.50% | 160 |
| `cKeyboardPopup::onUpdate` | Matching | 97.00% | 136 |
| `cKeyboardPopup::updateEdit(bool)` | Matching | 96.94% | 144 |
| `cKeyboardPopup::~cKeyboardPopup(void)` | Matching | 96.15% | 104 |
| `cKeyboardPopup::setPasswordText(char *)` | Matching | 96.15% | 104 |
| `cKeyboardPopup::setStatic(char const *)` | Matching | 96.07% | 112 |
| `cKeyboardPopup::onCreateScreen` | Matching | 95.77% | 104 |
| `cKeyboardPopup::setStatic(unsigned int)` | Matching | 95.77% | 104 |
| `cKeyboardPopup::onGainFocus(cUIState *)` | Matching | 95.45% | 88 |
| `cKeyboardPopup::setScale(cUIText *)` | Matching | 95.45% | 88 |
| `cKeyboardPopup::setIncludeKey(eScreenFullKeyboard, bool, eKeyStateType)` | Matching | 93.75% | 64 |

### `fe/felocale`

10 matching, 0 partial, 1 not started (11 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFELocale::~cFELocale(void)` | Matching | 100.00% | 88 |
| `func_00195A98()` | Matching | 100.00% | 8 |
| `cFELocale::setLanguage(char)` | Matching | 100.00% | 208 |
| `cFELocale::addFile(char)` | Matching | 97.62% | 168 |
| `cFELocale::unloadFE` | Matching | 97.22% | 144 |
| `cFELocale::func_00195DE0` | Matching | 96.67% | 120 |
| `cFELocale::cFELocale(void)` | Matching | 96.43% | 112 |
| `cFELocale::loadCommon` | Matching | 96.43% | 112 |
| `cFELocale::deleteAllFiles` | Matching | 95.83% | 96 |
| `cFELocale::deleteFile(char)` | Matching | 94.44% | 72 |

### `fe/fememcard`

64 matching, 0 partial, 2 not started (66 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEMemCard::writeDone` | Matching | 100.00% | 8 |
| `cFEMemCard::updateStart` | Matching | 100.00% | 64 |
| `cFEMemCard::getTextureElement(int)` | Matching | 100.00% | 8 |
| `cFEMemCard::allocRewards` | Matching | 100.00% | 8 |
| `func_001D93C8()` | Matching | 100.00% | 8 |
| `cFEMemCard::purgeRewards` | Matching | 100.00% | 8 |
| `cFEMemCard::onLoseTransition` | Matching | 100.00% | 16 |
| `cFEMemCard::triggerArrowPulse(char const *, char const *)` | Matching | 100.00% | 136 |
| `cFEMemCard::checkNextAvailableDevice(cMCOverlayManager *, int, bool)` | Matching | 100.00% | 56 |
| `cFEMemCard::onLoseFocus(cUIState *)` | Matching | 100.00% | 8 |
| `cFEMemCard::displayFileOK` | Matching | 99.98% | 200 |
| `cFEMemCard::readDone` | Matching | 99.97% | 1408 |
| `cFEMemCard::callbackCardsChecked` | Matching | 99.96% | 224 |
| `cFEMemCard::onPopupEvent(cUIState *, unsigned int)` | Matching | 99.96% | 1248 |
| `cFEMemCard::~cFEMemCard(void)` | Matching | 99.93% | 56 |
| `cFEMemCard::callbackReadUpdate(int)` | Matching | 99.92% | 336 |
| `cFEMemCard::callbackWriteUpdate(int)` | Matching | 99.90% | 120 |
| `cFEMemCard::callbackConfirmDelete` | Matching | 99.70% | 352 |
| `cFEMemCard::cFEMemCard(cUIEngine *, int, tOVStateEnum)` | Matching | 99.69% | 128 |
| `cFEMemCard::callbackFileChecked` | Matching | 99.64% | 392 |
| `cFEMemCard::callbackReadSuccess` | Matching | 99.64% | 288 |
| `cFEMemCard::callbackConfirmFormat` | Matching | 99.64% | 264 |
| `cFEMemCard::callbackConfirmOverwrite` | Matching | 99.63% | 248 |
| `cFEMemCard::callbackSaveSuccess` | Matching | 99.63% | 280 |
| `cFEMemCard::callbackConfirmNoCards` | Matching | 99.62% | 648 |
| `cFEMemCard::callbackConfirmLoadFailed` | Matching | 99.59% | 344 |
| `cFEMemCard::initFEMemCard(int)` | Matching | 99.58% | 1072 |
| `cFEMemCard::callbackConfirmInvalidCard` | Matching | 99.56% | 432 |
| `cFEMemCard::callbackDeleteFailed` | Matching | 99.56% | 320 |
| `cFEMemCard::callbackConfirmFormatDone` | Matching | 99.53% | 296 |
| `cFEMemCard::onUpdate` | Matching | 99.49% | 1144 |
| `cFEMemCard::triggerDisplayState(int)` | Matching | 99.35% | 880 |
| `cFEMemCard::writeStart` | Matching | 99.24% | 648 |
| `cFEMemCard::readStart` | Matching | 98.68% | 328 |
| `cFEMemCard::callbackFileCorrupt` | Matching | 98.58% | 384 |
| `cFEMemCard::callbackConfirmSaveTooBig` | Matching | 98.58% | 384 |
| `cFEMemCard::getPopup(unsigned short *, bool, bool, int, bool, bool)` | Matching | 98.58% | 320 |
| `cFEMemCard::callbackConfirmNoFreeBlocks` | Matching | 98.50% | 336 |
| `cFEMemCard::callbackConfirmSaveFailed` | Matching | 98.45% | 352 |
| `cFEMemCard::callbackCardChanged` | Matching | 98.45% | 352 |
| `cFEPopupConfirm::initPopup(unsigned short *, bool, bool, int, bool, bool)` | Matching | 98.45% | 336 |
| `cFEMemCard::callbackDeleteDone` | Matching | 98.36% | 336 |
| `cFEMemCard::callbackConfirmFormatFail` | Matching | 98.31% | 320 |
| `cFEMemCard::onInputBegin(cUIInput *)` | Matching | 98.29% | 280 |
| `cFEMemCard::onDestroyScreen` | Matching | 98.26% | 232 |
| `cFEMemCard::callbackSaveFileCorrupt` | Matching | 98.21% | 280 |
| `cFEMemCard::callbackFileExists` | Matching | 98.11% | 264 |
| `cFEMemCard::callbackDisplayNoCards` | Matching | 98.10% | 280 |
| `cFEMemCard::func_001D69E0` | Matching | 97.95% | 240 |
| `cFEPopupConfirm::cFEPopupConfirm(cUIEngine *, cUIState *, unsigned short *, bool, bool, int, bool, bool)` | Matching | 97.59% | 184 |
| `cFEMemCard::setMenuHighlight` | Matching | 97.50% | 176 |
| `cFEMemCard::displayStatusPopup` | Matching | 96.63% | 120 |
| `cFEMemCard::createReadBuffer(int)` | Matching | 96.56% | 128 |
| `cFEMemCard::callbackFileNotFound` | Matching | 96.32% | 112 |
| `cFEMemCard::SetLoadPressed(bool)` | Matching | 95.79% | 96 |
| `cFEMemCard::cancel` | Matching | 95.45% | 88 |
| `cFEMemCard::onGainFocus(cUIState *)` | Matching | 95.42% | 96 |
| `cFEMemCard::startLoad` | Matching | 95.00% | 80 |
| `cFEMemCard::callbackDisplayNoFiles` | Matching | 94.95% | 80 |
| `cFEMemCard::exitDelete` | Matching | 91.42% | 48 |
| `cFEMemCard::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 90.00% | 40 |
| `cFEMemCard::exitSave` | Matching | 83.33% | 24 |
| `cFEMemCard::exit` | Matching | 75.00% | 16 |
| `cFEMemCard::updateSkip` | Matching | 75.00% | 16 |

### `fe/fepopup`

74 matching, 2 partial, 6 not started (82 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPopupInfo::setPopupOptionNames(int, tPopupElement const *)` | Matching | 100.00% | 32 |
| `cPopupInfo::getPopupOptionNames(int)` | Matching | 100.00% | 16 |
| `cPopupInfo::setPopupConfirmation(int, char const *, int)` | Matching | 100.00% | 40 |
| `cPopupInfo::setPopupConfirmation(int, unsigned short const *, int)` | Matching | 100.00% | 40 |
| `cPopupInfo::setPopupConfirmation(int, unsigned int, int)` | Matching | 100.00% | 40 |
| `cScreenPopup::~cScreenPopup(void)` | Matching | 100.00% | 104 |
| `cScreenPopup::onDestroyScreen` | Matching | 100.00% | 32 |
| `cScreenPopup::onGainFocus(cUIState *)` | Matching | 100.00% | 168 |
| `cScreenPopup::onLoseTransition` | Matching | 100.00% | 8 |
| `cScreenPopup::SetTextObjectsVisibility(bool)` | Matching | 100.00% | 200 |
| `cScreenPopup::initScreenPopup(cPopupInfo *)` | Matching | 100.00% | 552 |
| `cScreenPopup::handleEntryBox(cPopupInfo *)` | Matching | 100.00% | 784 |
| `cScreenPopup::centerOffset` | Matching | 100.00% | 64 |
| `cScreenPopup::centerPopup` | Matching | 100.00% | 656 |
| `cScreenPopup::FillTextEntryBox` | Matching | 100.00% | 416 |
| `cScreenPopup::getStringSize(cUIText *, char const *, tRect *)` | Matching | 100.00% | 192 |
| `cScreenPopup::getStringSize(cUIText *, unsigned short const *, tRect *)` | Matching | 100.00% | 192 |
| `cUIStateBuyPopup::cUIStateBuyPopup(cUIEngine *, cUIState *, char)` | Matching | 100.00% | 136 |
| `cScreenPopup::onGainTransition(bool)` | Matching | 99.97% | 416 |
| `cScreenPopup::checkAndFixTextEntry(cUIText *, char const *)` | Matching | 99.92% | 512 |
| `cScreenPopup::getTextBoxWrapSize(cUIText *, unsigned short const *, t3Vector &)` | Matching | 99.91% | 496 |
| `cScreenPopup::getTextBoxSize(cUIText *, char const *, t3Vector &)` | Matching | 99.90% | 416 |
| `cScreenPopup::getMessageLineWrapSize(cUIText *, unsigned short const *, t3Vector &)` | Matching | 99.89% | 408 |
| `cScreenPopup::func_001C8EF0(tPopupElement *, t3Vector &, float, bool)` | Matching | 99.87% | 328 |
| `cScreenPopup::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 99.84% | 496 |
| `cScreenPopup::SetTextObjectsAlpha(float)` | Matching | 99.80% | 784 |
| `cScreenPopup::setTextString(cBXString &, cUIText *)` | Matching | 99.60% | 200 |
| `cScreenPopup::setTextString(cBXString &, tPopupElement const *)` | Matching | 99.55% | 368 |
| `cUIStateBuyPopup::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 99.55% | 88 |
| `cScreenPopup::resizeBackground(t3Vector, float, float)` | Matching | 99.50% | 800 |
| `cUIStateBuyPopup::onWidgetCreate(cUIThing *)` | Matching | 99.38% | 576 |
| `cScreenPopup::FillOptions(cPopupInfo *)` | Matching | 99.31% | 576 |
| `cUIStateBuyPopup::initBuyTrick(char const *, int, int)` | Matching | 99.23% | 104 |
| `cScreenPopup::scaleBackground(t3Vector)` | Matching | 98.98% | 392 |
| `cScreenPopup::adjustMenuPosition` | Matching | 98.91% | 368 |
| `cScreenPopup::setTextObjectSize(t3Vector &)` | Matching | 98.89% | 360 |
| `cScreenPopup::getStringSize(cUIText *, tPopupElement const *, tRect *)` | Matching | 98.87% | 392 |
| `cBuyPopupInfo::initBuyReward(int, char const *, int, int)` | Matching | 98.71% | 248 |
| `cScreenPopup::getTextBoxWrapSize(tPopupElement *, t3Vector &, float, bool)` | Matching | 98.71% | 344 |
| `cScreenPopup::setPopupMessage(cPopupInfo *)` | Matching | 98.68% | 304 |
| `cScreenPopup::changePivot(cUIText *, unsigned char, float)` | Matching | 98.48% | 264 |
| `cScreenPopup::determineAndSetScaling(t3Vector)` | Matching | 98.43% | 280 |
| `cScreenPopup::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 98.43% | 280 |
| `cScreenPopup::createConfirmationPopup(int)` | Matching | 98.33% | 312 |
| `cScreenPopup::onPopupEvent(cUIState *, unsigned int)` | Matching | 98.33% | 264 |
| `cScreenPopup::getMessageLineWrapSize(tPopupElement *, t3Vector &)` | Matching | 98.27% | 256 |
| `cScreenPopup::createTitleBar(cPopupInfo *)` | Matching | 98.21% | 224 |
| `cScreenPopup::handlePostPending(cPopupInfo *)` | Matching | 97.73% | 176 |
| `cScreenPopup::setTextString(cUIText *, tPopupElement const *)` | Matching | 97.11% | 152 |
| `cScreenPopup::redrawPopup` | Matching | 96.88% | 128 |
| `cBuyPopupInfo::initBuySong(char const *, int, int)` | Matching | 96.84% | 152 |
| `cBuyPopupInfo::func_001CAB10(char const *, int, int)` | Matching | 96.84% | 152 |
| `cBuyPopupInfo::initBuySongByCredit(char const *, int)` | Matching | 96.25% | 128 |
| `cScreenPopup::adjustButtonPosition` | Matching | 96.15% | 104 |
| `cScreenPopup::onCreateScreen` | Matching | 96.07% | 112 |
| `cScreenPopup::func_001CA0F0(int, bool)` | Matching | 95.83% | 96 |
| `cBuyPopupInfo::clear` | Matching | 95.83% | 96 |
| `cUIStateBuyPopup::onCreateScreen` | Matching | 95.77% | 104 |
| `cScreenPopup::setPrivateDefaultOption(cUIMenu *, int, ePopupType)` | Matching | 95.45% | 88 |
| `cScreenPopup::getStringSize(cUIText *, tRect *)` | Matching | 95.00% | 80 |
| `cScreenPopup::onUpdate` | Matching | 95.00% | 80 |
| `cScreenPopup::getCurrentlySelected` | Partial | 94.17% | 48 |
| `cScreenPopup::getTextBoxWrapSize(cUIText *, char const *, t3Vector &)` | Matching | 93.75% | 64 |
| `cScreenPopup::hideWidgetSafe(cUIThing *)` | Matching | 92.86% | 56 |
| `cScreenPopup::showWidgetSafe(cUIThing *)` | Matching | 92.86% | 56 |
| `cPopupInfo::setPopupConfirmation(int, tConfirmElement const *)` | Matching | 91.67% | 48 |
| `cScreenPopup::increaseBoxSize(t3Vector &, tRect &)` | Matching | 91.67% | 48 |
| `cScreenPopup::handleEvent(int, void *)` | Matching | 91.67% | 48 |
| `cScreenPopup::getTextBoxSize(cUIText *, unsigned short const *, t3Vector &)` | Partial | 90.47% | 472 |
| `cUIStateBuyPopup::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 90.00% | 40 |
| `cPopupInfo::setPopupOptionNames(int, char const *)` | Matching | 87.50% | 32 |
| `cPopupInfo::setPopupOptionNames(int, unsigned short const *)` | Matching | 87.50% | 32 |
| `cPopupInfo::setPopupOptionNames(int, unsigned int)` | Matching | 87.50% | 32 |
| `cScreenPopup::onRender2D` | Matching | 87.50% | 32 |
| `cPopupInfo::clearPopupConfirmation(int)` | Matching | 83.33% | 24 |
| `cPopupInfo::getPopupConfirmation(int)` | Matching | 83.33% | 24 |

### `fe/fereal`

1 matching, 0 partial, 10 not started (11 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRealFE::func_001A2B00` | Matching | 97.42% | 192 |

### `fe/ferider`

1 matching, 0 partial, 12 not started (13 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFERider::initBoneMap` | Matching | 99.78% | 368 |

### `fe/fesound`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVSound::cOVSound(void)` | Matching | 100.00% | 56 |

### `fe/festatebigradio`

23 matching, 3 partial, 8 not started (34 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateAudioOptions::onGainFocus(cUIState *)` | Matching | 100.00% | 456 |
| `cFEStateRequestLine::onGainFocus(cUIState *)` | Matching | 100.00% | 80 |
| `cFEStateRequestLine::onGainTransition(bool)` | Matching | 100.00% | 72 |
| `cFEStateRequestLine::onPopupEvent(cUIState *, unsigned int)` | Matching | 100.00% | 256 |
| `cFEStateRequestLine::updatePlayListSongTitles` | Matching | 100.00% | 216 |
| `cFEStateRequestLine::updateCash` | Matching | 100.00% | 64 |
| `cFEStateRequestLine::buySong(int)` | Matching | 100.00% | 176 |
| `cFEStateRequestLine::getSongCost(int)` | Matching | 100.00% | 8 |
| `cFEStateRequestLine::showBuyPopup(int)` | Matching | 99.84% | 256 |
| `cFEStateAudioOptions::onDestroyScreen` | Matching | 99.66% | 128 |
| `cFEStateRequestLine::onDestroyScreen` | Matching | 99.66% | 128 |
| `cFEStateAudioOptions::onCreateScreen` | Matching | 99.45% | 224 |
| `cFEStateRequestLine::onCreateScreen` | Matching | 99.40% | 208 |
| `cFEStateRequestLine::updateHelpText(int)` | Matching | 99.27% | 328 |
| `cFEStateAudioOptions::onWidgetCreate(cUIThing *)` | Matching | 99.13% | 416 |
| `cFEStateAudioOptions::cFEStateAudioOptions(cUIEngine *, char, bool)` | Matching | 98.49% | 344 |
| `cFEStateRequestLine::updateFreeSongMarkers` | Matching | 98.21% | 224 |
| `cFEStateAudioOptions::onGainTransition(bool)` | Matching | 98.08% | 208 |
| `cFEStateRequestLine::updatePlayListCounter` | Matching | 97.84% | 224 |
| `cFEStateRequestLine::updatePlayListArrows` | Matching | 97.83% | 184 |
| `cFEStateRequestLine::generatePlayList` | Matching | 97.73% | 176 |
| `cFEStateRequestLine::updateButtonsText(int)` | Partial | 97.53% | 624 |
| `cFEStateAudioOptions::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 97.06% | 136 |
| `cFEStateRequestLine::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Partial | 95.14% | 520 |
| `cFEStateRequestLine::updatePlayList` | Matching | 93.75% | 64 |
| `cFEStateRequestLine::updatePlayListCheckMarks` | Partial | 88.76% | 280 |

### `fe/festatecharequip`

23 matching, 0 partial, 24 not started (47 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateCharEquip::func_00198DA0(void const *, void const *)` | Matching | 100.00% | 24 |
| `cFEStateCharEquip::onGainFocus(cUIState *)` | Matching | 100.00% | 128 |
| `cFEStateCharEquip::func_0019A9B8` | Matching | 100.00% | 80 |
| `cFEStateCharEquip::func_0019BBA0` | Matching | 100.00% | 64 |
| `cFEStateCharEquip::func_0019BE80` | Matching | 100.00% | 104 |
| `func_0019BFE0()` | Matching | 100.00% | 8 |
| `getDollarString(int)` | Matching | 99.99% | 688 |
| `cFEStateCharEquip::func_0019A1E0` | Matching | 99.95% | 88 |
| `cFEStateCharEquip::onDestroyScreen` | Matching | 99.95% | 80 |
| `cFEStateCharEquip::func_0019A758` | Matching | 99.94% | 64 |
| `cFEStateCharEquip::onUpdate` | Matching | 99.81% | 256 |
| `cFEStateCharEquip::func_0019A3D0` | Matching | 99.52% | 200 |
| `cFEStateCharEquip::onCreateScreen` | Matching | 98.37% | 272 |
| `cFEStateCharEquip::onPopupEvent(cUIState *, unsigned int)` | Matching | 98.00% | 200 |
| `cFEStateCharEquip::func_0019B458(int)` | Matching | 97.92% | 192 |
| `cFEStateCharEquip::func_0019BC90` | Matching | 97.80% | 184 |
| `cFEStateCharEquip::func_0019A308` | Matching | 97.76% | 200 |
| `cFEStateCharEquip::func_0019C7E8(tUnknownEquipItem *)` | Matching | 97.11% | 152 |
| `cFEStateCharEquip::func_0019B518` | Matching | 96.88% | 128 |
| `cFEStateCharEquip::func_0019B598` | Matching | 96.88% | 128 |
| `cFEStateCharEquip::func_0019ACA0` | Matching | 96.63% | 120 |
| `cFEStateCharEquip::func_0019A498` | Matching | 94.95% | 80 |
| `cFEStateCharEquip::onLoseFocus(cUIState *)` | Matching | 92.79% | 56 |

### `fe/festatecharselect`

1 matching, 0 partial, 7 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateCharSelect::onWidgetCreate(cUIThing *)` | Matching | 98.55% | 456 |

### `fe/festatecharsetup`

30 matching, 0 partial, 13 not started (43 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateCheatCharSelect::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 100.00% | 376 |
| `cFEStateCheatCharSelect::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 100.00% | 104 |
| `cFEStateCheatCharSelect::updateCharWidgets` | Matching | 100.00% | 80 |
| `cFEStateCharSetup::onDestroyScreen` | Matching | 100.00% | 48 |
| `func_00183D08(cUIThing*, const cTextureElement*, float)` | Matching | 100.00% | 216 |
| `cFEStateCharSetup::func_001831D0(int)` | Matching | 99.96% | 104 |
| `cFEStateCharSetup::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 99.87% | 312 |
| `cFEStateRiderDetail::onPopupEvent(cUIState *, unsigned int)` | Matching | 99.86% | 280 |
| `cFEStateRiderDetail::onCreateScreen` | Matching | 99.84% | 296 |
| `cFEStateUberTrick::cFEStateUberTrick(cUIEngine *, char)` | Matching | 99.64% | 112 |
| `cFEStateCharSetup::cFEStateCharSetup(cUIEngine *, char)` | Matching | 99.62% | 104 |
| `cFEStateRiderDetail::onGainFocus(cUIState *)` | Matching | 99.48% | 384 |
| `cFEStateUberTrick::func_00183B08` | Matching | 99.38% | 256 |
| `cFEStateUberTrick::func_00183C08` | Matching | 99.38% | 256 |
| `cFEStateCharSetup::onCreateScreen` | Matching | 99.36% | 736 |
| `cFEStateCheatCharSelect::onWidgetCreate(cUIThing *)` | Matching | 98.85% | 520 |
| `cFEStateUberTrick::onWidgetCreate(cUIThing *)` | Matching | 98.73% | 488 |
| `cFEStateUberTrick::trickVisible(bool)` | Matching | 98.37% | 392 |
| `cFEStateUberTrick::costVisible(bool)` | Matching | 98.00% | 280 |
| `cFEStateUberTrick::func_00184780(bool)` | Matching | 97.14% | 168 |
| `cFEStateUberTrick::onGainFocus(cUIState *)` | Matching | 96.88% | 128 |
| `cFEStateRiderDetail::cFEStateRiderDetail(cUIEngine *, char)` | Matching | 96.07% | 112 |
| `cFEStateCheatCharSelect::onCreateScreen` | Matching | 95.77% | 104 |
| `cFEStateRiderDetail::onPreRender2D` | Matching | 95.00% | 88 |
| `cFEStateUberTrick::onDestroyScreen` | Matching | 94.39% | 72 |
| `cFEStateCharSetup::onUpdate` | Matching | 91.67% | 48 |
| `cFEStateRiderDetail::onUpdate` | Matching | 91.67% | 48 |
| `cFEStateUberTrick::onGainTransition(bool)` | Matching | 90.00% | 40 |
| `cFEStateRiderDetail::onRender2D` | Matching | 87.50% | 32 |
| `cFEStateCharSetup::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 83.33% | 24 |

### `fe/festatecredits`

1 matching, 0 partial, 1 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateCredits::onCreateScreen` | Matching | 100.00% | 264 |

### `fe/festatedebug`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEState::onLoseFocus(cUIState *)` | Matching | 99.58% | 104 |
| `cFEState::onGainFocus(cUIState *)` | Matching | 96.92% | 144 |

### `fe/festatenetaccount`

49 matching, 2 partial, 97 not started (148 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001A7BB0()` | Matching | 100.00% | 8 |
| `cFEStateNet::onCreateScreen` | Matching | 100.00% | 8 |
| `cFEStateNet::onUpdate` | Matching | 100.00% | 96 |
| `cFEStateNet::func_001A9090(cUIText *, char const *, char const *, bool, int, int)` | Matching | 100.00% | 96 |
| `cFEStateNet::func_001A90F0(cUIText *, unsigned short const *, char const *, bool, int, int)` | Matching | 100.00% | 96 |
| `cFEStateNet::func_001A9150(cUIText *, unsigned int, char const *, bool, int, int)` | Matching | 100.00% | 96 |
| `func_001A94D8()` | Matching | 100.00% | 8 |
| `cFEStateNet::func_001A94E0(cUIState *, unsigned int)` | Matching | 100.00% | 152 |
| `cFEStateNet::func_001A9638(cUIState *, unsigned int)` | Matching | 100.00% | 48 |
| `cFEStateNet::func_001A98B8(char const *)` | Matching | 100.00% | 120 |
| `cFEUseExistingAccount::onPopupEvent(cUIState *, unsigned int)` | Matching | 100.00% | 160 |
| `cFEUseExistingAccount::func_001ACA88(cUIState *, unsigned int)` | Matching | 99.83% | 192 |
| `cFEStateNet::updateSkip` | Matching | 99.74% | 232 |
| `cFEStateNet::func_001A9268(cUIState *, unsigned int)` | Matching | 99.64% | 112 |
| `cFEUseExistingAccount::func_001ACB48(cUIState *, unsigned int)` | Matching | 99.59% | 392 |
| `cFEUseExistingAccount::~cFEUseExistingAccount(void)` | Matching | 99.50% | 80 |
| `cFEUseExistingAccount::func_001AC2B8` | Matching | 99.50% | 168 |
| `cFEUseExistingAccount::func_001AC360` | Matching | 99.50% | 168 |
| `cFEUseExistingAccount::func_001A8E40(int, void *)` | Matching | 99.49% | 568 |
| `cFEStateSelectPersona::func_001A8E40(int, void *)` | Matching | 99.47% | 512 |
| `cFEStateNet::func_001A9578(cUIState *, unsigned int)` | Matching | 99.44% | 192 |
| `cFEStateSelectPersona::func_001ADC30(void *)` | Matching | 99.42% | 416 |
| `cFEStateSelectPersona::onWidgetCreate(cUIThing *)` | Matching | 99.09% | 224 |
| `cFEUseExistingAccount::onWidgetCreate(cUIThing *)` | Matching | 99.02% | 328 |
| `cFEUseExistingAccount::func_001DE868(cUIState *)` | Matching | 98.91% | 184 |
| `cFEUseExistingAccount::func_001ACDD0` | Matching | 98.32% | 296 |
| `cFEStateSelectPersona::func_001AD3E8(cUIMenu *)` | Matching | 98.32% | 264 |
| `cFEStateNet::onPopupEvent(cUIState *, unsigned int)` | Matching | 97.96% | 216 |
| `cFEStateSelectPersona::func_001AD208(char const *)` | Matching | 97.95% | 256 |
| `cFEUseExistingAccount::func_001AC9C0(cUIState *, unsigned int)` | Matching | 97.78% | 200 |
| `cFEStateNet::func_001A91B0(cUIText *, bool, int, int)` | Matching | 97.61% | 184 |
| `cFEStateSelectPersona::func_001DE868(cUIState *)` | Matching | 97.26% | 248 |
| `cFEStateNet::func_001A9438(cUIState *, unsigned int)` | Matching | 97.25% | 160 |
| `cFEStateNet::func_001A9BC0(cScreenPopup *)` | Matching | 97.22% | 144 |
| `cFEUseExistingAccount::func_001AC448` | Matching | 97.14% | 168 |
| `cFEStateNet::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 97.11% | 152 |
| `cFEUseExistingAccount::onCreateScreen` | Matching | 96.79% | 152 |
| `cFEStateSelectPersona::onPopupEvent(cUIState *, unsigned int)` | Matching | 96.43% | 112 |
| `cFEStateSelectPersona::func_001AD9C8(cUIState *, unsigned int)` | Matching | 96.12% | 104 |
| `cFEStateSelectPersona::onCreateScreen` | Matching | 96.07% | 112 |
| `cFEStateNet::func_001A93D0(cUIState *, unsigned int)` | Matching | 95.77% | 104 |
| `cUnknownFEStateNet46B6F8::onCreateScreen` | Matching | 95.77% | 104 |
| `cFEStateNet::onGainFocus(cUIState *)` | Matching | 95.45% | 88 |
| `cFEUseExistingAccount::cFEUseExistingAccount(cUIEngine *)` | Matching | 94.95% | 88 |
| `cFEStateSelectPersona::cFEStateSelectPersona(cUIEngine *)` | Matching | 93.89% | 72 |
| `cUnknownFEStateNet46B6F8::cUnknownFEStateNet46B6F8(cUIEngine *, cUIState *)` | Matching | 92.86% | 56 |
| `cFEUseExistingAccount::func_001AC408` | Partial | 90.00% | 64 |
| `cFEStateNet::createPopup` | Partial | 88.75% | 112 |
| `cFEUseExistingAccount::onUpdate` | Matching | 87.50% | 32 |
| `cFEStateSelectPersona::onUpdate` | Matching | 87.50% | 32 |
| `cFEUseExistingAccount::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 83.33% | 24 |

### `fe/festatenetconfig`

67 matching, 0 partial, 77 not started (144 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateChallengePopup::onPopupEvent(cUIState *, unsigned int)` | Matching | 100.00% | 72 |
| `cFEStateChallengeReceivedPopup::onPopupEvent(cUIState *, unsigned int)` | Matching | 100.00% | 72 |
| `cFEStateChallengeReceivedPopup::onGainTransition(bool)` | Matching | 100.00% | 112 |
| `func_001B0F28(int)` | Matching | 100.00% | 56 |
| `cFEStateChatRoom::~cFEStateChatRoom(void)` | Matching | 100.00% | 40 |
| `cFEStateChatRoom::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 100.00% | 72 |
| `cFEStateChatRoom::onPopupEvent(cUIState *, unsigned int)` | Matching | 100.00% | 128 |
| `cFEStateNetConfig::func_001B4C00(cUIState *, unsigned int)` | Matching | 100.00% | 64 |
| `cFEStateNetConfig::onWidgetPair(cUIPair *, unsigned int)` | Matching | 100.00% | 8 |
| `cFEStateAuthDNAS::onInputBegin(cUIInput *)` | Matching | 100.00% | 136 |
| `cFEStateAuthDNASError::~cFEStateAuthDNASError(void)` | Matching | 100.00% | 40 |
| `cFEStateAuthDNASError::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 100.00% | 104 |
| `cUnknownFEStateNet4687D0::func_001B7778` | Matching | 100.00% | 48 |
| `cFEStateChatRoom::onGainTransition(bool)` | Matching | 99.97% | 152 |
| `cFEStateOnlineCharacterSelect::onGainTransition(bool)` | Matching | 99.97% | 144 |
| `cFEStateNetConfig::func_001B5268(int)` | Matching | 99.96% | 96 |
| `cUnknownFEStateNet4687D0::func_001B77C8` | Matching | 99.95% | 88 |
| `cUnknownFEStateNet4687D0::func_001B78F0` | Matching | 99.94% | 72 |
| `cUnknownFEStateNet4687D0::func_001B7A08` | Matching | 99.94% | 72 |
| `cUnknownFEStateNet4687D0::func_001B7A50` | Matching | 99.94% | 72 |
| `cUnknownFEStateNet4687D0::func_001B7C28` | Matching | 99.94% | 72 |
| `cUnknownFEStateNet4687D0::func_001B7C70` | Matching | 99.94% | 72 |
| `cFEStateChallengeReceivedPopup::updateSkip` | Matching | 99.77% | 120 |
| `cFEStateNetConfig::cFEStateNetConfig(cUIEngine *)` | Matching | 99.72% | 160 |
| `cFEStateChatRoom::updateSkip` | Matching | 99.72% | 128 |
| `cFEStateAuthDNAS::~cFEStateAuthDNAS(void)` | Matching | 99.69% | 128 |
| `cFEStateChallengePopup::updateSkip` | Matching | 99.68% | 112 |
| `cFEStateChallengePopup::func_001AF688` | Matching | 99.25% | 160 |
| `cFEStateChallengeReceivedPopup::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 97.60% | 168 |
| `cFEStateAuthDNAS::onWidgetCreate(cUIThing *)` | Matching | 97.58% | 248 |
| `cFEStateOnlineCharacterSelect::func_001B1760(int)` | Matching | 97.38% | 168 |
| `cFEStateNetConfig::func_001B4C40(cUIState *, unsigned int)` | Matching | 97.34% | 152 |
| `cFEStateOnlineCharacterSelect::onCreateScreen` | Matching | 97.11% | 152 |
| `cFEStateNetConfig::onCreateScreen` | Matching | 97.08% | 152 |
| `cFEStateOnlineCharacterSelect::func_001B1B10(int, int)` | Matching | 97.06% | 136 |
| `cFEStateAuthDNASError::cFEStateAuthDNASError(cUIEngine *, cUIState *, int, int, int)` | Matching | 96.43% | 112 |
| `cFEStateOnlineCharacterSelect::func_001B1F18(cUIState *, unsigned int)` | Matching | 96.39% | 112 |
| `cFEStateChatRoom::func_001B3760(cUIState *, unsigned int)` | Matching | 96.33% | 120 |
| `cFEStateChatRoom::func_001B37D8(cUIState *, unsigned int)` | Matching | 96.33% | 120 |
| `cUnknownFEStateNet4687D0::func_001B7BC0` | Matching | 96.12% | 104 |
| `cFEStateNetConfig::func_001B5CF8(cUIState *, unsigned int)` | Matching | 95.83% | 96 |
| `cFEStateAuthDNASError::onCreateScreen` | Matching | 95.77% | 104 |
| `cFEStateOnlineCharacterSelect::onPopupEvent(cUIState *, unsigned int)` | Matching | 95.45% | 88 |
| `cFEStateChatRoom::onUpdate` | Matching | 95.41% | 88 |
| `cFEStateChallengeReceivedPopup::cFEStateChallengeReceivedPopup(cUIEngine *, cUIState *, char const *)` | Matching | 95.38% | 96 |
| `cFEStateOnlineCharacterSelect::cFEStateOnlineCharacterSelect(cUIEngine *)` | Matching | 95.00% | 80 |
| `cFEStateChallengePopup::func_001AF3E0(cUIState *, unsigned int)` | Matching | 94.44% | 72 |
| `cFEStateChallengeReceivedPopup::func_001B0628(cUIState *, unsigned int)` | Matching | 94.44% | 72 |
| `cFEStateOnlineCharacterSelect::onInputBegin(cUIInput *)` | Matching | 94.39% | 72 |
| `cFEStateChatRoom::onGainFocus(cUIState *)` | Matching | 93.75% | 64 |
| `cFEStateChallengePopup::onGainTransition(bool)` | Matching | 91.67% | 48 |
| `cFEStateNetConfig::onDestroyScreen` | Matching | 91.67% | 48 |
| `cFEStateAuthDNAS::handleEvent(int, void *)` | Matching | 91.67% | 48 |
| `cFEStateAuthDNASError::handleEvent(int, void *)` | Matching | 91.67% | 48 |
| `cFEStateChallengePopup::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 90.00% | 40 |
| `cFEStateChallengeReceivedPopup::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 90.00% | 40 |
| `cFEStateNetConfig::onWidgetListBox(cUIListBox *, unsigned int)` | Matching | 90.00% | 40 |
| `cFEStateAuthDNAS::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 90.00% | 40 |
| `cFEStateAuthDNAS::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 90.00% | 40 |
| `cFEStateAuthDNASError::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 90.00% | 40 |
| `cUnknownFEStateNet4687D0::func_001B70A8` | Matching | 90.00% | 40 |
| `cFEStateChallengePopup::onUpdate` | Matching | 87.50% | 32 |
| `cFEStateChallengeReceivedPopup::onUpdate` | Matching | 87.50% | 32 |
| `cFEStateOnlineCharacterSelect::onUpdate` | Matching | 87.50% | 32 |
| `cUnknownFEStateNet4687D0::onCreateScreen` | Matching | 87.50% | 32 |
| `cUnknownFEStateNet4687D0::func_001B77A8` | Matching | 87.50% | 32 |
| `cFEStateNetConfig::func_001B4198` | Matching | 75.00% | 16 |

### `fe/festatenetcreate`

77 matching, 2 partial, 56 not started (135 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateCreateStep1::func_001BA178` | Matching | 100.00% | 160 |
| `cFEStateCreateStep1::func_001BA218` | Matching | 100.00% | 104 |
| `cFEStateCreateStep1::func_001BA358` | Matching | 100.00% | 136 |
| `cFEStateCreateStep2::func_001BB968(int)` | Matching | 100.00% | 72 |
| `cFEStateCreateStep2::func_001BBAA8` | Matching | 100.00% | 32 |
| `cFEStateCreateDuplicate::onPopupEvent(cUIState *, unsigned int)` | Matching | 100.00% | 136 |
| `cFEStateLobbyMenu::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 100.00% | 136 |
| `cFEStateLobbyMenu::func_001BDF60(cUIThing *)` | Matching | 100.00% | 120 |
| `cFEStateLobbyMenu::func_001BE038` | Matching | 100.00% | 112 |
| `cFEStateNetCreateRoomPopup::onWidgetPair(cUIPair *, unsigned int)` | Matching | 100.00% | 8 |
| `cFEStateOnlineMainMenu::cFEStateOnlineMainMenu(cUIEngine *)` | Matching | 100.00% | 64 |
| `cFEStateLogin::func_001BF378(cUIState *, unsigned int)` | Matching | 99.83% | 192 |
| `cFEStateLobbyMenu::func_001BD540(char const *, char const *)` | Matching | 99.77% | 208 |
| `cFEStateCreateStep2::onCreateScreen` | Matching | 99.76% | 184 |
| `cFEStateLobbyMenu::func_001BD460(char const *, char const *)` | Matching | 99.75% | 224 |
| `cFEStateCreateStep2::func_001BA9F8(int)` | Matching | 99.69% | 144 |
| `cFEStateCreateStep1::onCreateScreen` | Matching | 99.68% | 136 |
| `cFEStateCreateDuplicate::func_001BC400` | Matching | 99.67% | 240 |
| `cFEStateCreateDuplicate::onCreateScreen` | Matching | 99.66% | 128 |
| `cFEStateCreateStep1::func_001B9740` | Matching | 99.64% | 112 |
| `cFEStateCreateStep1::func_001B97B0` | Matching | 99.64% | 112 |
| `cFEStateCreateStep2::func_001BB4B0` | Matching | 99.64% | 112 |
| `cFEStateCreateStep1::cFEStateCreateStep1(cUIEngine *, void *)` | Matching | 99.61% | 112 |
| `cFEStateCreateDuplicate::func_001BC290` | Matching | 99.61% | 112 |
| `cFEStateCreateStep2::func_001BBC40` | Matching | 99.60% | 200 |
| `cFEStateCreateStep1::func_001B96E0` | Matching | 99.58% | 96 |
| `cFEStateCreateStep2::func_001BB520(cUIListBox *, int)` | Matching | 99.55% | 176 |
| `cFEStateNetCreateRoomPopup::func_001BEC78` | Matching | 99.55% | 176 |
| `cFEStateLogin::~cFEStateLogin(void)` | Matching | 99.55% | 88 |
| `cFEStateCreateStep1::func_001B95C0` | Matching | 99.50% | 80 |
| `cFEStateLogin::cFEStateLogin(cUIEngine *)` | Matching | 99.44% | 72 |
| `cFEStateCreateStep1::func_001A8E40(int, void *)` | Matching | 99.42% | 208 |
| `cFEStateNetCreateRoomPopup::func_001DE868(cUIState *)` | Matching | 98.89% | 216 |
| `cFEStateLogin::func_001DE868(cUIState *)` | Matching | 98.89% | 216 |
| `cFEStateOnlineMainMenu::func_001DE868(cUIState *)` | Matching | 98.89% | 216 |
| `cFEStateLobbyMenu::onCreateScreen` | Partial | 98.67% | 120 |
| `cFEStateLobbyMenu::cFEStateLobbyMenu(cUIEngine *)` | Matching | 97.94% | 216 |
| `cFEStateLobbyMenu::func_001BE720` | Matching | 97.83% | 184 |
| `cFEStateCreateStep1::func_001BA280` | Matching | 97.76% | 216 |
| `cFEStateCreateStep2::func_001BB798(cUIListBox *, int)` | Matching | 97.38% | 168 |
| `cFEStateCreateStep1::onGainTransition(bool)` | Matching | 97.37% | 152 |
| `cFEStateLogin::onPopupEvent(cUIState *, unsigned int)` | Matching | 97.37% | 152 |
| `cFEStateOnlineMainMenu::onCreateScreen` | Matching | 97.31% | 168 |
| `cFEStateCreateStep2::onPopupEvent(cUIState *, unsigned int)` | Matching | 97.25% | 160 |
| `cFEStateCreateStep1::func_001B9CD8(char const *)` | Matching | 97.22% | 144 |
| `cFEStateCreateStep2::func_001BBA18(char const *)` | Matching | 97.22% | 144 |
| `cFEStateOnlineMainMenu::onWidgetCreate(cUIThing *)` | Matching | 97.04% | 216 |
| `cFEStateLobbyMenu::func_001BD848(int, void *)` | Matching | 96.88% | 128 |
| `cFEStateCreateStep2::func_001BB3B0` | Matching | 96.67% | 144 |
| `cFEStateLobbyMenu::func_001BDD60(cUIState *, unsigned int)` | Matching | 96.47% | 136 |
| `cFEStateCreateStep2::func_001BB0E8(cUIState *, unsigned int)` | Matching | 96.43% | 112 |
| `cFEStateLobbyMenu::func_001BDCF8(cUIState *, unsigned int)` | Matching | 96.15% | 104 |
| `cFEStateLobbyMenu::updateSkip` | Matching | 96.14% | 112 |
| `cFEStateCreateStep2::func_001BB2D0` | Matching | 96.07% | 112 |
| `cFEStateCreateStep2::func_001BB340` | Matching | 96.07% | 112 |
| `cFEStateCreateStep2::func_001BB440` | Matching | 96.07% | 112 |
| `cFEStateLogin::onCreateScreen` | Matching | 96.07% | 112 |
| `cFEStateCreateStep1::onPopupEvent(cUIState *, unsigned int)` | Matching | 95.83% | 96 |
| `cFEStateLobbyMenu::onPopupEvent(cUIState *, unsigned int)` | Matching | 95.83% | 96 |
| `cFEStateLobbyMenu::func_001BDFD8` | Matching | 95.83% | 96 |
| `cFEStateCreateStep1::func_001B9610` | Matching | 95.77% | 104 |
| `cFEStateCreateStep1::func_001B9678` | Matching | 95.77% | 104 |
| `cFEStateNetCreateRoomPopup::onCreateScreen` | Matching | 95.77% | 104 |
| `cFEStateCreateStep2::func_001BB9B0(int, int)` | Partial | 95.23% | 104 |
| `cFEStateCreateStep2::func_001BB098(cUIState *, unsigned int)` | Matching | 95.00% | 80 |
| `cFEStateCreateDuplicate::cFEStateCreateDuplicate(cUIEngine *, tUnknownNetAccount *)` | Matching | 95.00% | 88 |
| `cFEStateNetCreateRoomPopup::cFEStateNetCreateRoomPopup(cUIEngine *, cUIState *)` | Matching | 94.45% | 80 |
| `cFEStateCreateStep2::cFEStateCreateStep2(cUIEngine *)` | Matching | 93.89% | 72 |
| `cFEStateCreateStep1::func_001B9F68(signed char, signed char, signed char)` | Matching | 92.86% | 56 |
| `cFEStateLobbyMenu::func_001BD428` | Matching | 92.86% | 56 |
| `cFEStateLobbyMenu::func_001BE510(int)` | Matching | 91.67% | 48 |
| `cFEStateNetCreateRoomPopup::func_001A8E40(int, void *)` | Matching | 91.67% | 48 |
| `cFEStateCreateStep1::onUpdate` | Matching | 87.50% | 32 |
| `cFEStateCreateStep2::onUpdate` | Matching | 87.50% | 32 |
| `cFEStateCreateDuplicate::onUpdate` | Matching | 87.50% | 32 |
| `cFEStateLobbyMenu::onUpdate` | Matching | 87.50% | 32 |
| `cFEStateNetCreateRoomPopup::onUpdate` | Matching | 87.50% | 32 |
| `cFEStateLogin::onUpdate` | Matching | 87.50% | 32 |
| `cFEStateOnlineMainMenu::onUpdate` | Matching | 87.50% | 32 |

### `fe/festatenetmainmenu`

1 matching, 0 partial, 87 not started (88 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPopupInfo::~cPopupInfo(void)` | Matching | 100.00% | 48 |

### `fe/festateoptions`

27 matching, 0 partial, 33 not started (60 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateOptions::onCreateScreen` | Matching | 100.00% | 112 |
| `cFEStateOptionsController::onDestroyScreen` | Matching | 100.00% | 88 |
| `cFEStateOptionsSaveLoad::cFEStateOptionsSaveLoad(cUIEngine *)` | Matching | 100.00% | 64 |
| `cFEStateOptionsSound::cFEStateOptionsSound(cUIEngine *)` | Matching | 99.94% | 64 |
| `cFEStateOptionsHUD::cFEStateOptionsHUD(cUIEngine *)` | Matching | 99.94% | 64 |
| `cFEStateOptionsSaveLoad::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 99.80% | 424 |
| `cFEStateOptions::onInputBegin(cUIInput *)` | Matching | 99.75% | 16 |
| `cFEStateOptionsSound::onCreateScreen` | Matching | 99.49% | 320 |
| `cFEStateOptionsSaveLoad::onPreRender2D` | Matching | 99.13% | 120 |
| `cFEStateOptionsController::onCreateScreen` | Matching | 98.92% | 536 |
| `cFEStateOptionsSaveLoad::onWidgetCreate(cUIThing *)` | Matching | 97.04% | 216 |
| `cFEStateOptionsDeviceSelect::cFEStateOptionsDeviceSelect(cUIEngine *, int, bool, bool)` | Matching | 96.63% | 120 |
| `cFEStateOptionsHUD::onCreateScreen` | Matching | 96.07% | 112 |
| `cFEStateOptions::cFEStateOptions(cUIEngine *, bool)` | Matching | 95.79% | 96 |
| `cFEStateOptionsSaveLoad::onCreateScreen` | Matching | 95.77% | 104 |
| `cFEStateOptionsController::cFEStateOptionsController(cUIEngine *)` | Matching | 94.39% | 72 |
| `cFEStateOptionsGame::cFEStateOptionsGame(cUIEngine *)` | Matching | 93.75% | 64 |
| `cFEStateOptionsSound::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 91.67% | 48 |
| `cFEStateOptionsHUD::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 91.67% | 48 |
| `cFEStateOptionsSaveLoad::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 90.00% | 40 |
| `cFEStateOptionsGame::onGainFocus(cUIState *)` | Matching | 87.50% | 32 |
| `cFEStateOptionsSound::onGainFocus(cUIState *)` | Matching | 87.50% | 32 |
| `cFEStateOptionsHUD::onGainFocus(cUIState *)` | Matching | 87.50% | 32 |
| `cFEStateOptionsGame::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 83.33% | 24 |
| `cFEStateOptionsGame::onWidgetPair(cUIPair *, unsigned int)` | Matching | 75.00% | 16 |
| `cFEStateOptionsSound::onWidgetPair(cUIPair *, unsigned int)` | Matching | 75.00% | 16 |
| `cFEStateOptionsController::onWidgetPair(cUIPair *, unsigned int)` | Matching | 75.00% | 16 |

### `fe/festateprofile`

16 matching, 0 partial, 2 not started (18 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateProfileLoad::onDestroyScreen` | Matching | 100.00% | 40 |
| `cFEStateProfileLoad::displayOff` | Matching | 99.84% | 280 |
| `cFEStateProfileLoad::onCreateScreen` | Matching | 99.79% | 208 |
| `cFEStateProfileLoad::updateDone` | Matching | 99.76% | 384 |
| `cFEStateProfileLoad::hideMainButton(bool, bool)` | Matching | 99.54% | 272 |
| `cFEStateProfileLoad::hideActionButtons(bool)` | Matching | 99.38% | 328 |
| `cFEStateProfileLoad::initLoadScreen` | Matching | 99.34% | 248 |
| `cFEStateProfileLoad::initGeneral` | Matching | 98.69% | 640 |
| `cFEStateProfileLoad::cFEStateProfileLoad(cUIEngine *, int, unsigned char)` | Matching | 98.64% | 296 |
| `cFEStateProfileLoad::startSave` | Matching | 98.19% | 248 |
| `cFEStateProfileLoad::initCreateScreen` | Matching | 97.89% | 304 |
| `cFEStateProfileLoad::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 97.78% | 184 |
| `cFEStateProfileLoad::initSaveScreen` | Matching | 97.67% | 240 |
| `cFEStateProfileLoad::hideDeleteButton(bool)` | Matching | 97.25% | 176 |
| `cFEStateProfileLoad::displayStatus` | Matching | 93.75% | 64 |
| `cFEStateProfileLoad::onRender2D` | Matching | 87.50% | 32 |

### `fe/festaterewards`

98 matching, 0 partial, 22 not started (120 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateRewardGalleryCheatChars::onPopupEvent(cUIState *, unsigned int)` | Matching | 100.00% | 184 |
| `cFEStateRewardGalleryBase::updateList` | Matching | 100.00% | 200 |
| `cFEStateRewardGalleryBase::updateAvailableCash` | Matching | 100.00% | 64 |
| `cFEStateRewardGalleryPosters::cFEStateRewardGalleryPosters(cUIEngine *, char, bool)` | Matching | 100.00% | 112 |
| `cFEStateRewardGalleryTradingCards::cFEStateRewardGalleryTradingCards(cUIEngine *, char, bool)` | Matching | 100.00% | 104 |
| `cFEStateRewardGalleryConceptArts::cFEStateRewardGalleryConceptArts(cUIEngine *, char, bool)` | Matching | 100.00% | 104 |
| `cFEStateRewardGalleryVideos::cFEStateRewardGalleryVideos(cUIEngine *, char, bool)` | Matching | 100.00% | 104 |
| `cFEStateRewardGalleryToys::cFEStateRewardGalleryToys(cUIEngine *, char, bool)` | Matching | 100.00% | 104 |
| `cFEStateRewardGalleryCheatChars::cFEStateRewardGalleryCheatChars(cUIEngine *, char, bool)` | Matching | 100.00% | 104 |
| `cFEStateRewardGalleryCheatChars::getTextureElement(int)` | Matching | 100.00% | 64 |
| `cFEStateVideoPlayer::cFEStateVideoPlayer(cUIEngine *, cUIState *, char)` | Matching | 100.00% | 144 |
| `cFEStateVideoPlayer::onDestroyScreen` | Matching | 100.00% | 56 |
| `cFEStateVideoPlayer::onRender2D` | Matching | 100.00% | 64 |
| `cFEStateVideoPlayer::setVideoSourceFiles(char const *, char const *)` | Matching | 100.00% | 80 |
| `cFEStateVideoPlayer::func_001D25E8` | Matching | 100.00% | 80 |
| `cFEStateVideoPlayer::func_001D2638` | Matching | 100.00% | 64 |
| `cFEStateMountainRoom::onUpdate` | Matching | 100.00% | 64 |
| `cFEStateMountainRoom::showPassFront` | Matching | 100.00% | 96 |
| `cFEStateTrophyRoom::updateStats(int)` | Matching | 100.00% | 136 |
| `cFEStateRewardsRoom::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 100.00% | 192 |
| `cFEStateTrophyRoom::loadTextures` | Matching | 99.98% | 264 |
| `cFEStateRewardGalleryBase::updateIconsLoad` | Matching | 99.98% | 232 |
| `cFEStateRewardGalleryBase::allocIcons(tShapeFile *)` | Matching | 99.98% | 200 |
| `cFEStateMountainRoom::onInputBegin(cUIInput *)` | Matching | 99.97% | 160 |
| `cFEStateTrophyRoom::purgeTextures` | Matching | 99.95% | 168 |
| `cFEStatePreviewReward::loadTexture(char const *)` | Matching | 99.94% | 72 |
| `cFEStateMountainRoom::updateTextureLoad` | Matching | 99.83% | 288 |
| `cFEStatePreviewReward::onInputBegin(cUIInput *)` | Matching | 99.81% | 232 |
| `cFEStateRewardGalleryBase::onCreateScreen` | Matching | 99.78% | 184 |
| `cFEStateRewardsRoom::onCreateScreen` | Matching | 99.67% | 120 |
| `cFEStateRewardGalleryBase::showReward` | Matching | 99.64% | 280 |
| `cFEStateVideoPlayer::~cFEStateVideoPlayer(void)` | Matching | 99.58% | 96 |
| `cFEStatePeakRoom::func_001D3EC8(int)` | Matching | 99.57% | 184 |
| `cFEStateMountainRoom::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 99.45% | 440 |
| `cFEStatePreviewReward::onCreateScreen` | Matching | 99.44% | 144 |
| `cFEStateRewardGalleryBase::updateCounter` | Matching | 99.33% | 120 |
| `cFEStatePreviewReward::updateTextureLoad` | Matching | 98.81% | 344 |
| `cKeyboardPopup::handleQuickKeyPress(int)` | Matching | 98.51% | 272 |
| `cFEStateRewardGalleryBase::updatePageNumber` | Matching | 98.44% | 360 |
| `cFEStateTrophyRoom::updateBigArt(int)` | Matching | 98.33% | 240 |
| `cFEStateRewardGalleryBase::updateRewardsLoad` | Matching | 98.28% | 232 |
| `cFEStateTrophyRoom::updateTexturesLoad` | Matching | 98.25% | 256 |
| `cFEStateRewardGalleryBase::buyReward(int)` | Matching | 98.15% | 216 |
| `cFEStateRewardsRoom::onWidgetCreate(cUIThing *)` | Matching | 98.10% | 464 |
| `cFEStatePreviewReward::cFEStatePreviewReward(cUIEngine *, cUIState *, char)` | Matching | 98.00% | 200 |
| `cFEStateTrophyRoom::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 98.00% | 200 |
| `cFEStatePeakRoom::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 97.92% | 192 |
| `cFEStateRewardGalleryBase::purgeIcons` | Matching | 97.88% | 192 |
| `cFEStateRewardGalleryBase::loadRewards` | Matching | 97.83% | 184 |
| `cFEStateRewardGalleryBase::loadIcons` | Matching | 97.70% | 176 |
| `cFEStateRewardsRoom::func_001D4F90(int, cUIThing *)` | Matching | 97.38% | 168 |
| `cFEStateRewardGalleryPosters::allocRewards` | Matching | 97.37% | 152 |
| `cFEStateRewardGalleryTradingCards::allocRewards` | Matching | 97.37% | 152 |
| `cFEStateRewardGalleryConceptArts::allocRewards` | Matching | 97.37% | 152 |
| `cFEStateRewardGalleryVideos::allocRewards` | Matching | 97.37% | 152 |
| `cFEStateRewardGalleryToys::allocRewards` | Matching | 97.37% | 152 |
| `cFEStateRewardGalleryCheatChars::allocRewards` | Matching | 97.37% | 152 |
| `cFEStateMountainRoom::onCreateScreen` | Matching | 97.34% | 256 |
| `cFEStateRewardGalleryBase::getIconID(char const *)` | Matching | 97.22% | 144 |
| `cFEStatePreviewReward::~cFEStatePreviewReward(void)` | Matching | 97.20% | 160 |
| `cFEStateRewardsRoom::cFEStateRewardsRoom(cUIEngine *, char, int)` | Matching | 97.11% | 152 |
| `cFEStateRewardGalleryBase::updateArrows` | Matching | 96.88% | 128 |
| `cFEStateVideoPlayer::onInputBegin(cUIInput *)` | Matching | 96.88% | 128 |
| `cFEStateMountainRoom::~cFEStateMountainRoom(void)` | Matching | 96.79% | 152 |
| `cFEStatePreviewReward::setReward(int, void const *)` | Matching | 96.67% | 120 |
| `cFEStateVideoPlayer::onUpdate` | Matching | 96.43% | 112 |
| `func_001CE6F0(int, int)` | Matching | 96.15% | 104 |
| `cFEStateMountainRoom::loadPeakPass` | Matching | 95.79% | 96 |
| `cFEStatePeakRoom::onCreateScreen` | Matching | 95.77% | 104 |
| `cFEStateTrophyRoom::onCreateScreen` | Matching | 95.77% | 104 |
| `cFEStateRewardGalleryBase::isRewardOwned(int)` | Matching | 95.45% | 88 |
| `cFEStateRewardGalleryPosters::getIconID(int)` | Matching | 95.00% | 80 |
| `cFEStateRewardGalleryTradingCards::getIconID(int)` | Matching | 95.00% | 80 |
| `cFEStateRewardGalleryConceptArts::getIconID(int)` | Matching | 95.00% | 80 |
| `cFEStateRewardGalleryVideos::getIconID(int)` | Matching | 95.00% | 80 |
| `cFEStateRewardGalleryToys::getIconID(int)` | Matching | 95.00% | 80 |
| `cFEStateVideoPlayer::onCreateScreen` | Matching | 94.50% | 80 |
| `cFEStatePreviewReward::onUpdate` | Matching | 93.75% | 64 |
| `cFEStateMountainRoom::onGainFocus(cUIState *)` | Matching | 93.75% | 64 |
| `cFEStateTrophyRoom::onUpdate` | Matching | 93.75% | 64 |
| `cFEStateRewardGalleryBase::onUpdate` | Matching | 92.86% | 56 |
| `cFEStateRewardGalleryPosters::purgeRewards` | Matching | 92.86% | 56 |
| `cFEStateRewardGalleryTradingCards::purgeRewards` | Matching | 92.86% | 56 |
| `cFEStateRewardGalleryConceptArts::purgeRewards` | Matching | 92.86% | 56 |
| `cFEStateRewardGalleryVideos::purgeRewards` | Matching | 92.86% | 56 |
| `cFEStateRewardGalleryToys::purgeRewards` | Matching | 92.86% | 56 |
| `cFEStateRewardGalleryCheatChars::purgeRewards` | Matching | 92.86% | 56 |
| `cFEStatePreviewReward::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 92.86% | 56 |
| `cFEStateTrophyRoom::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 92.86% | 56 |
| `cFEStateMountainRoom::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 90.00% | 40 |
| `cFEStateRewardsRoom::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 90.00% | 40 |
| `cFEStatePeakRoom::onGainFocus(cUIState *)` | Matching | 87.50% | 32 |
| `cFEStateTrophyRoom::onGainFocus(cUIState *)` | Matching | 87.50% | 32 |
| `cFEStateRewardGalleryPosters::getIconsFileName` | Matching | 72.50% | 16 |
| `cFEStateRewardGalleryTradingCards::getIconsFileName` | Matching | 72.50% | 16 |
| `cFEStateRewardGalleryConceptArts::getIconsFileName` | Matching | 72.50% | 16 |
| `cFEStateRewardGalleryVideos::getIconsFileName` | Matching | 72.50% | 16 |
| `cFEStateRewardGalleryToys::getIconsFileName` | Matching | 72.50% | 16 |

### `fe/festateriderbio`

6 matching, 0 partial, 1 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateRiderBio::onCreateScreen` | Matching | 100.00% | 328 |
| `cFEStateRiderBio::fillDNAInfo` | Matching | 99.72% | 360 |
| `cFEStateRiderBio::fillQnAInfo` | Matching | 99.72% | 360 |
| `cFEStateRiderBio::func_00190CD8` | Matching | 99.70% | 264 |
| `cFEStateRiderBio::fillFavesInfo` | Matching | 98.67% | 376 |
| `cFEStateRiderBio::func_00191228` | Matching | 97.14% | 168 |

### `fe/festateruleselect`

17 matching, 2 partial, 15 not started (34 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBraggingRightsMenu::findListBoxP(cUIListBox *)` | Matching | 100.00% | 48 |
| `cBraggingRightsMenu::setEnableFlag(int)` | Matching | 100.00% | 8 |
| `cFEStateBraggingRights::onGainTransition(bool)` | Matching | 100.00% | 8 |
| `cFEStateBraggingRights::onPopupEvent(cUIState *, unsigned int)` | Matching | 99.94% | 72 |
| `cFEStateBraggingRights::handleEvent(int, void *)` | Matching | 99.92% | 48 |
| `cFEStateBraggingRights::func_00193DE0(int, int, int)` | Matching | 99.88% | 344 |
| `cFEStateBraggingRights::func_00193F38(int, int)` | Matching | 99.88% | 328 |
| `cFEStateBraggingRights::cFEStateBraggingRights(cUIEngine *)` | Matching | 99.69% | 128 |
| `cFEStateBraggingRights::onWidgetCreate(cUIThing *)` | Matching | 98.94% | 680 |
| `cBraggingRightsMenu::func_001927B0` | Matching | 98.83% | 360 |
| `cFEStateBraggingRights::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 98.05% | 232 |
| `cBraggingRightsMenu::setConfirmed(bool)` | Matching | 96.43% | 112 |
| `cBraggingRightsMenu::cBraggingRightsMenu(void)` | Matching | 95.00% | 80 |
| `cFEStateBraggingRights::onGainFocus(cUIState *)` | Partial | 93.78% | 232 |
| `cFEStateRuleSelect::onWidgetPair(cUIPair *, unsigned int)` | Matching | 93.12% | 64 |
| `cFEStateRuleSelect::onGainFocus(cUIState *)` | Matching | 87.50% | 32 |
| `cBraggingRightsMenu::isItemEnable(int)` | Matching | 87.50% | 32 |
| `cFEStateBraggingRights::onRender2D` | Matching | 87.50% | 32 |
| `cFEStateBraggingRights::func_00194080` | Partial | 84.24% | 184 |

### `fe/festatetitle`

8 matching, 0 partial, 0 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFEStateTitle::onPopupEvent(cUIState *, unsigned int)` | Matching | 100.00% | 8 |
| `cFEStateTitle::onUpdate` | Matching | 99.94% | 216 |
| `cFEStateTitle::onGainTransition(bool)` | Matching | 99.50% | 176 |
| `cFEStateTitle::onCreateScreen` | Matching | 96.56% | 128 |
| `cFEStateTitle::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 96.15% | 104 |
| `cFEStateTitle::onWidgetCreate(cUIThing *)` | Matching | 95.00% | 88 |
| `cFEStateTitle::cFEStateTitle(cUIEngine *)` | Matching | 93.75% | 64 |
| `cFEStateTitle::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 83.33% | 24 |

### `fe/messagecenter`

0 matching, 0 partial, 3 not started (3 total)

### `fe/ovstateautosave`

2 matching, 0 partial, 5 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState_AUTOSAVE::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 100.00% | 8 |
| `cOVState_AUTOSAVE::hideActionButtons(bool)` | Matching | 100.00% | 8 |

### `fe/ovstatehiscorelist`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVStateHiScoreList::onCreateScreen` | Matching | 99.88% | 320 |

### `fe/ovstatehud`

11 matching, 0 partial, 15 not started (26 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFont::textf(float, float, char const *, ...)` | Matching | 100.00% | 64 |
| `cOVStateHUD1P::calcElemPosX(float, float, float, int, int, bool)` | Matching | 100.00% | 88 |
| `cOVState_HEAT_STANDINGS::cOVState_HEAT_STANDINGS(cUIEngine *, tOVStateEnum)` | Matching | 99.23% | 104 |
| `cOVState_FINAL_STANDINGS::cOVState_FINAL_STANDINGS(cUIEngine *, tOVStateEnum)` | Matching | 99.23% | 104 |
| `cUnknownOVState473ED8::cUnknownOVState473ED8(cUIEngine *, tOVStateEnum)` | Matching | 99.23% | 104 |
| `cUnknownOVState473C50::cUnknownOVState473C50(cUIEngine *, tOVStateEnum)` | Matching | 99.23% | 104 |
| `cOVStateHiScoreList::cOVStateHiScoreList(cUIEngine *, tOVStateEnum)` | Matching | 99.23% | 104 |
| `cOVStateHiScoreList::cOVStateHiScoreList(void)` | Matching | 99.17% | 96 |
| `cUnknownOVState473E00::cUnknownOVState473E00(cUIEngine *, tOVStateEnum)` | Matching | 99.06% | 128 |
| `cUnknownOVState473D28::cUnknownOVState473D28(cUIEngine *, tOVStateEnum)` | Matching | 99.06% | 128 |
| `cOVStateHUD1P::calcElemPosY(float, float, float, int)` | Matching | 92.86% | 56 |

### `fe/ovstatelodge`

5 matching, 0 partial, 0 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState_ENTERLODGE::onDestroyScreen` | Matching | 100.00% | 32 |
| `cOVState_ENTERLODGE::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 97.94% | 200 |
| `cOVState_ENTERLODGE::onGainFocus(cUIState *)` | Matching | 96.47% | 136 |
| `cOVState_ENTERLODGE::onCreateScreen` | Matching | 96.33% | 120 |
| `cOVState_ENTERLODGE::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 90.00% | 40 |

### `fe/ovstatemap`

43 matching, 0 partial, 16 not started (59 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUITemplate_MAP::setupScreenExit` | Matching | 100.00% | 64 |
| `cUITemplate_MAP::onInputBegin(cUIInput *)` | Matching | 100.00% | 8 |
| `cUITemplate_MAP::setWidgetHiliteColor(cUIText *, bool)` | Matching | 100.00% | 96 |
| `cUITemplate_MAP::setWidgetUnHiliteColor(cUIText *, bool)` | Matching | 100.00% | 96 |
| `cOVState_TRANSPORT::onDestroyScreen` | Matching | 100.00% | 48 |
| `cOVState_TRANSPORT::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 100.00% | 88 |
| `cOVState_TRANSPORT::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 100.00% | 40 |
| `cOVState_MAP::onWidgetCreate(cUIThing *)` | Matching | 100.00% | 8 |
| `cOVState_MAP::onUpdate` | Matching | 99.97% | 632 |
| `cOVState_MAP::setupMapPic` | Matching | 99.97% | 120 |
| `cOVState_MAP::onDestroyScreen` | Matching | 99.94% | 64 |
| `cUITemplate_MAP::setupMapPic` | Matching | 99.90% | 200 |
| `cUITemplate_MAP::onUpdate` | Matching | 99.44% | 688 |
| `cUITemplate_MAP::setShowInfo(bool)` | Matching | 99.12% | 136 |
| `cUITemplate_MAP::isMapEventCompleted(tMapLocation, eBEPeakID)` | Matching | 99.07% | 432 |
| `cUITemplate_MAP::setupPopup` | Matching | 99.01% | 608 |
| `cOVState_MAP::showIndicators` | Matching | 98.72% | 344 |
| `cOVState_MAP::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 98.64% | 720 |
| `cOVState_MAP::cleanupIndicators` | Matching | 98.61% | 288 |
| `cUITemplate_MAP::setupPeakUnlock` | Matching | 98.57% | 280 |
| `cUITemplate_MAP::onCreateScreen(cUIScreen *, cUIState *)` | Matching | 98.48% | 720 |
| `cOVState_MAP::onCreateScreen` | Matching | 98.47% | 320 |
| `cOVState_MAP::hideIndicators` | Matching | 97.83% | 184 |
| `cUITemplate_MAP::onInputAlways(cUIInput *)` | Matching | 97.70% | 184 |
| `cUITemplate_MAP::onWidgetCreate(cUIThing *)` | Matching | 97.22% | 160 |
| `cOVState_TRANSPORT::onCreateScreen` | Matching | 96.88% | 128 |
| `cUITemplate_MAP::getMedalStr(int)` | Matching | 96.57% | 168 |
| `cOVState_MAP::setupScreenExit` | Matching | 96.43% | 112 |
| `cOVState_MAP::onInputAlways(cUIInput *)` | Matching | 96.43% | 112 |
| `cOVState_MAP::onGainFocus(cUIState *)` | Matching | 96.33% | 120 |
| `cOVState_MAP::setWidgetHiliteColor(cUIText *, bool)` | Matching | 95.83% | 96 |
| `cOVState_MAP::setWidgetUnHiliteColor(cUIText *, bool)` | Matching | 95.83% | 96 |
| `cUITemplate_MAP::onGainTransition(bool)` | Matching | 94.95% | 80 |
| `cUITemplate_MAP::func_002006B8` | Matching | 94.33% | 72 |
| `cUITemplate_MAP::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 91.67% | 48 |
| `cOVState_TRANSPORT::onGainFocus(cUIState *)` | Matching | 91.67% | 48 |
| `cOVState_TRANSPORT::onUpdate` | Matching | 91.67% | 48 |
| `cUITemplate_MAP::setupEventUnlock` | Matching | 91.58% | 48 |
| `cOVState_TRANSPORT::onWidgetCreate(cUIThing *)` | Matching | 87.50% | 32 |
| `cOVState_TRANSPORT::onGainTransition(bool)` | Matching | 87.50% | 32 |
| `cOVState_TRANSPORT::onInputBegin(cUIInput *)` | Matching | 87.50% | 32 |
| `cOVState_TRANSPORT::onInputAlways(cUIInput *)` | Matching | 87.50% | 32 |
| `cOVState_MAP::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 83.33% | 24 |

### `fe/ovstatemission`

5 matching, 0 partial, 1 not started (6 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState_BIGCHALLENGE_START::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 100.00% | 16 |
| `cOVState_BIGCHALLENGE_START::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 99.81% | 280 |
| `cOVState_BIGCHALLENGE_START::onGainTransition(bool)` | Matching | 99.50% | 200 |
| `cOVState_BIGCHALLENGE_START::onCreateScreen` | Matching | 96.07% | 112 |
| `cOVState_BIGCHALLENGE_START::onWidgetCreate(cUIThing *)` | Matching | 95.38% | 104 |

### `fe/ovstatenewrecord`

1 matching, 0 partial, 13 not started (14 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_001FD190(int)` | Matching | 98.59% | 216 |

### `fe/ovstatepause`

28 matching, 0 partial, 6 not started (34 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVTemplate_PauseMenu::onLoseFocus(cUIState *)` | Matching | 100.00% | 8 |
| `cOVTemplate_PauseMenu::onDestroyScreen` | Matching | 100.00% | 32 |
| `cOVTemplate_PauseMenu::onInputBegin(cUIInput *)` | Matching | 100.00% | 8 |
| `cOVState_PAUSE_OPTIONS::onWidgetPair(cUIPair *, unsigned int)` | Matching | 100.00% | 16 |
| `cOVState_PAUSE_ONLINE_ERROR::onGainTransition(bool)` | Matching | 100.00% | 8 |
| `cOVTemplate_PauseMenu::onGainFocus(cUIState *)` | Matching | 99.88% | 352 |
| `cOVTemplate_PauseMenu::onGainTransition(bool)` | Matching | 99.84% | 376 |
| `cOVState_PAUSE_OPTIONS::onUpdate` | Matching | 99.71% | 152 |
| `cOVState_PAUSE_OPTIONS::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 99.67% | 120 |
| `cOVTemplate_PauseMenu::setPDAIconColor(int, bool)` | Matching | 99.66% | 232 |
| `cOVState_PAUSE_ONLINE_ERROR::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 99.58% | 192 |
| `cOVTemplate_PauseMenu::onCreateScreen` | Matching | 99.21% | 736 |
| `cOVTemplate_PauseMenu::onUpdate` | Matching | 98.83% | 448 |
| `cOVState_PAUSE_ONLINE_ERROR::setContinueHighLight(bool)` | Matching | 98.29% | 304 |
| `cOVState_PAUSE_ONLINE_ERROR::setCancelHighLight(bool)` | Matching | 98.29% | 304 |
| `cOVState_PAUSE_OPTIONS::onPreRender2D` | Matching | 98.06% | 312 |
| `cOVState_PAUSE_ONLINE_ERROR::doContinueCancel(cUIThing *, unsigned int)` | Matching | 97.81% | 192 |
| `cOVState_PAUSE_ONLINE_ERROR::setContinueOptionVisible(bool)` | Matching | 97.59% | 224 |
| `cOVState_PAUSE_ONLINE::onCreateScreen` | Matching | 97.20% | 160 |
| `cOVState_PAUSE_ONLINE_ERROR::displayPingReceived` | Matching | 97.00% | 160 |
| `cOVState_PAUSE_ONLINE_ERROR::displayPingTimedOut` | Matching | 96.84% | 152 |
| `cOVState_PAUSE_COMPETE::onCreateScreen` | Matching | 95.77% | 104 |
| `cOVState_PAUSE_BIGCHAL::onCreateScreen` | Matching | 95.77% | 104 |
| `cOVState_PAUSE_FREERIDE::onCreateScreen` | Matching | 95.77% | 104 |
| `cOVState_PAUSE_SPOKE::onCreateScreen` | Matching | 95.77% | 104 |
| `cOVState_PAUSE_QUICKPLAY::onCreateScreen` | Matching | 95.77% | 104 |
| `cOVTemplate_PauseMenu::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 93.75% | 64 |
| `cOVState_PAUSE_OPTIONS::onWidgetListBox(cUIListBox *, unsigned int)` | Matching | 83.33% | 24 |

### `fe/ovstateprofile`

11 matching, 0 partial, 2 not started (13 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState_PROFILE::cOVState_PROFILE(cUIEngine *, unsigned char, tOVStateEnum)` | Matching | 100.00% | 280 |
| `cOVState_PROFILE::onDestroyScreen` | Matching | 100.00% | 40 |
| `cOVState_PROFILE::displayOff` | Matching | 99.84% | 272 |
| `cOVState_PROFILE::hideMainButton(bool, bool)` | Matching | 99.50% | 160 |
| `cOVState_PROFILE::hideActionButtons(bool)` | Matching | 99.38% | 288 |
| `cOVState_PROFILE::initGeneral` | Matching | 97.39% | 184 |
| `cOVState_PROFILE::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 97.19% | 144 |
| `cOVState_PROFILE::hideDeleteButton(bool)` | Matching | 96.84% | 152 |
| `cOVState_PROFILE::onCreateScreen` | Matching | 96.56% | 128 |
| `cOVState_PROFILE::updateDone` | Matching | 96.12% | 104 |
| `cOVState_PROFILE::displayStatus` | Matching | 95.00% | 80 |

### `fe/ovstaterewardslist`

6 matching, 0 partial, 2 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState_REWARDS::onGainFocus(cUIState *)` | Matching | 100.00% | 48 |
| `cOVState_REWARDS::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 99.64% | 112 |
| `cOVState_REWARDS::updateMenu(int)` | Matching | 99.24% | 624 |
| `cOVState_REWARDS::onCreateScreen` | Matching | 98.06% | 320 |
| `cOVStateRewardsList::onCreateScreen` | Matching | 96.07% | 112 |
| `cOVState_REWARDS::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 94.39% | 72 |

### `fe/ovstates`

15 matching, 1 partial, 21 not started (37 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVState::triggerTextFade(char *, char *)` | Matching | 100.00% | 136 |
| `cOVState::onUpdate` | Matching | 99.93% | 56 |
| `cOVStateManager::removePDATemplate` | Matching | 99.83% | 72 |
| `cOVState::onCreateScreen` | Matching | 99.75% | 176 |
| `cOVState_REPLAY::onWidgetCreate(cUIThing *)` | Matching | 99.45% | 224 |
| `cOVState_REPLAY::onCreateScreen` | Matching | 99.16% | 456 |
| `cOVState_REPLAY::onUpdate` | Matching | 99.00% | 384 |
| `cOVTemplate_Dialog::onCreateScreen` | Matching | 98.73% | 440 |
| `cPDATemplate::onCreateScreen` | Matching | 98.31% | 312 |
| `cOVState_REPLAY::setupTicker` | Matching | 97.76% | 200 |
| `cOVState::onDestroyScreen` | Matching | 97.48% | 176 |
| `cOVState_REPLAY::setupCameraName` | Matching | 97.21% | 360 |
| `cOVStateManager::addPDATemplate` | Matching | 96.47% | 128 |
| `cOVState::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 94.39% | 72 |
| `cOVState_REPLAY::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Partial | 88.50% | 40 |
| `cOVState::onRender2D` | Matching | 87.50% | 32 |

### `fe/ovstatetrophy`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOVStateTrophy::onCreateScreen` | Matching | 96.15% | 104 |

### `input/input`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInput::getValue(eInputStates)` | Matching | 90.00% | 40 |

### `input/inputmap`

6 matching, 0 partial, 1 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInputMap::init(int)` | Matching | 100.00% | 104 |
| `cInputMap::loadMapFile(char const *, int)` | Matching | 100.00% | 104 |
| `cInputMap::compileMap(int, char const *)` | Matching | 100.00% | 248 |
| `cInputMap::getValue(cInputPad *, int)` | Matching | 100.00% | 104 |
| `cInputMap::purgeMapFile` | Matching | 97.37% | 152 |
| `cInputMap::func_00320D50(char const *)` | Matching | 95.83% | 96 |

### `input/inputpad`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInputPad::update(int, float const *)` | Matching | 100.00% | 400 |

### `input/inputparse`

45 matching, 0 partial, 0 not started (45 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInputMapParser::error(char const *, ...)` | Matching | 100.00% | 144 |
| `cInputMapParser::skipPastSemicolon` | Matching | 100.00% | 104 |
| `cInputMapParser::newParseNode` | Matching | 100.00% | 64 |
| `cInputMapParser::freeParseNode(cInputMapParser::tParseNode *)` | Matching | 100.00% | 176 |
| `cInputMapParser::configToRegister(int)` | Matching | 100.00% | 8 |
| `cInputMapParser::parseStatement` | Matching | 100.00% | 392 |
| `cInputMapParser::parseAnd` | Matching | 100.00% | 408 |
| `cInputMapParser::parseCompare` | Matching | 100.00% | 552 |
| `cInputMapParser::parseSum` | Matching | 100.00% | 360 |
| `cInputMapParser::parseProduct` | Matching | 100.00% | 368 |
| `cInputMapParser::parseTerm` | Matching | 100.00% | 1376 |
| `cInputMapParser::compileBinaryNode(cInputMapParser::tParseNode *, int &, tInputOpCode *, int, eInputOpCodes, eButtonModifiers)` | Matching | 100.00% | 528 |
| `cInputExec::getTempReg(int)` | Matching | 100.00% | 16 |
| `cInputExec::getButton(int, eButtonModifiers)` | Matching | 100.00% | 312 |
| `cInputExec::getConfig(int)` | Matching | 100.00% | 32 |
| `cInputPreProcessor::loadFileSize(char const *, int *)` | Matching | 100.00% | 304 |
| `cInputPreProcessor::copyLine(cInputPreProcessor::tInputSource &, char const *, char const *)` | Matching | 100.00% | 440 |
| `cInputPreProcessor::skipCComment(cInputPreProcessor::tInputSource &, char const *, char const *)` | Matching | 100.00% | 272 |
| `cInputPreProcessor::skipCppComment(cInputPreProcessor::tInputSource &, char const *, char const *)` | Matching | 100.00% | 184 |
| `cInputPreProcessor::skipToEOL(cInputPreProcessor::tInputSource &)` | Matching | 100.00% | 112 |
| `cInputPreProcessor::error(cInputPreProcessor::tInputSource &, char const *, char const *, char const *)` | Matching | 100.00% | 8 |
| `cInputMapParser::compileParseNode(cInputMapParser::tParseNode *, int &, tInputOpCode *, int, eButtonModifiers)` | Matching | 99.99% | 2128 |
| `cInputMapParser::parseUnaryFunc(cInputMapParser::eNodeType)` | Matching | 99.98% | 528 |
| `cInputMapParser::readToken` | Matching | 99.90% | 5544 |
| `cInputPreProcessor::readCmdLine(cInputPreProcessor::tInputSource &, char const *, char const *)` | Matching | 99.88% | 824 |
| `cInputExec::execute(cInputPad *, tInputOpCode *)` | Matching | 99.85% | 2808 |
| `cInputMapParser::lookupButtonName(char const *)` | Matching | 99.83% | 232 |
| `cInputMapParser::lookupConfigName(char const *)` | Matching | 99.64% | 448 |
| `cInputMapParser::parseBinaryFunc(cInputMapParser::eNodeType)` | Matching | 99.32% | 608 |
| `cInputMapParser::lookupModifierName(char const *)` | Matching | 99.09% | 176 |
| `cInputMapParser::parseOr` | Matching | 98.98% | 392 |
| `cInputMapParser::compileUnaryNode(cInputMapParser::tParseNode *, int &, tInputOpCode *, int, eInputOpCodes, eButtonModifiers)` | Matching | 98.94% | 376 |
| `cInputMapParser::parseExpression` | Matching | 98.81% | 336 |
| `cInputMapParser::compileStatement(char const *, tInputOpCode *, int, eButtonModifiers)` | Matching | 98.08% | 208 |
| `cInputPreProcessor::writeChar(char)` | Matching | 98.08% | 208 |
| `cInputMapParser::cInputMapParser(char const *, int)` | Matching | 98.06% | 216 |
| `cInputPreProcessor::readFile(char const *, char const *)` | Matching | 97.96% | 216 |
| `cInputMapParser::lookupIdentifierName(char const *)` | Matching | 97.22% | 144 |
| `cInputExec::getRegister(int)` | Matching | 97.06% | 136 |
| `cInputPreProcessor::writeString(char const *)` | Matching | 95.45% | 88 |
| `cInputMapParser::parseFile` | Matching | 94.44% | 72 |
| `cInputPreProcessor::writeTagLine(int, char const *)` | Matching | 94.44% | 72 |
| `cInputPreProcessor::readChar(cInputPreProcessor::tInputSource &)` | Matching | 92.86% | 56 |
| `cInputMapParser::buttonToRegister(int, int)` | Matching | 83.33% | 24 |
| `cInputExec::cInputExec(void)` | Matching | 75.00% | 16 |

### `input/padcache`

8 matching, 0 partial, 0 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPadCache::nextInput` | Matching | 100.00% | 64 |
| `cPadCache::flush(void) const` | Matching | 100.00% | 64 |
| `cPadCache::cacheInput` | Matching | 98.15% | 216 |
| `cPadCache::purge` | Matching | 96.67% | 120 |
| `cPadCache::clearAllVibrations` | Matching | 96.15% | 104 |
| `cPadCache::init` | Matching | 93.75% | 64 |
| `cPadCache::numButtons(int) const` | Matching | 90.00% | 40 |
| `cPadCache::buttonValues(int) const` | Matching | 90.00% | 40 |

### `input/ps2pad`

2 matching, 0 partial, 5 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2PadDevice::cPS2PadDevice(int, int)` | Matching | 100.00% | 96 |
| `cPS2PadDevice::numActuators` | Matching | 100.00% | 8 |

### `inseq/inseq`

124 matching, 1 partial, 7 not started (132 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cScriptHeap::FreeMem(char *)` | Matching | 100.00% | 224 |
| `cScriptPlayerChannelSpline::Update(float, float, int &)` | Matching | 100.00% | 224 |
| `cInSeq::ReadyPlayer(char const *)` | Matching | 100.00% | 112 |
| `cInSeq::RecyclePlayer(int)` | Matching | 100.00% | 168 |
| `cInSeq::RecycleAll` | Matching | 100.00% | 80 |
| `cInSeq::Preview(int, cInSeqComm *)` | Matching | 100.00% | 48 |
| `cInSeq::Play(int, bool)` | Matching | 100.00% | 48 |
| `cInSeq::PlayAll(bool)` | Matching | 100.00% | 88 |
| `cInSeq::StopAll` | Matching | 100.00% | 80 |
| `cInSeq::PauseAll` | Matching | 100.00% | 80 |
| `cInSeq::ResumeAll` | Matching | 100.00% | 80 |
| `cInSeq::GetPlayer(int)` | Matching | 100.00% | 32 |
| `cScriptPlayerChannelBlock::Stop` | Matching | 100.00% | 104 |
| `cScriptPlayerChannelBlock::Update(float, float, int &)` | Matching | 100.00% | 280 |
| `cScriptPlayerChannelBlock::AddActiveKey(tInSeqBlockChannelKey *)` | Matching | 100.00% | 128 |
| `cScriptPlayerChannelEvent::Play(char const *, cScriptPlayerEntity *, int &)` | Matching | 100.00% | 192 |
| `cScriptPlayerChannelEvent::Stop` | Matching | 100.00% | 104 |
| `cScriptPlayerChannelEvent::GetNextKeyFrame` | Matching | 100.00% | 56 |
| `cScriptPlayerChannelObject::Stop` | Matching | 100.00% | 104 |
| `cScriptPlayerChannelObject::Update(float, float, int &)` | Matching | 100.00% | 328 |
| `cScriptPlayerEntity::Init(char const *, cScriptPlayerMain *)` | Matching | 100.00% | 72 |
| `cScriptPlayerEntity::DeInit` | Matching | 100.00% | 96 |
| `cScriptPlayerEntity::ExecutePlay` | Matching | 100.00% | 160 |
| `cScriptPlayerEntity::Update(float, float, float, bool)` | Matching | 100.00% | 304 |
| `cScriptPlayerEntity::SetEntityComm(cInSeqCommEntity *)` | Matching | 100.00% | 136 |
| `cScriptPlayerEntity::GetHeader(int)` | Matching | 100.00% | 56 |
| `func_00274318(const char*, int)` | Matching | 100.00% | 48 |
| `cScriptPlayerEntity::GetCurrVariation` | Matching | 100.00% | 8 |
| `cScriptPlayerEntity::GetNumVariations(char const *)` | Matching | 100.00% | 8 |
| `cScriptPlayerEntity::GetProjectID` | Matching | 100.00% | 16 |
| `func_002743C0(const char*)` | Matching | 100.00% | 8 |
| `cScriptPlayerEntity::GetType(char const *)` | Matching | 100.00% | 16 |
| `cScriptPlayerEntity::DoFrameUpdate(float, float)` | Matching | 100.00% | 304 |
| `cScriptPlayerMain::Init(char const *, cInSeq *, int)` | Matching | 100.00% | 312 |
| `cScriptPlayerMain::SetPlaySpeed(float)` | Matching | 100.00% | 8 |
| `cScriptPlayerMain::Play(bool)` | Matching | 100.00% | 48 |
| `cScriptPlayerMain::SetLoop(bool)` | Matching | 100.00% | 8 |
| `cScriptPlayerMain::StepNextFrame` | Matching | 100.00% | 16 |
| `cScriptPlayerMain::Stop` | Matching | 100.00% | 208 |
| `cScriptPlayerMain::Pause` | Matching | 100.00% | 32 |
| `cScriptPlayerMain::Resume` | Matching | 100.00% | 40 |
| `cScriptPlayerMain::UpdateFrame` | Matching | 100.00% | 480 |
| `cScriptPlayerMain::GetHeader(char const *)` | Matching | 100.00% | 32 |
| `cScriptPlayerMain::GetProjectID(char const *)` | Matching | 100.00% | 8 |
| `cScriptPlayerMain::GetDataSize(char const *)` | Matching | 100.00% | 8 |
| `cScriptPlayerMain::GetNumEntities(char const *)` | Matching | 100.00% | 8 |
| `cScriptPlayerMain::GetScriptLength` | Matching | 100.00% | 152 |
| `cScriptPlayerMain::GetInSeqCommInterface` | Matching | 100.00% | 32 |
| `cScriptPlayerMain::DoUpdate(float, float, float)` | Matching | 100.00% | 336 |
| `cScriptPlayerChannelSpline::GetValue` | Matching | 100.00% | 8 |
| `cScriptPlayerChannelSpline::GetCustom` | Matching | 100.00% | 8 |
| `cScriptPlayerChannelSpline::GetNextKeyFrame` | Matching | 100.00% | 8 |
| `cScriptPlayerChannelSpline::GetType` | Matching | 100.00% | 8 |
| `cScriptPlayerChannelSpline::GetOwner` | Matching | 100.00% | 8 |
| `cScriptPlayerChannelBlock::GetValue` | Matching | 100.00% | 8 |
| `cScriptPlayerChannelBlock::GetCustom` | Matching | 100.00% | 8 |
| `cScriptPlayerChannelBlock::GetType` | Matching | 100.00% | 8 |
| `cScriptPlayerChannelBlock::GetOwner` | Matching | 100.00% | 8 |
| `cScriptPlayerChannelEvent::GetValue` | Matching | 100.00% | 8 |
| `cScriptPlayerChannelEvent::GetCustom` | Matching | 100.00% | 8 |
| `cScriptPlayerChannelEvent::GetType` | Matching | 100.00% | 8 |
| `cScriptPlayerChannelEvent::GetOwner` | Matching | 100.00% | 8 |
| `cScriptPlayerChannelBlock::~cScriptPlayerChannelBlock(void)` | Matching | 99.50% | 80 |
| `cScriptPlayerChannelEvent::~cScriptPlayerChannelEvent(void)` | Matching | 99.50% | 80 |
| `cScriptPlayerChannelObject::~cScriptPlayerChannelObject(void)` | Matching | 99.50% | 80 |
| `cScriptPlayerEntity::Stop` | Matching | 99.06% | 424 |
| `cScriptPlayerEntity::Restart` | Matching | 99.02% | 408 |
| `cInSeq::cInSeq(char *, unsigned int, int, cInSeqComm *)` | Matching | 98.78% | 328 |
| `cScriptPlayerMain::DeInit` | Matching | 98.53% | 272 |
| `cScriptPlayerChannelObject::Play(char const *, cScriptPlayerEntity *, int &)` | Matching | 98.44% | 256 |
| `cScriptPlayerChannelBlock::Play(char const *, cScriptPlayerEntity *, int &)` | Matching | 98.08% | 208 |
| `cScriptPlayerChannelEvent::Update(float, float, int &)` | Matching | 97.73% | 176 |
| `cScriptHeap::AllocMem(unsigned int)` | Matching | 97.50% | 160 |
| `cScriptPlayerChannelObject::AddActiveKey(tInSeqObjectChannelKey *)` | Matching | 97.37% | 152 |
| `cScriptPlayerChannelSpline::Play(char const *, cScriptPlayerEntity *, int &)` | Matching | 97.22% | 144 |
| `cScriptPlayerMain::Preview(cInSeqComm *)` | Matching | 97.22% | 144 |
| `cScriptPlayerChannelBlock::GetNextKeyFrame` | Matching | 96.88% | 128 |
| `cScriptPlayerChannelObject::GetNextKeyFrame` | Matching | 96.88% | 128 |
| `cScriptPlayerMain::GetNumUpdatesToEndLeft` | Matching | 96.15% | 104 |
| `cScriptPlayerMain::cScriptPlayerMain(void)` | Matching | 95.83% | 96 |
| `cScriptPlayerChannelEvent::AddActiveKey(tInSeqEventChannelKey *)` | Matching | 95.00% | 80 |
| `func_00274D90(const char*, int)` | Matching | 95.00% | 80 |
| `cScriptPlayerEntity::~cScriptPlayerEntity(void)` | Matching | 94.44% | 72 |
| `cScriptPlayerEntity::SetEntityVariation(int)` | Matching | 94.44% | 72 |
| `cScriptPlayerMain::~cScriptPlayerMain(void)` | Matching | 94.44% | 72 |
| `cInSeq::UpdateFrame` | Matching | 93.75% | 64 |
| `cScriptPlayerChannelBlock::LoadNextScriptKey` | Matching | 93.75% | 64 |
| `cScriptPlayerChannelEvent::LoadNextScriptKey` | Matching | 93.75% | 64 |
| `cScriptPlayerChannelObject::LoadNextScriptKey` | Matching | 93.75% | 64 |
| `func_00272488(unsigned int, cScriptHeap&)` | Matching | 93.62% | 64 |
| `cScriptPlayerEntity::cScriptPlayerEntity(void)` | Matching | 92.86% | 56 |
| `cScriptPlayerChannelSpline::cScriptPlayerChannelSpline(void)` | Matching | 92.14% | 56 |
| `cScriptPlayerChannelBlock::cScriptPlayerChannelBlock(void)` | Matching | 92.14% | 56 |
| `cScriptPlayerChannelEvent::cScriptPlayerChannelEvent(void)` | Matching | 92.14% | 56 |
| `cScriptPlayerChannelObject::cScriptPlayerChannelObject(void)` | Matching | 92.14% | 56 |
| `GetCubicSplineValue(float, float*)` | Partial | 91.67% | 72 |
| `cScriptHeap::cScriptHeap(char *, int)` | Matching | 90.00% | 40 |
| `cScriptPlayerChannelSpline::Stop` | Matching | 90.00% | 40 |
| `cInSeq::~cInSeq(void)` | Matching | 90.00% | 40 |
| `cInSeq::Stop(int)` | Matching | 90.00% | 40 |
| `cInSeq::Pause(int)` | Matching | 90.00% | 40 |
| `cInSeq::Resume(int)` | Matching | 90.00% | 40 |
| `cInSeq::GetScriptDataNumEntityVariations(char const *, int)` | Matching | 90.00% | 40 |
| `cScriptPlayerEntity::func_00274358` | Matching | 90.00% | 40 |
| `cScriptMemOp::operator delete(void *)` | Matching | 89.90% | 40 |
| `__vn(unsigned int, cScriptHeap&)` | Matching | 87.50% | 32 |
| `cScriptMemOp::operator delete [](void *)` | Matching | 87.50% | 32 |
| `func_00272530(void*)` | Matching | 87.50% | 32 |
| `func_00272550(void*)` | Matching | 87.50% | 32 |
| `cInSeq::GetScriptDataProjectID(char const *)` | Matching | 87.50% | 32 |
| `cInSeq::GetScriptDataSize(char const *)` | Matching | 87.50% | 32 |
| `cInSeq::GetScriptDataNumEntities(char const *)` | Matching | 87.50% | 32 |
| `cScriptPlayerMain::Play` | Matching | 87.50% | 32 |
| `cScriptPlayerEntity::GetChannel(int)` | Matching | 83.33% | 24 |
| `cScriptPlayerMain::GetEntity(int)` | Matching | 83.33% | 24 |
| `cScriptPlayerEntity::SetUserData(void *)` | Matching | 75.00% | 16 |
| `cScriptPlayerEntity::GetScriptLength` | Matching | 75.00% | 16 |
| `cScriptPlayerEntity::GetNumVariations` | Matching | 75.00% | 16 |
| `cScriptPlayerEntity::GetDataSize` | Matching | 75.00% | 16 |
| `cScriptPlayerEntity::GetType` | Matching | 75.00% | 16 |
| `cScriptPlayerMain::GoToFrame(int)` | Matching | 75.00% | 16 |
| `cScriptPlayerMain::SetUserData(void *)` | Matching | 75.00% | 16 |
| `cScriptPlayerChannelSpline::IsPlaying` | Matching | 75.00% | 16 |
| `cScriptPlayerChannelBlock::IsPlaying` | Matching | 75.00% | 16 |
| `cScriptPlayerChannelEvent::IsPlaying` | Matching | 75.00% | 16 |

### `intersect/aifwddiff`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `tAIFwdDiff::tAIFwdDiff(void)` | Matching | 100.00% | 152 |

### `intersect/bxtree`

1 matching, 1 partial, 2 not started (4 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `bxSphereTree::operator=(bxSphereTree const &)` | Matching | 100.00% | 224 |
| `bxSphereTree::Load(unsigned char *, int)` | Partial | 98.04% | 368 |

### `intersect/intersect`

2 matching, 0 partial, 9 not started (11 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBXNash::purgeTheAIFwdDiffCache` | Matching | 100.00% | 56 |
| `cBXNash::initTheAIFwdDiffCache` | Matching | 99.50% | 80 |

### `intersect/nash`

0 matching, 0 partial, 7 not started (7 total)

### `intersect/overlaplist`

0 matching, 0 partial, 9 not started (9 total)

### `intersect/riderspheretree`

7 matching, 0 partial, 2 not started (9 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRiderSphereTree::Init(float)` | Matching | 100.00% | 48 |
| `cRiderSphereTree::operator=(cRiderSphereTree const &)` | Matching | 100.00% | 104 |
| `cRiderSphereTree::Init(tPose const *, int, int const *, float const *, int, float)` | Matching | 95.83% | 96 |
| `cRiderSphereTree::ApplyOffset(t4Vector const &)` | Matching | 95.00% | 80 |
| `cRiderSphereTree::cRiderSphereTree(cRiderSphereTree const &)` | Matching | 92.86% | 56 |
| `cRiderSphereTree::cRiderSphereTree(void)` | Matching | 90.00% | 40 |
| `cRiderSphereTree::~cRiderSphereTree(void)` | Matching | 90.00% | 40 |

### `intersect/tree`

5 matching, 1 partial, 17 not started (23 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `SphereTree::SphereTree(void)` | Matching | 100.00% | 56 |
| `SphereTree::GetRadius(void) const` | Matching | 100.00% | 24 |
| `SphereTree::purgeCache` | Matching | 99.68% | 264 |
| `SphereTree::TransformRel(t4Matrix const &, float)` | Partial | 99.32% | 296 |
| `SphereTree::initCache(int, int, int, int)` | Matching | 98.80% | 528 |
| `SphereTree::init` | Matching | 95.00% | 80 |

### `intersect/worldline`

0 matching, 0 partial, 2 not started (2 total)

### `intersect/worldrider`

0 matching, 0 partial, 1 not started (1 total)

### `intersect/worldsphere`

0 matching, 0 partial, 1 not started (1 total)

### `intersect/worldsphtree`

4 matching, 0 partial, 1 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cWorldSphTree::IsInBoxTransformed(t3Vector const &, t3Vector const &) const` | Matching | 100.00% | 408 |
| `cWorldSphTree::GetIdealParam(void) const` | Matching | 100.00% | 56 |
| `cWorldSphTree::cWorldSphTree(bxSphereTree *, bool)` | Matching | 99.84% | 248 |
| `cWorldSphTree::Transform(t4Matrix const &, float)` | Matching | 96.15% | 104 |

### `libc/ctime`

0 matching, 0 partial, 1 not started (1 total)

### `libc/memcmp`

0 matching, 0 partial, 1 not started (1 total)

### `luno/lunotable`

17 matching, 0 partial, 10 not started (27 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `luno::cLunoFunc::writeToReplayFrame(cBxReplayFrame *, char const *) const` | Matching | 100.00% | 120 |
| `luno::cLunoTable::destroyTable` | Matching | 100.00% | 56 |
| `luno::cLunoVar::castIndex(void) const` | Matching | 100.00% | 8 |
| `luno::cLunoTable::readFromReplayFrame(cBxReplayFrame *, char const *)` | Matching | 99.92% | 488 |
| `luno::cLunoTable::constructTable(int)` | Matching | 99.64% | 224 |
| `luno::cLunoTable::writeToReplayFrame(cBxReplayFrame *, char const *) const` | Matching | 99.12% | 456 |
| `luno::cLunoVar::readFromReplayFrame(cBxReplayFrame *, char const *)` | Matching | 98.78% | 328 |
| `luno::cLunoTable::get(luno::cLunoVar const &) const` | Matching | 98.33% | 240 |
| `luno::cLunoVar::writeToReplayFrame(cBxReplayFrame *, char const *) const` | Matching | 97.83% | 184 |
| `luno::cLunoTableData::~cLunoTableData(void)` | Matching | 97.50% | 160 |
| `luno::cLunoFunc::readFromReplayFrame(cBxReplayFrame *, char const *)` | Matching | 97.06% | 136 |
| `luno::cLunoTableEntry::~cLunoTableEntry(void)` | Matching | 97.06% | 136 |
| `luno::cLunoTable::operator=(luno::cLunoTable const &)` | Matching | 96.67% | 120 |
| `luno::cLunoTable::~cLunoTable(void)` | Matching | 95.83% | 96 |
| `luno::cLunoVar::~cLunoVar(void)` | Matching | 95.45% | 88 |
| `luno::cLunoTable::cLunoTable(int)` | Matching | 91.67% | 48 |
| `luno::cLunoFunc::init(char const *, int)` | Matching | 75.00% | 16 |

### `luno/lunovm`

2 matching, 0 partial, 4 not started (6 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `luno::cLunoVM::cLunoVM(void)` | Matching | 100.00% | 8 |
| `func_002224B0()` | Matching | 100.00% | 8 |

### `main/aivisualeffectsmenu`

5 matching, 0 partial, 7 not started (12 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAIVisualEffectsMainMenu::cAIVisualEffectsMainMenu(void)` | Matching | 96.47% | 136 |
| `cAIVisualEffectsMainMenu::onGainFocus(cMenuSys *)` | Matching | 87.50% | 32 |
| `cAIVisualEffectsMainMenu::onLoseFocus` | Matching | 87.50% | 32 |
| `cAvalancheMenu::onGainFocus(cMenuSys *)` | Matching | 87.50% | 32 |
| `cAvalancheMenu::onLoseFocus` | Matching | 87.50% | 32 |

### `main/crowdman2d`

0 matching, 0 partial, 14 not started (14 total)

### `main/game`

26 matching, 0 partial, 11 not started (37 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGameViewMan::snapAll` | Matching | 100.00% | 120 |
| `cGame::getTransitionMan(int)` | Matching | 100.00% | 16 |
| `cGame::getSplashManager(int)` | Matching | 100.00% | 16 |
| `func_00230E90()` | Matching | 100.00% | 8 |
| `cGame::setState(int, int, bool)` | Matching | 100.00% | 40 |
| `cGame::setPreloadState(int)` | Matching | 100.00% | 8 |
| `cGame::isPreloadedStateReady` | Matching | 100.00% | 72 |
| `cGame::doNextState` | Matching | 100.00% | 40 |
| `cGame::restart` | Matching | 99.97% | 144 |
| `cGame::renderBuckets` | Matching | 99.95% | 88 |
| `cGame::canUserActivatePauseMenu` | Matching | 99.95% | 152 |
| `cGameViewMan::updateViewState` | Matching | 99.94% | 480 |
| `cGame::loseFocus` | Matching | 99.86% | 168 |
| `cGame::partialRestart` | Matching | 99.82% | 296 |
| `cGame::gainFocus` | Matching | 99.72% | 160 |
| `cGame::exit(bool)` | Matching | 99.52% | 208 |
| `cGameViewMan::cGameViewMan(unsigned int)` | Matching | 98.87% | 408 |
| `cGame::sectionUnloading(unsigned int)` | Matching | 98.00% | 208 |
| `cGameViewMan::~cGameViewMan(void)` | Matching | 97.37% | 152 |
| `cGame::resetWorld` | Matching | 97.17% | 144 |
| `cGameViewMan::updateAll` | Matching | 96.67% | 120 |
| `cGame::stopReplay` | Matching | 96.57% | 120 |
| `cGameViewMan::updateStreamFocus` | Matching | 96.15% | 104 |
| `cGame::loadWScriptManSection(unsigned int)` | Matching | 95.36% | 88 |
| `cGameViewMan::isStreamReady` | Matching | 94.44% | 72 |
| `cGame::sectionLoaded(unsigned int)` | Matching | 90.00% | 40 |

### `main/gamemode`

13 matching, 0 partial, 3 not started (16 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `GMrand()` | Matching | 100.00% | 32 |
| `cGameModeMan::restartHeat` | Matching | 100.00% | 112 |
| `cGameModeMan::riderCheckpointHit(int, int)` | Matching | 100.00% | 64 |
| `cGameModeMan::riderGateHit(int, int)` | Matching | 100.00% | 64 |
| `cGameModeMan::getHeatScore(int, int)` | Matching | 100.00% | 64 |
| `cGameModeMan::writeToReplayFrame(cReplayFramePtr *)` | Matching | 100.00% | 720 |
| `cGameModeMan::readFromReplayFrame(cReplayFramePtr *)` | Matching | 100.00% | 720 |
| `cGameModeMan::sortScores(int)` | Matching | 100.00% | 136 |
| `cGameModeMan::sortTimes(int)` | Matching | 100.00% | 136 |
| `cGameModeMan::purgeGM` | Matching | 99.93% | 120 |
| `cGameModeMan::initGameMode(int)` | Matching | 99.77% | 344 |
| `GMsrand(unsigned int)` | Matching | 90.00% | 40 |
| `cGameModeMan::restorePreviousHeat` | Matching | 75.00% | 16 |

### `main/gamemodehandler`

6 matching, 0 partial, 12 not started (18 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGMRaceHandler::riderGateHit(int, int)` | Matching | 100.00% | 8 |
| `cGMFreerideHandler::init` | Matching | 99.95% | 248 |
| `cGMFreestyleHandler::writeToReplayFrame(cReplayFramePtr *)` | Matching | 92.86% | 56 |
| `cGMFreestyleHandler::readFromReplayFrame(cReplayFramePtr *)` | Matching | 92.86% | 56 |
| `cGMRaceHandler::writeToReplayFrame(cReplayFramePtr *)` | Matching | 92.86% | 56 |
| `cGMRaceHandler::readFromReplayFrame(cReplayFramePtr *)` | Matching | 92.86% | 56 |

### `main/gamerender`

92 matching, 0 partial, 4 not started (96 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGame::getMultiParticleMan(void) const` | Matching | 100.00% | 8 |
| `cGame::getCurrentRenderView` | Matching | 100.00% | 24 |
| `tUnknownVtable47D0E8::func_002443F0(int)` | Matching | 100.00% | 8 |
| `tUnknownVtable47D0E8::func_002443F8` | Matching | 100.00% | 8 |
| `cInput::func_00244400(cInputPad *)` | Matching | 100.00% | 8 |
| `cInput::func_00244408(cInputMap *)` | Matching | 100.00% | 8 |
| `cGameModeHandler::init` | Matching | 100.00% | 8 |
| `cGameModeHandler::riderCheckpointHit(int, int)` | Matching | 100.00% | 8 |
| `cGameModeHandler::riderGateHit(int, int)` | Matching | 100.00% | 8 |
| `cGameModeHandler::raceFinish(int)` | Matching | 100.00% | 8 |
| `cGameModeHandler::getHeatScore(int, int)` | Matching | 100.00% | 8 |
| `cGameModeHandler::writeToReplayFrame(cReplayFramePtr *)` | Matching | 100.00% | 8 |
| `cGameModeHandler::readFromReplayFrame(cReplayFramePtr *)` | Matching | 100.00% | 8 |
| `cGMMPSlopeHandler::writeToReplayFrame(cReplayFramePtr *)` | Matching | 100.00% | 8 |
| `cGMMPSlopeHandler::readFromReplayFrame(cReplayFramePtr *)` | Matching | 100.00% | 8 |
| `cMCOverlayManager::CallbackMemcard` | Matching | 100.00% | 8 |
| `cMCOverlayManager::CallbackFalse` | Matching | 100.00% | 8 |
| `cMCOverlayManager::CallbackTrue` | Matching | 100.00% | 8 |
| `cMCOverlayManager::Callbackpdate(int)` | Matching | 100.00% | 8 |
| `func_00244520(cGameModeMan*)` | Matching | 99.50% | 8 |
| `cGMFreestyleHandler::~cGMFreestyleHandler(void)` | Matching | 99.17% | 48 |
| `cGMRaceHandler::~cGMRaceHandler(void)` | Matching | 99.17% | 48 |
| `cGMMPRaceHandler::~cGMMPRaceHandler(void)` | Matching | 99.17% | 48 |
| `cGMMPSlopeHandler::~cGMMPSlopeHandler(void)` | Matching | 99.17% | 48 |
| `cGMFreerideHandler::~cGMFreerideHandler(void)` | Matching | 99.17% | 48 |
| `cGMTimeHandler::~cGMTimeHandler(void)` | Matching | 99.17% | 48 |
| `cGMRivalTimeHandler::~cGMRivalTimeHandler(void)` | Matching | 99.17% | 48 |
| `cGMRivalPointHandler::~cGMRivalPointHandler(void)` | Matching | 99.17% | 48 |
| `cGMPointHandler::~cGMPointHandler(void)` | Matching | 99.17% | 48 |
| `cGMDebugHandler::~cGMDebugHandler(void)` | Matching | 99.17% | 48 |
| `cVisualEffectsObjNode::~cVisualEffectsObjNode(void)` | Matching | 96.15% | 104 |
| `cAIVisualEffectsObjNode::~cAIVisualEffectsObjNode(void)` | Matching | 96.15% | 104 |
| `cGame::func_00244888` | Matching | 95.45% | 88 |
| `cSSXStatsObjNode::~cSSXStatsObjNode(void)` | Matching | 95.00% | 80 |
| `cPauseState::set(tPauseState)` | Matching | 92.71% | 56 |
| `cVisualEffectsObjNode::update` | Matching | 91.67% | 48 |
| `cVisualEffectsObjNode::render` | Matching | 91.67% | 48 |
| `cAIVisualEffectsObjNode::update` | Matching | 91.67% | 48 |
| `cAIVisualEffectsObjNode::render` | Matching | 91.67% | 48 |
| `cMCOverlayManager::setNewFileName(unsigned short const *)` | Matching | 87.50% | 32 |
| `cMCOverlayManager::setNewFileName(char const *)` | Matching | 87.50% | 32 |
| `cSSXStatsObjNode::update` | Matching | 87.50% | 32 |
| `cSSXStatsObjNode::render` | Matching | 87.50% | 32 |
| `cGame::getCurrentState` | Matching | 0.00% | 8 |
| `cGame::getPreviousState` | Matching | 0.00% | 8 |
| `cGame::getCurrentStateInstance` | Matching | 0.00% | 8 |
| `cGame::getNash` | Matching | 0.00% | 8 |
| `cGame::getWorld` | Matching | 0.00% | 8 |
| `cGame::getDebugFont` | Matching | 0.00% | 8 |
| `cGame::getMenuSys` | Matching | 0.00% | 8 |
| `cGame::getAI` | Matching | 0.00% | 8 |
| `cGame::getUI` | Matching | 0.00% | 8 |
| `cGame::getReplay` | Matching | 0.00% | 8 |
| `cGame::getFXLoader` | Matching | 0.00% | 8 |
| `cGame::getSurfPropCache` | Matching | 0.00% | 8 |
| `cGame::getWorldSound` | Matching | 0.00% | 8 |
| `cGame::getAIVisualEffectsObjNode` | Matching | 0.00% | 8 |
| `cGame::getVisualEffectsObjNode` | Matching | 0.00% | 8 |
| `cGame::getCutSceneTransitionman` | Matching | 0.00% | 8 |
| `cGame::getFlagManager` | Matching | 0.00% | 8 |
| `cGame::getSnowFall` | Matching | 0.00% | 8 |
| `cGame::getPlaybackMan` | Matching | 0.00% | 8 |
| `cGame::getSectionMan` | Matching | 0.00% | 8 |
| `cGame::getInputSync` | Matching | 0.00% | 8 |
| `cGame::getSkyBox` | Matching | 0.00% | 8 |
| `cGame::func_00244328` | Matching | 0.00% | 8 |
| `cGame::func_00244330` | Matching | 0.00% | 8 |
| `cGame::getInstanceMan(void) const` | Matching | 0.00% | 8 |
| `cGame::getOcclusionMan(void) const` | Matching | 0.00% | 8 |
| `cGame::getWorldLightMan(void) const` | Matching | 0.00% | 8 |
| `cGame::getLoadIndicator(void) const` | Matching | 0.00% | 8 |
| `cGame::getControllerUnplugged` | Matching | 0.00% | 8 |
| `cGame::getViewMan` | Matching | 0.00% | 8 |
| `cGame::getGameView(unsigned int)` | Matching | 0.00% | 24 |
| `cGame::getNumGameView` | Matching | 0.00% | 16 |
| `cGame::getCurrentRenderViewNum` | Matching | 0.00% | 16 |
| `cMCOverlayManager::getMemCard(void) const` | Matching | 0.00% | 8 |
| `cMCOverlayManager::GetState` | Matching | 0.00% | 8 |
| `cMCOverlayManager::isInSaveOperation` | Matching | 0.00% | 8 |
| `cMCOverlayManager::isInDeleteOperation` | Matching | 0.00% | 8 |
| `cMCOverlayManager::isInLoadOperation` | Matching | 0.00% | 32 |
| `cMCOverlayManager::func_00244790` | Matching | 0.00% | 32 |
| `cMCOverlayManager::func_002447B0` | Matching | 0.00% | 16 |
| `cMCOverlayManager::func_002447C0` | Matching | 0.00% | 8 |
| `cMCOverlayManager::forceCardStatusAck` | Matching | 0.00% | 16 |
| `cMCOverlayManager::func_002447D8` | Matching | 0.00% | 24 |
| `cMCOverlayManager::getNewFileName` | Matching | 0.00% | 8 |
| `cMCOverlayManager::PollForFullCard(bool)` | Matching | 0.00% | 8 |
| `cMCOverlayManager::func_00244840(bool)` | Matching | 0.00% | 8 |
| `cMCOverlayManager::func_00244848(bool)` | Matching | 0.00% | 8 |
| `cMCOverlayManager::func_00244850(bool)` | Matching | 0.00% | 8 |
| `cMCOverlayManager::func_00244858(bool)` | Matching | 0.00% | 8 |

### `main/gamestate`

11 matching, 0 partial, 10 not started (21 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGameState::preloadInit` | Matching | 100.00% | 8 |
| `cGameState::preloadUpdate` | Matching | 100.00% | 8 |
| `cGameState::preloadCancel` | Matching | 100.00% | 8 |
| `func_00243CC8()` | Matching | 100.00% | 8 |
| `func_00243CD0()` | Matching | 100.00% | 8 |
| `cGameState::loseFocus` | Matching | 100.00% | 8 |
| `cGameState::isPreloadComplete` | Matching | 100.00% | 8 |
| `cGameState::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 100.00% | 8 |
| `cGFGateState::~cGFGateState(void)` | Matching | 100.00% | 48 |
| `cGFTrackStartState::~cGFTrackStartState(void)` | Matching | 100.00% | 48 |
| `cGameState::~cGameState(void)` | Matching | 0.00% | 48 |

### `main/inputsync`

2 matching, 0 partial, 1 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInputSync::~cInputSync(void)` | Matching | 100.00% | 160 |
| `cInputSync::createlocalinput(cInput *)` | Matching | 100.00% | 320 |

### `main/loadscreens`

39 matching, 0 partial, 6 not started (45 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPreStartScreen::loseFocus` | Matching | 100.00% | 40 |
| `cInitLoadScreen::~cInitLoadScreen(void)` | Matching | 100.00% | 48 |
| `func_00232710()` | Matching | 100.00% | 8 |
| `func_00232718()` | Matching | 100.00% | 8 |
| `cPreGameLoadScreen::cPreGameLoadScreen(void)` | Matching | 100.00% | 24 |
| `cPreFELoadScreen::cPreFELoadScreen(void)` | Matching | 100.00% | 24 |
| `cPreGameLoadScreen::~cPreGameLoadScreen(void)` | Matching | 100.00% | 48 |
| `cPreFELoadScreen::~cPreFELoadScreen(void)` | Matching | 100.00% | 48 |
| `cStartScreen::cStartScreen(eStartScreenType)` | Matching | 100.00% | 72 |
| `cStartScreen::update` | Matching | 100.00% | 56 |
| `cGameLoadScreen::loseFocus` | Matching | 100.00% | 32 |
| `cGameLoadScreen::update` | Matching | 100.00% | 48 |
| `cGameLoadScreen::purge` | Matching | 99.93% | 168 |
| `cStartScreen::purge` | Matching | 99.91% | 88 |
| `cFadeScreen::loseFocus` | Matching | 99.90% | 40 |
| `cPreStartScreen::render` | Matching | 99.88% | 136 |
| `cInitLoadScreen::render` | Matching | 99.88% | 136 |
| `cPreGameLoadScreen::render` | Matching | 99.88% | 136 |
| `cPreFELoadScreen::render` | Matching | 99.88% | 136 |
| `cFadeScreen::cFadeScreen(void)` | Matching | 99.88% | 32 |
| `cInitLoadScreen::load` | Matching | 99.88% | 32 |
| `cStartScreen::gainFocus` | Matching | 99.79% | 96 |
| `cPreFELoadScreen::update` | Matching | 99.70% | 216 |
| `cInitLoadScreen::update` | Matching | 99.68% | 200 |
| `cPreStartScreen::update` | Matching | 99.62% | 320 |
| `cGameLoadScreen::loadTexture` | Matching | 99.53% | 536 |
| `cPreGameLoadScreen::update` | Matching | 99.52% | 216 |
| `cStartScreen::render` | Matching | 96.57% | 120 |
| `cGameLoadScreen::render` | Matching | 96.57% | 120 |
| `cGameLoadScreen::gainFocus` | Matching | 96.00% | 104 |
| `cFadeScreen::update` | Matching | 94.33% | 72 |
| `cUnknownFadeScreen47D818::loseFocus` | Matching | 93.69% | 64 |
| `cLoadIndicator::update` | Matching | 93.69% | 64 |
| `cInitLoadScreen::loseFocus` | Matching | 92.79% | 56 |
| `cPreGameLoadScreen::loseFocus` | Matching | 92.79% | 56 |
| `cPreFELoadScreen::loseFocus` | Matching | 92.79% | 56 |
| `cUnknownFadeScreen47D818::update` | Matching | 87.50% | 32 |
| `cStartScreen::loseFocus` | Matching | 87.50% | 32 |
| `cPreStartScreen::cPreStartScreen(void)` | Matching | 86.25% | 32 |

### `main/memcard`

112 matching, 2 partial, 6 not started (120 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMCOverlayManager::isManagerDone` | Matching | 100.00% | 16 |
| `cMCOverlayManager::isManagerLoaded` | Matching | 100.00% | 16 |
| `cMCOverlayManager::isManagerSaved` | Matching | 100.00% | 8 |
| `cMCOverlayManager::readFile(int, char *, int)` | Matching | 100.00% | 72 |
| `cMCOverlayManager::readSetSize(int)` | Matching | 100.00% | 72 |
| `cMCOverlayManager::writeClose` | Matching | 100.00% | 56 |
| `cMCOverlayManager::update` | Matching | 100.00% | 72 |
| `cMCOverlayManager::UpdateInitCardsCheck` | Matching | 100.00% | 88 |
| `cMCOverlayManager::UpdateInitCardsCheckDone` | Matching | 100.00% | 8 |
| `cMCOverlayManager::UpdateInitFileCheckWait` | Matching | 100.00% | 88 |
| `cMCOverlayManager::UpdateInitFileCheckDevice` | Matching | 100.00% | 160 |
| `cMCOverlayManager::UpdateFileExists` | Matching | 100.00% | 104 |
| `cMCOverlayManager::UpdateInitFileCheck` | Matching | 100.00% | 88 |
| `cMCOverlayManager::UpdateInitFileCheckDone` | Matching | 100.00% | 8 |
| `cMCOverlayManager::UpdateCheckCards` | Matching | 100.00% | 736 |
| `cMCOverlayManager::UpdateNoCardsError` | Matching | 100.00% | 128 |
| `cMCOverlayManager::UpdateCardInvalid` | Matching | 100.00% | 128 |
| `cMCOverlayManager::UpdateFormatProgress` | Matching | 100.00% | 168 |
| `cMCOverlayManager::UpdateSaveFailed` | Matching | 100.00% | 136 |
| `cMCOverlayManager::UpdateSaveTooBig` | Matching | 100.00% | 128 |
| `cMCOverlayManager::UpdatePreSaveFile` | Matching | 100.00% | 152 |
| `cMCOverlayManager::UpdateSaveFile` | Matching | 100.00% | 128 |
| `cMCOverlayManager::setSelectedDevice` | Matching | 100.00% | 56 |
| `cMCOverlayManager::selectDevice(int)` | Matching | 100.00% | 8 |
| `cMCOverlayManager::UpdateSaveClosing` | Matching | 100.00% | 184 |
| `cMCOverlayManager::UpdateLoadFailed` | Matching | 100.00% | 152 |
| `cMCOverlayManager::UpdateSaveCorrupt` | Matching | 100.00% | 304 |
| `cMCOverlayManager::UpdateLoadCorrupt` | Matching | 100.00% | 144 |
| `cMCOverlayManager::UpdateLoadDoneWait` | Matching | 100.00% | 192 |
| `cMCOverlayManager::UpdateLoadConfirm` | Matching | 100.00% | 192 |
| `cMCOverlayManager::UpdateLoadStart` | Matching | 100.00% | 128 |
| `cMCOverlayManager::UpdateLoad` | Matching | 100.00% | 768 |
| `cMCOverlayManager::UpdateLoadClosing` | Matching | 100.00% | 184 |
| `cMCOverlayManager::UpdateDeleteDoneWait` | Matching | 100.00% | 256 |
| `cMCOverlayManager::UpdateDeleteDone` | Matching | 100.00% | 104 |
| `cMCOverlayManager::UpdateOverwriteConfirm` | Matching | 100.00% | 232 |
| `cMCOverlayManager::UpdateInitFormatConfirm` | Matching | 100.00% | 216 |
| `cMCOverlayManager::UpdateInitFormatProgress` | Matching | 100.00% | 168 |
| `cMCOverlayManager::UpdateInitDeleteConfirm` | Matching | 100.00% | 208 |
| `cMCOverlayManager::GetMaxFiles` | Matching | 100.00% | 104 |
| `cMCOverlayManager::ManagerStart` | Matching | 100.00% | 128 |
| `cMCOverlayManager::OnHighlightNextDevice` | Matching | 100.00% | 320 |
| `cMCOverlayManager::OnHighlightPrevFile` | Matching | 100.00% | 72 |
| `func_00241AA0(unsigned short*, int)` | Matching | 100.00% | 32 |
| `cMCOverlayManager::RetryCardOp` | Matching | 99.98% | 192 |
| `cMCOverlayManager::WriteFile(char const *, char *, int)` | Matching | 99.95% | 80 |
| `cMCOverlayManager::WriteFile(unsigned short const *, char *, int)` | Matching | 99.95% | 80 |
| `cMCOverlayManager::WriteFile(int, char *, int)` | Matching | 99.95% | 80 |
| `cMCOverlayManager::ManagerGainState` | Matching | 99.94% | 64 |
| `cMCOverlayManager::readSetFileType(tMCFileType)` | Matching | 99.87% | 312 |
| `cMCOverlayManager::purge` | Matching | 99.86% | 56 |
| `cMCOverlayManager::SettingsWriteStart` | Matching | 99.80% | 224 |
| `cMCOverlayManager::setTitleString(int)` | Matching | 99.67% | 392 |
| `cMCOverlayManager::GetTitleString(int, unsigned short *)` | Matching | 99.60% | 312 |
| `cMCOverlayManager::UpdateReadingCard` | Matching | 99.54% | 872 |
| `cMCOverlayManager::GatherDeviceInfo(int)` | Matching | 99.11% | 448 |
| `cMCOverlayManager::getDeviceState` | Matching | 99.09% | 440 |
| `cMCOverlayManager::getFileName(tMCFileType, unsigned short *, int)` | Matching | 99.06% | 128 |
| `cMCOverlayManager::UpdateLoadProgress` | Matching | 99.04% | 416 |
| `cMCOverlayManager::GetDeviceDisplayString(int, unsigned short *, int)` | Matching | 98.93% | 536 |
| `cMCOverlayManager::OnHighlightPrevDevice` | Matching | 98.72% | 312 |
| `cMCOverlayManager::UpdateSaveProgress` | Matching | 98.61% | 288 |
| `cMCOverlayManager::UpdateInitDeleteProgress` | Matching | 98.61% | 288 |
| `cMCOverlayManager::writeSetFileType(tMCFileType, int)` | Matching | 98.59% | 312 |
| `cMCOverlayManager::UpdateFormatConfirm` | Matching | 98.28% | 232 |
| `cMCOverlayManager::UpdateDeleteConfirm` | Matching | 98.21% | 224 |
| `cMCOverlayManager::GetMessage(unsigned short *, int)` | Matching | 98.18% | 408 |
| `cMCOverlayManager::UpdateCreateFile` | Matching | 97.92% | 192 |
| `cMCOverlayManager::UpdatePreSaveFileDelete` | Matching | 97.37% | 152 |
| `cMCOverlayManager::UpdateDeleteProgress` | Matching | 97.37% | 152 |
| `cMCOverlayManager::GetDeviceFreeString(int, unsigned short *)` | Matching | 97.27% | 176 |
| `cMCOverlayManager::GetDeviceTotalString(int, unsigned short *)` | Matching | 97.27% | 176 |
| `cMCOverlayManager::UpdateNoFreeBlocks` | Matching | 96.88% | 128 |
| `cMCOverlayManager::UpdateCardDamaged` | Matching | 96.88% | 128 |
| `cMCOverlayManager::InitiateFileCheck` | Matching | 96.88% | 128 |
| `cMCOverlayManager::WriteFailed(bool)` | Matching | 96.84% | 128 |
| `cMCOverlayManager::RecheckCard` | Matching | 96.67% | 120 |
| `cMCOverlayManager::UpdateCardChanged` | Matching | 96.43% | 112 |
| `cMCOverlayManager::updateDeviceStateMonitor` | Matching | 96.15% | 104 |
| `cMCOverlayManager::ReturnToDevSelectScreen` | Matching | 95.83% | 96 |
| `cMCOverlayManager::UpdateDeleteFailed` | Matching | 95.83% | 96 |
| `cMCOverlayManager::UpdateInitFormatFailed` | Matching | 95.83% | 96 |
| `cMCOverlayManager::ReadFailed` | Matching | 95.83% | 96 |
| `cMCOverlayManager::getMaxDevicesSupported` | Matching | 95.83% | 96 |
| `cMCOverlayManager::CancelCardOp(bool)` | Matching | 95.79% | 96 |
| `cMCOverlayManager::UpdateFormatFailed` | Matching | 95.45% | 88 |
| `cMCOverlayManager::OnHighlightNextFile` | Matching | 95.00% | 80 |
| `cMCOverlayManager::getDeviceNumberString(unsigned short *, int)` | Matching | 94.50% | 80 |
| `cMCOverlayManager::UpdateCheckCardsWait` | Matching | 94.44% | 72 |
| `cMCOverlayManager::WriteData(char *, int)` | Matching | 94.39% | 72 |
| `cMCOverlayManager::ReadData(char *, int)` | Matching | 93.75% | 64 |
| `cMCOverlayManager::getManager` | Matching | 93.72% | 72 |
| `cMCOverlayManager::managerDeviceSelectUpdate` | Partial | 92.93% | 328 |
| `cMCOverlayManager::checkDevice(int)` | Matching | 92.86% | 56 |
| `cMCOverlayManager::UpdateLoadFileNotFound` | Matching | 92.86% | 56 |
| `cMCOverlayManager::SetAction(tMCOverlayManagerAction)` | Matching | 92.79% | 56 |
| `cMCOverlayManager::~cMCOverlayManager(void)` | Matching | 92.79% | 56 |
| `cMCOverlayManager::cMCOverlayManager(void)` | Partial | 92.60% | 576 |
| `cMCOverlayManager::readClose` | Matching | 91.67% | 48 |
| `cMCOverlayManager::ManagerLoseState` | Matching | 91.67% | 48 |
| `cMCOverlayManager::func_0023D7A8` | Matching | 91.67% | 48 |
| `cMCOverlayManager::TriggerPollNoCardError` | Matching | 91.67% | 48 |
| `cMCOverlayManager::UpdateSaveDone` | Matching | 91.67% | 48 |
| `cMCOverlayManager::UpdateLoadDone` | Matching | 91.67% | 48 |
| `cMCOverlayManager::UpdateInitFormatDone` | Matching | 91.67% | 48 |
| `cMCOverlayManager::UpdateInitDeleteFailed` | Matching | 91.67% | 48 |
| `cMCOverlayManager::UpdateInitDeleteDone` | Matching | 91.67% | 48 |
| `cMCOverlayManager::cleanUp` | Matching | 91.67% | 48 |
| `cMCOverlayManager::hasCardStatusCriticalError` | Matching | 87.50% | 32 |
| `cMCOverlayManager::writeSetSize(int)` | Matching | 87.50% | 32 |
| `cMCOverlayManager::UpdateCardUnusable` | Matching | 87.50% | 32 |
| `cMCOverlayManager::GatherDeviceInfo` | Matching | 87.50% | 32 |
| `cMCOverlayManager::hasManager` | Matching | 74.75% | 16 |
| `cMCOverlayManager::isSaveInProgress` | Matching | 74.75% | 16 |

### `main/occlude`

4 matching, 0 partial, 0 not started (4 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cOcclusionMan::cOcclusionMan(void)` | Matching | 100.00% | 24 |
| `cOcclusionMan::removeVisCurtain(tVisCurtainRecord *)` | Matching | 95.00% | 80 |
| `cOcclusionMan::addVisCurtain(tVisCurtainRecord *)` | Matching | 91.67% | 48 |
| `cOcclusionMan::~cOcclusionMan(void)` | Matching | 90.00% | 40 |

### `main/sectionman`

27 matching, 3 partial, 1 not started (31 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSectionMan::init` | Matching | 100.00% | 360 |
| `cSectionMan::isLoaded(eBELocationID)` | Matching | 100.00% | 280 |
| `cSectionMan::skyLoadComplete(eBESectionID)` | Matching | 100.00% | 64 |
| `cSectionMan::skySwap` | Matching | 100.00% | 184 |
| `cSectionMan::isSectionLoaded(eBESectionID)` | Matching | 100.00% | 32 |
| `cSectionMan::getWorldSectionIDFromBELocationID(eBELocationID)` | Matching | 100.00% | 48 |
| `cSectionMan::getWorldSectionIDFromBESectionID(eBESectionID)` | Matching | 100.00% | 24 |
| `cSectionMan::getBESectionIDFromWorldSectionID(int)` | Matching | 100.00% | 56 |
| `cSectionMan::allocEvent` | Matching | 100.00% | 16 |
| `cSectionMan::freeEvent(tSectionManEvent *)` | Matching | 100.00% | 16 |
| `cSectionMan::getNextActiveEvent(tSectionManEvent *)` | Matching | 100.00% | 24 |
| `cSectionMan::loadSection(eBESectionID)` | Matching | 99.97% | 160 |
| `cSectionMan::changeMode` | Matching | 99.97% | 136 |
| `cSectionMan::activateSection(eBESectionID)` | Matching | 98.56% | 288 |
| `cSectionMan::activate(eBELocationID, eSectionManMode)` | Partial | 98.23% | 496 |
| `cSectionMan::addActiveEvent(eBESectionID)` | Matching | 97.73% | 176 |
| `cSectionMan::unloadSection(eBESectionID)` | Matching | 97.60% | 168 |
| `cSectionMan::preLoadMode` | Matching | 96.84% | 128 |
| `cSectionMan::setSky(eBELocationID)` | Matching | 96.17% | 168 |
| `cSectionMan::func_0022E118(eBELocationID)` | Matching | 96.15% | 104 |
| `cSectionMan::eventbegin(eSectionManMode)` | Partial | 96.11% | 528 |
| `cSectionMan::activateMode(eSectionManMode)` | Matching | 95.83% | 96 |
| `cSectionMan::removeActiveEvent(tSectionManEvent *, tSectionManEvent *)` | Matching | 95.45% | 88 |
| `cSectionMan::initEventPool` | Matching | 95.00% | 80 |
| `cSectionMan::func_0022D390(eBELocationID)` | Matching | 94.44% | 72 |
| `cSectionMan::load(eBELocationID, eSectionManMode)` | Partial | 92.90% | 480 |
| `cSectionMan::cSectionMan(cGame *)` | Matching | 91.67% | 48 |
| `cSectionMan::~cSectionMan(void)` | Matching | 90.00% | 40 |
| `cSectionMan::loadMode(eSectionManMode)` | Matching | 90.00% | 40 |
| `cSectionMan::isPreLoadModeDone` | Matching | 87.50% | 32 |

### `main/ssxapp`

11 matching, 0 partial, 6 not started (17 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSSXApp::cSSXApp(void)` | Matching | 99.98% | 208 |
| `cSSXApp::purge` | Matching | 99.92% | 536 |
| `cSSXApp::initLocale` | Matching | 99.88% | 320 |
| `cSSXApp::preUpdate` | Matching | 99.85% | 192 |
| `cSSXApp::init(int, char **)` | Matching | 99.49% | 608 |
| `cSSXApp::parseCommandLine(int, char **)` | Matching | 98.98% | 632 |
| `cSSXApp::startFELoad` | Matching | 96.95% | 152 |
| `cSSXApp::startGameLoad` | Matching | 95.42% | 96 |
| `cSSXApp::flush(void) const` | Matching | 91.58% | 48 |
| `cSSXApp::timerCallback` | Matching | 89.90% | 40 |
| `cSSXApp::getMCManager` | Matching | 87.50% | 32 |

### `main/streampause`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cStreamPause::construct` | Matching | 92.50% | 64 |

### `main/visualeffectsmenu`

48 matching, 0 partial, 32 not started (80 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFlagsMenu::cFlagsMenu(void)` | Matching | 99.50% | 256 |
| `cDepthFogMenu::cDepthFogMenu(void)` | Matching | 99.40% | 648 |
| `cDetailSystemMenu::cDetailSystemMenu(void)` | Matching | 99.39% | 792 |
| `cShadowMenu::cShadowMenu(void)` | Matching | 99.39% | 728 |
| `cSnowfallTogglesMenu::cSnowfallTogglesMenu(void)` | Matching | 99.36% | 888 |
| `cPlantsMenu::cPlantsMenu(void)` | Matching | 98.92% | 896 |
| `cShellRendererMenu::cShellRendererMenu(void)` | Matching | 98.76% | 680 |
| `cSnowSurfaceMenu::cSnowSurfaceMenu(void)` | Matching | 98.75% | 600 |
| `cTubeMenu::cTubeMenu(void)` | Matching | 98.67% | 528 |
| `cHeightFogMenu::cHeightFogMenu(void)` | Matching | 98.16% | 320 |
| `cVisualEffectsMainMenu::onGainFocus(cMenuSys *)` | Matching | 87.50% | 32 |
| `cVisualEffectsMainMenu::onLoseFocus` | Matching | 87.50% | 32 |
| `cRenderTogglesMenu::onGainFocus(cMenuSys *)` | Matching | 87.50% | 32 |
| `cRenderTogglesMenu::onLoseFocus` | Matching | 87.50% | 32 |
| `cVisualEffectsTestMenu::onGainFocus(cMenuSys *)` | Matching | 87.50% | 32 |
| `cVisualEffectsTestMenu::onLoseFocus` | Matching | 87.50% | 32 |
| `cPlantsMenu::onGainFocus(cMenuSys *)` | Matching | 87.50% | 32 |
| `cPlantsMenu::onLoseFocus` | Matching | 87.50% | 32 |
| `cLightGlowMenu::onGainFocus(cMenuSys *)` | Matching | 87.50% | 32 |
| `cLightGlowMenu::onLoseFocus` | Matching | 87.50% | 32 |
| `cDepthFogMenu::onGainFocus(cMenuSys *)` | Matching | 87.50% | 32 |
| `cDepthFogMenu::onLoseFocus` | Matching | 87.50% | 32 |
| `cHeightFogMenu::onGainFocus(cMenuSys *)` | Matching | 87.50% | 32 |
| `cHeightFogMenu::onLoseFocus` | Matching | 87.50% | 32 |
| `cDetailSystemMenu::onGainFocus(cMenuSys *)` | Matching | 87.50% | 32 |
| `cDetailSystemMenu::onLoseFocus` | Matching | 87.50% | 32 |
| `cShellRendererMenu::onGainFocus(cMenuSys *)` | Matching | 87.50% | 32 |
| `cShellRendererMenu::onLoseFocus` | Matching | 87.50% | 32 |
| `cScreenTintMenu::onGainFocus(cMenuSys *)` | Matching | 87.50% | 32 |
| `cScreenTintMenu::onLoseFocus` | Matching | 87.50% | 32 |
| `cShadowMenu::onGainFocus(cMenuSys *)` | Matching | 87.50% | 32 |
| `cShadowMenu::onLoseFocus` | Matching | 87.50% | 32 |
| `cSnowSurfaceMenu::onGainFocus(cMenuSys *)` | Matching | 87.50% | 32 |
| `cSnowSurfaceMenu::onLoseFocus` | Matching | 87.50% | 32 |
| `cBoardTrailMenu::onGainFocus(cMenuSys *)` | Matching | 87.50% | 32 |
| `cBoardTrailMenu::onLoseFocus` | Matching | 87.50% | 32 |
| `cFlagsMenu::onGainFocus(cMenuSys *)` | Matching | 87.50% | 32 |
| `cFlagsMenu::onLoseFocus` | Matching | 87.50% | 32 |
| `cPowerUpFXTogglesMenu::onGainFocus(cMenuSys *)` | Matching | 87.50% | 32 |
| `cPowerUpFXTogglesMenu::onLoseFocus` | Matching | 87.50% | 32 |
| `cSnowfallTogglesMenu::onGainFocus(cMenuSys *)` | Matching | 87.50% | 32 |
| `cSnowfallTogglesMenu::onLoseFocus` | Matching | 87.50% | 32 |
| `cSplashTogglesMenu::onGainFocus(cMenuSys *)` | Matching | 87.50% | 32 |
| `cSplashTogglesMenu::onLoseFocus` | Matching | 87.50% | 32 |
| `cTubeMenu::onGainFocus(cMenuSys *)` | Matching | 87.50% | 32 |
| `cTubeMenu::onLoseFocus` | Matching | 87.50% | 32 |
| `cPathArrowMenu::onGainFocus(cMenuSys *)` | Matching | 87.50% | 32 |
| `cPathArrowMenu::onLoseFocus` | Matching | 87.50% | 32 |

### `mem/memblock`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MEM_initblock` | Matching | 100.00% | 32 |

### `mem/memclass`

0 matching, 0 partial, 1 not started (1 total)

### `mem/memfree`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MEM_free` | Matching | 90.00% | 40 |

### `mem/meminit`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `MEM_initadr` | Matching | 99.44% | 72 |

### `movie/movieplayer`

14 matching, 0 partial, 5 not started (19 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMoviePlayer::asyncUpdate` | Matching | 100.00% | 168 |
| `cMoviePlayer::asyncPause` | Matching | 100.00% | 96 |
| `cMoviePlayer::SSXAllocMemFunc(char const *, int, int, int, int)` | Matching | 100.00% | 40 |
| `cMoviePlayer::startPlay` | Matching | 99.91% | 128 |
| `cMoviePlayer::syncPlay` | Matching | 98.54% | 280 |
| `cMoviePlayer::purge` | Matching | 98.02% | 208 |
| `cMoviePlayer::asyncRender(bool)` | Matching | 97.62% | 168 |
| `cMoviePlayer::asyncResume` | Matching | 95.83% | 96 |
| `cMoviePlayer::cMoviePlayer(void)` | Matching | 95.00% | 80 |
| `cMoviePlayer::~cMoviePlayer(void)` | Matching | 94.44% | 72 |
| `tMoviePlayOptions::SetDefaults` | Matching | 92.86% | 56 |
| `cMoviePlayer::asyncPlay` | Matching | 91.67% | 48 |
| `cMoviePlayer::SetSSXREALDefaults` | Matching | 91.67% | 48 |
| `cMoviePlayer::SSXFreeMemFunc(void *)` | Matching | 87.50% | 32 |

### `movie/ps2/ps2videodriver`

18 matching, 0 partial, 7 not started (25 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00254350(int)` | Matching | 100.00% | 24 |
| `SSX_VD_PS2_SINGLE_BUFFERD::func_002543F0(float, float, float)` | Matching | 100.00% | 16 |
| `RCMP::VIDEO_DRIVER::CompleteDraw` | Matching | 100.00% | 8 |
| `SSX_VD_PS2_SINGLE_BUFFERD::operator new(unsigned int, void *)` | Matching | 100.00% | 8 |
| `SSX_VD_PS2_SINGLE_BUFFERD::operator delete(void *, void *)` | Matching | 100.00% | 8 |
| `SSX_VD_PS2_SINGLE_BUFFERD::operator new [](unsigned int, void *)` | Matching | 100.00% | 8 |
| `SSX_VD_PS2_SINGLE_BUFFERD::operator delete [](void *, void *)` | Matching | 100.00% | 8 |
| `RCMP::VIDEO_DRIVER::~VIDEO_DRIVER(void)` | Matching | 99.17% | 48 |
| `SSX_VD_PS2_SINGLE_BUFFERD::CompleteDraw` | Matching | 95.83% | 96 |
| `func_00254E20(const char*, ...)` | Matching | 93.75% | 64 |
| `SSX_VD_PS2_SINGLE_BUFFERD::operator new(unsigned int)` | Matching | 93.12% | 64 |
| `SSX_VD_PS2_SINGLE_BUFFERD::operator new [](unsigned int)` | Matching | 93.12% | 64 |
| `SSX_VD_PS2_SINGLE_BUFFERD::operator new(unsigned int, char const *, int, int, int)` | Matching | 91.67% | 48 |
| `SSX_VD_PS2_SINGLE_BUFFERD::operator new [](unsigned int, char const *, int, int, int)` | Matching | 91.67% | 48 |
| `SSX_VD_PS2_SINGLE_BUFFERD::operator delete(void *)` | Matching | 89.00% | 40 |
| `SSX_VD_PS2_SINGLE_BUFFERD::operator delete [](void *)` | Matching | 89.00% | 40 |
| `SSX_VD_PS2_SINGLE_BUFFERD::func_00254DA0` | Matching | 87.50% | 32 |
| `SSX_VD_PS2_SINGLE_BUFFERD::func_00254400(float, float)` | Matching | 75.00% | 16 |

### `network/commchannel`

4 matching, 0 partial, 0 not started (4 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCommChannel::~cCommChannel(void)` | Matching | 100.00% | 48 |
| `cCommChannel::channelOpen` | Matching | 100.00% | 16 |
| `cCommChannel::cCommChannel(void)` | Matching | 87.50% | 32 |
| `cCommChannel::channelClose` | Matching | 87.50% | 32 |

### `network/commsystem`

16 matching, 0 partial, 5 not started (21 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCommSystem::~cCommSystem(void)` | Matching | 100.00% | 96 |
| `cCommSystem::netConnConnect(int)` | Matching | 100.00% | 80 |
| `cCommSystem::netConnFailed(int)` | Matching | 100.00% | 80 |
| `cCommSystem::netConnLocalAddr(unsigned int *)` | Matching | 100.00% | 80 |
| `cCommSystem::destroy` | Matching | 99.80% | 40 |
| `cCommSystem::cCommSystem(void)` | Matching | 99.65% | 240 |
| `cCommSystem::construct` | Matching | 99.21% | 56 |
| `cCommSystem::update` | Matching | 99.07% | 472 |
| `cCommSystem::openDSockChannel(char const *, unsigned short, bool, int)` | Matching | 97.88% | 208 |
| `cCommSystem::closeChannel(int)` | Matching | 96.43% | 112 |
| `cCommSystem::netConnDisconnect` | Matching | 94.44% | 72 |
| `cCommSystem::readPacket(int, void *, int)` | Matching | 93.75% | 64 |
| `cCommSystem::writePacket(int, void const *, int)` | Matching | 93.75% | 64 |
| `cCommSystem::isChannelConnected(int) const` | Matching | 92.86% | 56 |
| `cCommSystem::getLatency(int) const` | Matching | 92.86% | 56 |
| `cCommSystem::getError(int) const` | Matching | 90.00% | 40 |

### `network/dsockchannel`

5 matching, 0 partial, 2 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cDSockChannel::~cDSockChannel(void)` | Matching | 100.00% | 72 |
| `cDSockChannel::disconnect` | Matching | 100.00% | 104 |
| `cDSockChannel::listen(char *, unsigned short)` | Matching | 99.74% | 152 |
| `cDSockChannel::connect(char *, unsigned short)` | Matching | 97.25% | 160 |
| `cDSockChannel::cDSockChannel(void)` | Matching | 94.95% | 80 |

### `network/gamecomm`

31 matching, 0 partial, 6 not started (37 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cGameComm::~cGameComm(void)` | Matching | 100.00% | 344 |
| `cGameComm::gameStartGate` | Matching | 100.00% | 32 |
| `cGameComm::checkErrors` | Matching | 99.99% | 304 |
| `cGameComm::syncWait` | Matching | 99.98% | 224 |
| `cGameComm::updateWriteQueue` | Matching | 99.98% | 216 |
| `cGameComm::localDisconnected(bool)` | Matching | 99.96% | 104 |
| `cGameComm::checkActive` | Matching | 99.95% | 344 |
| `cGameComm::calcLatency` | Matching | 99.92% | 48 |
| `cGameComm::destroy` | Matching | 99.80% | 40 |
| `cGameComm::updateDisplayError` | Matching | 99.70% | 184 |
| `cGameComm::construct(int, int)` | Matching | 99.50% | 88 |
| `cGameComm::updateCmdQueue` | Matching | 99.03% | 456 |
| `cGameComm::readPacket(int, void *, int)` | Matching | 98.44% | 256 |
| `cGameComm::writePacket(int, void const *, int)` | Matching | 98.42% | 256 |
| `cGameComm::sendPauseCmd(bool)` | Matching | 98.21% | 224 |
| `cGameComm::setCommError` | Matching | 98.15% | 216 |
| `cGameComm::displayError` | Matching | 97.96% | 208 |
| `cGameComm::setUnPauseTimer` | Matching | 97.60% | 168 |
| `cGameComm::setState(tGameComm)` | Matching | 97.25% | 160 |
| `cGameComm::asyncWriteUpdate` | Matching | 97.22% | 144 |
| `cGameComm::asyncReadUpdate` | Matching | 97.06% | 136 |
| `cGameComm::updateTimeout` | Matching | 96.67% | 120 |
| `cGameComm::getLatency` | Matching | 94.33% | 72 |
| `cGameComm::func_00258870(int, int)` | Matching | 92.86% | 56 |
| `cGameComm::allocPacket` | Matching | 90.83% | 48 |
| `cGameComm::freePacket(tGameCommPacket *)` | Matching | 87.50% | 32 |
| `cGameComm::setFinishRaceAlone` | Matching | 83.33% | 24 |
| `cGameComm::asyncReadComplete(void) const` | Matching | 75.00% | 16 |
| `cGameComm::asyncRead(void *, int)` | Matching | 75.00% | 16 |
| `cGameComm::asyncWriteComplete(void) const` | Matching | 75.00% | 16 |
| `cGameComm::asyncWrite(void *, int)` | Matching | 75.00% | 16 |

### `object/animcombo`

8 matching, 1 partial, 1 not started (10 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimComboNode::updateIntersectInfo(tIntersectInfo &)` | Matching | 100.00% | 64 |
| `cAnimComboNode::loseFocus` | Matching | 100.00% | 40 |
| `cAnimComboNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 80 |
| `cAnimComboNode::cAnimComboNode(int, cBxReplayFrame *)` | Matching | 99.75% | 160 |
| `cAnimComboNode::cacheFrame` | Matching | 98.28% | 232 |
| `cAnimComboNode::updateNode` | Matching | 98.13% | 216 |
| `cAnimComboNode::setComboXform` | Matching | 97.37% | 152 |
| `cAnimComboNode::signal(int, float)` | Matching | 95.83% | 96 |
| `cAnimComboNode::cAnimComboNode(int, tInstanceRecord *, tMakeAnimComboData const *)` | Partial | 90.11% | 304 |

### `object/animdelta`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimDeltaNode::~cAnimDeltaNode(void)` | Matching | 100.00% | 40 |
| `cAnimDeltaNode::getNodeState` | Matching | 100.00% | 8 |

### `object/animnode`

10 matching, 1 partial, 3 not started (14 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimNode::setAnimMeshCache` | Matching | 99.82% | 440 |
| `cAnimNode::cAnimNode(int, tObjNodeType, tInstanceRecord *, bool)` | Matching | 98.41% | 280 |
| `cAnimNode::~cAnimNode(void)` | Matching | 98.28% | 232 |
| `cAnimNode::cAnimNode(int, cBxReplayFrame *)` | Matching | 98.04% | 224 |
| `cAnimNode::calcPosition(tInstanceRecord *, int, t4Vector &)` | Matching | 97.37% | 152 |
| `cAnimNode::cacheFrame` | Matching | 97.22% | 144 |
| `cAnimNode::updateRootTransform` | Matching | 97.06% | 136 |
| `cAnimNode::frameUpdateEvent(float)` | Matching | 96.63% | 120 |
| `cAnimNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 96.43% | 112 |
| `cAnimNode::updateIntersectInfo(tIntersectInfo &)` | Partial | 94.27% | 256 |
| `cAnimNode::frameUpdate` | Matching | 93.75% | 64 |

### `object/animobject`

10 matching, 0 partial, 0 not started (10 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimObjectNode::~cAnimObjectNode(void)` | Matching | 100.00% | 88 |
| `cAnimObjectNode::updateOnce` | Matching | 100.00% | 144 |
| `cAnimObjectNode::expire(bool)` | Matching | 100.00% | 32 |
| `cAnimObjectNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 80 |
| `cAnimObjectNode::updateNode` | Matching | 99.98% | 256 |
| `cAnimObjectNode::cAnimObjectNode(int, tObjNodeType, tInstanceRecord *, tMakeAnimObjectData const *)` | Matching | 99.11% | 480 |
| `cAnimObjectNode::signal(int, float)` | Matching | 98.82% | 360 |
| `cAnimObjectNode::updateCycle` | Matching | 96.67% | 120 |
| `cAnimObjectNode::updateOscillate` | Matching | 96.67% | 120 |
| `cAnimObjectNode::cAnimObjectNode(int, cBxReplayFrame *)` | Matching | 96.43% | 112 |

### `object/animteeter`

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAnimTeeterNode::~cAnimTeeterNode(void)` | Matching | 100.00% | 88 |
| `cAnimTeeterNode::getNodeState` | Matching | 100.00% | 8 |
| `cAnimTeeterNode::getAnimDir(void) const` | Matching | 90.00% | 40 |

### `object/boostmodifier`

1 matching, 0 partial, 6 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBoostModifier::cBoostModifier(tAddBoostData const &, tInstanceRecord *)` | Matching | 97.22% | 160 |

### `object/crowdman3d`

16 matching, 3 partial, 2 not started (21 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCrowdMan3d::func_00343BC0` | Matching | 100.00% | 72 |
| `cCrowdMan3d::func_00343C08(unsigned int)` | Matching | 100.00% | 88 |
| `cCrowdMan3d::func_003440C8` | Matching | 100.00% | 112 |
| `cCrowdMan3d::func_00344138` | Matching | 100.00% | 112 |
| `cCrowdMan3d::func_003441A8(cReplayFramePtr *)` | Matching | 100.00% | 152 |
| `cCrowdMan3d::func_00344240(cReplayFramePtr *)` | Matching | 100.00% | 160 |
| `tUnknownCrowd3DSection::func_00344800` | Matching | 100.00% | 152 |
| `tUnknownCrowd3DSection::func_00344FF8(cReplayFramePtr *)` | Matching | 100.00% | 80 |
| `tUnknownCrowd3DSection::func_00344368(tResourceID)` | Matching | 99.94% | 64 |
| `tUnknownCrowd3DSection::func_003443A8` | Partial | 99.37% | 904 |
| `cCrowdMan3d::func_00343F38(tResourceID)` | Matching | 99.00% | 400 |
| `tUnknownCrowd3DSection::func_00344730(int)` | Matching | 98.08% | 208 |
| `tUnknownCrowd3DSection::func_003449F0` | Matching | 97.73% | 176 |
| `cCrowdMan3d::~cCrowdMan3d(void)` | Matching | 97.34% | 152 |
| `tUnknownCrowd3DSection::func_003442E0` | Matching | 96.15% | 104 |
| `tUnknownCrowd3DSection::func_00344FC0(cReplayFramePtr *)` | Matching | 92.86% | 56 |
| `tUnknownCrowd3DSection::func_00344348` | Matching | 87.50% | 32 |
| `tUnknownCrowd3DSection::func_00344898(unsigned int)` | Partial | 85.22% | 344 |
| `cCrowdMan3d::func_00343C60(tResourceID)` | Partial | 83.14% | 728 |

### `object/debouncenode`

7 matching, 0 partial, 0 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cDebounceNode::cDebounceNode(int, cBxReplayFrame *)` | Matching | 100.00% | 120 |
| `cDebounceNode::updateNode` | Matching | 100.00% | 80 |
| `cDebounceNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 104 |
| `cDebounceNode::cDebounceNode(int, tInstanceRecord *, tMakeDebounceData const *, cInstanceNode *)` | Matching | 99.98% | 264 |
| `cDebounceNode::loseFocus` | Matching | 99.75% | 160 |
| `cDebounceNode::expire(bool)` | Matching | 99.71% | 272 |
| `cDebounceNode::signal(int, float)` | Matching | 87.50% | 32 |

### `object/effectmodifier`

15 matching, 0 partial, 9 not started (24 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cEffectLink::add(cEffectLink *)` | Matching | 100.00% | 32 |
| `cEffectModifier::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 48 |
| `cParticleModifier::render` | Matching | 100.00% | 40 |
| `cParticleModifier::cParticleModifier(cBxReplayFrame *)` | Matching | 99.96% | 296 |
| `cEffectModifier::~cEffectModifier(void)` | Matching | 99.92% | 104 |
| `cHaloModifier::cHaloModifier(cBxReplayFrame *)` | Matching | 99.92% | 104 |
| `cHaloModifier::~cHaloModifier(void)` | Matching | 99.83% | 48 |
| `cParticleModifier::writeToReplayFrame(cBxReplayFrame *)` | Matching | 97.50% | 160 |
| `cHaloModifier::cHaloModifier(tAddHaloData const &, tInstanceRecord *)` | Matching | 97.45% | 160 |
| `cParticleModifier::update` | Matching | 97.00% | 136 |
| `cParticleModifier::~cParticleModifier(void)` | Matching | 96.36% | 112 |
| `cEffectModifier::cEffectModifier(cBxReplayFrame *)` | Matching | 95.75% | 96 |
| `cEffectLink::append(cEffectLink *)` | Matching | 93.75% | 64 |
| `cEffectLink::unlink` | Matching | 92.86% | 56 |
| `cEffectModifier::cEffectModifier(tInstanceRecord *)` | Matching | 91.50% | 48 |

### `object/flagnode`

18 matching, 0 partial, 9 not started (27 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `tFlagSetState::tFlagSetState(void)` | Matching | 100.00% | 24 |
| `cFlagSet::~cFlagSet(void)` | Matching | 100.00% | 48 |
| `cFlagSet::AddFlag(tFlagState *, tInstanceRecord *)` | Matching | 100.00% | 304 |
| `cFlagSet::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 152 |
| `cFlagManager::~cFlagManager(void)` | Matching | 100.00% | 144 |
| `cFlagManager::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 80 |
| `cFlagManager::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 80 |
| `cFlagSet::update` | Matching | 99.98% | 408 |
| `cFlagManager::update` | Matching | 98.94% | 400 |
| `cFlagSet::RemoveFlag(tInstanceRecord *)` | Matching | 97.92% | 192 |
| `cFlagManager::AddFlag(tInstanceRecord *, tFlagState *)` | Matching | 97.83% | 184 |
| `cFlagSet::readFromReplayFrame(cBxReplayFrame *)` | Matching | 97.73% | 176 |
| `cFlagManager::cFlagManager(int)` | Matching | 97.22% | 144 |
| `cFlagSet::cFlagSet(void)` | Matching | 96.78% | 128 |
| `cFlagManager::RemoveFlag(tInstanceRecord *)` | Matching | 96.15% | 104 |
| `cFlagSet::PurgeMesh` | Matching | 95.79% | 96 |
| `cFlagSet::SameKind(tFlagState *, tInstanceRecord *)` | Matching | 95.00% | 80 |
| `cFlagManager::render` | Matching | 95.00% | 80 |

### `object/flexbridgenode`

0 matching, 3 partial, 4 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFlexBridgeNode::updateIntersectInfo(tIntersectInfo &)` | Partial | 95.35% | 408 |
| `cFlexBridgeNode::initSpringNodes` | Partial | 83.17% | 256 |
| `cFlexBridgeNode::~cFlexBridgeNode(void)` | Partial | 0.00% | 312 |

### `object/flexrailnode`

19 matching, 2 partial, 5 not started (26 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFlexRailNode::update` | Matching | 100.00% | 80 |
| `cFlexRailNode::updateSpaceHash` | Matching | 100.00% | 112 |
| `cFloatRailNode::getPosition(tFloatRailNode &) const` | Matching | 100.00% | 136 |
| `cFloatRailNode::applyForce(tIntersectInfo const &, t4Vector const &)` | Matching | 100.00% | 168 |
| `cFloatRailNode::updateIntersectInfo(tIntersectInfo &)` | Matching | 100.00% | 168 |
| `cFloatRailNode::cFloatRailNode(int, cBxReplayFrame *)` | Matching | 99.85% | 272 |
| `cSpringRailNode::cSpringRailNode(int, cBxReplayFrame *)` | Matching | 99.85% | 264 |
| `cFlexRailNode::cFlexRailNode(tObjNodeType, tInstanceRecord *, tMakeFlexRailData const *)` | Matching | 99.79% | 280 |
| `cFlexRailNode::cFlexRailNode(int, cBxReplayFrame *)` | Matching | 99.74% | 232 |
| `cFloatRailNode::cFloatRailNode(tInstanceRecord *, tMakeFloatRailData const *)` | Matching | 99.15% | 520 |
| `cFlexRailNode::remSpaceHash` | Matching | 98.81% | 336 |
| `cFloatRailNode::updateBoundBox` | Matching | 98.53% | 272 |
| `cSpringRailNode::updateBoundBox` | Matching | 98.53% | 272 |
| `cSpringRailNode::cSpringRailNode(tInstanceRecord *, tMakeSpringRailData const *)` | Partial | 98.25% | 616 |
| `cSpringRailNode::getPosition(tSpringRailNode &) const` | Matching | 97.06% | 136 |
| `cFlexRailNode::addSpaceHash` | Partial | 97.00% | 184 |
| `cFlexRailNode::~cFlexRailNode(void)` | Matching | 96.67% | 120 |
| `cFloatRailNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 96.67% | 120 |
| `cFloatRailNode::~cFloatRailNode(void)` | Matching | 95.83% | 96 |
| `cSpringRailNode::~cSpringRailNode(void)` | Matching | 95.83% | 96 |
| `cFlexRailNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 95.00% | 80 |

### `object/floatingnode`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFloatingNode::initInfo` | Matching | 95.00% | 80 |

### `object/instancenode`

30 matching, 1 partial, 6 not started (37 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cInstanceNode::cInstanceNode(int, tObjNodeType, tInstanceRecord *)` | Matching | 100.00% | 144 |
| `cInstanceNode::~cInstanceNode(void)` | Matching | 100.00% | 136 |
| `cInstanceNode::setActiveNode(tInstanceRecord *)` | Matching | 100.00% | 8 |
| `cInstanceNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 72 |
| `cInstanceNode::getBoundBoxInfo(tBoundBox &, float &) const` | Matching | 100.00% | 296 |
| `cDeadFadeNode::update` | Matching | 100.00% | 88 |
| `cInstanceMan::~cInstanceMan(void)` | Matching | 100.00% | 80 |
| `cInstanceMan::freeInstance(tInstanceRecord *)` | Matching | 100.00% | 16 |
| `cInstanceNode::makeAnimMats(t4Matrix const *, t4Matrix *)` | Matching | 99.46% | 744 |
| `cInstanceMan::cInstanceMan(int, int)` | Matching | 98.17% | 240 |
| `cInstanceNode::expire(bool)` | Matching | 97.22% | 144 |
| `cInstanceMan::allocInstance(tResourceID)` | Matching | 97.22% | 144 |
| `cHideNode::cHideNode(tInstanceRecord *)` | Matching | 96.67% | 120 |
| `cInstanceNode::loseFocus` | Matching | 96.43% | 112 |
| `cDeadNode::cDeadNode(tInstanceRecord *)` | Matching | 96.33% | 120 |
| `cRestoreNode::cRestoreNode(tInstanceRecord *)` | Matching | 96.33% | 120 |
| `cInstanceNode::cInstanceNode(int, cBxReplayFrame *)` | Matching | 95.83% | 96 |
| `cInstanceMan::allocInstance` | Matching | 95.83% | 96 |
| `cInstanceNode::makeThisDead` | Matching | 95.77% | 104 |
| `cDeadFadeNode::~cDeadFadeNode(void)` | Matching | 95.45% | 88 |
| `cInstanceMan::copyInstance(tInstanceRecord *, tInstanceRecord *)` | Matching | 95.00% | 80 |
| `cDeadFadeNode::cDeadFadeNode(int, cBxReplayFrame *)` | Matching | 94.44% | 72 |
| `cHideNode::cHideNode(int, cBxReplayFrame *)` | Matching | 92.86% | 56 |
| `cDeadFadeNode::render` | Partial | 92.48% | 440 |
| `cInstanceNode::runCollideScript(tCollideInfo const *, tIntersectInfo const *, cBeing *)` | Matching | 90.00% | 40 |
| `cDeadFadeNode::loseFocus` | Matching | 90.00% | 40 |
| `cInstanceNode::clearActiveNode(tInstanceRecord *)` | Matching | 87.50% | 32 |
| `cInstanceNode::runExpireScript` | Matching | 87.50% | 32 |
| `cInstanceNode::runOnLoseFocusScript` | Matching | 87.50% | 32 |
| `cDeadFadeNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 87.50% | 32 |
| `cHideNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 87.50% | 32 |

### `object/keyframeanim`

6 matching, 0 partial, 0 not started (6 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMeshAnimFrame::~cMeshAnimFrame(void)` | Matching | 100.00% | 48 |
| `cAnimFrame::getAngles(t4Vector &) const` | Matching | 93.75% | 64 |
| `cMeshAnimFrame::init` | Matching | 92.86% | 56 |
| `cAnimFrame::cAnimFrame(void)` | Matching | 0.00% | 56 |
| `cAnimFrame::~cAnimFrame(void)` | Matching | 0.00% | 48 |
| `cMeshAnimFrame::cMeshAnimFrame(void)` | Matching | 0.00% | 72 |

### `object/meshanimnode`

6 matching, 1 partial, 2 not started (9 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMeshAnimNode::cMeshAnimNode(int, cBxReplayFrame *)` | Matching | 100.00% | 160 |
| `cMeshAnimNode::~cMeshAnimNode(void)` | Matching | 100.00% | 40 |
| `cMeshAnimNode::init` | Matching | 99.43% | 720 |
| `cMeshAnimNode::loseFocus` | Matching | 97.22% | 144 |
| `cMeshAnimNode::expire(bool)` | Matching | 96.67% | 120 |
| `cMeshAnimNode::update` | Partial | 95.63% | 520 |
| `cMeshAnimNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 95.00% | 80 |

### `object/modifierblock`

25 matching, 0 partial, 3 not started (28 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `tModifierBlock::tModifierBlock(void)` | Matching | 100.00% | 64 |
| `tModifierBlock::getBoundBox(void) const` | Matching | 100.00% | 56 |
| `tModifierBlock::preUpdate` | Matching | 100.00% | 176 |
| `tModifierBlock::isComplete` | Matching | 100.00% | 56 |
| `tModifierBlock::signal(int, float)` | Matching | 100.00% | 224 |
| `tModifierBlock::remUVScrollModifier` | Matching | 100.00% | 56 |
| `tModifierBlock::remTexFlipModifier` | Matching | 100.00% | 56 |
| `tModifierBlock::remEffectModifier` | Matching | 100.00% | 88 |
| `tModifierBlock::fadeEffectModifier` | Matching | 100.00% | 80 |
| `tModifierBlock::transferEffectModifier(cEffectLink &)` | Matching | 100.00% | 128 |
| `tModifierBlock::findRail(tResourceID)` | Matching | 100.00% | 48 |
| `tModifierBlock::writeToReplayFrame(cBxReplayFrame *)` | Matching | 99.39% | 656 |
| `tModifierBlock::postUpdate` | Matching | 97.73% | 176 |
| `tModifierBlock::remRailModifier(tResourceID)` | Matching | 97.37% | 152 |
| `tModifierBlock::remHaloModifier` | Matching | 97.06% | 136 |
| `tModifierBlock::render` | Matching | 96.88% | 128 |
| `tModifierBlock::applyForce(tIntersectInfo const &, t4Vector const &)` | Matching | 96.67% | 120 |
| `tModifierBlock::isRootTransformDirty(void) const` | Matching | 94.44% | 72 |
| `tModifierBlock::remTransformModifier` | Matching | 94.44% | 72 |
| `tModifierBlock::remPhysicsModifier` | Matching | 94.44% | 72 |
| `tModifierBlock::getRadius(void) const` | Matching | 93.75% | 64 |
| `tModifierBlock::setBoundBox(tBoundBox const &)` | Matching | 92.86% | 56 |
| `tModifierBlock::setRadius(float)` | Matching | 92.86% | 56 |
| `tModifierBlock::clearComplete` | Matching | 92.86% | 56 |
| `tModifierBlock::updateIntersectInfo(tIntersectInfo &)` | Matching | 92.86% | 56 |

### `object/movenode`

53 matching, 0 partial, 8 not started (61 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMoveNode::cMoveNode(int, tObjNodeType, tInstanceRecord *)` | Matching | 100.00% | 88 |
| `cMoveNode::cMoveNode(int, cBxReplayFrame *)` | Matching | 100.00% | 232 |
| `cMoveNode::shouldRebound` | Matching | 100.00% | 72 |
| `cMoveNode::preUpdateModifierBlock` | Matching | 100.00% | 80 |
| `cMoveNode::postUpdateModifierBlock` | Matching | 100.00% | 40 |
| `cMoveNode::transferEffectModifier(cMoveNode *)` | Matching | 100.00% | 88 |
| `cMoveNode::getRootTransform` | Matching | 100.00% | 72 |
| `cMoveNode::getInstAnimMats(tInstanceRecord *)` | Matching | 100.00% | 104 |
| `cMoveNode::getRootTransform(tInstanceRecord *)` | Matching | 100.00% | 112 |
| `cMoveNode::updateOverlapSystem` | Matching | 100.00% | 288 |
| `cMoveNode::getBoundBox(void) const` | Matching | 100.00% | 40 |
| `cMoveNode::hasIntersect(void) const` | Matching | 100.00% | 72 |
| `cMoveNode::intersect(cWorldIntersectType &, tIntersectInfo *, int, int)` | Matching | 100.00% | 72 |
| `cMoveNode::applyForce(tIntersectInfo const &, t4Vector const &)` | Matching | 100.00% | 40 |
| `cMoveNode::updateIntersectInfo(tIntersectInfo &)` | Matching | 100.00% | 40 |
| `cMoveNode::signal(int, float)` | Matching | 100.00% | 40 |
| `cMoveNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 192 |
| `cPositionModifier::cPositionModifier(t4Vector const &)` | Matching | 100.00% | 88 |
| `cMoveNode::onCollide(tCollideInfo const *, tIntersectInfo const *, cBeing *)` | Matching | 99.98% | 232 |
| `cMoveNode::setDebounce(float)` | Matching | 99.88% | 32 |
| `cMoveNode::addMagnet(t4Matrix const &, float, float)` | Matching | 99.69% | 128 |
| `cMoveNode::addRail(tAddRailData const &)` | Matching | 99.67% | 120 |
| `cMoveNode::addSpline(tAddMultiSplineData const &)` | Matching | 99.58% | 96 |
| `cMoveNode::addTexFlip(tAddTexFlipData const &)` | Matching | 99.58% | 96 |
| `cMoveNode::addBoost(tAddBoostData const &)` | Matching | 99.58% | 96 |
| `cMoveNode::addParticle(tAddParticleData *)` | Matching | 99.58% | 96 |
| `cMoveNode::addHalo(tAddHaloData const &)` | Matching | 99.58% | 96 |
| `cMoveNode::renderModel(t4Matrix const *, int)` | Matching | 98.91% | 376 |
| `cMoveNode::transferFromOld(cInstanceNode *)` | Matching | 98.53% | 272 |
| `cMoveNode::update` | Matching | 98.44% | 256 |
| `cMoveNode::restoreOverlapSystem` | Matching | 98.08% | 208 |
| `cMoveNode::addTransformModifier(cTransformModifier *)` | Matching | 97.50% | 160 |
| `cPositionModifier::cPositionModifier(cBxReplayFrame *)` | Matching | 97.06% | 136 |
| `cMoveNode::incFocusCount(tInstanceRecord *)` | Matching | 96.88% | 128 |
| `cMoveNode::decFocusCount(tInstanceRecord *)` | Matching | 96.88% | 128 |
| `cMoveNode::addParent(tInstanceRecord *, int, t4Vector const &)` | Matching | 96.56% | 128 |
| `cMoveNode::addRoller(tAddRollerData const &, tIntersectInfo const *, tCollideInfo const *)` | Matching | 96.56% | 128 |
| `cMoveNode::getFocusCount(void) const` | Matching | 96.15% | 104 |
| `cMoveNode::~cMoveNode(void)` | Matching | 95.83% | 96 |
| `cMoveNode::setupOverlapSystem` | Matching | 95.83% | 96 |
| `cMoveNode::addUVScrollModifier(cUVScrollModifier *)` | Matching | 95.45% | 88 |
| `cMoveNode::addTexFlipModifier(cTexFlipModifier *)` | Matching | 95.45% | 88 |
| `cMoveNode::addPhysicsModifier(cPhysicsModifier *)` | Matching | 95.45% | 88 |
| `cMoveNode::hasFocusCount(void) const` | Matching | 95.45% | 88 |
| `cPositionModifier::cPositionModifier(t4Matrix const &)` | Matching | 95.45% | 88 |
| `cMoveNode::addPosition(t4Matrix const &)` | Matching | 95.42% | 96 |
| `cMoveNode::addUVScroll(tAddUVScrollData const &)` | Matching | 95.42% | 96 |
| `cMoveNode::addEffectModifier(cEffectModifier *)` | Matching | 95.00% | 80 |
| `cMoveNode::addRailModifier(cRailModifier *)` | Matching | 95.00% | 80 |
| `cMoveNode::addModifierBlock` | Matching | 94.44% | 72 |
| `cMoveNode::addDebounce(tAddDebounceData const &)` | Matching | 91.67% | 48 |
| `cMoveNode::hasBoundBox` | Matching | 91.67% | 48 |
| `cMoveNode::addFade(tAddFadeData const &)` | Matching | 75.00% | 16 |

### `object/objnode`

28 matching, 0 partial, 1 not started (29 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTypeObjNode::cTypeObjNode(int, tObjNodeType)` | Matching | 100.00% | 104 |
| `cSortObjNode::~cSortObjNode(void)` | Matching | 100.00% | 40 |
| `cBucketMan::cBucketMan(void)` | Matching | 100.00% | 16 |
| `cBucketMan::remove(cObjNode *)` | Matching | 100.00% | 48 |
| `cBucketMan::updateBucket(int)` | Matching | 100.00% | 144 |
| `cObjNode::~cObjNode(void)` | Matching | 99.95% | 88 |
| `cObjNode::cObjNode(int)` | Matching | 99.94% | 64 |
| `cObjNode::cObjNode(int, cBxReplayFrame *)` | Matching | 99.94% | 64 |
| `cBucketMan::init(int)` | Matching | 99.88% | 344 |
| `cSortObjNode::cSortObjNode(int, tObjNodeType)` | Matching | 99.86% | 112 |
| `cBucketMan::mergeBucket(int)` | Matching | 99.07% | 432 |
| `cBucketMan::purge` | Matching | 98.08% | 208 |
| `cBucketMan::purgeBucket(int, unsigned int)` | Matching | 97.83% | 184 |
| `cBucketMan::add(cObjNode *, int)` | Matching | 97.22% | 144 |
| `cBucketMan::purgeBucket(int)` | Matching | 97.22% | 144 |
| `cTypeObjNode::cTypeObjNode(int, cBxReplayFrame *)` | Matching | 96.88% | 128 |
| `cBucketMan::applyBucket(int)` | Matching | 96.67% | 120 |
| `cBucketMan::renderBucket(int)` | Matching | 96.67% | 120 |
| `cSortObjNode::cSortObjNode(int, cBxReplayFrame *)` | Matching | 95.83% | 96 |
| `cSortObjNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 95.00% | 80 |
| `cTypeObjNode::~cTypeObjNode(void)` | Matching | 94.44% | 72 |
| `cTypeObjNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 92.86% | 56 |
| `cBucketMan::first(int)` | Matching | 90.00% | 40 |
| `cBucketMan::last(int)` | Matching | 90.00% | 40 |
| `cBucketMan::next(cObjNode *, int)` | Matching | 90.00% | 40 |
| `cBucketMan::prev(cObjNode *, int)` | Matching | 90.00% | 40 |
| `cBucketMan::addfirst(int)` | Matching | 90.00% | 40 |
| `cBucketMan::addnext(cObjNode *, int)` | Matching | 90.00% | 40 |

### `object/parentmodifier`

11 matching, 2 partial, 0 not started (13 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cParentModifier::cParentModifier(tInstanceRecord *, int, t4Vector const &)` | Matching | 100.00% | 88 |
| `cMagnetModifier::cMagnetModifier(cBxReplayFrame *)` | Matching | 100.00% | 160 |
| `cMagnetModifier::updateRootTransform` | Matching | 100.00% | 16 |
| `cMagnetModifier::cMagnetModifier(tInstanceRecord *, t4Matrix const &, float, float)` | Matching | 99.97% | 120 |
| `cParentModifier::updateRootTransform` | Matching | 98.48% | 264 |
| `cMagnetModifier::intersect(cWorldIntersectType &, tIntersectInfo *, int, int)` | Partial | 97.43% | 296 |
| `cMagnetModifier::update` | Partial | 97.37% | 304 |
| `cMagnetModifier::writeToReplayFrame(cBxReplayFrame *)` | Matching | 96.88% | 128 |
| `cParentModifier::cParentModifier(cBxReplayFrame *)` | Matching | 96.67% | 120 |
| `cMagnetModifier::runCollide(int)` | Matching | 96.43% | 112 |
| `cParentModifier::updateIntersectInfo(tIntersectInfo &)` | Matching | 96.15% | 104 |
| `cParentModifier::writeToReplayFrame(cBxReplayFrame *)` | Matching | 96.15% | 104 |
| `cPositionModifier::writeToReplayFrame(cBxReplayFrame *)` | Matching | 92.86% | 56 |

### `object/particlenode`

24 matching, 0 partial, 1 not started (25 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cParticleNode::cParticleNode(int, tInstanceRecord *, tMakeParticleData *, cInstanceNode *)` | Matching | 100.00% | 112 |
| `cParticleNode::update` | Matching | 100.00% | 88 |
| `cMultiParticleMan::addInst(int, tResourceID)` | Matching | 100.00% | 40 |
| `cMultiParticleMan::remInst(int, tResourceID)` | Matching | 100.00% | 40 |
| `cMultiParticleMan::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 128 |
| `cMultiParticle::remInst(tResourceID)` | Matching | 100.00% | 112 |
| `cMultiParticle::render` | Matching | 100.00% | 288 |
| `cMultiParticle::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 232 |
| `cMultiParticleMan::~cMultiParticleMan(void)` | Matching | 99.97% | 120 |
| `cMultiParticle::update` | Matching | 99.88% | 32 |
| `cMultiParticleMan::addParticle(int, tParticleData *, int)` | Matching | 99.64% | 112 |
| `cMultiParticle::cMultiParticle(cBxReplayFrame *)` | Matching | 98.47% | 288 |
| `cMultiParticleMan::readFromReplayFrame(cBxReplayFrame *)` | Matching | 97.50% | 176 |
| `cMultiParticle::cMultiParticle(tParticleData *, int)` | Matching | 97.38% | 168 |
| `cMultiParticle::~cMultiParticle(void)` | Matching | 96.88% | 128 |
| `cMultiParticle::unloadSection(unsigned int)` | Matching | 96.67% | 120 |
| `cMultiParticleMan::unloadSection(unsigned int)` | Matching | 96.15% | 104 |
| `cMultiParticleMan::reset` | Matching | 95.45% | 88 |
| `cMultiParticleMan::update` | Matching | 95.45% | 88 |
| `cMultiParticleMan::render` | Matching | 95.45% | 88 |
| `cParticleNode::cParticleNode(int, cBxReplayFrame *)` | Matching | 92.86% | 56 |
| `cMultiParticle::addInst(tResourceID)` | Matching | 92.86% | 56 |
| `cMultiParticleMan::cMultiParticleMan(void)` | Matching | 92.79% | 56 |
| `cParticleNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 87.50% | 32 |

### `object/physicsmodifier`

6 matching, 0 partial, 0 not started (6 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00360C58()` | Matching | 100.00% | 8 |
| `func_00360C60()` | Matching | 100.00% | 8 |
| `cPhysicsModifier::isActive(void) const` | Matching | 100.00% | 8 |
| `cPhysicsModifier::getType(void) const` | Matching | 100.00% | 8 |
| `cPhysicsModifier::cPhysicsModifier(void)` | Matching | 0.00% | 32 |
| `cPhysicsModifier::~cPhysicsModifier(void)` | Matching | 0.00% | 48 |

### `object/railmannode`

7 matching, 1 partial, 0 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRailManNode::cRailManNode(int)` | Matching | 99.97% | 152 |
| `cRailManNode::disableRail(int)` | Matching | 99.25% | 536 |
| `cRailManNode::enableRail(int)` | Matching | 99.00% | 400 |
| `cRailManNode::addRail(tResourceID, int)` | Matching | 98.30% | 264 |
| `cRailManNode::cRailManNode(int, cBxReplayFrame *)` | Matching | 98.20% | 224 |
| `cRailManNode::~cRailManNode(void)` | Matching | 97.34% | 152 |
| `cRailManNode::unloadSection(unsigned int)` | Partial | 95.84% | 128 |
| `cRailManNode::writeToReplayFrame(cBxReplayFrame *)` | Matching | 95.00% | 80 |

### `object/railmodifier`

6 matching, 0 partial, 4 not started (10 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRailLink::add(cRailLink *)` | Matching | 100.00% | 32 |
| `cRailModifier::updateBoundBox` | Matching | 100.00% | 168 |
| `cRailModifier::update` | Matching | 100.00% | 96 |
| `cRailModifier::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 96 |
| `cRailLink::append(cRailLink *)` | Matching | 93.75% | 64 |
| `cRailLink::unlink` | Matching | 92.86% | 56 |

### `object/rollermodifier`

12 matching, 0 partial, 0 not started (12 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRollerModifier::~cRollerModifier(void)` | Matching | 100.00% | 48 |
| `cRollerModifier::shouldRebound` | Matching | 100.00% | 8 |
| `cRollerModifier::isComplete` | Matching | 100.00% | 40 |
| `cRollerModifier::collide(tCollideInfo const *, tIntersectInfo const *)` | Matching | 100.00% | 32 |
| `cRollerModifier::runCollide(int)` | Matching | 100.00% | 8 |
| `cRollerModifier::getBoundBox(void) const` | Matching | 100.00% | 8 |
| `cRollerModifier::getRadius(void) const` | Matching | 100.00% | 8 |
| `cRollerModifier::setRadius(float)` | Matching | 100.00% | 8 |
| `cRollerModifier::getRootTransform` | Matching | 100.00% | 8 |
| `cRollerModifier::getRootTransform(tInstanceRecord *)` | Matching | 100.00% | 8 |
| `cRollerModifier::getTransformType(void) const` | Matching | 100.00% | 8 |
| `cRollerModifier::setBoundBox(tBoundBox const &)` | Matching | 83.33% | 24 |

### `object/skybox`

5 matching, 0 partial, 0 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSkyBox::cSkyBox(void)` | Matching | 100.00% | 40 |
| `cSkyBox::~cSkyBox(void)` | Matching | 100.00% | 40 |
| `cSkyBox::reset` | Matching | 100.00% | 16 |
| `cSkyBox::render` | Matching | 99.98% | 480 |
| `cSkyBox::setSection(int)` | Matching | 97.62% | 168 |

### `object/spline3d`

5 matching, 0 partial, 4 not started (9 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSpline::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 200 |
| `cSpline::draw(tARGB const &)` | Matching | 97.80% | 184 |
| `cSpline::init(tResourceID)` | Matching | 97.06% | 136 |
| `cSpline::calcLength` | Matching | 95.00% | 80 |
| `cSpline::writeToReplayFrame(cBxReplayFrame *)` | Matching | 92.86% | 56 |

### `object/splinemodifier`

22 matching, 4 partial, 3 not started (29 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSplineModifier::cSplineModifier(cBxReplayFrame *)` | Matching | 100.00% | 176 |
| `cMultiSplineModifier::~cMultiSplineModifier(void)` | Matching | 100.00% | 216 |
| `cMultiSplineModifier::allocInstances` | Matching | 100.00% | 104 |
| `cMultiSplineModifier::update` | Matching | 100.00% | 120 |
| `cMultiSplineModifier::incFocusCount(tInstanceRecord *)` | Matching | 100.00% | 16 |
| `cMultiSplineModifier::decFocusCount(tInstanceRecord *)` | Matching | 100.00% | 16 |
| `cMultiSplineModifier::getAnimMats(tInstanceRecord *)` | Matching | 100.00% | 144 |
| `cMultiSplineModifier::postUpdate` | Matching | 100.00% | 48 |
| `cMultiSplineModifier::updateIntersectInfo(tIntersectInfo &)` | Partial | 99.98% | 536 |
| `cSplineModifier::setSpeed(float)` | Matching | 99.75% | 16 |
| `cMultiSplineModifier::setSpeed(float)` | Matching | 99.75% | 16 |
| `cSplineModifier::updateIntersectInfo(tIntersectInfo &)` | Partial | 99.08% | 448 |
| `cMultiSplineModifier::restoreOverlapSystem` | Matching | 99.02% | 408 |
| `cSplineModifier::update` | Matching | 98.99% | 408 |
| `cMultiSplineModifier::cMultiSplineModifier(tAddMultiSplineData const &, tInstanceRecord *)` | Matching | 98.99% | 400 |
| `cMultiSplineModifier::render` | Matching | 98.99% | 400 |
| `cMultiSplineModifier::cMultiSplineModifier(cBxReplayFrame *)` | Matching | 98.72% | 312 |
| `cMultiSplineModifier::setupNodes` | Matching | 98.39% | 248 |
| `cMultiSplineModifier::writeToReplayFrame(cBxReplayFrame *)` | Matching | 98.00% | 200 |
| `cMultiSplineModifier::setupOverlapSystem` | Partial | 97.96% | 392 |
| `cMultiSplineModifier::allocNodes` | Matching | 97.40% | 200 |
| `cSplineModifier::signal(int, float)` | Matching | 96.67% | 120 |
| `cMultiSplineModifier::getRootTransform(tInstanceRecord *)` | Matching | 96.43% | 112 |
| `cSplineModifier::writeToReplayFrame(cBxReplayFrame *)` | Matching | 95.45% | 88 |
| `cMultiSplineModifier::updateOverlapSystem` | Partial | 94.55% | 440 |
| `cMultiSplineModifier::updateRootTransform` | Matching | 87.50% | 32 |

### `object/spring`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSpring::setupNodes` | Matching | 100.00% | 192 |

### `object/texflipmodifier`

6 matching, 1 partial, 1 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTexFlipModifier::setTexIndex(int)` | Matching | 100.00% | 48 |
| `cTexFlipModifier::setupMaterialRecords` | Matching | 100.00% | 104 |
| `cTexFlipModifier::writeToReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 96 |
| `cTexFlipModifier::update` | Matching | 99.99% | 392 |
| `cTexFlipModifier::cTexFlipModifier(tAddTexFlipData const &, tInstanceRecord *)` | Matching | 99.98% | 240 |
| `cTexFlipModifier::setupTexFlip` | Partial | 99.75% | 352 |
| `cTexFlipModifier::signal(int, float)` | Matching | 98.33% | 240 |

### `object/uvscrollmodifier`

6 matching, 0 partial, 0 not started (6 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUVScrollModifier::signal(int, float)` | Matching | 100.00% | 240 |
| `cUVScrollModifier::cUVScrollModifier(tAddUVScrollData const &)` | Matching | 99.97% | 160 |
| `cUVScrollModifier::update` | Matching | 99.53% | 864 |
| `cUVScrollModifier::getTextureMat(t4Matrix &) const` | Matching | 98.94% | 376 |
| `cUVScrollModifier::cUVScrollModifier(cBxReplayFrame *)` | Matching | 94.44% | 72 |
| `cUVScrollModifier::writeToReplayFrame(cBxReplayFrame *)` | Matching | 92.86% | 56 |

### `online/dnasman`

0 matching, 0 partial, 5 not started (5 total)

### `online/lobbyman`

4 matching, 1 partial, 207 not started (212 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00259390()` | Matching | 100.00% | 8 |
| `func_0025FC20()` | Matching | 100.00% | 8 |
| `BuddyMan::onBuddySend(BuddyApiMsgT *)` | Matching | 100.00% | 8 |
| `LobbyMan::func_0025B800` | Partial | 94.22% | 72 |
| `LobbyMan::onincomingmsg(LobbyApiMsgT *)` | Matching | 87.50% | 32 |

### `online/sharedloginman`

39 matching, 0 partial, 6 not started (45 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `tUnknownLoginState::tUnknownLoginState(void)` | Matching | 100.00% | 40 |
| `func_002660C8(char const *, char const *, void const *, int)` | Matching | 99.94% | 128 |
| `func_00265880()` | Matching | 99.93% | 56 |
| `func_00266170(const char*, int, const void*)` | Matching | 99.92% | 104 |
| `func_002661D8(char const *, char const *, void const *)` | Matching | 99.92% | 104 |
| `func_00265D68()` | Matching | 99.92% | 48 |
| `func_00266240(const char*, const void*)` | Matching | 99.91% | 88 |
| `tUnknownLoginState::func_002662E8(int, int)` | Matching | 99.86% | 56 |
| `func_002659E8()` | Matching | 99.85% | 80 |
| `func_002658B8()` | Matching | 99.80% | 40 |
| `func_00266148()` | Matching | 99.80% | 40 |
| `tUnknownLoginState::func_00266298(char *, int)` | Matching | 99.80% | 40 |
| `tUnknownLoginState::func_002662C0(char *, int)` | Matching | 99.80% | 40 |
| `func_00266320()` | Matching | 99.80% | 40 |
| `func_00266060(const void*)` | Matching | 99.75% | 64 |
| `func_00266728(void*, int, int)` | Matching | 99.29% | 56 |
| `func_00266550(char*)` | Matching | 98.90% | 40 |
| `func_00265CB0()` | Matching | 95.36% | 88 |
| `func_00265F18(const char*)` | Matching | 95.00% | 80 |
| `func_00265F68(const char*)` | Matching | 95.00% | 80 |
| `func_00265FB8(const char*, const void*)` | Matching | 94.91% | 88 |
| `tUnknownLoginState::~tUnknownLoginState(void)` | Matching | 94.44% | 72 |
| `tUnknownLoginState::func_00265E80` | Matching | 94.39% | 72 |
| `tUnknownLoginState::func_00265E40` | Matching | 93.69% | 64 |
| `tUnknownLoginState::func_00265EC8` | Matching | 92.79% | 56 |
| `func_00265A38()` | Matching | 91.58% | 48 |
| `func_00265D08()` | Matching | 91.58% | 48 |
| `func_00265D38()` | Matching | 91.58% | 48 |
| `func_00266760(void*, char*)` | Matching | 90.00% | 40 |
| `func_00266010(const void*)` | Matching | 89.90% | 40 |
| `func_00266038(const void*)` | Matching | 89.90% | 40 |
| `func_002660A0(const void*)` | Matching | 89.90% | 40 |
| `tUnknownLoginState::func_00265F00` | Matching | 83.17% | 24 |
| `tUnknownLoginState::func_00265DF0` | Matching | 75.00% | 16 |
| `tUnknownLoginState::func_00265E00` | Matching | 75.00% | 16 |
| `tUnknownLoginState::func_00265E10` | Matching | 75.00% | 16 |
| `tUnknownLoginState::func_00265E20` | Matching | 75.00% | 16 |
| `tUnknownLoginState::func_00265E30` | Matching | 75.00% | 16 |
| `func_00266348()` | Matching | 74.75% | 16 |

### `online/usbkeyboard`

0 matching, 0 partial, 5 not started (5 total)

### `online/voipman`

0 matching, 0 partial, 4 not started (4 total)

### `path/basepath`

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPath::initPath(char *)` | Matching | 100.00% | 440 |
| `cPath::populateNode(char *, cPath::tPathNode *)` | Matching | 100.00% | 64 |
| `cPath::populateEvent(char *, tPathEventNode *)` | Matching | 100.00% | 176 |

### `path/patheditmenu`

0 matching, 0 partial, 3 not started (3 total)

### `path/pathsys`

29 matching, 0 partial, 13 not started (42 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPathSys::removeInjectedPathFile` | Matching | 100.00% | 8 |
| `cPathSys::loadPaths(char const *)` | Matching | 100.00% | 64 |
| `cPathSys::isPathfileLoaded` | Matching | 100.00% | 8 |
| `cPathSys::resolvePaths` | Matching | 100.00% | 128 |
| `cPathSys::purgePaths` | Matching | 100.00% | 112 |
| `cPathSys::getAIPath(int)` | Matching | 100.00% | 16 |
| `cPathSys::loadStartpoints(char *)` | Matching | 100.00% | 456 |
| `pathREAD_t3Vector(t3Vector*, const char*)` | Matching | 100.00% | 32 |
| `pathREAD_tInt32(int*, const char*)` | Matching | 100.00% | 32 |
| `pathREAD_float(float*, const char*)` | Matching | 100.00% | 32 |
| `func_0026C410()` | Matching | 100.00% | 8 |
| `func_0026C418()` | Matching | 100.00% | 8 |
| `cPathSys::getNearAIPaths(t4Vector const &, cAIPath **, int, bool) const` | Matching | 99.09% | 448 |
| `cPathSys::getNearTrackPaths(t4Vector const &, cTrackPath **, int) const` | Matching | 99.00% | 408 |
| `cPathSys::getNearestSessionPoint(t3Vector &) const` | Matching | 98.81% | 344 |
| `cPath::getPathPos(float, bool *) const` | Matching | 98.65% | 296 |
| `cPathSys::loadTrackPaths(char *)` | Matching | 98.44% | 256 |
| `cPathSys::loadAIPaths(char *)` | Matching | 98.06% | 248 |
| `cPathSys::loadCheckpoints(char *)` | Matching | 97.62% | 168 |
| `cPathSys::getStartpoint(tPathStartType, int) const` | Matching | 96.15% | 104 |
| `cPathSys::getTrackPathIndex(cTrackPath const *) const` | Matching | 94.44% | 72 |
| `cPathSys::getAIPathIndex(cAIPath const *) const` | Matching | 94.44% | 72 |
| `cPathSys::isStartpoint(tPathStartType, int) const` | Matching | 94.44% | 72 |
| `cPath::getLength(void) const` | Matching | 93.75% | 64 |
| `cPathSys::getStartpointByIndex(int)` | Matching | 92.86% | 56 |
| `cPathSys::loadInjectedPaths(char *)` | Matching | 91.67% | 48 |
| `cPath::getStart(void) const` | Matching | 91.67% | 48 |
| `cPathSys::getNearResetPaths(t4Vector const &, cAIPath **, int) const` | Matching | 87.50% | 32 |
| `cPathSys::getTrackPath(int)` | Matching | 83.33% | 24 |

### `render/beziercache`

0 matching, 0 partial, 10 not started (10 total)

### `render/bezierman`

2 matching, 0 partial, 1 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBezierMan::SetPatchDist(float)` | Matching | 100.00% | 8 |
| `cBezierMan::GetPatchDist` | Matching | 100.00% | 8 |

### `render/bxps2deferman`

0 matching, 0 partial, 1 not started (1 total)

### `render/bxps2tex`

27 matching, 1 partial, 20 not started (48 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `tUnknownTexMemMan::func_00365FE8` | Matching | 100.00% | 32 |
| `tUnknownTexMemMan::func_00366008(int)` | Matching | 100.00% | 160 |
| `tUnknownTexMemMan::func_00366DD8(int)` | Matching | 100.00% | 88 |
| `tUnknownTexMemMan::func_00366E30(int)` | Matching | 100.00% | 96 |
| `cPS2TexMan::func_00366FE0(int)` | Matching | 100.00% | 8 |
| `cPS2TexMan::func_00367340(int, int)` | Matching | 100.00% | 32 |
| `func_003673D0()` | Matching | 100.00% | 8 |
| `cPS2TexMan::func_00368138(unsigned long *&)` | Matching | 100.00% | 56 |
| `cPS2TexMan::AddLockedFrameTexture(int, int, eGMTexelFormat)` | Matching | 99.50% | 80 |
| `tUnknownTexMemMan::func_00366238(int)` | Matching | 97.37% | 152 |
| `cPS2TexMan::SetNewTextureData(int, char const *, unsigned int, unsigned int, unsigned int, eGMTexelFormat, eGMClutFormat, char const *, bool)` | Matching | 97.37% | 152 |
| `cPS2TexMan::func_00369098(int)` | Matching | 97.37% | 152 |
| `cPS2TexMan::func_00366FE8` | Matching | 97.22% | 144 |
| `cPS2TexMan::func_00369130(int, int, int, int, int)` | Matching | 96.88% | 128 |
| `cPS2TexMan::NewNonBindTexID` | Matching | 96.67% | 120 |
| `tUnknownTexMemMan::func_00366888` | Matching | 96.43% | 112 |
| `cPS2TexMan::InitTexInfo` | Matching | 96.43% | 112 |
| `cPS2TexMan::func_00367360` | Matching | 96.43% | 112 |
| `cPS2TexMan::func_00367078` | Matching | 96.15% | 104 |
| `cPS2TexMan::DeleteNonBindTexID(int)` | Matching | 96.15% | 104 |
| `cPS2TexMan::func_003673D8(int)` | Matching | 96.15% | 104 |
| `cPS2TexMan::NewBindTexID(int)` | Matching | 95.83% | 96 |
| `cPS2TexMan::DeleteBindTexID(int)` | Matching | 95.00% | 80 |
| `cPS2TexMan::func_00367B60(int)` | Partial | 94.79% | 96 |
| `tUnknownTexMemMan::func_00365F68` | Matching | 93.75% | 64 |
| `tUnknownTexMemMan::func_00365FA8` | Matching | 93.75% | 64 |
| `cPS2TexMan::func_00367230` | Matching | 91.67% | 48 |
| `cPS2TexMan::func_00367310` | Matching | 91.67% | 48 |

### `render/bxshadow`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPlayerShadow::cPlayerShadow(void)` | Matching | 87.50% | 32 |

### `render/dmautil`

0 matching, 0 partial, 3 not started (3 total)

### `render/font`

16 matching, 1 partial, 4 not started (21 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFont::cFont(char const *, int)` | Matching | 100.00% | 216 |
| `cFont::centertext(float, float, char const *)` | Matching | 100.00% | 120 |
| `cFont::text(float, float, char const *)` | Matching | 99.99% | 384 |
| `cFont::text(float, float, unsigned short const *)` | Matching | 99.99% | 384 |
| `cFont::vcentertextf(float, float, char const *, char *)` | Matching | 99.96% | 104 |
| `cFont::vrighttextf(float, float, char const *, char *)` | Matching | 99.96% | 104 |
| `cFont::textExtent(float, float, char const *, tRect *, bool) const` | Matching | 99.31% | 576 |
| `cFont::textExtent(float, float, unsigned short const *, tRect *, bool) const` | Matching | 99.31% | 576 |
| `cFont::linkFont(char const *, int)` | Matching | 99.28% | 608 |
| `cFont::downloadTexture(SHAPE const *)` | Partial | 98.90% | 512 |
| `cFont::charAdvance(char) const` | Matching | 97.83% | 184 |
| `cFont::charAdvance(unsigned short) const` | Matching | 97.83% | 184 |
| `cFont::loadFont(char const *, int)` | Matching | 96.56% | 128 |
| `cFont::righttext(float, float, char const *)` | Matching | 96.43% | 112 |
| `cFont::purge` | Matching | 95.79% | 96 |
| `cFont::vtextf(float, float, char const *, char *)` | Matching | 95.77% | 104 |
| `cFont::~cFont(void)` | Matching | 94.44% | 72 |

### `render/graphicsman`

49 matching, 0 partial, 0 not started (49 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00394008()` | Matching | 100.00% | 8 |
| `cGraphicsMan::IsRenderReady` | Matching | 100.00% | 8 |
| `cGraphicsMan::IsRenderIdle` | Matching | 100.00% | 8 |
| `cGraphicsMan::SetNumViews(int)` | Matching | 100.00% | 8 |
| `cGraphicsMan::GetNumViews(void) const` | Matching | 100.00% | 8 |
| `cGraphicsMan::SetViewIndex(int)` | Matching | 100.00% | 8 |
| `cGraphicsMan::GetViewIndex(void) const` | Matching | 100.00% | 8 |
| `cGraphicsMan::setSpecularTextureId(int, eRenderStateQueryId)` | Matching | 100.00% | 16 |
| `cGraphicsMan::getSpecularTextureId(eRenderStateQueryId) const` | Matching | 100.00% | 16 |
| `cGraphicsMan::setPatchSpecularTextureId(int, eRenderStateQueryId)` | Matching | 100.00% | 16 |
| `cGraphicsMan::getPatchSpecularTextureId(eRenderStateQueryId) const` | Matching | 100.00% | 16 |
| `cGraphicsMan::setSnowSparkleTextureId(int, eRenderStateQueryId)` | Matching | 100.00% | 16 |
| `cGraphicsMan::getSnowSparkleTextureId(eRenderStateQueryId) const` | Matching | 100.00% | 16 |
| `cGraphicsMan::setRimTextureId(int, eRenderStateQueryId)` | Matching | 100.00% | 16 |
| `cGraphicsMan::getRimTextureId(eRenderStateQueryId) const` | Matching | 100.00% | 16 |
| `cGraphicsMan::setisInNIS(int, eRenderStateQueryId)` | Matching | 100.00% | 16 |
| `cGraphicsMan::getisInNIS(eRenderStateQueryId) const` | Matching | 100.00% | 16 |
| `cGraphicsMan::setSnowSparkleDensity(float, eRenderStateQueryId)` | Matching | 100.00% | 16 |
| `cGraphicsMan::getSnowSparkleDensity(eRenderStateQueryId) const` | Matching | 100.00% | 16 |
| `cGraphicsMan::setDrawDistance(float, eRenderStateQueryId)` | Matching | 100.00% | 16 |
| `cGraphicsMan::getDrawDistance(eRenderStateQueryId) const` | Matching | 100.00% | 16 |
| `cGraphicsMan::setFogDensity(float, eRenderStateQueryId)` | Matching | 100.00% | 16 |
| `cGraphicsMan::getFogDensity(eRenderStateQueryId) const` | Matching | 100.00% | 16 |
| `cGraphicsMan::setFogColourR(float, eRenderStateQueryId)` | Matching | 100.00% | 16 |
| `cGraphicsMan::getFogColourR(eRenderStateQueryId) const` | Matching | 100.00% | 16 |
| `cGraphicsMan::setFogColourG(float, eRenderStateQueryId)` | Matching | 100.00% | 16 |
| `cGraphicsMan::getFogColourG(eRenderStateQueryId) const` | Matching | 100.00% | 16 |
| `cGraphicsMan::setFogColourB(float, eRenderStateQueryId)` | Matching | 100.00% | 16 |
| `cGraphicsMan::getFogColourB(eRenderStateQueryId) const` | Matching | 100.00% | 16 |
| `cGraphicsMan::setFogNear(float, eRenderStateQueryId)` | Matching | 100.00% | 16 |
| `cGraphicsMan::getFogNear(eRenderStateQueryId) const` | Matching | 100.00% | 16 |
| `cGraphicsMan::setFogFar(float, eRenderStateQueryId)` | Matching | 100.00% | 16 |
| `cGraphicsMan::getFogFar(eRenderStateQueryId) const` | Matching | 100.00% | 16 |
| `cGraphicsMan::setScreenTintScaleR(float, eRenderStateQueryId)` | Matching | 100.00% | 16 |
| `cGraphicsMan::getScreenTintScaleR(eRenderStateQueryId) const` | Matching | 100.00% | 16 |
| `cGraphicsMan::setScreenTintScaleG(float, eRenderStateQueryId)` | Matching | 100.00% | 16 |
| `cGraphicsMan::getScreenTintScaleG(eRenderStateQueryId) const` | Matching | 100.00% | 16 |
| `cGraphicsMan::setScreenTintScaleB(float, eRenderStateQueryId)` | Matching | 100.00% | 16 |
| `cGraphicsMan::getScreenTintScaleB(eRenderStateQueryId) const` | Matching | 100.00% | 16 |
| `cGraphicsMan::setScreenTintOffsetR(float, eRenderStateQueryId)` | Matching | 100.00% | 16 |
| `cGraphicsMan::getScreenTintOffsetR(eRenderStateQueryId) const` | Matching | 100.00% | 16 |
| `cGraphicsMan::setScreenTintOffsetG(float, eRenderStateQueryId)` | Matching | 100.00% | 16 |
| `cGraphicsMan::getScreenTintOffsetG(eRenderStateQueryId) const` | Matching | 100.00% | 16 |
| `cGraphicsMan::setScreenTintOffsetB(float, eRenderStateQueryId)` | Matching | 100.00% | 16 |
| `cGraphicsMan::getScreenTintOffsetB(eRenderStateQueryId) const` | Matching | 100.00% | 16 |
| `cGraphicsMan::GetTexel(unsigned int, float, float, eGMFilterMode)` | Matching | 100.00% | 32 |
| `cGraphicsMan::SetScreenOffset(int, int)` | Matching | 87.50% | 32 |
| `cGraphicsMan::GetScreenXOffset` | Matching | 83.33% | 24 |
| `cGraphicsMan::GetScreenYOffset` | Matching | 83.33% | 24 |

### `render/irradiance`

3 matching, 0 partial, 1 not started (4 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cIrradianceDataBase::Load` | Matching | 98.21% | 224 |
| `cIrradianceDataBase::GetIDByName(char const *)` | Matching | 96.88% | 128 |
| `cIrradianceDataBase::Get(int)` | Matching | 90.00% | 40 |

### `render/lightman`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cLightMan::construct` | Matching | 99.50% | 80 |

### `render/particle`

32 matching, 1 partial, 13 not started (46 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `tParticleEmitter::randomize` | Matching | 100.00% | 328 |
| `tParticleEmitter::setLife(float, float)` | Matching | 100.00% | 32 |
| `tParticleEmitter::setTime(float)` | Matching | 100.00% | 16 |
| `tParticleEmitter::step(float)` | Matching | 100.00% | 24 |
| `cStaticEmitter::cStaticEmitter(void)` | Matching | 100.00% | 64 |
| `cStaticEmitter::~cStaticEmitter(void)` | Matching | 100.00% | 48 |
| `cBaseClass_DynamicEmitter::purge(bool)` | Matching | 100.00% | 104 |
| `cBaseClass_DynamicEmitter::readFromReplayFrame(cBxReplayFrame *)` | Matching | 100.00% | 104 |
| `cStaticEmitter::render` | Matching | 99.98% | 488 |
| `cStaticEmitter::update(float)` | Matching | 99.97% | 256 |
| `cDynamicColourEmitter::reset` | Matching | 99.76% | 136 |
| `cBaseClass_DynamicEmitter::updateBASE(t4Vector const *, t4Vector const *, bool, float)` | Matching | 99.02% | 408 |
| `cDynamicEmitter::render(eGMDrawLayer)` | Matching | 98.71% | 312 |
| `cDynamicColourEmitter::render(eGMDrawLayer)` | Matching | 98.71% | 312 |
| `cStaticEmitter::setupEmitter(t4Matrix const &, tParticleData const *)` | Matching | 98.65% | 296 |
| `cDynamicColourEmitter::update(t4Vector const *, t4Vector const *, t4Vector const *, bool, float)` | Matching | 98.65% | 296 |
| `tParticleEmitter::setColour(t4Vector const &, t4Vector const &, t4Vector const &, t4Vector const &, float)` | Matching | 97.92% | 192 |
| `tParticleEmitter::setPlane(t4Vector const &, t4Vector const &, t4Vector const &)` | Matching | 97.73% | 176 |
| `cBaseClass_DynamicEmitter::cBaseClass_DynamicEmitter(void)` | Matching | 97.62% | 168 |
| `cBaseClass_DynamicEmitter::Allocate` | Matching | 96.84% | 152 |
| `cStaticEmitter::readFromReplayFrame(cBxReplayFrame *)` | Matching | 96.15% | 104 |
| `cBaseClass_DynamicEmitter::reset` | Matching | 96.15% | 104 |
| `cBaseClass_DynamicEmitter::writeToReplayFrame(cBxReplayFrame *)` | Matching | 95.83% | 96 |
| `cDynamicColourEmitter::Allocate` | Matching | 95.77% | 104 |
| `cBaseClass_DynamicEmitter::~cBaseClass_DynamicEmitter(void)` | Matching | 95.45% | 88 |
| `cStaticEmitter::writeToReplayFrame(cBxReplayFrame *)` | Matching | 95.00% | 80 |
| `cDynamicColourEmitter::~cDynamicColourEmitter(void)` | Matching | 95.00% | 80 |
| `cDynamicColourEmitter::purge(bool)` | Matching | 95.00% | 80 |
| `cDynamicColourEmitter::cDynamicColourEmitter(void)` | Matching | 93.75% | 64 |
| `cStaticEmitter::render(tBoundBox const &, t4Vector const &)` | Matching | 92.86% | 56 |
| `tParticleEmitter::setSize(float, float, float)` | Matching | 90.00% | 40 |
| `tParticleEmitter::stopMotion` | Matching | 83.33% | 24 |
| `tParticleEmitter::stepContinous(float)` | Partial | 75.56% | 216 |

### `render/playerlights`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPlayerLights::Clear` | Matching | 93.75% | 64 |

### `render/ps2bezierman`

4 matching, 0 partial, 15 not started (19 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2BezierMan::Purge` | Matching | 100.00% | 96 |
| `func_0038D660()` | Matching | 100.00% | 8 |
| `cPS2BezierMan::Reset` | Matching | 87.50% | 32 |
| `cPS2BezierMan::ClearPatches` | Matching | 83.33% | 24 |

### `render/ps2graphicsman`

41 matching, 4 partial, 103 not started (148 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2GraphicsMan::SetDisplayMode(int, int, int, int, int, int)` | Matching | 100.00% | 88 |
| `cPS2GraphicsMan::SetDTV(bool)` | Matching | 100.00% | 64 |
| `cPS2GraphicsMan::GetViewportFOV` | Matching | 100.00% | 24 |
| `cPS2GraphicsMan::GetViewportPerspective(float &, float &, float &)` | Matching | 100.00% | 48 |
| `cPS2GraphicsMan::SetTVDisplayFormat(tTVDisplayFormat const &)` | Matching | 100.00% | 48 |
| `cPS2GraphicsMan::SetScreenBrightness(float)` | Matching | 100.00% | 80 |
| `cPS2GraphicsMan::InitTextures(int)` | Matching | 100.00% | 72 |
| `cPS2GraphicsMan::PlatformPurgeTextures` | Matching | 100.00% | 112 |
| `cPS2GraphicsMan::AddTexture(char const *, char const *, unsigned int, unsigned int, unsigned int, int, int, char const *, eGMTexLockType, bool, int)` | Matching | 100.00% | 88 |
| `cPS2GraphicsMan::RemoveTexture(int)` | Matching | 100.00% | 64 |
| `cPS2GraphicsMan::AddProjectiveTexture(t4Vector const &, t4Matrix const &, t4Matrix const &, float, int)` | Matching | 100.00% | 168 |
| `cPS2GraphicsMan::GetTextureWidth(int)` | Matching | 100.00% | 48 |
| `cPS2GraphicsMan::GetTextureHeight(int)` | Matching | 100.00% | 48 |
| `cPS2GraphicsMan::func_00382688` | Matching | 100.00% | 88 |
| `cPS2GraphicsMan::SetScreenClearColour(tRGB const &)` | Matching | 100.00% | 128 |
| `cPS2GraphicsMan::func_00389118` | Matching | 100.00% | 72 |
| `cGridMesh::~cGridMesh(void)` | Matching | 99.17% | 48 |
| `cPS2GridMesh::func_00385A38(short *, int, t3Vector const &)` | Partial | 97.69% | 104 |
| `cLineBuilder::func_00384DC0` | Matching | 97.22% | 144 |
| `cLineBuilder::func_003850A8(tUnknownLineVertex const &, t4Vector const &)` | Matching | 97.22% | 144 |
| `cPS2GraphicsMan::GetViewportWindow` | Matching | 96.88% | 128 |
| `cPS2GraphicsMan::RemoveScreenGrabTexture(tScreenGrabHandle &)` | Matching | 96.15% | 104 |
| `cPS2GraphicsMan::func_003825F8` | Matching | 95.45% | 88 |
| `cPS2GraphicsMan::GetScreenBrightness` | Matching | 95.00% | 80 |
| `cPS2GraphicsMan::func_003826E0` | Matching | 95.00% | 80 |
| `cPS2GridMesh::~cPS2GridMesh(void)` | Matching | 95.00% | 88 |
| `cPS2GraphicsMan::CreateScreenGrabTexture(tScreenGrabHandle &, unsigned int, unsigned int)` | Matching | 94.44% | 72 |
| `cPS2GridMesh::func_00385BA0(short *, int, t2Vector const &)` | Matching | 93.75% | 64 |
| `cPS2GraphicsMan::IsValidTexture(int)` | Matching | 92.86% | 56 |
| `func_003825C0(int, void *, void *)` | Matching | 92.86% | 56 |
| `func_00382650(int, void *, void *)` | Matching | 92.86% | 56 |
| `cPS2GraphicsMan::SetNewTextureData(int, char const *, unsigned int, unsigned int, unsigned int, int, int, char const *, bool)` | Matching | 91.67% | 48 |
| `cPS2GraphicsMan::func_0037C808` | Matching | 90.00% | 40 |
| `cLineBuilder::cLineBuilder(unsigned long *&)` | Matching | 90.00% | 40 |
| `cPS2GraphicsMan::SetTVDisplayFormat(GMDisplayFormat)` | Partial | 88.75% | 144 |
| `cPS2GraphicsMan::SetTextureMemType(int)` | Matching | 87.50% | 32 |
| `cPS2GraphicsMan::func_0037D090(int, int, int, int, int)` | Matching | 87.50% | 32 |
| `cPS2GraphicsMan::AddLockedFrameTexture(int, int, int)` | Matching | 87.50% | 32 |
| `cPS2GraphicsMan::func_00382740` | Matching | 87.50% | 32 |
| `cPS2GraphicsMan::func_00386CF0` | Matching | 87.50% | 32 |
| `cPS2GraphicsMan::GetDisplayModeName(int)` | Matching | 83.33% | 24 |
| `cLineBuilder::func_00384FD0(tUnknownLineVertex const &, t4Vector const &)` | Partial | 81.65% | 216 |
| `cPS2GraphicsMan::SetDisplayMode(int)` | Partial | 79.00% | 160 |
| `cPS2GraphicsMan::func_00382730` | Matching | 75.00% | 16 |
| `cPS2GraphicsMan::func_003866E0(int, int)` | Matching | 75.00% | 16 |

### `render/ps2lightman`

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2LightMan::GetLightObj(int)` | Matching | 100.00% | 16 |
| `cPS2LightMan::Purge` | Matching | 100.00% | 40 |
| `cPS2LightMan::Init(int)` | Matching | 99.50% | 80 |

### `render/ps2scratchpad`

0 matching, 0 partial, 4 not started (4 total)

### `render/screentint`

5 matching, 0 partial, 0 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cScreenTint::LightningRedColour` | Matching | 99.50% | 16 |
| `cScreenTint::LightningGreenColour` | Matching | 99.50% | 16 |
| `cScreenTint::LightningBlueColour` | Matching | 99.50% | 16 |
| `cScreenTint::Fill(float)` | Matching | 99.25% | 16 |
| `cScreenTint::Colour` | Matching | 95.32% | 88 |

### `replay/frame`

28 matching, 0 partial, 6 not started (34 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cReplayFrame::clearFrame` | Matching | 100.00% | 80 |
| `cReplayFrame::loadFrame(char **)` | Matching | 100.00% | 184 |
| `cReplayFrame::setRanking(int, int)` | Matching | 100.00% | 16 |
| `cReplay::saveReplayFrame(tReplayFrameType)` | Matching | 100.00% | 112 |
| `cReplay::saveFrame(cReplayFrame *, tReplayFrameType)` | Matching | 100.00% | 72 |
| `cReplayFrameList::reset` | Matching | 100.00% | 16 |
| `cReplayFrameList::addFrame(cReplayFrame *)` | Matching | 100.00% | 56 |
| `cReplayFrameList::remFrame(cReplayFrame *)` | Matching | 100.00% | 104 |
| `cReplayFrameList::findFrame(int) const` | Matching | 100.00% | 64 |
| `cReplayHighlight::end` | Matching | 100.00% | 8 |
| `cReplayHighlight::setRanking(tRiderStats const *, bool)` | Matching | 100.00% | 168 |
| `cReplay::saveDeadBucket(cReplayFramePtr *)` | Matching | 99.98% | 256 |
| `cReplay::restoreBucket(int, cReplayFramePtr *)` | Matching | 99.97% | 152 |
| `cReplay::saveFrame(cReplayFramePtr *)` | Matching | 99.90% | 368 |
| `cReplay::restoreFrame(cReplayFramePtr *)` | Matching | 99.89% | 464 |
| `cReplayHighlight::begin(cReplayFrame *, tRiderStats const *)` | Matching | 98.57% | 280 |
| `cReplay::saveBucket(cReplayFramePtr *, int)` | Matching | 98.42% | 256 |
| `cReplay::restoreDeadBucket(cReplayFramePtr *)` | Matching | 98.32% | 264 |
| `cReplay::applyBucket(int)` | Matching | 96.84% | 128 |
| `cReplay::restoreReplayFrame(cReplayFrame *)` | Matching | 94.44% | 72 |
| `cReplayFrame::cReplayFrame(void)` | Matching | 93.75% | 64 |
| `cReplayHighlight::cancel` | Matching | 92.86% | 56 |
| `cReplayFrameList::remTail` | Matching | 91.67% | 48 |
| `cReplayFramePtr::cReplayFramePtr(void)` | Matching | 90.00% | 40 |
| `cReplay::addReplayFrame(cReplayFrame *)` | Matching | 87.50% | 32 |
| `cReplay::restoreFrame(cReplayFrame *)` | Matching | 87.50% | 32 |
| `cReplay::findFrame(int)` | Matching | 87.50% | 32 |
| `cReplayFrameList::cReplayFrameList(void)` | Matching | 83.33% | 24 |

### `replay/frameptr`

11 matching, 0 partial, 4 not started (15 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cReplayFramePtr::initBlock(int)` | Matching | 100.00% | 72 |
| `cReplayFramePtr::setBlock(char *, int)` | Matching | 100.00% | 24 |
| `cReplayFramePtr::writeRewind` | Matching | 100.00% | 16 |
| `cReplayFramePtr::peekObjNodeType` | Matching | 100.00% | 80 |
| `cReplayFramePtr::putFrameBlock(bool)` | Matching | 100.00% | 8 |
| `cReplayFramePtr::getFrameBlock(bool)` | Matching | 100.00% | 8 |
| `cReplayFramePtr::loadBlock(char **, tFramePtrSave *)` | Matching | 97.22% | 144 |
| `cReplayFramePtr::write(char const *, int)` | Matching | 95.00% | 80 |
| `cReplayFramePtr::purgeBlock` | Matching | 94.44% | 72 |
| `cReplayFramePtr::read(char *, int)` | Matching | 94.44% | 72 |
| `cReplayFramePtr::readRewind` | Matching | 75.00% | 16 |

### `replay/playbackman`

14 matching, 0 partial, 6 not started (20 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPlaybackMan::~cPlaybackMan(void)` | Matching | 100.00% | 112 |
| `cPlaybackMan::update` | Matching | 100.00% | 240 |
| `cPlaybackMan::initLocation(char const *)` | Matching | 100.00% | 432 |
| `cPlaybackMan::restart` | Matching | 100.00% | 104 |
| `cPlaybackMan::reset` | Matching | 100.00% | 8 |
| `cPlaybackMan::startPreview` | Matching | 100.00% | 216 |
| `cPlaybackMan::stopPerform` | Matching | 100.00% | 40 |
| `cPlaybackMan::stop` | Matching | 100.00% | 88 |
| `cPlaybackMan::isPauseAI` | Matching | 99.98% | 408 |
| `cPlaybackMan::purgeLocation` | Matching | 98.44% | 256 |
| `cPlaybackMan::cPlaybackMan(int)` | Matching | 98.38% | 304 |
| `cPlaybackMan::stopPreview` | Matching | 96.67% | 120 |
| `cPlaybackMan::saveFrame` | Matching | 95.83% | 96 |
| `cPlaybackMan::restoreFrame` | Matching | 91.67% | 48 |

### `replay/replay`

47 matching, 2 partial, 6 not started (55 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cReplay::cReplay(void)` | Matching | 100.00% | 208 |
| `cReplay::frameSync` | Matching | 100.00% | 8 |
| `cReplay::setReplayState(tReplayState)` | Matching | 100.00% | 8 |
| `cReplay::setReplayPadNum(int)` | Matching | 100.00% | 8 |
| `cReplay::removeCache(cReplayCache *)` | Matching | 100.00% | 88 |
| `cReplay::freeReplayFrame(cReplayFrame *)` | Matching | 100.00% | 72 |
| `cReplay::rewind(cReplayFrame *)` | Matching | 100.00% | 128 |
| `cReplay::beginMarkInstantReplay(tRiderStats const *)` | Matching | 100.00% | 8 |
| `cReplay::startInstantReplay` | Matching | 100.00% | 24 |
| `cReplay::startAutoReplay` | Matching | 100.00% | 56 |
| `cReplay::stopAutoReplay` | Matching | 100.00% | 64 |
| `cReplay::eventJump(int, tRiderStats const &)` | Matching | 100.00% | 144 |
| `cReplay::eventLand(int, tRiderStats const &)` | Matching | 100.00% | 128 |
| `cReplay::eventWipeout(int, tRiderStats const &)` | Matching | 100.00% | 128 |
| `cReplay::eventReset(int)` | Matching | 100.00% | 104 |
| `cReplay::eventChapter(int, int)` | Matching | 100.00% | 216 |
| `cReplay::beginMarkHighlight(int, tRiderStats const *)` | Matching | 100.00% | 80 |
| `cReplay::countHighlights(int, bool) const` | Matching | 100.00% | 104 |
| `cReplay::maxHighlights(bool) const` | Matching | 100.00% | 24 |
| `cReplay::compareHighlights(int, cReplayFrame *, bool) const` | Matching | 100.00% | 144 |
| `cReplay::endMarkHighlight(int, tRiderStats const *, bool)` | Matching | 100.00% | 248 |
| `cReplay::cancelMarkHighlight(int)` | Matching | 100.00% | 56 |
| `cReplay::updateInput(bool)` | Matching | 99.98% | 712 |
| `cReplay::eventWScript(int, int)` | Matching | 99.98% | 216 |
| `cReplay::setupGameCamerasOnExitReplay` | Matching | 99.97% | 144 |
| `cReplay::endMarkInstantReplay(tRiderStats const *, bool)` | Matching | 99.97% | 120 |
| `cReplay::updateCameraSelect` | Matching | 99.96% | 272 |
| `cReplay::setupGameCamerasOnExitInstantReplay` | Matching | 99.93% | 56 |
| `cReplay::addCache` | Matching | 99.62% | 104 |
| `cReplay::reset` | Partial | 99.12% | 512 |
| `cReplay::stepFrame(bool)` | Matching | 98.77% | 328 |
| `cReplay::~cReplay(void)` | Matching | 98.39% | 248 |
| `cReplay::startReplay(cReplayFrame *, bool, bool)` | Matching | 98.21% | 224 |
| `cReplay::stopReplay` | Matching | 98.08% | 208 |
| `cReplay::cancelMarkInstantReplay` | Partial | 97.83% | 48 |
| `findPlayerId(int)` | Matching | 97.68% | 176 |
| `cReplay::init` | Matching | 97.62% | 168 |
| `cReplay::freeOneReplayFrame` | Matching | 97.37% | 152 |
| `cReplay::setCurrentReplayCamera` | Matching | 97.19% | 144 |
| `cReplay::purge` | Matching | 96.43% | 112 |
| `cReplay::allocReplayFrame` | Matching | 96.43% | 112 |
| `cReplay::isPauseAI(void) const` | Matching | 96.33% | 120 |
| `cReplay::pushReplaySaveFrame` | Matching | 95.45% | 88 |
| `cReplay::setupInstantReplayCameras` | Matching | 95.00% | 80 |
| `cReplay::popReplaySaveFrame` | Matching | 94.44% | 72 |
| `cReplay::cycleReplayCameraAlgorithm` | Matching | 93.75% | 64 |
| `cReplay::startRace` | Matching | 93.75% | 64 |
| `cReplay::setupReplayCameras` | Matching | 92.86% | 56 |
| `cReplay::endReplay` | Matching | 90.00% | 40 |

### `replay/replaycache`

10 matching, 0 partial, 1 not started (11 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cReplayCache::cReplayCache(void)` | Matching | 100.00% | 72 |
| `cReplayCache::purge` | Matching | 100.00% | 56 |
| `cReplayCache::reset` | Matching | 100.00% | 16 |
| `cReplayCache::getControlCmd(tControlCmd &)` | Matching | 100.00% | 184 |
| `cReplayCache::updateControlCmd(tControlCmd &)` | Matching | 99.98% | 176 |
| `cReplayCache::addControlCmd(tControlCmd const &)` | Matching | 98.21% | 224 |
| `cReplayCache::load(char **)` | Matching | 97.22% | 144 |
| `cReplayCache::addCmdFrame(tControlCmd const &)` | Matching | 97.03% | 136 |
| `cReplayCache::moveTo(unsigned int)` | Matching | 96.88% | 128 |
| `cReplayCache::~cReplayCache(void)` | Matching | 94.44% | 72 |

### `replay/replaysaveload`

22 matching, 0 partial, 7 not started (29 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cReplay::writeBuffered` | Matching | 100.00% | 152 |
| `cReplay::writeHeader` | Matching | 100.00% | 56 |
| `cReplay::writeFramesStart` | Matching | 100.00% | 56 |
| `cReplay::writeFrames` | Matching | 100.00% | 352 |
| `cReplay::writeInputStart` | Matching | 100.00% | 48 |
| `cReplay::writeCheckSumStart` | Matching | 100.00% | 24 |
| `cReplayFramePtr::func_00272210` | Matching | 100.00% | 8 |
| `cReplayFramePtr::func_00272238` | Matching | 100.00% | 8 |
| `cReplayFramePtr::func_00272240` | Matching | 100.00% | 8 |
| `cReplay::writeHeaderStart` | Matching | 99.97% | 152 |
| `cReplay::getSaveData(tReplayMemCardBlock **, int &)` | Matching | 98.85% | 384 |
| `cReplay::load(char *)` | Matching | 98.80% | 336 |
| `cReplay::writeInput` | Matching | 98.53% | 272 |
| `cReplay::writePadStart` | Matching | 96.15% | 104 |
| `cReplay::writePad` | Matching | 96.15% | 104 |
| `cReplay::writeSetup(char *, int)` | Matching | 95.00% | 80 |
| `cReplay::writeFrameCount` | Matching | 95.00% | 80 |
| `cReplay::writeCheckSum` | Matching | 95.00% | 80 |
| `func_002718A8(const char*, ...)` | Matching | 93.75% | 64 |
| `cReplayHighlight::reset` | Matching | 92.86% | 56 |
| `cReplayFramePtr::getReadPos(tFramePos &)` | Matching | 75.00% | 16 |
| `cReplayFramePtr::setReadPos(tFramePos const &)` | Matching | 75.00% | 16 |

### `sce/crt0`

0 matching, 0 partial, 4 not started (4 total)

### `sce/libcdvd/cdvd005`

0 matching, 0 partial, 1 not started (1 total)

### `sce/libcdvd/cdvd009`

0 matching, 0 partial, 1 not started (1 total)

### `sce/libcdvd/cdvd015`

0 matching, 0 partial, 1 not started (1 total)

### `sce/libcdvd/cdvd035`

0 matching, 0 partial, 1 not started (1 total)

### `sce/libcdvd/cdvd039`

0 matching, 0 partial, 1 not started (1 total)

### `sce/libcdvd/cdvd046`

0 matching, 0 partial, 1 not started (1 total)

### `sce/libdev/devvif0`

0 matching, 0 partial, 8 not started (8 total)

### `sce/libdma/libdma`

0 matching, 0 partial, 19 not started (19 total)

### `sce/libgraph/graph001`

0 matching, 0 partial, 2 not started (2 total)

### `sce/libgraph/graph002`

0 matching, 0 partial, 1 not started (1 total)

### `sce/libgraph/graph012`

0 matching, 0 partial, 1 not started (1 total)

### `sce/libipu/ipuinit`

0 matching, 0 partial, 2 not started (2 total)

### `sce/libipu/libipu`

0 matching, 0 partial, 5 not started (5 total)

### `sce/libkernl/alarm`

0 matching, 0 partial, 5 not started (5 total)

### `sce/libkernl/cache`

0 matching, 0 partial, 6 not started (6 total)

### `sce/libkernl/deci2`

0 matching, 0 partial, 10 not started (10 total)

### `sce/libkernl/diei`

0 matching, 0 partial, 2 not started (2 total)

### `sce/libkernl/eeloadfile`

0 matching, 0 partial, 18 not started (18 total)

### `sce/libkernl/exit`

0 matching, 0 partial, 9 not started (9 total)

### `sce/libkernl/glue`

0 matching, 0 partial, 16 not started (16 total)

### `sce/libkernl/initsys`

0 matching, 0 partial, 9 not started (9 total)

### `sce/libkernl/intr`

0 matching, 0 partial, 9 not started (9 total)

### `sce/libkernl/iopheap`

0 matching, 0 partial, 11 not started (11 total)

### `sce/libkernl/iopreset`

0 matching, 0 partial, 4 not started (4 total)

### `sce/libkernl/klib`

0 matching, 0 partial, 138 not started (138 total)

### `sce/libkernl/kprintf`

0 matching, 0 partial, 8 not started (8 total)

### `sce/libkernl/libosd`

0 matching, 0 partial, 6 not started (6 total)

### `sce/libkernl/sifcmd`

0 matching, 0 partial, 17 not started (17 total)

### `sce/libkernl/thread`

0 matching, 0 partial, 5 not started (5 total)

### `sce/libkernl/tlbfunc`

0 matching, 0 partial, 19 not started (19 total)

### `sce/libkernl/tlbtrap`

0 matching, 0 partial, 3 not started (3 total)

### `sce/libkernl/tty`

0 matching, 0 partial, 7 not started (7 total)

### `sce/libmpeg/alalc`

0 matching, 0 partial, 5 not started (5 total)

### `sce/libmpeg/defhandler`

0 matching, 0 partial, 2 not started (2 total)

### `sce/libmpeg/init`

0 matching, 0 partial, 19 not started (19 total)

### `sce/libmrpc/msifrpc`

0 matching, 0 partial, 9 not started (9 total)

### `sce/libscf/libscf`

0 matching, 0 partial, 21 not started (21 total)

### `scripter/bxscriptengine`

31 matching, 0 partial, 9 not started (40 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBXScriptEngine::PurgeBXEngine` | Matching | 100.00% | 144 |
| `cBXScriptEngine::AttachScript(void *, int)` | Matching | 100.00% | 40 |
| `cBXScriptEngine::DetachScript(int)` | Matching | 100.00% | 40 |
| `cBXScriptEngine::StopScript(int)` | Matching | 100.00% | 88 |
| `cBXScriptEngine::ForcePlayUpdate(int)` | Matching | 100.00% | 72 |
| `cBXScriptEngine::PauseScript(int)` | Matching | 100.00% | 72 |
| `cBXScriptEngine::ResumeScript(int)` | Matching | 100.00% | 112 |
| `cBXScriptEngine::GetRequestScriptIndex(int)` | Matching | 100.00% | 64 |
| `cBXScriptEngine::ResetInstVars` | Matching | 100.00% | 80 |
| `cBXScriptEngine::OnInSeqRemoteScriptPlayerReady(cScriptPlayerMain *)` | Matching | 100.00% | 72 |
| `cBXScriptEngine::GetRequestPlayerByReqHandle(int)` | Matching | 100.00% | 40 |
| `cBXScriptEngine::CreateNewRequest(eScriptRequestType)` | Matching | 100.00% | 80 |
| `cBXScriptEngine::ResetRequest(tScriptRequestInfo *)` | Matching | 100.00% | 40 |
| `cBXScriptEngine::ReleaseRequest(int)` | Matching | 99.88% | 344 |
| `cBXScriptEngine::SetupBXEngine(int, int, int)` | Matching | 99.50% | 240 |
| `cBXScriptEngine::~cBXScriptEngine(void)` | Matching | 99.05% | 88 |
| `cBXScriptEngine::RequestAnimationScript(int, void *)` | Matching | 98.44% | 256 |
| `cBXScriptEngine::UpdatePendingRequestState(tScriptRequestInfo *)` | Matching | 98.00% | 200 |
| `cBXScriptEngine::OnInSeqRequestEntityCommInterface(cScriptPlayerEntity *, int)` | Matching | 97.92% | 192 |
| `cBXScriptEngine::PlayScript(int, bool, bool)` | Matching | 97.37% | 152 |
| `cBXScriptEngine::Update` | Matching | 97.25% | 160 |
| `cBXScriptEngine::IsRequestPlaybackEnding(int)` | Matching | 96.88% | 128 |
| `cBXScriptEngine::OnInSeqStop(cScriptPlayerMain *)` | Matching | 96.15% | 104 |
| `cBXScriptEngine::StopScriptAll` | Matching | 95.83% | 96 |
| `cBXScriptEngine::ReleaseRequestAll` | Matching | 95.83% | 96 |
| `cBXScriptEngine::GetRequestState(int)` | Matching | 95.83% | 96 |
| `cBXScriptEngine::OnInSeqRemoteScriptPlayerDiscard(cScriptPlayerMain *)` | Matching | 90.00% | 40 |
| `cBXScriptEngine::GetRequestPlayerByPlayerID(int)` | Matching | 87.50% | 32 |
| `cBXScriptEngine::GetRequest(int)` | Matching | 87.50% | 32 |
| `cBXScriptEngine::GetRequestUserData(cScriptPlayerMain *)` | Matching | 75.00% | 16 |
| `cBXScriptEngine::GetRequestHandleFromPlayer(cScriptPlayerMain *)` | Matching | 75.00% | 16 |

### `scripter/datamanager`

7 matching, 0 partial, 3 not started (10 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cDataManager::DetachData(void *)` | Matching | 100.00% | 232 |
| `cDataManager::AttachDataFromBigfile(void *, tDataInstanceInfo *)` | Matching | 100.00% | 312 |
| `cDataManager::GetEmptyInstance` | Matching | 100.00% | 24 |
| `cDataManager::cDataManager(int, int)` | Matching | 99.74% | 152 |
| `cDataManager::AttachData(char const *, void *, int)` | Matching | 98.44% | 256 |
| `cDataManager::~cDataManager(void)` | Matching | 95.83% | 96 |
| `cDataManager::AddToEmptyInstanceList(tDataInstanceInfo *)` | Matching | 90.00% | 40 |

### `scripter/scanimmgr`

8 matching, 0 partial, 0 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cScriptAnimBankManager::GetEmptyBankInfo` | Matching | 100.00% | 56 |
| `cScriptAnimBankManager::LinkBank(int, char *)` | Matching | 99.75% | 336 |
| `cScriptAnimBankManager::cScriptAnimBankManager(int, int, int)` | Matching | 98.04% | 224 |
| `cScriptAnimBankManager::UnlinkBank(tScriptAnimBankInfo *)` | Matching | 97.19% | 144 |
| `cScriptAnimBankManager::UnlinkBanksAll` | Matching | 96.88% | 128 |
| `cScriptAnimBankManager::~cScriptAnimBankManager(void)` | Matching | 96.15% | 104 |
| `cScriptAnimBankManager::UnlinkBank(int)` | Matching | 94.44% | 72 |
| `cScriptAnimBankManager::GetBankInfo(int)` | Matching | 94.44% | 72 |

### `scripter/scriptdbobject`

18 matching, 1 partial, 0 not started (19 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cScriptDatabaseObject::AddObject(cScriptObject *)` | Matching | 100.00% | 224 |
| `cScriptDatabaseObject::RemoveObjectAll` | Matching | 100.00% | 112 |
| `cScriptDatabaseObject::IsObjInUseByPlayer(int, int)` | Matching | 100.00% | 184 |
| `cScriptDatabaseObject::GetPlayerIDByEntity(cScriptEntity *)` | Matching | 100.00% | 48 |
| `cScriptDatabaseObject::GetObject(int)` | Matching | 100.00% | 16 |
| `cScriptDatabaseObject::RemoveEntity(cScriptEntity *)` | Matching | 100.00% | 112 |
| `cScriptDatabaseObject::MarkEntityAsFree(cScriptEntity *)` | Matching | 100.00% | 160 |
| `cScriptDatabaseObject::MarkEntityAsReserved(cScriptEntity *, int)` | Matching | 100.00% | 24 |
| `cScriptDatabaseObject::cScriptDatabaseObject(void)` | Matching | 99.97% | 136 |
| `cScriptDatabaseObject::~cScriptDatabaseObject(void)` | Matching | 99.95% | 80 |
| `cScriptDatabaseObject::GetDatabaseObject` | Matching | 99.50% | 8 |
| `cScriptDatabaseObject::RemoveObject(int)` | Matching | 98.00% | 200 |
| `cScriptDatabaseObject::MarkObjectAsReserved(int, int)` | Matching | 97.73% | 176 |
| `cScriptDatabaseObject::MarkObjectAsUnreserved(int)` | Matching | 97.50% | 160 |
| `cScriptDatabaseObject::MarkEntityAsUsed(cScriptEntity *, int)` | Matching | 97.50% | 160 |
| `cScriptDatabaseObject::AddEntity(int, cScriptEntity *)` | Matching | 95.83% | 96 |
| `cScriptDatabaseObject::GetAvailableEntities(int, cScriptEntity **, int)` | Partial | 88.39% | 112 |
| `cScriptDatabaseObject::IsEntityInUseByPlayer(int, int)` | Matching | 87.50% | 32 |
| `cScriptDatabaseObject::MarkEntityAsUnreserved(cScriptEntity *)` | Matching | 87.50% | 32 |

### `scripter/scriptentity`

7 matching, 0 partial, 0 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cScriptEntity::DetachEntity` | Matching | 100.00% | 40 |
| `cScriptEntity::OnInSeqLock(cScriptPlayerEntity *, int)` | Matching | 100.00% | 72 |
| `cScriptEntity::PauseEntityScript` | Matching | 100.00% | 40 |
| `cScriptEntity::ResumeEntityScript` | Matching | 100.00% | 40 |
| `cScriptEntity::cScriptEntity(void)` | Matching | 98.75% | 32 |
| `cScriptEntity::OnInSeqRelease(cScriptPlayerEntity *, int)` | Matching | 92.86% | 56 |
| `cScriptEntity::IsPlaying` | Matching | 75.00% | 16 |

### `scripter/scriptentitycam`

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cScriptEntityCamera::cScriptEntityCamera(void)` | Matching | 100.00% | 64 |
| `cScriptEntityCamera::OnInSeqLock(cScriptPlayerEntity *, int)` | Matching | 100.00% | 184 |
| `cScriptEntityCamera::OnInSeqRelease(cScriptPlayerEntity *, int)` | Matching | 91.67% | 48 |

### `scripter/scriptobj`

8 matching, 0 partial, 0 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cScriptObject::InitScriptObject` | Matching | 100.00% | 64 |
| `cScriptObject::OnStartObjectUse(int)` | Matching | 100.00% | 16 |
| `cScriptObject::OnEndObjectUse(int)` | Matching | 100.00% | 16 |
| `cScriptObject::PauseObjScript` | Matching | 97.06% | 136 |
| `cScriptObject::ResumeObjScript` | Matching | 97.06% | 136 |
| `cScriptObject::~cScriptObject(void)` | Matching | 96.43% | 112 |
| `cScriptObject::DeInitScriptObject` | Matching | 94.44% | 72 |
| `cScriptObject::cScriptObject(int)` | Matching | 90.00% | 40 |

### `scripter/scriptobjcam`

9 matching, 0 partial, 1 not started (10 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cScriptObjCamera::SetCameraManager(cScriptObjCameraManager *)` | Matching | 100.00% | 8 |
| `cScriptObjCamera::SetCameraEntity(cScriptEntityCamera *)` | Matching | 100.00% | 256 |
| `cScriptObjCamera::SetCameraWeight(float)` | Matching | 100.00% | 8 |
| `cScriptObjCamera::OnStartObjectUse(int)` | Matching | 99.94% | 136 |
| `cScriptObjCamera::cScriptObjCamera(int)` | Matching | 97.37% | 152 |
| `cScriptObjCamera::OnEndObjectUse(int)` | Matching | 97.34% | 152 |
| `cScriptObjCamera::IsInUseByPlayer(int)` | Matching | 95.83% | 96 |
| `cScriptObjCamera::PauseObjScript` | Matching | 91.67% | 48 |
| `cScriptObjCamera::ResumeObjScript` | Matching | 91.67% | 48 |

### `scripter/scriptobjcammgr`

16 matching, 0 partial, 1 not started (17 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cScriptObjCameraManager::SetViewIndex(int)` | Matching | 100.00% | 8 |
| `cScriptObjCameraManager::GetNumScriptEntities` | Matching | 100.00% | 8 |
| `cScriptObjCameraManager::GetScriptEntity(int)` | Matching | 100.00% | 32 |
| `cScriptObjCameraManager::OnInSeqKeyEvent(cScriptPlayerEntity *, int, float, int)` | Matching | 100.00% | 424 |
| `cScriptObjCameraManager::GetCameraObjectByTrack(int)` | Matching | 100.00% | 40 |
| `cScriptObjCameraManager::OnStartObjectUse(int)` | Matching | 99.92% | 144 |
| `cScriptObjCameraManager::cScriptObjCameraManager(void)` | Matching | 99.66% | 232 |
| `cScriptObjCameraManager::DoCameraTransition(tSSXFrameCameraManager *, float)` | Matching | 99.25% | 536 |
| `cScriptObjCameraManager::SetupCameraObject(int, int)` | Matching | 98.94% | 376 |
| `cScriptObjCameraManager::RemoveCameraObject(cScriptObjCamera *)` | Matching | 98.39% | 248 |
| `cScriptObjCameraManager::OnEndObjectUse(int)` | Matching | 98.37% | 248 |
| `cScriptObjCameraManager::SetTransitionObject(cScriptObjTransition *)` | Matching | 97.22% | 144 |
| `cScriptObjCameraManager::ResetScriptManagementVars` | Matching | 96.63% | 120 |
| `cScriptObjCameraManager::Update` | Matching | 95.79% | 96 |
| `cScriptObjCameraManager::AddCameraObject(cScriptObjCamera *)` | Matching | 95.45% | 88 |
| `cScriptObjCameraManager::IsMatchingEntity(cScriptPlayerEntity *, int)` | Matching | 94.95% | 80 |

### `scripter/scriptobjevent`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cScriptObjEvent::~cScriptObjEvent(void)` | Matching | 0.00% | 104 |

### `scripter/scriptobjgs`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cScriptObjGS::~cScriptObjGS(void)` | Matching | 0.00% | 104 |

### `scripter/scriptobjrider`

2 matching, 0 partial, 1 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cScriptObjRider::OnEndObjectUse(int)` | Matching | 100.00% | 104 |
| `cScriptObjRider::cScriptObjRider(void)` | Matching | 97.22% | 144 |

### `scripter/scriptobjtransition`

6 matching, 0 partial, 0 not started (6 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cScriptObjTransition::cScriptObjTransition(void)` | Matching | 100.00% | 96 |
| `cScriptObjTransition::SetCameraManager(cScriptObjCameraManager *)` | Matching | 100.00% | 8 |
| `cScriptObjTransition::IsInUseByPlayer(int)` | Matching | 100.00% | 16 |
| `cScriptObjTransition::SetTransition(int, eScriptTransition, int, float, float, float, float)` | Matching | 98.60% | 288 |
| `cScriptObjTransition::Update(float)` | Matching | 96.60% | 120 |
| `cScriptObjTransition::SetTransition(int, eScriptTransition, float, float, float, float)` | Matching | 87.50% | 32 |

### `scripter/scsndmgr`

8 matching, 0 partial, 0 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cScriptSoundBankManager::LinkBank(int, char *, int)` | Matching | 100.00% | 144 |
| `cScriptSoundBankManager::UnlinkBank(tScriptSoundBankInfo *)` | Matching | 100.00% | 64 |
| `cScriptSoundBankManager::GetEmptyBankInfo` | Matching | 100.00% | 56 |
| `cScriptSoundBankManager::cScriptSoundBankManager(int, int, int)` | Matching | 97.80% | 200 |
| `cScriptSoundBankManager::UnlinkBanksAll` | Matching | 96.88% | 128 |
| `cScriptSoundBankManager::~cScriptSoundBankManager(void)` | Matching | 96.15% | 104 |
| `cScriptSoundBankManager::UnlinkBank(int)` | Matching | 94.44% | 72 |
| `cScriptSoundBankManager::GetBankInfo(int)` | Matching | 94.44% | 72 |

### `scripter/ssxscriptengine`

164 matching, 3 partial, 5 not started (172 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `tNISList::~tNISList(void)` | Matching | 100.00% | 72 |
| `tNISList::AddByScriptCategory(eSSXScriptCategory, int, bool, int, int, int)` | Matching | 100.00% | 376 |
| `tNISList::ReadyList(tNISList::ePlayOnReady)` | Matching | 100.00% | 280 |
| `tNISList::SkipForward(int, bool)` | Matching | 100.00% | 408 |
| `tNISList::GetVideoCategory(int)` | Matching | 100.00% | 112 |
| `tNISList::GetScriptIndex(int)` | Matching | 100.00% | 144 |
| `tNISList::GetPlayState` | Matching | 100.00% | 208 |
| `tNISList::IsSkipAllowed` | Matching | 100.00% | 96 |
| `tNISList::func_00277248` | Matching | 100.00% | 80 |
| `tNISList::IsPausedPendingNextScript` | Matching | 100.00% | 32 |
| `tNISList::IsInTransition` | Matching | 100.00% | 8 |
| `tNISList::RemoveFromHead(int)` | Matching | 100.00% | 328 |
| `tNISList::WaitOnPendingNextScript` | Matching | 100.00% | 152 |
| `tNISList::PlayNextScriptOnAvailable` | Matching | 100.00% | 56 |
| `tNISList::IsVideo(tNISListEntry *)` | Matching | 100.00% | 16 |
| `tSSXScriptBankInfo::Clear` | Matching | 100.00% | 24 |
| `cSSXScriptEngine::DeInitOnce` | Matching | 100.00% | 80 |
| `cSSXScriptEngine::Purge` | Matching | 100.00% | 384 |
| `cSSXScriptEngine::Init` | Matching | 100.00% | 8 |
| `cSSXScriptEngine::DeInit` | Matching | 100.00% | 8 |
| `cSSXScriptEngine::DisallowNISListSkip(int)` | Matching | 100.00% | 8 |
| `cSSXScriptEngine::func_00278E20(eNISList, int, int)` | Matching | 100.00% | 48 |
| `cSSXScriptEngine::AddToNISListByScriptCategory(eNISList, eSSXScriptCategory, int, bool, int, int, int)` | Matching | 100.00% | 64 |
| `cSSXScriptEngine::SkipNISListScripts(eNISList, int, bool)` | Matching | 100.00% | 48 |
| `cSSXScriptEngine::ResetNISList(eNISList)` | Matching | 100.00% | 88 |
| `cSSXScriptEngine::GetNISListPlayState(eNISList)` | Matching | 100.00% | 40 |
| `cSSXScriptEngine::GetNISListLength(eNISList)` | Matching | 100.00% | 40 |
| `cSSXScriptEngine::func_00279270(eNISList)` | Matching | 100.00% | 40 |
| `cSSXScriptEngine::func_002793F8(eNISList, bool)` | Matching | 100.00% | 48 |
| `cSSXScriptEngine::func_00279428(eNISList)` | Matching | 100.00% | 48 |
| `cSSXScriptEngine::RequestScriptByCategory(eSSXScriptCategory, int, int, int)` | Matching | 100.00% | 168 |
| `cSSXScriptEngine::func_002796B8(unsigned int, int, int, int)` | Matching | 100.00% | 104 |
| `cSSXScriptEngine::SelectScriptFromCategory(eSSXScriptCategory, int, int, int)` | Matching | 100.00% | 40 |
| `cSSXScriptEngine::OnScriptDataReleased(int)` | Matching | 100.00% | 56 |
| `cSSXScriptEngine::OnDetachData(void *, int, void *, void *)` | Matching | 100.00% | 144 |
| `cSSXScriptEngine::OnStartScript(cScriptPlayerMain *, int, void *)` | Matching | 100.00% | 624 |
| `cSSXScriptEngine::AddObject(cScriptObject *)` | Matching | 100.00% | 168 |
| `cSSXScriptEngine::OnInSeqPlay(cScriptPlayerMain *)` | Matching | 100.00% | 112 |
| `cSSXScriptEngine::OnInSeqUpdate(cScriptPlayerMain *, float, float)` | Matching | 100.00% | 120 |
| `cSSXScriptEngine::OnInSeqPlayStopping(cScriptPlayerMain *)` | Matching | 100.00% | 88 |
| `cSSXScriptEngine::OnInSeqStop(cScriptPlayerMain *)` | Matching | 100.00% | 112 |
| `cSSXScriptEngine::ProcessAsyncLoadTrackTableComplete(int)` | Matching | 100.00% | 160 |
| `cSSXScriptEngine::AllocScriptSetupInfo` | Matching | 100.00% | 24 |
| `cSSXScriptEngine::IsBankLoading(int)` | Matching | 100.00% | 64 |
| `cSSXScriptEngine::ClearNISPlayListState` | Matching | 100.00% | 64 |
| `cScriptObjGS::OnInSeqKeyEvent(cScriptPlayerEntity *, int, float, int)` | Matching | 100.00% | 32 |
| `GetSSXScriptHeader(cScriptPlayerMain*)` | Matching | 100.00% | 8 |
| `GetSSXCameraManualHeader(cScriptPlayerEntity*)` | Matching | 100.00% | 8 |
| `func_0027C0C0(const char*, int, int)` | Matching | 100.00% | 48 |
| `GetSSXCameraTargetHeader(cScriptPlayerEntity*)` | Matching | 100.00% | 8 |
| `func_0027C2D0(const char*, int, int)` | Matching | 100.00% | 48 |
| `GetSSXCameraSubjectHeader(cScriptPlayerEntity*)` | Matching | 100.00% | 8 |
| `func_0027C4E0(const char*, int, int)` | Matching | 100.00% | 48 |
| `GetSSXCameraAlgorithmicHeader(cScriptPlayerEntity*)` | Matching | 100.00% | 8 |
| `func_0027C6C8(const char*, int, int)` | Matching | 100.00% | 48 |
| `GetSSXCameraManagerHeader(cScriptPlayerEntity*)` | Matching | 100.00% | 8 |
| `func_0027C8B0(const char*, int, int)` | Matching | 100.00% | 48 |
| `GetSSXActorHeader(cScriptPlayerEntity*)` | Matching | 100.00% | 8 |
| `func_0027C980(const char*, int, int)` | Matching | 100.00% | 48 |
| `tNISList::Update` | Matching | 99.99% | 640 |
| `cSSXScriptEngine::RequestScriptByIndex(int, int, int, int)` | Matching | 99.98% | 232 |
| `tNISList::IsPlayingScriptOwner(cScriptPlayerMain *)` | Matching | 99.97% | 128 |
| `cSSXScriptEngine::FillOrientationFromObjectOrientationInfo(int, t4Vector &, float &, float &, float &, eBESectionID, t4Vector *)` | Matching | 99.97% | 624 |
| `tNISList::DoPause(bool, bool)` | Matching | 99.97% | 464 |
| `tNISList::DoTransitionToNext` | Matching | 99.95% | 648 |
| `cSSXScriptEngine::AttachAnchorDataTable(int, char const *)` | Matching | 99.94% | 72 |
| `cSSXScriptEngine::AppendStartSequence(eNISStartSituation)` | Matching | 99.94% | 360 |
| `tNISList::Play(bool, bool)` | Matching | 99.92% | 808 |
| `cSSXScriptEngine::MakeTransitionObject(int, int)` | Matching | 99.91% | 456 |
| `cSSXScriptEngine::GetTransportWorldSectionID` | Matching | 99.90% | 40 |
| `cSSXScriptEngine::BuildCharacterBitRoleArray(int *, int, int, int)` | Matching | 99.89% | 408 |
| `cSSXScriptEngine::GetBankNumberByDataIdentifier(int, int)` | Partial | 99.83% | 96 |
| `tNISList::Reset(bool)` | Matching | 99.83% | 304 |
| `cSSXScriptEngine::ProcessAsyncLoadScriptBankComplete(int)` | Matching | 99.81% | 216 |
| `cSSXScriptEngine::Load` | Matching | 99.78% | 568 |
| `cSSXScriptEngine::AppendEndEventSequence` | Matching | 99.59% | 1120 |
| `tNISList::OnScriptPlay(int, cScriptPlayerMain *)` | Matching | 99.50% | 80 |
| `cSSXScriptEngine::AsyncLoadTrack` | Matching | 99.50% | 320 |
| `GetSSXActorFrame(cScriptPlayerEntity*, tSSXFrameActor*)` | Matching | 99.22% | 512 |
| `cSSXScriptEngine::FillOrientationFromStartPointInfo(cRider *, t4Vector &, float &, float &, float &)` | Matching | 99.14% | 504 |
| `cSSXScriptEngine::Update` | Matching | 99.10% | 504 |
| `cSSXScriptEngine::~cSSXScriptEngine(void)` | Matching | 99.06% | 344 |
| `GetSSXGameEventFrame(cScriptPlayerEntity*, tSSXFrameGameEvent*)` | Matching | 99.06% | 424 |
| `cSSXScriptEngine::FillOrientationFromRiderOrientationInfo(cRider *, t4Vector &, float &, float &, float &)` | Matching | 99.04% | 448 |
| `cSSXScriptEngine::GetSubjectRider(int, cScriptPlayerMain *)` | Matching | 98.96% | 448 |
| `cSSXScriptEngine::GetScriptFromCategory(eSSXScriptCategory, int, int, int)` | Matching | 98.96% | 424 |
| `tNISList::AddByScriptIndex(int, int, int, int, int)` | Matching | 98.81% | 336 |
| `tNISList::PlayNextScript` | Matching | 98.77% | 328 |
| `cSSXScriptEngine::cSSXScriptEngine(void)` | Matching | 98.62% | 408 |
| `tNISList::GetVideoDBRecord(tNISListEntry *)` | Matching | 98.61% | 288 |
| `tNISList::DoSkip` | Matching | 98.57% | 280 |
| `cSSXScriptEngine::SyncLoadScriptBank(int, char const *, int, int, char *, int)` | Matching | 98.48% | 264 |
| `tNISList::AddByVideoCategory(int, int)` | Matching | 98.39% | 248 |
| `cSSXScriptEngine::InitOnce` | Matching | 98.35% | 248 |
| `cSSXScriptEngine::OnAttachData(char const *, void *, int, void *&, void *&)` | Matching | 98.19% | 288 |
| `tNISList::TransferFromNISList(tNISList *)` | Matching | 98.15% | 216 |
| `cSSXScriptEngine::ForcePlayUpdate(int)` | Matching | 98.00% | 200 |
| `tNISList::func_00277100` | Matching | 97.62% | 168 |
| `cSSXScriptEngine::UpdateLoad` | Matching | 97.62% | 168 |
| `cSSXScriptEngine::RemoveObject(int)` | Matching | 97.62% | 168 |
| `cSSXScriptEngine::PurgeScriptBank(int)` | Matching | 97.62% | 168 |
| `cSSXScriptEngine::AsyncLoadScriptBank(int, char const *, int, int, char *, int)` | Matching | 97.50% | 160 |
| `tNISList::SetupNextScript(int, bool)` | Partial | 97.35% | 328 |
| `cSSXScriptEngine::GetAnchorOrientation(int, cScriptPlayerMain *, t4Vector &, float &, float &, float &)` | Partial | 97.27% | 968 |
| `tNISList::GetScriptPlayer(int)` | Matching | 97.22% | 144 |
| `tNISList::OnScriptUpdate(int, cScriptPlayerMain *, float, float)` | Matching | 97.22% | 144 |
| `cSSXScriptEngine::PlayNISList(eNISList, bool, bool)` | Matching | 97.22% | 144 |
| `cSSXScriptEngine::IsActiveNISSkippable` | Matching | 97.22% | 144 |
| `tNISList::CheckOnLoading` | Matching | 97.06% | 136 |
| `cSSXScriptEngine::IsObjInUseByPlayer(int, int)` | Matching | 97.06% | 136 |
| `cSSXScriptEngine::EndTransportSequence` | Matching | 96.94% | 144 |
| `tNISList::tNISList(void)` | Matching | 96.88% | 128 |
| `cSSXScriptEngine::PurgeTrack` | Matching | 96.88% | 128 |
| `cSSXScriptEngine::PlayRequestScript(int, int, bool, bool)` | Matching | 96.88% | 128 |
| `cSSXScriptEngine::IsInTransportSequence` | Matching | 96.67% | 120 |
| `GetSSXCameraManagerFrame(cScriptPlayerEntity*, tSSXFrameCameraManager*)` | Matching | 96.67% | 120 |
| `GetSSXGameStateManagerFrame(cScriptPlayerEntity*, tSSXFrameGameStateManager*)` | Matching | 96.67% | 120 |
| `tNISList::GetScriptCategory(int)` | Matching | 96.43% | 112 |
| `cSSXScriptEngine::CancelAsyncLoadScriptBank(int, int)` | Matching | 96.43% | 112 |
| `cSSXScriptEngine::AddToNISListByScriptHashID(eNISList, unsigned int, int, int, int, int)` | Matching | 96.15% | 104 |
| `cSSXScriptEngine::OnDataUnavailable(int)` | Matching | 96.00% | 120 |
| `tNISList::OnScriptStopping(int, cScriptPlayerMain *)` | Matching | 95.83% | 96 |
| `cSSXScriptEngine::ResetIdleListAll` | Matching | 95.45% | 88 |
| `tNISList::OnScriptStop(int, cScriptPlayerMain *)` | Matching | 95.00% | 80 |
| `cSSXScriptEngine::ResetNISListAll` | Matching | 95.00% | 80 |
| `cSSXScriptEngine::GetNextAvailableAsyncBankID` | Matching | 95.00% | 80 |
| `cSSXScriptEngine::IsLoadTrackComplete` | Matching | 94.44% | 72 |
| `cSSXScriptEngine::IsPauseMenuAllowed` | Matching | 94.44% | 72 |
| `cSSXScriptEngine::func_00278FF8(eNISList, eNISList)` | Matching | 94.44% | 72 |
| `cSSXScriptEngine::GetNISListState(eNISList)` | Matching | 94.44% | 72 |
| `cSSXScriptEngine::IsActiveNISInTransition` | Matching | 94.44% | 72 |
| `cSSXScriptEngine::IsPlayingNISListPlayer(cScriptPlayerMain *)` | Matching | 94.44% | 72 |
| `cSSXScriptEngine::func_002794E0(eNISList)` | Matching | 94.44% | 72 |
| `cSSXScriptEngine::OnPendingDataCancelled(int)` | Matching | 94.44% | 72 |
| `cScriptObjGS::cScriptObjGS(void)` | Matching | 94.00% | 80 |
| `tNISList::GetState` | Matching | 93.75% | 64 |
| `tNISList::IsPauseMenuAllowed` | Matching | 93.75% | 64 |
| `cSSXScriptEngine::AddToNISListByScriptIndex(eNISList, int, int, int, int, int)` | Matching | 93.75% | 64 |
| `cSSXScriptEngine::func_002793B8(eNISList, eSSXScriptCategory, bool, int, int, int)` | Matching | 93.75% | 64 |
| `cSSXScriptEngine::DetachAnchorDataTable(int)` | Matching | 93.69% | 64 |
| `cSSXScriptEngine::ForceEndScriptsAll` | Matching | 92.86% | 56 |
| `cSSXScriptEngine::Restart` | Matching | 91.67% | 48 |
| `cSSXScriptEngine::func_00278DF0(int)` | Matching | 91.67% | 48 |
| `cSSXScriptEngine::ReadyNISList(eNISList)` | Matching | 91.67% | 48 |
| `cSSXScriptEngine::PauseNISList(eNISList, bool)` | Matching | 91.67% | 48 |
| `cSSXScriptEngine::GetNISListScriptCategory(eNISList, int)` | Matching | 91.67% | 48 |
| `cSSXScriptEngine::GetNISListVideoCategory(eNISList, int)` | Matching | 91.67% | 48 |
| `cSSXScriptEngine::GetNISListScriptIndex(eNISList, int)` | Matching | 91.67% | 48 |
| `cSSXScriptEngine::func_00279458(eNISList)` | Matching | 91.67% | 48 |
| `cSSXScriptEngine::ReleaseScriptSetupInfo(tSSXScriptSetupInfo *)` | Matching | 90.00% | 40 |
| `tNISList::Pause(bool)` | Matching | 87.50% | 32 |
| `tNISList::GetLength` | Matching | 87.50% | 32 |
| `tNISList::IsListFull` | Matching | 87.50% | 32 |
| `cSSXScriptEngine::Render` | Matching | 87.50% | 32 |
| `cSSXScriptEngine::OnReleaseRequest(int, void *)` | Matching | 87.50% | 32 |
| `cSSXScriptEngine::GetAnimationBankInfo(int)` | Matching | 87.50% | 32 |
| `cSSXScriptEngine::GetSoundBankInfo(int)` | Matching | 87.50% | 32 |
| `cSSXScriptEngine::GetScriptSetupInfo(cScriptPlayerMain *)` | Matching | 87.50% | 32 |
| `cScriptObjGS::OnEndObjectUse(int)` | Matching | 87.50% | 32 |
| `GetSSXScriptHeader(const char*)` | Matching | 87.50% | 32 |
| `func_0027C0A0(cScriptPlayerEntity*, int)` | Matching | 87.50% | 32 |
| `func_0027C2B0(cScriptPlayerEntity*, int)` | Matching | 87.50% | 32 |
| `func_0027C4C0(cScriptPlayerEntity*, int)` | Matching | 87.50% | 32 |
| `func_0027C6A8(cScriptPlayerEntity*, int)` | Matching | 87.50% | 32 |
| `func_0027C890(cScriptPlayerEntity*, int)` | Matching | 87.50% | 32 |
| `GetSSXActorHeader(cScriptPlayerEntity*, int)` | Matching | 87.50% | 32 |
| `cScriptObjGS::IsMatchingEntity(cScriptPlayerEntity *, int)` | Matching | 75.00% | 16 |

### `scripter/videngine`

9 matching, 0 partial, 0 not started (9 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cVidEngine::~cVidEngine(void)` | Matching | 100.00% | 80 |
| `cVidEngine::RenderVideo` | Matching | 100.00% | 128 |
| `cVidEngine::PauseVideo(bool)` | Matching | 100.00% | 64 |
| `cVidEngine::IsVideoOnLastFrame` | Matching | 100.00% | 40 |
| `cVidEngine::PlayVideo` | Matching | 98.13% | 248 |
| `cVidEngine::ResetVideoEngine` | Matching | 97.98% | 208 |
| `cVidEngine::ReadyVideo(char const *)` | Matching | 97.71% | 192 |
| `cVidEngine::UpdateVideo` | Matching | 95.45% | 88 |
| `cVidEngine::cVidEngine(void)` | Matching | 91.67% | 48 |

### `sound/asyncsys`

5 matching, 0 partial, 3 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAsyncSys::DoCancel(bool)` | Matching | 100.00% | 616 |
| `cAsyncSys::ASYNCSYS_DeInit` | Matching | 100.00% | 104 |
| `cAsyncSys::~cAsyncSys(void)` | Matching | 99.97% | 160 |
| `cAsyncSys::cAsyncSys(void)` | Matching | 99.82% | 240 |
| `cAsyncSys::ASYNCSYS_Init(unsigned int, int)` | Matching | 93.89% | 72 |

### `sound/audiointerface`

8 matching, 0 partial, 1 not started (9 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAudioInterface::isInGame` | Matching | 99.75% | 16 |
| `cAudioInterface::getAI` | Matching | 99.75% | 16 |
| `cAudioInterface::bxAudio` | Matching | 99.50% | 8 |
| `cAudioInterface::getApp` | Matching | 99.50% | 8 |
| `cAudioInterface::getGameView(unsigned int)` | Matching | 87.38% | 32 |
| `cAudioInterface::getNumGameView` | Matching | 83.17% | 24 |
| `cAudioInterface::getGame` | Matching | 74.75% | 16 |
| `cAudioInterface::getBE` | Matching | 74.75% | 16 |

### `sound/bankmanager`

24 matching, 0 partial, 7 not started (31 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBankInstance::cBankInstance(void)` | Matching | 100.00% | 48 |
| `cBankInstance::SharedUnload` | Matching | 100.00% | 80 |
| `cBankInstance::Attach(char *, int)` | Matching | 100.00% | 88 |
| `cBankInstance::UnAttach` | Matching | 100.00% | 80 |
| `cBankInstance::IsBankLoaded(char *)` | Matching | 100.00% | 72 |
| `cBankInstance::OnAsyncMainMemSize` | Matching | 100.00% | 8 |
| `cBankManager::BANK_UnLoad(int)` | Matching | 100.00% | 40 |
| `cBankManager::BANK_DeallocMem(int)` | Matching | 100.00% | 40 |
| `cBankManager::BANK_Attach(int, char *, int)` | Matching | 100.00% | 48 |
| `cBankManager::BANK_UnAttach(int)` | Matching | 100.00% | 40 |
| `cBankManager::ASYNCSYS_OnBeginAsyncLoad(int)` | Matching | 100.00% | 40 |
| `cBankManager::ASYNCSYS_OnAsyncMainMemAlloc(int, int, int)` | Matching | 100.00% | 48 |
| `cBankManager::ASYNCSYS_OnAsyncMainMemSize(int)` | Matching | 100.00% | 40 |
| `cBankInstance::OnEndAsyncLoad(int, eAsyncSysEndState, char *, void *, int)` | Matching | 99.97% | 136 |
| `cBankInstance::OnBeginAsyncLoad` | Matching | 99.96% | 96 |
| `cBankManager::cBankManager(int, int, eSOUNDDEF_MODE)` | Matching | 98.30% | 344 |
| `cBankInstance::AllocMem(int, int, int)` | Matching | 97.78% | 200 |
| `cBankManager::BANK_SyncLoad(int, char *, int)` | Matching | 97.22% | 144 |
| `cBankInstance::DeallocMem` | Matching | 96.63% | 120 |
| `cBankInstance::Unload` | Matching | 95.83% | 96 |
| `cBankInstance::UnshareBank` | Matching | 95.45% | 88 |
| `cBankInstance::OnAsyncMainMemAlloc(int, int)` | Matching | 94.50% | 80 |
| `cBankManager::ASYNCSYS_OnEndAsyncLoad(int, int, eAsyncSysEndState, char *, void *, int)` | Matching | 93.75% | 64 |
| `cBankManager::BANK_AllocMem(int, int, int, int)` | Matching | 92.86% | 56 |

### `sound/bankmonitor`

35 matching, 0 partial, 5 not started (40 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBankMonitorInstance::cBankMonitorInstance(void)` | Matching | 100.00% | 56 |
| `cBankMonitorInstance::DonePlaying` | Matching | 100.00% | 248 |
| `cBankMonitorInstance::Reset` | Matching | 100.00% | 72 |
| `cBankMonitorInstance::IsFree` | Matching | 100.00% | 88 |
| `cBankMonitorInstance::SetStream(int, char const *, int)` | Matching | 100.00% | 64 |
| `cBankMonitorInstance::SetLastDistance(cBankMonitor *)` | Matching | 100.00% | 72 |
| `cBankMonitorInstance::PitchUpdate(int)` | Matching | 100.00% | 232 |
| `cBankMonitorInstance::VolUpdate(int)` | Matching | 100.00% | 544 |
| `cBankMonitorInstance::Pause` | Matching | 100.00% | 104 |
| `cBankMonitorInstance::Resume` | Matching | 100.00% | 80 |
| `cBankMonitorInstance::Fade(float, int, bool)` | Matching | 100.00% | 392 |
| `cBankMonitor::BANKMONITOR_Pause` | Matching | 100.00% | 88 |
| `cBankMonitor::BANKMONITOR_Destroy(int)` | Matching | 100.00% | 40 |
| `cBankMonitor::BANKMONITOR_DestroyAll(void (cController::*)(cBankMonitorInstance *, float))` | Matching | 100.00% | 200 |
| `cBankMonitor::BANKMONITOR_StopHandle(int, float, eMonitorType)` | Matching | 100.00% | 96 |
| `cBankMonitor::BANKMONITOR_StopBank(int, float)` | Matching | 100.00% | 224 |
| `cBankMonitor::BANKMONITOR_Active` | Matching | 100.00% | 120 |
| `cBankMonitor::BANKMONITOR_Used` | Matching | 100.00% | 104 |
| `cBankMonitor::cBankMonitor(int, eSOUNDDEF_MODE)` | Matching | 99.55% | 312 |
| `cBankMonitorInstance::PosUpdate(int, int)` | Matching | 98.28% | 232 |
| `cBankMonitorInstance::StopSound` | Matching | 97.50% | 160 |
| `cBankMonitor::BANKMONITOR_GetHandle(int, eMonitorType)` | Matching | 97.50% | 160 |
| `cBankMonitor::FindFreeInstance(int)` | Matching | 96.88% | 128 |
| `cBankMonitorInstance::CheckActive(cBankMonitor *, float)` | Matching | 96.67% | 120 |
| `cBankMonitor::BANKMONITOR_DestroyAllWithPtr(void *)` | Matching | 96.67% | 120 |
| `ExpScale(int, float, float)` | Matching | 96.15% | 104 |
| `cBankMonitor::BANKMONITOR_Resume` | Matching | 95.45% | 88 |
| `cBankMonitor::BANKMONITOR_DestroyAll` | Matching | 95.00% | 80 |
| `cBankMonitorInstance::Doppler(float, float)` | Matching | 94.28% | 72 |
| `cBankMonitorInstance::DistSq(t4Vector const &, t4Vector const &)` | Matching | 93.75% | 64 |
| `cBankMonitor::BANKMONITOR_FadeOut(int, float, eMonitorType)` | Matching | 93.75% | 64 |
| `cBankMonitor::BANKMONITOR_CameraChange` | Matching | 92.86% | 56 |
| `cBankMonitorInstance::Dist2Vol(int, float, float)` | Matching | 87.50% | 32 |
| `cBankMonitorInstance::SetBank(int, int)` | Matching | 75.00% | 16 |
| `cBankMonitorInstance::SetMIDI(int, int)` | Matching | 75.00% | 16 |

### `sound/banksys`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBankSys::SFX_Bank(int)` | Matching | 87.50% | 32 |
| `cBankSys::SFX_Patch(int)` | Matching | 87.50% | 32 |

### `sound/controller`

0 matching, 0 partial, 2 not started (2 total)

### `sound/crowdsys`

19 matching, 0 partial, 15 not started (34 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `tUnknownCrowdFileList::func_002A4C28(char const *, int)` | Matching | 100.00% | 120 |
| `tUnknownCrowdFileList::func_002A4CF8` | Matching | 100.00% | 112 |
| `tUnknownCrowdInstance::~tUnknownCrowdInstance(void)` | Matching | 100.00% | 80 |
| `tUnknownCrowdInstance::func_002A67F0` | Matching | 100.00% | 24 |
| `cCrowdSys::func_002A6D18` | Matching | 100.00% | 96 |
| `cCrowdSys::func_002A73A8(int, int)` | Matching | 100.00% | 48 |
| `cCrowdSys::func_002A73D8(int, int)` | Matching | 100.00% | 48 |
| `cCrowdSys::func_002A7408(int)` | Matching | 100.00% | 48 |
| `cCrowdSys::func_002A7438(int)` | Matching | 100.00% | 48 |
| `tUnknownCrowdInstance::func_002A6848` | Matching | 99.96% | 104 |
| `tUnknownCrowdInstance::func_002A62F0(int, float)` | Matching | 98.72% | 320 |
| `tUnknownCrowdInstance::func_002A6430(float)` | Matching | 96.43% | 112 |
| `cCrowdSys::func_002A7340(int, int)` | Matching | 96.15% | 104 |
| `tUnknownCrowdFileList::func_002A4CA0` | Matching | 95.45% | 88 |
| `tUnknownCrowdFileList::~tUnknownCrowdFileList(void)` | Matching | 94.44% | 72 |
| `tUnknownCrowdInstance::func_002A6808` | Matching | 93.75% | 64 |
| `tUnknownCrowdFileList::tUnknownCrowdFileList(void)` | Matching | 92.86% | 56 |
| `tUnknownCrowdInstance::func_002A5CD8(int, int)` | Matching | 91.67% | 48 |
| `cCrowdSys::func_002A72C0(int, int *, int *)` | Matching | 83.33% | 24 |

### `sound/icepick/worldsound`

2 matching, 0 partial, 15 not started (17 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cWorldSound::GetAudioVolumeTriggers(tInstanceRecord *, int &, int &, int &, int &)` | Matching | 100.00% | 296 |
| `cWorldSound::cWorldSound(bool)` | Matching | 93.75% | 64 |

### `sound/icepick/worldtriggermanager`

33 matching, 0 partial, 7 not started (40 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cWorldTriggerInstance::SameTriggerInstance(int, int, int)` | Matching | 100.00% | 48 |
| `cWorldTriggerManager::~cWorldTriggerManager(void)` | Matching | 100.00% | 144 |
| `cWorldTriggerManager::GetFreeInstance` | Matching | 100.00% | 48 |
| `cWorldTriggerManager::StopAllTriggers` | Matching | 100.00% | 112 |
| `cWorldTriggerManager::TriggerToPatch(int, int &, int &, bool &, int, eTriggerToPatchCheck)` | Matching | 100.00% | 384 |
| `cWorldTriggerManager::AdvancedTriggerToPatch(int, int &, int &, bool &, int)` | Matching | 100.00% | 96 |
| `cWorldTriggerManager::AdvancedTriggerToString(int, char *)` | Matching | 100.00% | 8 |
| `cWorldTriggerManager::PlayingTriggerInstance(int, int, cWorldTriggerInstance *)` | Matching | 100.00% | 88 |
| `cWorldTriggerManager::HasAfterCollisionTrigger(int)` | Matching | 100.00% | 152 |
| `cWorldTriggerManager::AfterCollisionTrigger(int)` | Matching | 100.00% | 48 |
| `cWorldTriggerManager::ObjectHit(int)` | Matching | 100.00% | 96 |
| `cWorldTriggerManager::ResetStates` | Matching | 100.00% | 24 |
| `cWorldTriggerManager::SyncToAnimationTrigger(int)` | Matching | 100.00% | 48 |
| `cWorldTriggerManager::TouchAllUsed` | Matching | 100.00% | 56 |
| `cWorldTriggerInstance::TriggerToPatch(int, int &, int &, bool &, int, eTriggerToPatchCheck)` | Matching | 99.88% | 32 |
| `cWorldTriggerInstance::SwapTriggerToString(int, char *)` | Matching | 99.88% | 32 |
| `cWorldTriggerManager::LoadTriggerInfo` | Matching | 99.84% | 296 |
| `cWorldTriggerManager::Update` | Matching | 99.83% | 240 |
| `WORLDTRIGGERMANAGER_DeInit()` | Matching | 99.80% | 40 |
| `cWorldTriggerManager::cWorldTriggerManager(void)` | Matching | 99.78% | 184 |
| `cWorldTriggerInstance::Reset` | Matching | 99.29% | 56 |
| `WORLDTRIGGERMANAGER_Init()` | Matching | 99.25% | 64 |
| `cWorldTriggerManager::HandleTrigger(int, int, int, int, float, bool, t3Vector)` | Matching | 98.53% | 272 |
| `cWorldTriggerInstance::Stop` | Matching | 97.71% | 192 |
| `cWorldTriggerManager::GetTriggerInstance(int, int, int)` | Matching | 97.62% | 168 |
| `cWorldTriggerManager::SwapTriggerPlaying(int)` | Matching | 97.61% | 184 |
| `cWorldTriggerManager::ObjectRefFirstFrame(int, cWorldTriggerInstance *)` | Matching | 96.88% | 128 |
| `cWorldTriggerManager::SwapTriggerToString(int, char *)` | Matching | 96.67% | 120 |
| `cWorldTriggerManager::AddHitObject(int)` | Matching | 96.15% | 104 |
| `cWorldTriggerInstance::cWorldTriggerInstance(void)` | Matching | 96.07% | 112 |
| `cWorldTriggerInstance::CrowdTrigger(int)` | Matching | 93.69% | 64 |
| `cWorldTriggerManager::Reset` | Matching | 91.67% | 48 |
| `cWorldTriggerInstance::~cWorldTriggerInstance(void)` | Matching | 90.00% | 40 |

### `sound/monitor`

14 matching, 0 partial, 1 not started (15 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMonitorInstance::Create(int, int (cController::*)(cController &, cMonitorInstance *), void *, int, int, int, int)` | Matching | 100.00% | 168 |
| `cMonitorInstance::IsFree` | Matching | 100.00% | 16 |
| `cMonitorInstance::Reset` | Matching | 100.00% | 48 |
| `cMonitorInstance::Disable` | Matching | 100.00% | 8 |
| `cMonitor::MONITOR_BeginMonitoring` | Matching | 100.00% | 32 |
| `cMonitor::MONITOR_Update` | Matching | 100.00% | 32 |
| `cMonitor::cMonitor(int, eSOUNDDEF_MODE)` | Matching | 99.75% | 256 |
| `cMonitor::MONITOR_Create(int, int (cController::*)(cController &, cMonitorInstance *), void *, int, int, int, int)` | Matching | 98.15% | 216 |
| `cMonitor::func_002ADC30(int)` | Matching | 96.43% | 112 |
| `MONITOR_Callback()` | Matching | 91.58% | 48 |
| `cMonitorInstance::~cMonitorInstance(void)` | Matching | 90.00% | 40 |
| `cMonitorInstance::cMonitorInstance(void)` | Matching | 83.33% | 24 |
| `cMonitorInstance::CountReset(int)` | Matching | 75.00% | 16 |
| `cMonitorInstance::Enable` | Matching | 75.00% | 16 |

### `sound/musicsys`

55 matching, 0 partial, 30 not started (85 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `tUnknownMusicStream::func_002B2018` | Matching | 100.00% | 88 |
| `tUnknownMusicStream::func_002B2070` | Matching | 100.00% | 88 |
| `tUnknownMusicStream::func_002B20C8(int, int)` | Matching | 100.00% | 88 |
| `tUnknownMusicStream::func_002B2120` | Matching | 100.00% | 32 |
| `tUnknownMusicStream::func_002B2140` | Matching | 100.00% | 32 |
| `tUnknownMusicStream::func_002B23E8(signed char)` | Matching | 100.00% | 48 |
| `tUnknownMusicStream::func_002B2550` | Matching | 100.00% | 40 |
| `tUnknownMusicStream::func_002B2600` | Matching | 100.00% | 64 |
| `tUnknownMusicStream::func_002B2640` | Matching | 100.00% | 80 |
| `tUnknownMusicStream::func_002B26B8` | Matching | 100.00% | 64 |
| `cMusicSys::func_002B3A70` | Matching | 100.00% | 40 |
| `cMusicSys::func_002B3D10(signed char)` | Matching | 100.00% | 56 |
| `cMusicSys::func_002B3FE8(int)` | Matching | 100.00% | 120 |
| `func_002B4060()` | Matching | 100.00% | 8 |
| `cMusicSys::func_002B4068` | Matching | 100.00% | 8 |
| `cMusicSys::func_002B4540(int)` | Matching | 100.00% | 40 |
| `cMusicSys::func_002B46D0` | Matching | 100.00% | 24 |
| `cMusicSys::func_002B4908` | Matching | 100.00% | 24 |
| `cMusicSys::func_002B4920` | Matching | 100.00% | 88 |
| `cMusicSys::func_002B49C0(int)` | Matching | 100.00% | 32 |
| `cMusicSys::func_002B49E0` | Matching | 100.00% | 40 |
| `cMusicSys::func_002B4AA0(int)` | Matching | 100.00% | 72 |
| `cMusicSys::func_002B4AE8` | Matching | 100.00% | 8 |
| `tUnknownMusicStream::func_002B24C0` | Matching | 99.94% | 64 |
| `tUnknownMusicStream::func_002B2418(float)` | Matching | 96.43% | 112 |
| `cMusicSys::func_002B3BC0(int)` | Matching | 96.15% | 104 |
| `cMusicSys::func_002B4180(int)` | Matching | 96.15% | 104 |
| `tUnknownMusicStream::func_002B2718` | Matching | 95.83% | 96 |
| `tUnknownMusicStream::func_002B2578(tUnknownStreamStatus *)` | Matching | 95.00% | 80 |
| `cMusicSys::func_002B4388` | Matching | 95.00% | 80 |
| `tUnknownMusicStream::func_002B2500` | Matching | 94.95% | 80 |
| `tUnknownMusicStream::func_002B2778` | Matching | 94.44% | 72 |
| `cMusicSys::func_002B4878` | Matching | 93.75% | 64 |
| `cMusicSys::func_002B48C8` | Matching | 93.75% | 64 |
| `tUnknownMusicStream::func_002B2488` | Matching | 92.86% | 56 |
| `tUnknownMusicStream::func_002B25C8(SNDREQUESTSTATUS *)` | Matching | 92.86% | 56 |
| `cMusicSys::func_002B3B88(int)` | Matching | 92.86% | 56 |
| `cMusicSys::func_002B3C28(int)` | Matching | 92.86% | 56 |
| `cMusicSys::func_002B3C60` | Matching | 92.86% | 56 |
| `cMusicSys::func_002B3CD8` | Matching | 92.86% | 56 |
| `cMusicSys::func_002B3D48(float)` | Matching | 92.86% | 56 |
| `cMusicSys::func_002B3EB0` | Matching | 92.86% | 56 |
| `cMusicSys::func_002B40F0(int)` | Matching | 91.67% | 48 |
| `cMusicSys::func_002B4120(int)` | Matching | 91.67% | 48 |
| `cMusicSys::func_002B4150(int)` | Matching | 91.67% | 48 |
| `tUnknownMusicStream::func_002B2690` | Matching | 90.00% | 40 |
| `cMusicSys::func_002B3C98(signed char)` | Matching | 90.00% | 40 |
| `tUnknownMusicStream::func_002B26F8` | Matching | 87.50% | 32 |
| `cMusicSys::func_002B46E8` | Matching | 87.50% | 32 |
| `cMusicSys::func_002B4720` | Matching | 87.50% | 32 |
| `cMusicSys::func_002B3CC0(int)` | Matching | 83.33% | 24 |
| `cMusicSys::func_002B4708` | Matching | 83.33% | 24 |
| `cMusicSys::func_002B4A08(int)` | Matching | 83.33% | 24 |
| `tUnknownMusicStream::func_002B4868` | Matching | 75.00% | 16 |
| `tUnknownMusicStream::func_002B48B8` | Matching | 75.00% | 16 |

### `sound/ps2soundman`

2 matching, 0 partial, 10 not started (12 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2SoundManager::cPS2SoundManager(void)` | Matching | 100.00% | 48 |
| `cSoundManager::Construct` | Matching | 92.14% | 56 |

### `sound/sndplayopts`

45 matching, 0 partial, 0 not started (45 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSndPlayOpts::OPTS_Current` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_GetStaticPos` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_GetVol` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_GetVolControl` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_GetPtr` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_GetViewport` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_GetVanish` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_GetRadius` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_GetExternalVol` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_GetMapToMaxVol` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_GetCloseOnEnd` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_GetTwoPlayerPan` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_GetTwoPlayerSide` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_Reset` | Matching | 100.00% | 504 |
| `cSndPlayOpts::OPTS_ScaleVol(int)` | Matching | 100.00% | 352 |
| `cSndPlayOpts::OPTS_DelayCount(int)` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_DelayTime(int)` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_DelayFeedback(int)` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_DelayLevel(int)` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_Viewport(int)` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_LowPassCutOffFrequency(int)` | Matching | 100.00% | 56 |
| `cSndPlayOpts::OPTS_Ptr(void *)` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_VolControl(float *)` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_ExternalVol(bool)` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_MapToMaxVol(int)` | Matching | 100.00% | 24 |
| `cSndPlayOpts::OPTS_Open` | Matching | 99.23% | 520 |
| `cSndPlayOpts::OPTS_ScaleVol(float)` | Matching | 98.75% | 320 |
| `cSndPlayOpts::OPTS_Vol(int)` | Matching | 97.37% | 152 |
| `cSndPlayOpts::OPTS_SetDefault` | Matching | 95.00% | 80 |
| `cSndPlayOpts::OPTS_GetCallback` | Matching | 93.75% | 64 |
| `cSndPlayOpts::OPTS_LibDefault` | Matching | 91.67% | 48 |
| `cSndPlayOpts::OPTS_Callback(void (cController::*)(cBankMonitorInstance *, float))` | Matching | 91.67% | 48 |
| `cSndPlayOpts::OPTS_GetAzimuth` | Matching | 87.50% | 32 |
| `cSndPlayOpts::OPTS_GetElevation` | Matching | 87.50% | 32 |
| `cSndPlayOpts::OPTS_Key(signed char)` | Matching | 87.50% | 32 |
| `cSndPlayOpts::OPTS_Velocity(signed char)` | Matching | 87.50% | 32 |
| `cSndPlayOpts::OPTS_Bend(signed char)` | Matching | 87.50% | 32 |
| `cSndPlayOpts::OPTS_PitchMult(unsigned short)` | Matching | 87.50% | 32 |
| `cSndPlayOpts::OPTS_Azimuth(unsigned short)` | Matching | 87.50% | 32 |
| `cSndPlayOpts::OPTS_Elevation(short)` | Matching | 87.50% | 32 |
| `cSndPlayOpts::OPTS_StaticPos` | Matching | 87.50% | 32 |
| `cSndPlayOpts::OPTS_GetPos` | Matching | 83.33% | 24 |
| `cSndPlayOpts::OPTS_GetDelay` | Matching | 83.33% | 24 |
| `cSndPlayOpts::OPTS_Close` | Matching | 83.33% | 24 |
| `cSndPlayOpts::OPTS_Position(t4Vector const *)` | Matching | 83.33% | 24 |

### `sound/soundsys`

5 matching, 0 partial, 0 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002ADF58()` | Matching | 100.00% | 8 |
| `cSoundSys::cSoundSys(eSOUNDDEF_MODE)` | Matching | 99.54% | 96 |
| `cSoundSys::~cSoundSys(void)` | Matching | 96.04% | 112 |
| `cSoundSys::SetMode(eSOUNDDEF_MODE)` | Matching | 91.67% | 48 |
| `cSoundSys::SndRand` | Matching | 87.50% | 32 |

### `sound/speechsys`

21 matching, 1 partial, 20 not started (42 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSpeechBank::func_002AFA58(int)` | Matching | 100.00% | 16 |
| `cSpeechInstance::func_002AFD10(int)` | Matching | 100.00% | 48 |
| `cSpeechInstance::func_002B07E8(int)` | Matching | 100.00% | 8 |
| `cSpeechInstance::func_002B07F0(int)` | Matching | 100.00% | 8 |
| `tUnknownSpeechSys::func_002B0C78` | Matching | 100.00% | 104 |
| `tUnknownSpeechSys::func_002B1220(int)` | Matching | 100.00% | 40 |
| `tUnknownSpeechSys::func_002B16A0(int, int)` | Matching | 100.00% | 128 |
| `tUnknownSpeechSys::func_002B1720` | Matching | 100.00% | 56 |
| `cSpeechInstance::func_002B0348(char const *, int, void *)` | Matching | 96.36% | 112 |
| `cSpeechBank::~cSpeechBank(void)` | Matching | 95.83% | 96 |
| `tUnknownSpeechSys::func_002B0E28(int)` | Matching | 92.86% | 56 |
| `tUnknownSpeechSys::func_002B0F10(int, int)` | Matching | 92.86% | 56 |
| `tUnknownSpeechSys::func_002B0FE8(int, int)` | Matching | 92.86% | 56 |
| `tUnknownSpeechSys::func_002B1020(int, int)` | Matching | 92.86% | 56 |
| `func_002B11B0(void*, int)` | Matching | 92.86% | 56 |
| `tUnknownSpeechSys::func_002B11E8(int)` | Matching | 92.86% | 56 |
| `tUnknownSpeechSys::func_002B1428` | Matching | 91.67% | 48 |
| `cSpeechInstance::func_002B0320` | Matching | 89.90% | 40 |
| `cSpeechInstance::func_002B07C0` | Matching | 89.90% | 40 |
| `cSpeechBank::cSpeechBank(void)` | Matching | 87.50% | 32 |
| `tUnknownSpeechSys::func_002B1248(cMonitorInstance *)` | Matching | 87.50% | 32 |
| `tUnknownSpeechSys::func_002B1458(int, int, int, int, float, int, bool)` | Partial | 59.66% | 200 |

### `sound/ssxAudio`

28 matching, 0 partial, 55 not started (83 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSSXAudio::RestartEvent` | Matching | 100.00% | 104 |
| `cSSXAudio::SetSFXVolume(int)` | Matching | 100.00% | 152 |
| `cSSXAudio::GetSFXVolume` | Matching | 100.00% | 48 |
| `cSSXAudio::GetCurrSetVolume(eVolumeControl)` | Matching | 100.00% | 16 |
| `cSSXAudio::GetCameraPos(int)` | Matching | 100.00% | 32 |
| `cSSXAudio::ReplayMode` | Matching | 100.00% | 96 |
| `cSSXAudio::InCameraView(t4Vector const &, float)` | Matching | 100.00% | 224 |
| `cSSXAudio::GetNumViews` | Matching | 100.00% | 48 |
| `cSSXAudio::DuckByRMS(float)` | Matching | 100.00% | 80 |
| `cSSXAudio::NeedWPAmbience` | Matching | 100.00% | 16 |
| `cSSXAudio::RiderCreated(cRider *)` | Matching | 100.00% | 8 |
| `cSSXAudio::PlayAniTag(cRider *, int)` | Matching | 100.00% | 88 |
| `cSSXAudio::ResumeAudio` | Matching | 100.00% | 96 |
| `cSSXAudio::StartEvent` | Matching | 99.97% | 128 |
| `cSSXAudio::ChangeMixFinalAndStepValues(int, float, float, bool)` | Matching | 99.95% | 80 |
| `cSSXAudio::Volume2Float(int)` | Matching | 99.93% | 56 |
| `cSSXAudio::ResetAudioVariables` | Matching | 98.37% | 248 |
| `cSSXAudio::DuckToStream(int, float, float)` | Matching | 98.00% | 200 |
| `cSSXAudio::CameraInRange(t4Vector const &, float)` | Matching | 98.00% | 200 |
| `cSSXAudio::InGamePurge` | Matching | 97.62% | 168 |
| `cSSXAudio::PartialRestart` | Matching | 97.60% | 168 |
| `cSSXAudio::SetArcadeSFX(bool)` | Matching | 97.50% | 160 |
| `cSSXAudio::BEAudioModeToAudioMode(unsigned char)` | Matching | 95.45% | 88 |
| `cSSXAudio::MixIntToFloat(int, int)` | Matching | 93.69% | 64 |
| `cSSXAudio::GetCurrAppliedVolumePtr(eVolumeControl, int)` | Matching | 92.86% | 56 |
| `cSSXAudio::RiderDeleted(cRider *)` | Matching | 87.50% | 32 |
| `cSSXAudio::SetAudioUpdateState(eUpdateState)` | Matching | 83.33% | 24 |
| `StreamToDuckVolumeControl(int)` | Matching | 75.00% | 16 |

### `sound/ssxSFX`

0 matching, 0 partial, 1 not started (1 total)

### `sound/ssxSpeech`

70 matching, 2 partial, 30 not started (102 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSSXAudio::func_0029F0D8` | Matching | 100.00% | 80 |
| `func_0029F2B0(int, int)` | Matching | 100.00% | 128 |
| `cSSXAudio::func_0029F5E0` | Matching | 100.00% | 64 |
| `cSSXAudio::func_002A10C0(int)` | Matching | 100.00% | 120 |
| `cSSXAudio::func_002A1B58(int, cRider *)` | Matching | 100.00% | 48 |
| `cSSXAudio::func_002A1B88(int, int, int)` | Matching | 100.00% | 72 |
| `cSSXAudio::func_002A1BD0` | Matching | 100.00% | 8 |
| `cSSXAudio::func_002A1D48(cRider *)` | Matching | 100.00% | 88 |
| `cSSXAudio::func_002A4040` | Matching | 100.00% | 56 |
| `cSSXAudio::func_002A4078` | Matching | 100.00% | 104 |
| `cSSXAudio::func_002A40E0(int)` | Matching | 100.00% | 8 |
| `cSSXAudio::func_002A40E8` | Matching | 100.00% | 112 |
| `cSSXAudio::func_002A4248` | Matching | 100.00% | 72 |
| `cSSXAudio::func_002A4290` | Matching | 100.00% | 56 |
| `cSSXAudio::func_002A4590(int)` | Matching | 100.00% | 48 |
| `cSSXAudio::func_002A3B18(cRider *, int)` | Matching | 99.98% | 232 |
| `cSSXAudio::func_002A3C00(cRider *, int)` | Matching | 99.98% | 232 |
| `cSSXAudio::func_002A23D0(int)` | Matching | 99.98% | 224 |
| `cSSXAudio::func_002A2188` | Matching | 99.98% | 216 |
| `cSSXAudio::func_002A2860(int)` | Matching | 99.98% | 216 |
| `cSSXAudio::func_002A2938` | Matching | 99.98% | 216 |
| `cSSXAudio::func_002A3400` | Matching | 99.98% | 208 |
| `cSSXAudio::func_002A16B0(int)` | Matching | 99.98% | 200 |
| `cSSXAudio::func_002A2018` | Matching | 99.98% | 184 |
| `cSSXAudio::func_002A20D0` | Matching | 99.98% | 184 |
| `cSSXAudio::func_002A2260` | Matching | 99.98% | 184 |
| `cSSXAudio::func_002A2318` | Matching | 99.98% | 184 |
| `cSSXAudio::func_002A2638` | Matching | 99.98% | 184 |
| `cSSXAudio::func_002A2AD0` | Matching | 99.98% | 184 |
| `cSSXAudio::func_002A2CF0(int)` | Matching | 99.98% | 176 |
| `cSSXAudio::func_002A2DA0(int)` | Matching | 99.98% | 176 |
| `cSSXAudio::func_002A45C0` | Matching | 99.97% | 160 |
| `cSSXAudio::func_002A1DA0(int, int)` | Matching | 99.69% | 128 |
| `cSSXAudio::func_002A26F0(int, int)` | Partial | 98.69% | 232 |
| `cSSXAudio::func_002A3CE8(cRider *, int)` | Matching | 98.37% | 248 |
| `cSSXAudio::func_002A31C0` | Matching | 98.30% | 240 |
| `cSSXAudio::func_002A3DE0(cRider *, int)` | Matching | 98.13% | 216 |
| `cSSXAudio::func_002A3EB8(cRider *, int)` | Matching | 98.13% | 216 |
| `cSSXAudio::func_002A2568(int)` | Matching | 98.06% | 208 |
| `cSSXAudio::func_002A2A10` | Matching | 97.90% | 192 |
| `cSSXAudio::func_002A2C30` | Matching | 97.90% | 192 |
| `cSSXAudio::func_002A24B0(int)` | Matching | 97.80% | 184 |
| `cSSXAudio::func_002A4660(int, int, int, bool)` | Matching | 97.80% | 184 |
| `cSSXAudio::func_002A1778(int)` | Matching | 97.60% | 168 |
| `cSSXAudio::func_002A2B88` | Matching | 97.60% | 168 |
| `cSSXAudio::func_002A32B0` | Matching | 97.60% | 168 |
| `cSSXAudio::func_002A3358` | Matching | 97.60% | 168 |
| `cSSXAudio::func_002A1028(int)` | Partial | 97.08% | 152 |
| `cSSXAudio::func_002A27D8` | Matching | 97.03% | 136 |
| `cSSXAudio::func_0029F378(cRider *)` | Matching | 96.88% | 128 |
| `cSSXAudio::func_002A1FA0(cRider *)` | Matching | 96.33% | 120 |
| `cSSXAudio::func_002A4168` | Matching | 95.83% | 96 |
| `cSSXAudio::func_002A41D8` | Matching | 95.83% | 96 |
| `cSSXAudio::func_002A4718` | Matching | 95.45% | 88 |
| `cSSXAudio::func_002A42C8` | Matching | 95.00% | 80 |
| `cSSXAudio::func_002A4318` | Matching | 95.00% | 80 |
| `cSSXAudio::func_002A4368` | Matching | 95.00% | 80 |
| `func_0029F330(cRider*)` | Matching | 94.44% | 72 |
| `cSSXAudio::func_002A3F90` | Matching | 94.44% | 72 |
| `cSSXAudio::func_002A3FE8` | Matching | 94.44% | 72 |
| `cSSXAudio::func_002A1E20(int)` | Matching | 93.89% | 72 |
| `cSSXAudio::func_002A4550` | Matching | 93.75% | 64 |
| `cSSXAudio::func_0029F0A0` | Matching | 92.86% | 56 |
| `cSSXAudio::func_0029F128` | Matching | 92.86% | 56 |
| `cSSXAudio::func_0029F160` | Matching | 92.86% | 56 |
| `cSSXAudio::func_002A4A38` | Matching | 91.67% | 48 |
| `cSSXAudio::func_002A3FD8(int)` | Matching | 75.00% | 16 |
| `cSSXAudio::func_002A4030(int)` | Matching | 75.00% | 16 |
| `cSSXAudio::func_002A4158(int)` | Matching | 75.00% | 16 |
| `cSSXAudio::func_002A41C8(int)` | Matching | 75.00% | 16 |
| `cSSXAudio::func_002A4238(int)` | Matching | 75.00% | 16 |
| `cSSXAudio::func_002A4A68` | Matching | 75.00% | 16 |

### `sound/ssxmusic`

19 matching, 1 partial, 20 not started (40 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSSXAudio::func_0028D5A0(int)` | Matching | 100.00% | 144 |
| `cSSXAudio::func_0028D740(int, cRider *)` | Matching | 100.00% | 152 |
| `cSSXAudio::func_0028D898` | Matching | 100.00% | 8 |
| `cSSXAudio::func_0028D960` | Matching | 100.00% | 40 |
| `cSSXAudio::func_0028E068` | Matching | 100.00% | 32 |
| `cSSXAudio::func_0028E888` | Matching | 100.00% | 56 |
| `cSSXAudio::func_0028F678(bool)` | Matching | 100.00% | 136 |
| `cSSXAudio::func_0028F730` | Matching | 100.00% | 56 |
| `cSSXAudio::func_0028F140(int)` | Matching | 99.79% | 192 |
| `cSSXAudio::func_0028D7D8(cRider *)` | Matching | 97.92% | 192 |
| `cSSXAudio::func_0028F3C8(int)` | Matching | 97.68% | 176 |
| `cSSXAudio::func_0028F328(int)` | Matching | 97.45% | 160 |
| `cSSXAudio::func_0028F5B8` | Partial | 97.40% | 192 |
| `cSSXAudio::func_0028F2C0` | Matching | 96.15% | 104 |
| `cSSXAudio::func_0028F558(int)` | Matching | 95.83% | 96 |
| `cSSXAudio::func_0028FA98(float)` | Matching | 94.44% | 72 |
| `cSSXAudio::func_0028F520` | Matching | 92.86% | 56 |
| `cSSXAudio::func_0028F700` | Matching | 91.58% | 48 |
| `cSSXAudio::func_0028DEF0(int)` | Matching | 83.33% | 24 |
| `cSSXAudio::func_0028DF08` | Matching | 75.00% | 16 |

### `sound/streamsys`

51 matching, 0 partial, 6 not started (57 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cStreamInstance::cStreamInstance(int)` | Matching | 100.00% | 24 |
| `cStreamInstance::func_002A9E78(char const *)` | Matching | 100.00% | 96 |
| `cStreamInstance::SetBaseVolume(int)` | Matching | 100.00% | 8 |
| `cStreamInstance::func_002A9F80` | Matching | 100.00% | 160 |
| `cStreamInstance::func_002AA020(tUnknownStreamStatus *)` | Matching | 100.00% | 72 |
| `cStreamInstance::func_002AA068(SNDREQUESTSTATUS *, tUnknownStreamStatus *)` | Matching | 100.00% | 88 |
| `cStreamInstance::func_002AA1E8` | Matching | 100.00% | 40 |
| `cStreamInstance::func_002AA240(int)` | Matching | 100.00% | 32 |
| `cStreamInstance::func_002AA2B0` | Matching | 100.00% | 56 |
| `cStreamInstance::func_002AA2E8` | Matching | 100.00% | 56 |
| `cStreamInstance::func_002AA320(int, char const *, int)` | Matching | 100.00% | 120 |
| `cStreamInstance::func_002AA398(int, int, int)` | Matching | 100.00% | 112 |
| `cStreamInstance::func_002AA428` | Matching | 100.00% | 32 |
| `cStreamInstance::func_002AA448(int)` | Matching | 100.00% | 72 |
| `cStreamSys::func_002AAF78(int)` | Matching | 100.00% | 88 |
| `cStreamSys::func_002AB0D0(int, float *)` | Matching | 100.00% | 32 |
| `cStreamSys::func_002AB128(int)` | Matching | 100.00% | 40 |
| `cStreamSys::cStreamSys(int, int, int, eSOUNDDEF_MODE)` | Matching | 98.64% | 440 |
| `cStreamInstance::~cStreamInstance(void)` | Matching | 97.06% | 136 |
| `cStreamSys::func_002AAC28` | Matching | 96.43% | 112 |
| `cStreamSys::func_002AAC98` | Matching | 96.43% | 112 |
| `cStreamSys::func_002AAD08` | Matching | 96.43% | 112 |
| `cStreamInstance::Set3DPosition(int, int)` | Matching | 95.45% | 88 |
| `cStreamSys::func_002AABD0(int)` | Matching | 95.45% | 88 |
| `cStreamSys::func_002AAFD0(int)` | Matching | 95.45% | 88 |
| `cStreamInstance::func_002AA260` | Matching | 95.00% | 80 |
| `cStreamInstance::SetPitch(int)` | Matching | 94.44% | 72 |
| `cStreamInstance::func_002AA0C0` | Matching | 94.44% | 72 |
| `cStreamInstance::func_002AA108` | Matching | 94.44% | 72 |
| `cStreamSys::func_002AAD78(int, int, char const *, int)` | Matching | 94.44% | 72 |
| `cStreamSys::func_002AADC0(int, int, int, int)` | Matching | 94.44% | 72 |
| `cStreamSys::func_002AAE78(int)` | Matching | 94.44% | 72 |
| `cStreamSys::func_002AAEC0(int)` | Matching | 94.44% | 72 |
| `cStreamInstance::func_002AA150(int)` | Matching | 92.86% | 56 |
| `cStreamSys::func_002AAB98(int, char const *)` | Matching | 92.86% | 56 |
| `cStreamSys::func_002AAE08(int)` | Matching | 92.86% | 56 |
| `cStreamSys::func_002AAE40(int)` | Matching | 92.86% | 56 |
| `cStreamSys::func_002AAF08(int, int)` | Matching | 92.86% | 56 |
| `cStreamSys::func_002AAF40(int)` | Matching | 92.86% | 56 |
| `cStreamSys::func_002AB028(int)` | Matching | 92.86% | 56 |
| `cStreamSys::func_002AB060(int)` | Matching | 92.86% | 56 |
| `cStreamSys::func_002AB098(int, int)` | Matching | 92.86% | 56 |
| `cStreamSys::func_002AB0F0(int, int)` | Matching | 92.86% | 56 |
| `cStreamSys::func_002AB150(int)` | Matching | 92.86% | 56 |
| `cStreamSys::func_002AB1C8(int, int)` | Matching | 92.86% | 56 |
| `cStreamInstance::func_002AA188` | Matching | 91.67% | 48 |
| `cStreamInstance::func_002AA1B8` | Matching | 91.67% | 48 |
| `cStreamInstance::func_002AA210` | Matching | 91.67% | 48 |
| `cStreamSys::func_002AB1A0(cMonitorInstance *)` | Matching | 90.00% | 40 |
| `cStreamInstance::Purge` | Matching | 87.50% | 32 |
| `cStreamSys::func_002AB188(int)` | Matching | 83.33% | 24 |

### `system/cmn/assert`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `DEBUG_trace` | Matching | 95.83% | 96 |

### `ui/uianimation`

10 matching, 0 partial, 2 not started (12 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIAnimationBank::setData(char *)` | Matching | 100.00% | 8 |
| `cUIAnimationChannel::setAnimChanData(tUIAnimChannel *)` | Matching | 100.00% | 8 |
| `cUIAnimation::updateFrame(unsigned char)` | Matching | 100.00% | 304 |
| `cUIAnimation::updateThing(cUIThing *, unsigned char, unsigned short)` | Matching | 100.00% | 312 |
| `cUIAnimationBank::getAnimationByHashName(unsigned int)` | Matching | 99.71% | 136 |
| `cUIAnimation::cUIAnimation(tUIAnimation *)` | Matching | 98.48% | 264 |
| `cUIAnimationChannel::evalAtFrameFloat(int) const` | Matching | 97.73% | 176 |
| `cUIAnimation::~cUIAnimation(void)` | Matching | 97.37% | 152 |
| `cUIAnimation::start(unsigned char, unsigned short)` | Matching | 94.44% | 72 |
| `cUIAnimationChannel::getAnimChanType(void) const` | Matching | 87.50% | 32 |

### `ui/uidef`

14 matching, 0 partial, 2 not started (16 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cListNode::removeFromList` | Matching | 100.00% | 72 |
| `cListNode::traverseFlat(cListOperator *)` | Matching | 100.00% | 48 |
| `cListNode::traverseRecurse(cListOperator *)` | Matching | 100.00% | 48 |
| `cList::getByIndex(int)` | Matching | 100.00% | 120 |
| `cList::clear` | Matching | 100.00% | 24 |
| `cList::traverseFlat(cListOperator *)` | Matching | 100.00% | 112 |
| `cList::traverseRecurse(cListOperator *)` | Matching | 100.00% | 112 |
| `cList::cList(void)` | Matching | 99.55% | 88 |
| `cList::destroyList` | Matching | 96.67% | 120 |
| `cList::size` | Matching | 92.86% | 56 |
| `cListNode::isSentinel` | Matching | 90.00% | 40 |
| `cList::addToFront(cListNode *)` | Matching | 87.50% | 32 |
| `cList::addToEnd(cListNode *)` | Matching | 87.50% | 32 |
| `cList::first` | Matching | 83.33% | 24 |

### `ui/uiengine`

14 matching, 0 partial, 3 not started (17 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `UIAsciiToUnicode(unsigned short*, const char*)` | Matching | 100.00% | 48 |
| `cUIEngine::cUIEngine(void)` | Matching | 100.00% | 104 |
| `cUIEngine::update` | Matching | 100.00% | 64 |
| `cUITextureBank::getElementByHashname(unsigned int)` | Matching | 100.00% | 56 |
| `cUIFontInterface::getFontByHashName(unsigned int)` | Matching | 100.00% | 72 |
| `cUIFontInterface::addFontEntry(int, char *, unsigned int)` | Matching | 100.00% | 56 |
| `cUIFontInterface::loadFonts` | Matching | 99.77% | 176 |
| `cUITextureBank::setData(char const *, char *)` | Matching | 99.24% | 584 |
| `cUIEngine::render2D` | Matching | 99.19% | 544 |
| `cUIEngine::addScreenByHashName(cUIState *, unsigned int, cUIScreen *)` | Matching | 98.46% | 312 |
| `cUIEngine::~cUIEngine(void)` | Matching | 98.08% | 208 |
| `cUITextureBank::~cUITextureBank(void)` | Matching | 97.88% | 192 |
| `cUIFontInterface::purgeFonts` | Matching | 96.67% | 120 |
| `cUIEngine::loadFile(char const *)` | Matching | 96.56% | 128 |

### `ui/uigroup`

7 matching, 0 partial, 0 not started (7 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIGroup::setFocus(bool)` | Matching | 100.00% | 120 |
| `cUIGroup::getObjectByHashName(unsigned int)` | Matching | 100.00% | 136 |
| `cUIGroup::render2D(float, float)` | Matching | 97.62% | 168 |
| `cUIGroup::update(unsigned short)` | Matching | 97.06% | 136 |
| `cUIGroup::render3D(cUIRenderContext *)` | Matching | 96.43% | 112 |
| `cUIGroup::updateLocale` | Matching | 95.83% | 96 |
| `cUIGroup::onInput(cUIInput const *)` | Matching | 95.42% | 96 |

### `ui/uiicon`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIIcon::setTextureByHashValue(int)` | Matching | 100.00% | 56 |

### `ui/uilistbox`

12 matching, 0 partial, 5 not started (17 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIListBox::getFont` | Matching | 100.00% | 80 |
| `cUIListBox::setUnicodePrivate(unsigned char, unsigned short const *)` | Matching | 100.00% | 168 |
| `cUIListBox::updateLocale` | Matching | 100.00% | 216 |
| `cUIListBox::addEntryByAsciiString(char const *, void *)` | Matching | 100.00% | 184 |
| `cUIListBox::deleteAllEntries` | Matching | 100.00% | 152 |
| `cUIListBox::getCurrentEntryData(void) const` | Matching | 100.00% | 48 |
| `cUIListBox::getEntryByData(void *, unsigned char *)` | Matching | 100.00% | 64 |
| `cUIListBox::addEntryByStringID(unsigned int, void *)` | Matching | 98.48% | 264 |
| `cUIListBox::setUIData(tUIBaseObject *)` | Matching | 98.42% | 256 |
| `cUIListBox::setEntryByAsciiString(unsigned char, char const *, void *)` | Matching | 98.19% | 232 |
| `cUIListBox::cUIListBox(cUIScreen *, cUIThing *)` | Matching | 97.83% | 184 |
| `cUIListBox::setCurrentEntryByIndex(unsigned char)` | Matching | 87.50% | 32 |

### `ui/uimenu`

11 matching, 0 partial, 3 not started (14 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIMenu::setFocus(bool)` | Matching | 100.00% | 408 |
| `cUIMenu::setUIData(tUIBaseObject *)` | Matching | 100.00% | 64 |
| `cUIMenu::setInputMap(char)` | Matching | 100.00% | 80 |
| `cUIMenu::getNext` | Matching | 100.00% | 248 |
| `cUIMenu::getPrev` | Matching | 100.00% | 240 |
| `cUIMenu::onInputChangeItem(unsigned char)` | Matching | 100.00% | 360 |
| `cUIMenu::findFirstHighlightable(unsigned char)` | Matching | 100.00% | 200 |
| `cUIMenu::setSelected(cUIThing *, bool)` | Matching | 98.86% | 352 |
| `cUIMenu::setSelectedByIndex(unsigned char)` | Matching | 98.81% | 336 |
| `cUIMenu::render2D(float, float)` | Matching | 97.92% | 192 |
| `cUIMenu::setScrollableMenu(unsigned char)` | Matching | 94.44% | 72 |

### `ui/uipair`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIPair::tAttrPair::tAttrPair(void)` | Matching | 100.00% | 32 |

### `ui/uiscreen`

28 matching, 0 partial, 10 not started (38 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIThread::deleteThread` | Matching | 100.00% | 64 |
| `cUIScreen::getPrimaryThread` | Matching | 100.00% | 96 |
| `cUIScreen::jumpToFrame(unsigned short)` | Matching | 100.00% | 80 |
| `cUIScreen::parseKeyframePause(tUIFrameHeader *, tUIKCPBase *, cUIThread *)` | Matching | 100.00% | 24 |
| `cUIScreen::parseObjectSetPos(tUIFrameHeader *, tUIKCPBase *, cUIThread *)` | Matching | 100.00% | 96 |
| `cUIScreen::parseObjectVisible(tUIFrameHeader *, tUIKCPBase *, cUIThread *)` | Matching | 100.00% | 8 |
| `cUIScreen::parseEventAudio(tUIFrameHeader *, tUIKCPBase *, cUIThread *)` | Matching | 100.00% | 8 |
| `cUIScreen::parseEventTrigger(tUIFrameHeader *, tUIKCPBase *, cUIThread *)` | Matching | 100.00% | 128 |
| `cUIScreen::parseScreenFocusLose(tUIFrameHeader *, tUIKCPBase *, cUIThread *)` | Matching | 100.00% | 72 |
| `cUIScreen::parseScreenStart(tUIFrameHeader *, tUIKCPBase *, cUIThread *)` | Matching | 100.00% | 8 |
| `cUIScreen::parseScreenEnd(tUIFrameHeader *, tUIKCPBase *, cUIThread *)` | Matching | 100.00% | 56 |
| `cUIScrollBar::setScrollVisibile(bool)` | Matching | 100.00% | 192 |
| `cUIScreen::createAllObjects` | Matching | 99.87% | 312 |
| `cUIScreen::playFrame(unsigned short, cUIThread::tType)` | Matching | 99.77% | 264 |
| `cUIScreen::setData(tUIScreenHeader *)` | Matching | 99.75% | 160 |
| `cUIScreen::playFrameByThread(cUIThread *)` | Matching | 99.26% | 592 |
| `cUIScreen::update` | Matching | 98.28% | 232 |
| `cUIScreen::~cUIScreen(void)` | Matching | 98.22% | 304 |
| `cUIScrollBar::render2D(float, float)` | Matching | 97.83% | 184 |
| `cUIScreen::parseObjectAnim(tUIFrameHeader *, tUIKCPBase *, cUIThread *)` | Matching | 97.06% | 136 |
| `cUIScreen::parseKeyframeSpawn(tUIFrameHeader *, tUIKCPBase *, cUIThread *)` | Matching | 96.43% | 112 |
| `cUIScreen::getObjectByHashName(unsigned int)` | Matching | 95.83% | 96 |
| `cUIScreen::parseKeyframeJump(tUIFrameHeader *, tUIKCPBase *, cUIThread *)` | Matching | 95.45% | 88 |
| `cUIScreen::getFrameByIndex(unsigned short)` | Matching | 95.00% | 80 |
| `cUIScreen::getFrameByLabel(unsigned int)` | Matching | 94.44% | 72 |
| `cUIScreen::parseScreenFocusGain(tUIFrameHeader *, tUIKCPBase *, cUIThread *)` | Matching | 90.00% | 40 |
| `cUIScreen::onInput(cUIInput const *)` | Matching | 87.50% | 32 |
| `cUIScrollBar::setUIData(tUIBaseObject *)` | Matching | 87.50% | 32 |

### `ui/uisound`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUISoundInterface::cUISoundInterface(void)` | Matching | 83.33% | 24 |

### `ui/uistate`

17 matching, 0 partial, 3 not started (20 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIState::onCreateScreen` | Matching | 100.00% | 8 |
| `cUIState::onGainTransition(bool)` | Matching | 100.00% | 8 |
| `cUIState::onInputBegin(cUIInput *)` | Matching | 100.00% | 8 |
| `cUIState::onLoseTransition` | Matching | 100.00% | 8 |
| `cUIState::onLoseFocus(cUIState *)` | Matching | 100.00% | 8 |
| `cUIState::onPreRender2D` | Matching | 100.00% | 8 |
| `cUIState::onScreenEvent(cUIScreen *, unsigned int)` | Matching | 100.00% | 8 |
| `cUIState::getParentState` | Matching | 100.00% | 8 |
| `cUIState::setUserNum(char)` | Matching | 100.00% | 8 |
| `cUIState::onPopupEvent(cUIState *, unsigned int)` | Matching | 100.00% | 8 |
| `cUIState::onWidgetCreate(cUIThing *)` | Matching | 100.00% | 8 |
| `cUIState::onWidgetEvent(cUIThing *, unsigned int)` | Matching | 100.00% | 8 |
| `cUIState::onWidgetMenu(cUIMenu *, unsigned int, unsigned int)` | Matching | 100.00% | 8 |
| `cUIState::onWidgetPair(cUIPair *, unsigned int)` | Matching | 100.00% | 8 |
| `cUIState::onWidgetListBox(cUIListBox *, unsigned int)` | Matching | 100.00% | 8 |
| `cUIState::getData(int)` | Matching | 100.00% | 8 |
| `cUIState::handleEvent(int, void *)` | Matching | 100.00% | 8 |

### `ui/uistatestack`

15 matching, 2 partial, 5 not started (22 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIStateStack::checkForState(char)` | Matching | 100.00% | 128 |
| `func_0039ECA8()` | Matching | 100.00% | 8 |
| `cUIStateStack::pushExplicit(cUIState *)` | Matching | 100.00% | 88 |
| `cUIStateStack::pushPopup(cUIState *)` | Matching | 100.00% | 144 |
| `cUIStateStack::push(cUIState *)` | Matching | 100.00% | 192 |
| `cUIStateStack::popToStateInclusive` | Matching | 100.00% | 160 |
| `cUIStateStack::purgeNormalStates` | Matching | 100.00% | 136 |
| `cUIStateStack::getCurrentState` | Matching | 100.00% | 96 |
| `cUIStateStack::~cUIStateStack(void)` | Matching | 99.78% | 184 |
| `cUIStateStack::setVisibleToChain(cUIState *, bool, bool)` | Partial | 99.71% | 136 |
| `cUIStateStack::pushCheck(cUIState *)` | Matching | 98.75% | 320 |
| `cUIStateStack::destroyStates` | Matching | 98.53% | 272 |
| `cUIStateStack::pushSpecial(cUIState *, bool, bool)` | Matching | 98.21% | 224 |
| `cUIStateStack::enableState(char)` | Matching | 98.08% | 208 |
| `cUIStateStack::render2D` | Matching | 98.00% | 200 |
| `cUIStateStack::findState(unsigned int)` | Matching | 97.73% | 176 |
| `cUIStateStack::pop(int)` | Partial | 85.00% | 112 |

### `ui/uitext`

14 matching, 0 partial, 1 not started (15 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIText::cUIText(cUIScreen *, cUIThing *)` | Matching | 100.00% | 168 |
| `cUIText::getFont` | Matching | 100.00% | 56 |
| `cUIText::setAsciiString(char const *)` | Matching | 100.00% | 32 |
| `cUIText::setUnicodeString(unsigned short const *)` | Matching | 100.00% | 32 |
| `cUIText::setUnicodeStringByID(unsigned int)` | Matching | 100.00% | 48 |
| `cUIText::setUnicodeStringWrap(unsigned short const *)` | Matching | 99.89% | 400 |
| `cUIText::setUnicodeStringPrivate(unsigned short const *)` | Matching | 99.75% | 336 |
| `cUIText::setUIData(tUIBaseObject *)` | Matching | 98.42% | 256 |
| `cUIText::updateLocale` | Matching | 97.92% | 192 |
| `cUIText::setAsciiStringPrivate(char const *)` | Matching | 97.22% | 144 |
| `cUIText::getNumTextLines` | Matching | 96.39% | 112 |
| `cUIText::deleteText` | Matching | 95.45% | 88 |
| `cUIText::getAsciiString(void) const` | Matching | 90.00% | 40 |
| `cUIText::getUnicodeString(void) const` | Matching | 90.00% | 40 |

### `ui/uitextscroll`

10 matching, 0 partial, 4 not started (14 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUITextScroll::setInputMap(char)` | Matching | 100.00% | 80 |
| `cUITextScroll::updateLocale` | Matching | 100.00% | 128 |
| `cUITextScroll::onInput(cUIInput const *)` | Matching | 100.00% | 424 |
| `cUITextScroll::clearBuffer` | Matching | 100.00% | 152 |
| `cUITextScroll::addUnicodeString(unsigned short const *)` | Matching | 100.00% | 136 |
| `cUITextScroll::addUnicodeStringByID(unsigned int)` | Matching | 100.00% | 120 |
| `cUITextScroll::addUnicodeStringWrap(unsigned short const *)` | Matching | 99.10% | 488 |
| `cUITextScroll::allocLine` | Matching | 97.50% | 160 |
| `cUITextScroll::getFont` | Matching | 93.75% | 64 |
| `cUITextScroll::setUnicodeStringWrap(unsigned short const *)` | Matching | 93.75% | 64 |

### `ui/uithing`

14 matching, 0 partial, 4 not started (18 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIThing::~cUIThing(void)` | Matching | 100.00% | 128 |
| `cUIThing::setUIData(tUIBaseObject *)` | Matching | 100.00% | 184 |
| `cUIThing::applyPivot(t3Vector *, t3Vector const &)` | Matching | 100.00% | 152 |
| `cUIThing::getEngine` | Matching | 100.00% | 16 |
| `cUIThing::getKeyframerEvent(char)` | Matching | 100.00% | 40 |
| `cUIThing::setChannelDataKCP(unsigned int, short *)` | Matching | 98.60% | 312 |
| `cUIThing::cUIThing(cUIScreen *, cUIThing *)` | Matching | 98.57% | 280 |
| `cUIThing::setChannelData(unsigned short, float)` | Matching | 98.40% | 272 |
| `cUIThing::playAnimation(cUIAnimation *, unsigned char, unsigned short, bool)` | Matching | 96.43% | 112 |
| `cUIThing::deleteAnimation` | Matching | 94.44% | 72 |
| `cUIThing::update(unsigned short)` | Matching | 94.44% | 72 |
| `cUIThing::getObjectByHashName(unsigned int)` | Matching | 83.33% | 24 |
| `cUIThing::getSound(char) const` | Matching | 83.33% | 24 |
| `cUIThing::setSound(char, int)` | Matching | 83.33% | 24 |

### `ui/uivector`

9 matching, 0 partial, 1 not started (10 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cUIVector::cUIVector(cUIScreen *, cUIThing *)` | Matching | 100.00% | 112 |
| `cUIVector::setColour(tARGB const &)` | Matching | 100.00% | 296 |
| `cUIVector::setUIData(tUIBaseObject *)` | Matching | 100.00% | 528 |
| `cUIVector::getSize(t3Vector &)` | Matching | 100.00% | 200 |
| `cUIVector::setSize(t3Vector const &)` | Matching | 100.00% | 208 |
| `cUIVector::setChannelDataKCP(unsigned int, short *)` | Matching | 99.79% | 496 |
| `cUIVector::setChannelData(unsigned short, float)` | Matching | 98.59% | 312 |
| `cUIVector::~cUIVector(void)` | Matching | 97.62% | 168 |
| `cUIVector::update(unsigned short)` | Matching | 94.44% | 72 |

### `util/bxmemcard`

2 matching, 0 partial, 1 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2MemCard::Init` | Matching | 99.95% | 328 |
| `cPS2MemCard::cPS2MemCard(void)` | Matching | 92.86% | 56 |

### `util/bxps2memcard`

75 matching, 0 partial, 18 not started (93 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPS2MemCard::func_002C4290(int)` | Matching | 100.00% | 32 |
| `cPS2MemCard::DeleteFileSlot(int)` | Matching | 100.00% | 32 |
| `cPS2MemCard::GetDataSize` | Matching | 100.00% | 8 |
| `cPS2MemCard::SetDataSize(int)` | Matching | 100.00% | 8 |
| `cPS2MemCard::StartFileSlotWrite(int, char *, int)` | Matching | 100.00% | 96 |
| `cPS2MemCard::WriteData(char *, int)` | Matching | 100.00% | 40 |
| `cPS2MemCard::IsWriteWaiting` | Matching | 100.00% | 16 |
| `cPS2MemCard::ReadData(char *, int)` | Matching | 100.00% | 40 |
| `cPS2MemCard::IsReadWaiting` | Matching | 100.00% | 16 |
| `cPS2MemCard::IsBusy` | Matching | 100.00% | 40 |
| `cPS2MemCard::DidFormatFail` | Matching | 100.00% | 104 |
| `cPS2MemCard::DidErrorOccur` | Matching | 100.00% | 32 |
| `cPS2MemCard::func_002C5250` | Matching | 100.00% | 40 |
| `cPS2MemCard::func_002C5278` | Matching | 100.00% | 96 |
| `cPS2MemCard::IsInvalid(int)` | Matching | 100.00% | 32 |
| `cPS2MemCard::IsAvailable(int)` | Matching | 100.00% | 88 |
| `cPS2MemCard::IsFormatted(int)` | Matching | 100.00% | 24 |
| `cPS2MemCard::func_002C53C8(int)` | Matching | 100.00% | 24 |
| `cPS2MemCard::SetTitleString(int)` | Matching | 100.00% | 8 |
| `cPS2MemCard::SetBrokenFile(int)` | Matching | 100.00% | 24 |
| `cPS2MemCard::func_002C5570(int)` | Matching | 100.00% | 24 |
| `cPS2MemCard::IsFileSlotBroken(int)` | Matching | 100.00% | 56 |
| `cPS2MemCard::IsFileSlotDisabled(int)` | Matching | 100.00% | 24 |
| `cPS2MemCard::GetLastSavedFile` | Matching | 100.00% | 448 |
| `cPS2MemCard::SetFileSlotInfo(char const *, int)` | Matching | 100.00% | 32 |
| `cPS2MemCard::IsEncodingCorrect(int)` | Matching | 100.00% | 8 |
| `cPS2MemCard::IsEncodingCorrect` | Matching | 100.00% | 8 |
| `cPS2MemCard::IsRemovable(int)` | Matching | 100.00% | 8 |
| `cPS2MemCard::GetBlockSize` | Matching | 100.00% | 8 |
| `cPS2MemCard::GetTotalSpace` | Matching | 100.00% | 8 |
| `cPS2MemCard::SpaceRequired(int)` | Matching | 100.00% | 32 |
| `cPS2MemCard::IsDamaged(int)` | Matching | 100.00% | 8 |
| `cPS2MemCard::GetFreeDirEntries` | Matching | 100.00% | 8 |
| `cPS2MemCard::func_002C67E8(int)` | Matching | 100.00% | 40 |
| `cPS2MemCard::func_002C6810(char const *)` | Matching | 100.00% | 56 |
| `cPS2MemCard::func_002C68C8(int, char *)` | Matching | 100.00% | 40 |
| `cPS2MemCard::func_002C6968(char const *, int)` | Matching | 100.00% | 56 |
| `cPS2MemCard::func_002C6A60(int, int)` | Matching | 100.00% | 40 |
| `cPS2MemCard::func_002C6B50(char *, int)` | Matching | 100.00% | 40 |
| `cPS2MemCard::func_002C6BD0(char *, int)` | Matching | 100.00% | 40 |
| `cPS2MemCard::func_002C6C50(char const *, int)` | Matching | 100.00% | 56 |
| `cPS2MemCard::CleanUp` | Matching | 99.91% | 136 |
| `cPS2MemCard::StartFileSlotWrite(unsigned short const *, char *, int)` | Matching | 99.67% | 120 |
| `cPS2MemCard::StartFileSlotWrite(char const *, char *, int)` | Matching | 99.67% | 120 |
| `cPS2MemCard::func_002C4410` | Matching | 99.64% | 112 |
| `cPS2MemCard::GetDeviceName(int, unsigned short *, int)` | Matching | 99.52% | 176 |
| `cPS2MemCard::GetTitleString(int, unsigned short *)` | Matching | 98.30% | 344 |
| `cPS2MemCard::func_002C6280` | Matching | 98.21% | 224 |
| `cPS2MemCard::GetNumFiles` | Matching | 96.67% | 120 |
| `cPS2MemCard::CheckDevice(int)` | Matching | 95.83% | 96 |
| `cPS2MemCard::StartFileSlotRead(int, char *, int)` | Matching | 95.45% | 88 |
| `cPS2MemCard::CreateFileSlot(char const *)` | Matching | 95.00% | 88 |
| `cPS2MemCard::CreateFileSlot(unsigned short const *)` | Matching | 95.00% | 88 |
| `cPS2MemCard::ClearCardChanged` | Matching | 93.75% | 64 |
| `cPS2MemCard::func_002C6CE0(char const *)` | Matching | 92.86% | 56 |
| `cPS2MemCard::func_002C54D0(int, char *)` | Matching | 91.67% | 48 |
| `cPS2MemCard::HasFileName(int)` | Matching | 91.67% | 48 |
| `cPS2MemCard::IsRemovable` | Matching | 91.67% | 48 |
| `cPS2MemCard::SpaceRequired` | Matching | 91.67% | 48 |
| `cPS2MemCard::IsDamaged` | Matching | 91.67% | 48 |
| `cPS2MemCard::func_002C52D8` | Matching | 90.00% | 40 |
| `cPS2MemCard::FileExistsError` | Matching | 90.00% | 40 |
| `cPS2MemCard::GetFileDate(int, unsigned short *)` | Matching | 89.00% | 40 |
| `cPS2MemCard::GetFileTime(int, unsigned short *)` | Matching | 89.00% | 40 |
| `cPS2MemCard::Format` | Matching | 87.50% | 32 |
| `cPS2MemCard::SetWriteClose` | Matching | 87.50% | 32 |
| `cPS2MemCard::SetReadClose` | Matching | 87.50% | 32 |
| `cPS2MemCard::GetFreeSpace` | Matching | 87.50% | 32 |
| `cPS2MemCard::SetTitleString(unsigned short const *)` | Matching | 87.50% | 32 |
| `cPS2MemCard::func_002C6A08` | Matching | 87.50% | 32 |
| `cPS2MemCard::func_002C6AE0` | Matching | 87.50% | 32 |
| `cPS2MemCard::func_002C5320(int)` | Matching | 83.33% | 24 |
| `cPS2MemCard::SetWriteFailed` | Matching | 75.00% | 16 |
| `cPS2MemCard::SetReadFailed` | Matching | 75.00% | 16 |
| `cPS2MemCard::func_002C63E8(int)` | Matching | 75.00% | 16 |

### `util/comm/commendian`

3 matching, 0 partial, 0 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `get_t3Vector(char**, t3Vector&)` | Matching | 100.00% | 136 |
| `get_float(char**, float&)` | Matching | 94.44% | 72 |
| `get_uint(char**, unsigned int&)` | Matching | 94.44% | 72 |

### `util/consoleconfig`

3 matching, 0 partial, 8 not started (11 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cConsoleConfig::func_002C6F78(unsigned short *, int, int, int, int, eConsoleTimeFormat)` | Matching | 100.00% | 192 |
| `cPS2ConsoleConfig::cPS2ConsoleConfig(void)` | Matching | 99.86% | 584 |
| `cConsoleConfig::construct` | Matching | 92.14% | 56 |

### `util/huffread`

5 matching, 1 partial, 0 not started (6 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `HUFF_size` | Matching | 100.00% | 80 |
| `HUFF_decompress(unsigned char *, unsigned char *)` | Partial | 99.49% | 3208 |
| `HUFF_about` | Matching | 99.17% | 288 |
| `HUFF_is` | Matching | 97.73% | 176 |
| `ggetm(const void*, int)` | Matching | 92.86% | 56 |
| `HUFF_decode` | Matching | 87.50% | 32 |

### `util/huffwrite`

13 matching, 0 partial, 0 not started (13 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `HUFF_deltabytes(unsigned char *, unsigned char *, int)` | Matching | 100.00% | 64 |
| `HUFF_treechase(HuffEncodeContext*, unsigned int, unsigned int)` | Matching | 100.00% | 120 |
| `HUFF_maketree(HuffEncodeContext*)` | Matching | 100.00% | 512 |
| `HUFF_minrep(HuffEncodeContext*, unsigned int, unsigned int)` | Matching | 100.00% | 264 |
| `HUFF_writeexp(HuffEncodeContext*, HUFFMemStruct*, unsigned int)` | Matching | 100.00% | 120 |
| `HUFF_packfile(HuffEncodeContext *, HUFFMemStruct *, HUFFMemStruct *, int, int)` | Matching | 100.00% | 416 |
| `HUFF_analysis(HuffEncodeContext*, unsigned int, unsigned int)` | Matching | 99.87% | 3072 |
| `HUFF_pack(HuffEncodeContext*, HUFFMemStruct*, unsigned int)` | Matching | 99.69% | 1304 |
| `HUFF_writenum(HuffEncodeContext*, HUFFMemStruct*, unsigned int)` | Matching | 99.09% | 440 |
| `HUFF_init(HuffEncodeContext*)` | Matching | 98.81% | 336 |
| `HUFF_encode` | Matching | 98.49% | 344 |
| `HUFF_writebits(HuffEncodeContext*, HUFFMemStruct*, unsigned int, unsigned int)` | Matching | 98.39% | 248 |
| `HUFF_writecode(HuffEncodeContext*, HUFFMemStruct*, unsigned int)` | Matching | 95.00% | 80 |

### `util/localefile`

2 matching, 0 partial, 2 not started (4 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cLocaleFile::~cLocaleFile(void)` | Matching | 100.00% | 80 |
| `cLocaleFile::InitLocale(char const *, char)` | Matching | 98.04% | 224 |

### `util/menu`

156 matching, 0 partial, 17 not started (173 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cMenuItem::input` | Matching | 100.00% | 112 |
| `cMenuItem::canHaveFocus` | Matching | 100.00% | 72 |
| `cMenuItem::gainFocus(tMIGainFocus)` | Matching | 100.00% | 8 |
| `cMenuItem::loseFocus` | Matching | 100.00% | 8 |
| `cMenuItem::getKey` | Matching | 100.00% | 32 |
| `cMenuItem::getLeft` | Matching | 100.00% | 32 |
| `cMenuItem::getRight` | Matching | 100.00% | 32 |
| `cMenuItem::getUp` | Matching | 100.00% | 32 |
| `cMenuItem::getDown` | Matching | 100.00% | 32 |
| `cMenuItem::getLeftShift` | Matching | 100.00% | 32 |
| `cMenuItem::getRightShift` | Matching | 100.00% | 32 |
| `cMenuItem::textRender(tRect const &, char const *, char const *, char const *, tARGB const &, tARGB const &)` | Matching | 100.00% | 544 |
| `cMenuItem::textRender(tRect const &, char const *, char const *, char const *)` | Matching | 100.00% | 208 |
| `cMenu::nextFocus` | Matching | 100.00% | 216 |
| `cMenu::onCommand(cMenuItem *, int)` | Matching | 100.00% | 8 |
| `cMenu::onChange(cMenuItem *)` | Matching | 100.00% | 8 |
| `cMenu::drawBox(tRect const &, bool)` | Matching | 100.00% | 72 |
| `cMenu::getFocus` | Matching | 100.00% | 40 |
| `cMenu::getFocusItem` | Matching | 100.00% | 48 |
| `cMenu::onGainFocus(cMenuSys *)` | Matching | 100.00% | 112 |
| `cMenu::onLoseFocus` | Matching | 100.00% | 72 |
| `cMenuSys::init` | Matching | 100.00% | 40 |
| `cMenuSys::activate(int)` | Matching | 100.00% | 8 |
| `cMenuSys::getKey` | Matching | 100.00% | 8 |
| `cMenuSys::getVKey` | Matching | 100.00% | 8 |
| `cMenuSys::getAsciiKey` | Matching | 100.00% | 8 |
| `cMenuSys::getLeft` | Matching | 100.00% | 32 |
| `cMenuSys::getRight` | Matching | 100.00% | 32 |
| `cMenuSys::getUp` | Matching | 100.00% | 32 |
| `cMenuSys::getDown` | Matching | 100.00% | 32 |
| `cMenuSys::getLeftShift` | Matching | 100.00% | 56 |
| `cMenuSys::getRightShift` | Matching | 100.00% | 56 |
| `cMenuSys::pushMenu(cMenu *)` | Matching | 100.00% | 168 |
| `cMenuSys::popMenu` | Matching | 100.00% | 160 |
| `cBoolMenuItem::render(tRect const &)` | Matching | 100.00% | 88 |
| `cSubMenuItem::input` | Matching | 100.00% | 112 |
| `cCommandMenuItem::init(char const *, int)` | Matching | 100.00% | 16 |
| `cCommandMenuItem::render(tRect const &)` | Matching | 100.00% | 64 |
| `cCallbackMenuItem::preRender` | Matching | 100.00% | 56 |
| `cCallbackMenuItem::render(tRect const &)` | Matching | 100.00% | 40 |
| `cNullMenuItem::canHaveFocus` | Matching | 100.00% | 8 |
| `cSpaceMenuItem::canHaveFocus` | Matching | 100.00% | 8 |
| `cSpaceMenuItem::render(tRect const &)` | Matching | 100.00% | 8 |
| `cCharMenuItem::preRender` | Matching | 100.00% | 56 |
| `cIntMenuItem::setMinMax(int, int)` | Matching | 100.00% | 64 |
| `cIntMenuItem::preRender` | Matching | 100.00% | 56 |
| `cFloatMenuItem::zeroValue` | Matching | 100.00% | 40 |
| `cFloatMenuItem::preRender` | Matching | 100.00% | 56 |
| `cFloatMenuItem::render(tRect const &)` | Matching | 100.00% | 112 |
| `cAngleMenuItem::preRender` | Matching | 100.00% | 56 |
| `cExpandMenuItem::zeroValue` | Matching | 100.00% | 48 |
| `cExpandMenuItem::onChange(cMenuItem *)` | Matching | 100.00% | 48 |
| `cExpandMenuItem::preRender` | Matching | 100.00% | 464 |
| `cRGBTitleMenuItem::canHaveFocus` | Matching | 100.00% | 8 |
| `cRGBTitleMenuItem::preRender` | Matching | 100.00% | 128 |
| `cVectorTitleMenuItem::canHaveFocus` | Matching | 100.00% | 8 |
| `cVectorMenuItem::input` | Matching | 100.00% | 288 |
| `cMenuSys::input` | Matching | 99.99% | 392 |
| `cCharMenuItem::input` | Matching | 99.98% | 536 |
| `cIntMenuItem::input` | Matching | 99.98% | 536 |
| `cColorMenuItem::input` | Matching | 99.97% | 368 |
| `cMenuSys::render` | Matching | 99.96% | 104 |
| `cMenu::preRender` | Matching | 99.95% | 376 |
| `cARGBMenuItem::cARGBMenuItem(int, char const *, tARGB *)` | Matching | 99.86% | 288 |
| `cVectorTitleMenuItem::render(tRect const &)` | Matching | 99.76% | 168 |
| `cColorMenuItem::preRender` | Matching | 99.76% | 736 |
| `cCharMenuItem::cCharMenuItem(int, char *, char, char, char const *)` | Matching | 99.71% | 136 |
| `cIntMenuItem::cIntMenuItem(int, int *, int, int, char const *)` | Matching | 99.69% | 128 |
| `cAngleMenuItem::render(tRect const &)` | Matching | 99.63% | 120 |
| `cFloatMenuItem::cFloatMenuItem(void)` | Matching | 99.58% | 96 |
| `cSubMenuItem::cSubMenuItem(cMenu *, char const *)` | Matching | 99.55% | 88 |
| `cColorMenuItem::cColorMenuItem(tARGB *, cColorMenuItem::tCMIColor)` | Matching | 99.55% | 88 |
| `cRGBTitleMenuItem::cRGBTitleMenuItem(char const *, tARGB *)` | Matching | 99.55% | 88 |
| `cVectorTitleMenuItem::cVectorTitleMenuItem(char const *, t3Vector *)` | Matching | 99.55% | 88 |
| `cCharMenuItem::cCharMenuItem(int)` | Matching | 99.50% | 80 |
| `cIntMenuItem::cIntMenuItem(int)` | Matching | 99.50% | 80 |
| `cVectorMenuItem::cVectorMenuItem(int, t3Vector *, float, float, char const *)` | Matching | 99.50% | 320 |
| `cPopMenuItem::cPopMenuItem(char const *)` | Matching | 99.44% | 72 |
| `cCommandMenuItem::cCommandMenuItem(void)` | Matching | 99.44% | 72 |
| `cNullMenuItem::cNullMenuItem(char const *)` | Matching | 99.44% | 72 |
| `cSpaceMenuItem::cSpaceMenuItem(int)` | Matching | 99.44% | 72 |
| `cMenuItem::textPreRender(char const *, char const *, char const *)` | Matching | 99.40% | 672 |
| `cEnumMenuItem::cEnumMenuItem(int)` | Matching | 99.38% | 64 |
| `cCallbackMenuItem::cCallbackMenuItem(void)` | Matching | 99.38% | 64 |
| `cExpandMenuItem::cExpandMenuItem(void)` | Matching | 99.33% | 120 |
| `cExpandMenuItem::cExpandMenuItem(int, cMenuItem *)` | Matching | 99.33% | 120 |
| `cEnumMenuItem::input` | Matching | 99.28% | 552 |
| `cFloatMenuItem::input` | Matching | 99.19% | 512 |
| `cMenuItem::~cMenuItem(void)` | Matching | 99.17% | 48 |
| `cMenu::~cMenu(void)` | Matching | 99.17% | 48 |
| `prettyFloat(float)` | Matching | 99.16% | 296 |
| `cAngleMenuItem::input` | Matching | 98.89% | 376 |
| `cExpandMenuItem::render(tRect const &)` | Matching | 98.81% | 336 |
| `cEnumMenuItem::preRender` | Matching | 98.61% | 288 |
| `cBoolMenuItem::preRender` | Matching | 98.53% | 272 |
| `cExpandMenuItem::input` | Matching | 98.33% | 240 |
| `cMenu::prevFocus` | Matching | 98.21% | 224 |
| `cTextMenuItem::preRender` | Matching | 98.17% | 240 |
| `cBoolMenuItem::input` | Matching | 98.08% | 208 |
| `cMenu::remItem(int)` | Matching | 97.92% | 192 |
| `cMenu::setFocus(int)` | Matching | 97.50% | 160 |
| `cVectorTitleMenuItem::preRender` | Matching | 97.50% | 176 |
| `cEnumMenuItem::render(tRect const &)` | Matching | 97.22% | 144 |
| `cMenu::input` | Matching | 97.06% | 136 |
| `cMenu::addItem(cMenuItem *, int)` | Matching | 97.06% | 136 |
| `cCommandMenuItem::input` | Matching | 97.06% | 136 |
| `cFloatMenuItem::cFloatMenuItem(int, float *, float, float, char const *)` | Matching | 96.94% | 144 |
| `cExpandMenuItem::setTitle(cMenuItem *)` | Matching | 96.88% | 128 |
| `cExpandMenuItem::gainFocus(tMIGainFocus)` | Matching | 96.88% | 128 |
| `cAngleMenuItem::cAngleMenuItem(int, float *, float, float, char const *)` | Matching | 96.56% | 128 |
| `cPopMenuItem::input` | Matching | 96.43% | 112 |
| `cCallbackMenuItem::input` | Matching | 96.43% | 112 |
| `cTextMenuItem::cTextMenuItem(char const *, char const *)` | Matching | 96.43% | 112 |
| `cBoolMenuItem::cBoolMenuItem(int, bool *, char const *, char const *, char const *)` | Matching | 96.33% | 120 |
| `cEnumMenuItem::cEnumMenuItem(int, int *, char const *, int, tCFMEnumTag const *)` | Matching | 96.33% | 120 |
| `cMenu::checkFocus` | Matching | 95.45% | 88 |
| `cCommandMenuItem::preRender` | Matching | 95.45% | 88 |
| `cCommandMenuItem::cCommandMenuItem(int, char const *, int)` | Matching | 95.42% | 96 |
| `cCharMenuItem::render(tRect const &)` | Matching | 95.42% | 96 |
| `cIntMenuItem::render(tRect const &)` | Matching | 95.42% | 96 |
| `cMenu::postRender` | Matching | 95.32% | 88 |
| `cCallbackMenuItem::cCallbackMenuItem(int, char const *, void (*)(void))` | Matching | 95.00% | 88 |
| `cSpaceMenuItem::preRender` | Matching | 95.00% | 80 |
| `cCharMenuItem::cCharMenuItem(void)` | Matching | 95.00% | 88 |
| `cCharMenuItem::setMinMax(int, int)` | Matching | 95.00% | 80 |
| `cIntMenuItem::cIntMenuItem(void)` | Matching | 95.00% | 88 |
| `cEnumMenuItem::cEnumMenuItem(void)` | Matching | 93.89% | 72 |
| `cCommandMenuItem::cCommandMenuItem(int)` | Matching | 93.89% | 72 |
| `cEnumMenuItem::setEnumTagsNullTerm(tCFMEnumTag const *)` | Matching | 93.75% | 64 |
| `cExpandMenuItem::remAllItems` | Matching | 93.75% | 64 |
| `cSubMenuItem::preRender` | Matching | 92.86% | 56 |
| `cPopMenuItem::preRender` | Matching | 92.86% | 56 |
| `cNullMenuItem::preRender` | Matching | 92.86% | 56 |
| `cMenuSys::cMenuSys(void)` | Matching | 91.67% | 48 |
| `cExpandMenuItemMenu::onCommand(cMenuItem *, int)` | Matching | 91.67% | 48 |
| `cExpandMenuItemMenu::onChange(cMenuItem *)` | Matching | 91.67% | 48 |
| `cExpandMenuItem::onCommand(cMenuItem *, int)` | Matching | 91.67% | 48 |
| `cExpandMenuItem::loseFocus` | Matching | 91.67% | 48 |
| `cMenuItem::activate(int)` | Matching | 90.00% | 40 |
| `cMenuItem::lock(int)` | Matching | 90.00% | 40 |
| `cMenuSys::~cMenuSys(void)` | Matching | 90.00% | 40 |
| `cSubMenuItem::render(tRect const &)` | Matching | 90.00% | 40 |
| `cPopMenuItem::render(tRect const &)` | Matching | 90.00% | 40 |
| `cNullMenuItem::render(tRect const &)` | Matching | 90.00% | 40 |
| `cCharMenuItem::zeroValue` | Matching | 90.00% | 40 |
| `cMenuItem::cMenuItem(int)` | Matching | 89.00% | 40 |
| `cMenu::cMenu(void)` | Matching | 89.00% | 40 |
| `cMenuSys::isActive` | Matching | 87.50% | 32 |
| `cIntMenuItem::zeroValue` | Matching | 87.50% | 32 |
| `cExpandMenuItem::addItem(cMenuItem *, int)` | Matching | 87.50% | 32 |
| `cExpandMenuItem::remItem(int)` | Matching | 87.50% | 32 |
| `cARGBMenuItem::input` | Matching | 87.50% | 32 |
| `cMenuItem::isActive` | Matching | 75.00% | 16 |
| `cMenuItem::isLocked` | Matching | 75.00% | 16 |
| `cMenu::remAllItems` | Matching | 75.00% | 16 |
| `cCallbackMenuItem::init(char const *, void (*)(void))` | Matching | 75.00% | 16 |

### `util/objectinterface`

19 matching, 0 partial, 4 not started (23 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cObjectInterface::getAIIndex(cBeing *)` | Matching | 100.00% | 40 |
| `cObjectInterface::runCollideScript(tCollideInfo const *, tIntersectInfo const *, cBeing *)` | Matching | 99.92% | 48 |
| `cObjectInterface::runExpireScript(tInstanceRecord *)` | Matching | 99.89% | 72 |
| `cObjectInterface::runOnLoseFocusScript(tInstanceRecord *)` | Matching | 99.89% | 72 |
| `cObjectInterface::getCameraPosition(int)` | Matching | 99.88% | 32 |
| `cObjectInterface::getNash` | Matching | 99.75% | 16 |
| `cObjectInterface::getFlagManager` | Matching | 99.75% | 16 |
| `cObjectInterface::getInstanceMan` | Matching | 99.75% | 16 |
| `cObjectInterface::getWorld` | Matching | 99.50% | 8 |
| `cObjectInterface::getPosition(int)` | Matching | 94.39% | 72 |
| `cObjectInterface::getPeakNumber` | Matching | 92.86% | 56 |
| `cObjectInterface::addToFocusBox(tInstanceRecord *)` | Matching | 91.58% | 48 |
| `cObjectInterface::runFrameUpdateScript(tInstanceRecord *)` | Matching | 89.90% | 40 |
| `cObjectInterface::getBeing(int)` | Matching | 89.90% | 40 |
| `cObjectInterface::makeDead(tInstanceRecord *, tMakeDeadData const *)` | Matching | 87.50% | 32 |
| `cObjectInterface::getNumBeings` | Matching | 83.17% | 24 |
| `cObjectInterface::getCurrentCameraNum` | Matching | 83.17% | 24 |
| `cObjectInterface::getAITick` | Matching | 83.17% | 24 |
| `cObjectInterface::getUpdateTime` | Matching | 74.75% | 16 |

### `util/ssxstatsman`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSSXStatsMan::update` | Matching | 100.00% | 8 |
| `cSSXStatsMan::render` | Matching | 100.00% | 8 |

### `util/surfprop`

1 matching, 0 partial, 1 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSurfPropCache::purge` | Matching | 100.00% | 8 |

### `viewer/viewer`

0 matching, 0 partial, 10 not started (10 total)

### `visualfx/airstreamer`

0 matching, 0 partial, 2 not started (2 total)

### `visualfx/aivisualeffectsman`

5 matching, 0 partial, 0 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002F0388()` | Matching | 100.00% | 8 |
| `cPS2AIVisualEffectsMan::cPS2AIVisualEffectsMan(void)` | Matching | 99.64% | 112 |
| `cPS2AIVisualEffectsMan::~cPS2AIVisualEffectsMan(void)` | Matching | 96.67% | 120 |
| `cAIVisualEffectsMan::construct` | Matching | 92.14% | 56 |
| `cAIVisualEffectsMan::cAIVisualEffectsMan(void)` | Matching | 87.38% | 32 |

### `visualfx/angerfx`

0 matching, 0 partial, 2 not started (2 total)

### `visualfx/attachedemitterfx`

18 matching, 0 partial, 1 not started (19 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAttachedDynamicEmitter::cAttachedDynamicEmitter(void)` | Matching | 100.00% | 64 |
| `cAttachedDynamicEmitter::~cAttachedDynamicEmitter(void)` | Matching | 100.00% | 40 |
| `cAttachedEmitterFX::cAttachedEmitterFX(cRider *)` | Matching | 100.00% | 64 |
| `cAttachedEmitterFX::cAttachedEmitterFX(cFERider *)` | Matching | 100.00% | 72 |
| `cAttachedEmitterFX::func_002F1A00` | Matching | 100.00% | 8 |
| `cAttachedEmitterFX::func_002F2268(int)` | Matching | 100.00% | 24 |
| `cAttachedEmitterFX::func_002F22B0(int)` | Matching | 100.00% | 24 |
| `cAttachedEmitterFX::func_002F22C8` | Matching | 98.69% | 704 |
| `cAttachedEmitterFX::func_002F2130(int, int)` | Matching | 98.09% | 232 |
| `cAttachedEmitterFX::~cAttachedEmitterFX(void)` | Matching | 97.68% | 176 |
| `cAttachedEmitterFX::func_002F2088` | Matching | 97.62% | 168 |
| `cAttachedEmitterFX::func_002F18D8` | Matching | 96.04% | 104 |
| `cAttachedEmitterFX::func_002F2218(int)` | Matching | 95.00% | 80 |
| `func_002F1810()` | Matching | 93.62% | 64 |
| `func_002F17D0()` | Matching | 93.06% | 64 |
| `cAttachedEmitterFX::func_002F2280(int)` | Matching | 83.33% | 24 |
| `cAttachedEmitterFX::func_002F2298(int)` | Matching | 83.33% | 24 |
| `cAttachedEmitterFX::func_002F19F0(cAnimModel *)` | Matching | 75.00% | 16 |

### `visualfx/avalanche`

23 matching, 0 partial, 17 not started (40 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cAvalanche::~cAvalanche(void)` | Matching | 100.00% | 152 |
| `tAvalanche::calculate` | Matching | 100.00% | 80 |
| `tAvalanche::addGroundCollision(int, tAvalancheNode *)` | Matching | 100.00% | 112 |
| `tActiveAvalancheNode::update(float)` | Matching | 99.99% | 304 |
| `cAvalanche::init` | Matching | 99.98% | 200 |
| `cAvalanche::end` | Matching | 99.96% | 192 |
| `cAvalanche::writeData(bool, int, int, char *, int, int)` | Matching | 99.86% | 280 |
| `cAvalanche::reset` | Matching | 99.83% | 192 |
| `cAvalanche::resolve(void *)` | Matching | 99.71% | 112 |
| `cAvalanche::LoadData` | Matching | 99.67% | 376 |
| `cAvalanche::readFromReplayFrame(cReplayFramePtr *)` | Matching | 99.32% | 592 |
| `tAvalancheNode::fixVelocity(t4Vector &)` | Matching | 99.11% | 456 |
| `cAvalanche::resolveDataPointers` | Matching | 98.98% | 408 |
| `cAvalanche::render` | Matching | 98.96% | 416 |
| `cAvalanche::writeToReplayFrame(cReplayFramePtr *)` | Matching | 97.83% | 184 |
| `cAvalanche::getTransform(tInstanceRecord *, t4Matrix &)` | Matching | 97.73% | 176 |
| `tActiveAvalancheNode::calculateScale(float)` | Matching | 97.62% | 168 |
| `tActiveAvalanche::end` | Matching | 97.60% | 168 |
| `cAvalanche::update` | Matching | 97.52% | 184 |
| `tActiveAvalanche::buildArray` | Matching | 97.11% | 152 |
| `tActiveAvalancheNode::end(bool)` | Matching | 97.06% | 136 |
| `cAvalanche::calculate` | Matching | 95.41% | 88 |
| `cAvalanche::SaveData` | Matching | 92.78% | 72 |

### `visualfx/boardsparkfx`

0 matching, 0 partial, 2 not started (2 total)

### `visualfx/boardtrailfx`

1 matching, 0 partial, 2 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBoardTrailFX::reset` | Matching | 99.94% | 400 |

### `visualfx/boardwakefx`

2 matching, 0 partial, 6 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cBoardWakeFX::reset` | Matching | 99.96% | 400 |
| `cBoardWakeFX::cWakeParams::Clear` | Matching | 91.67% | 48 |

### `visualfx/boltonfx`

0 matching, 0 partial, 7 not started (7 total)

### `visualfx/cheatfx`

3 matching, 0 partial, 10 not started (13 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002F64E8()` | Matching | 100.00% | 8 |
| `func_002F6908()` | Matching | 100.00% | 8 |
| `cCheatFX::setCheatInput(int)` | Matching | 95.83% | 96 |

### `visualfx/crowdrender2d`

5 matching, 0 partial, 3 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_002DB6D8(void*)` | Matching | 100.00% | 40 |
| `func_002DB9C8(void *, void *)` | Matching | 99.94% | 64 |
| `func_002DBA08(void*, int, int, eAnimPlayType*)` | Matching | 99.78% | 184 |
| `func_002DB700(void*, int)` | Matching | 94.44% | 72 |
| `func_002DB980(void*)` | Matching | 94.44% | 72 |

### `visualfx/cutscenetransitionman`

8 matching, 0 partial, 0 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cCutSceneTransitionMan::FindTVParameters` | Matching | 99.96% | 184 |
| `cCutSceneTransitionMan::ForceToCutSceneMode` | Matching | 99.91% | 88 |
| `cCutSceneTransitionMan::update` | Matching | 98.62% | 296 |
| `cCutSceneTransitionMan::StartCutScene(float)` | Matching | 98.00% | 200 |
| `cCutSceneTransitionMan::EndCutScene(float)` | Matching | 97.50% | 160 |
| `cCutSceneTransitionMan::cCutSceneTransitionMan(int)` | Matching | 94.44% | 72 |
| `cCutSceneTransitionMan::Pause(bool)` | Matching | 94.44% | 72 |
| `cCutSceneTransitionMan::ForceToRegularMode` | Matching | 93.69% | 64 |

### `visualfx/fxloader`

2 matching, 0 partial, 0 not started (2 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFXLoader::~cFXLoader(void)` | Matching | 99.97% | 160 |
| `cFXLoader::cFXLoader(bool)` | Matching | 99.90% | 464 |

### `visualfx/lensfx`

3 matching, 0 partial, 2 not started (5 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cLensFxMan::Reset(int)` | Matching | 100.00% | 16 |
| `cLensFxMan::AddHalo(tHaloRecord *, int)` | Matching | 100.00% | 80 |
| `cLensFxMan::AddLightHalos(tHaloRecord const **, int, GMClipCodes, int)` | Matching | 100.00% | 104 |

### `visualfx/renderstateman`

64 matching, 0 partial, 11 not started (75 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cRenderStateMan::getIrradiance(eRenderStateQueryId)` | Matching | 100.00% | 24 |
| `cRenderStateMan::resolveIrradianceName(tWPNameField &)` | Matching | 100.00% | 64 |
| `cRenderStateMan::SunPitchOffset(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::SunYawOffset(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::SunColorR(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::SunColorG(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::SunColorB(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::SunIntensity(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::SunType(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::LensIntensity(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::SunRadius(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::DrawDistance(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::SkyBoxRotation(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::FlakeSize(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::WindRotation(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::SnowFlurries(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::SnowFluffWindIntensity(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::SnowGravityMultiplier(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::LightningChance(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::SnowFlakeColourA(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::SnowFlakeColourR(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::SnowFlakeColourG(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::SnowFlakeColourB(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::SnowFluffColourA(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::SnowFluffColourR(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::SnowFluffColourG(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::SnowFluffColourB(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::FogDensity(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::FogNear(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::FogFar(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::FogColourR(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::FogColourG(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::FogColourB(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::LightGlowCutoff(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::LightGlowCutoffScale(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::LightGlowCopyIntensity(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::LightGlowSourceIntensity(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::LightGlowFrameIntensity(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::LightGlowBlend2(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::LightGlowBlend3(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::AmbientLightIntensityOffset(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::PlayerWindIntensity(eRenderStateQueryId)` | Matching | 100.00% | 72 |
| `cRenderStateMan::SnowIntensity(eRenderStateQueryId)` | Matching | 99.97% | 120 |
| `cRenderStateMan::Irradiance(tWPNameField const &)` | Matching | 99.96% | 96 |
| `cRenderStateMan::ScreenTintScaleR(eRenderStateQueryId)` | Matching | 99.96% | 96 |
| `cRenderStateMan::ScreenTintScaleG(eRenderStateQueryId)` | Matching | 99.96% | 96 |
| `cRenderStateMan::ScreenTintScaleB(eRenderStateQueryId)` | Matching | 99.96% | 96 |
| `cRenderStateMan::purge` | Matching | 99.95% | 168 |
| `cRenderStateMan::LightIrradianceName(eRenderStateQueryId)` | Matching | 99.91% | 88 |
| `cRenderStateMan::TunnelIrradianceName(eRenderStateQueryId)` | Matching | 99.91% | 88 |
| `cRenderStateMan::calculateIrradianceBlend(tARGB const &)` | Matching | 99.85% | 184 |
| `cRenderStateMan::setCustomIrradiance(char const *)` | Matching | 99.79% | 56 |
| `cRenderStateMan::setInNIS(bool)` | Matching | 99.50% | 16 |
| `cRenderStateMan::init` | Matching | 98.87% | 392 |
| `cRenderStateMan::writeToReplayFrame(cReplayFramePtr *)` | Matching | 97.22% | 144 |
| `cRenderStateMan::readFromReplayFrame(cReplayFramePtr *)` | Matching | 97.22% | 144 |
| `cRenderStateMan::WindIntensity(eRenderStateQueryId)` | Matching | 96.15% | 104 |
| `cRenderStateMan::SnowSparkleDensity(eRenderStateQueryId)` | Matching | 96.15% | 104 |
| `cRenderStateMan::SnowFluffItensity(eRenderStateQueryId)` | Matching | 95.79% | 96 |
| `cRenderStateMan::ScreenTintOffsetR(eRenderStateQueryId)` | Matching | 95.79% | 96 |
| `cRenderStateMan::ScreenTintOffsetG(eRenderStateQueryId)` | Matching | 95.79% | 96 |
| `cRenderStateMan::ScreenTintOffsetB(eRenderStateQueryId)` | Matching | 95.79% | 96 |
| `cRenderStateMan::LightIrradiance(eRenderStateQueryId)` | Matching | 90.00% | 40 |
| `cRenderStateMan::TunnelIrradiance(eRenderStateQueryId)` | Matching | 90.00% | 40 |

### `visualfx/snowfall`

5 matching, 0 partial, 6 not started (11 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSnowFall::~cSnowFall(void)` | Matching | 100.00% | 136 |
| `cSnowBox::updateForCameraPosition(t4Vector const &)` | Matching | 99.06% | 424 |
| `cSnowFall::readFromReplayFrame(cBxReplayFrame *)` | Matching | 95.45% | 88 |
| `cSnowBox::~cSnowBox(void)` | Matching | 90.00% | 40 |
| `cSnowBox::resetWind` | Matching | 83.33% | 24 |

### `visualfx/speedboostfx`

2 matching, 0 partial, 1 not started (3 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSpeedBoostFX::cSpeedBoostFX(int)` | Matching | 99.47% | 416 |
| `cSpeedBoostFX::reset` | Matching | 96.67% | 120 |

### `visualfx/splashfx`

11 matching, 2 partial, 6 not started (19 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cSplashManager::cSplashManager(int, int)` | Matching | 100.00% | 200 |
| `cSplashManager::~cSplashManager(void)` | Matching | 100.00% | 40 |
| `cSplashManager::reset` | Matching | 100.00% | 24 |
| `cSplashManager::render` | Matching | 99.97% | 752 |
| `cSplashManager::AddDrop(t2Vector const &, t2Vector const &)` | Matching | 99.96% | 104 |
| `cSplashManager::AddCrystal(t2Vector const &, int)` | Matching | 99.91% | 360 |
| `cSplashManager::AddSplashes` | Matching | 99.89% | 440 |
| `tDrop::init(t2Vector, t2Vector const &)` | Matching | 99.25% | 632 |
| `tCrystal::init(t2Vector, int)` | Partial | 98.34% | 704 |
| `cSplashManager::CameraSnapped(cCamera *)` | Matching | 97.70% | 184 |
| `tDrop::tDrop(void)` | Matching | 75.00% | 16 |
| `tCrystal::tCrystal(void)` | Matching | 75.00% | 16 |
| `tDrop::render(t2Vector &)` | Partial | 71.87% | 304 |

### `visualfx/transitionman`

15 matching, 0 partial, 3 not started (18 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cTransitionMan::StartTransitionScreenGrab(eTransitionInitiator, cTransitionObj *, float, float *)` | Matching | 100.00% | 56 |
| `cTransitionMan::GetTransitionTimeLeft` | Matching | 100.00% | 80 |
| `cTransitionMan::OnEndObjectUse(int)` | Matching | 100.00% | 48 |
| `cTransitionMan::StartTransition(eTransitionInitiator, cTransitionObj *, cTransitionObj *, float, float, float, bool, float *)` | Matching | 99.99% | 344 |
| `cTransitionObj::operator new(unsigned int)` | Matching | 99.94% | 72 |
| `cTransitionMan::update` | Matching | 98.58% | 288 |
| `cTransitionMan::OnStartObjectUse(int)` | Matching | 97.96% | 200 |
| `cTransitionMan::EndTransition` | Matching | 97.90% | 192 |
| `cTransitionMan::cTransitionMan(int, int)` | Matching | 97.14% | 168 |
| `cTransitionMan::~cTransitionMan(void)` | Matching | 96.97% | 160 |
| `cTransitionMan::StartTransitionOut(eTransitionInitiator, cTransitionObj *, float)` | Matching | 95.00% | 80 |
| `cTransitionMan::PauseTransition(bool)` | Matching | 93.75% | 64 |
| `cTransitionObj::InitializeBuffers` | Matching | 92.86% | 56 |
| `cTransitionMan::IsTransitionPending` | Matching | 87.50% | 32 |
| `cTransitionObj::cTransitionObj(void)` | Matching | 83.33% | 24 |

### `visualfx/transitions`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cFade_TObj::cFade_TObj(tARGB)` | Matching | 0.00% | 120 |

### `visualfx/visualeffectsman`

0 matching, 0 partial, 1 not started (1 total)

### `visualfx/worldlightman`

7 matching, 0 partial, 5 not started (12 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cWorldLightMan::~cWorldLightMan(void)` | Matching | 100.00% | 104 |
| `cWorldLightMan::CalcLightDist(t4Vector const *, tLightRecord const *, float *, float *, float *)` | Matching | 100.00% | 208 |
| `cWorldLightMan::cWorldLightMan(cBXNash *)` | Matching | 99.95% | 176 |
| `cWorldLightMan::IntersectLights(t4Vector const &, cOverlapList *, tLightRecord **, int)` | Matching | 99.12% | 456 |
| `cWorldLightMan::initLightCache` | Matching | 98.43% | 280 |
| `cWorldLightMan::purgeLightCache` | Matching | 95.00% | 80 |
| `cWorldLightMan::flushOverlapCache` | Matching | 92.86% | 56 |

### `world/chunkresolve`

19 matching, 1 partial, 5 not started (25 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cChunkResolve::resolveModel(tModelRecord *)` | Matching | 100.00% | 72 |
| `cChunkResolve::resolveParticleModelHeirarchy(tParticleModelRecord *)` | Matching | 100.00% | 224 |
| `cChunkResolve::resolveSpline(tSplineRecord *)` | Matching | 100.00% | 168 |
| `cChunkResolve::resolveCollideModel(tResourceID, tCollideModelRecord *)` | Matching | 100.00% | 464 |
| `cChunkResolve::unresolveLight(tLightRecord *)` | Matching | 100.00% | 56 |
| `cPspChunkResolve::purge` | Matching | 100.00% | 8 |
| `cChunkResolve::construct` | Matching | 99.50% | 80 |
| `cPspChunkResolve::~cPspChunkResolve(void)` | Matching | 99.09% | 88 |
| `cChunkResolve::resolveModelHeirarchy(tModelRecord *)` | Matching | 98.28% | 232 |
| `cChunkResolve::resolveMaterialBlocks(int, tMaterialBlockRecord *)` | Matching | 97.73% | 176 |
| `cChunkResolve::resolveMesh(tMeshRecord *, tModelRecord *)` | Matching | 97.62% | 168 |
| `cChunkResolve::resolveAnimation(tAnimRecord *, void *)` | Matching | 97.62% | 168 |
| `cChunkResolve::resolveHalo(tHaloRecord *)` | Matching | 96.67% | 120 |
| `cChunkResolve::resolveInstance(tInstanceRecord *)` | Matching | 96.43% | 112 |
| `cChunkResolve::resolveLight(tLightRecord *)` | Matching | 95.41% | 88 |
| `cChunkResolve::resolveParticleModel(tParticleModelRecord *)` | Matching | 93.75% | 64 |
| `cChunkResolve::resolveMaterial(tMaterialRecord *)` | Matching | 90.00% | 40 |
| `cChunkResolve::cChunkResolve(void)` | Partial | 87.14% | 256 |
| `cChunkResolve::resolveParticleMesh(tParticleMeshRecord *)` | Matching | 83.33% | 24 |
| `cChunkResolve::resolveChannel(tChannelRecord *, void *)` | Matching | 83.33% | 24 |

### `world/ps2chunkresolve`

1 matching, 0 partial, 7 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cPspChunkResolve::resolveInstance(tInstanceRecord *)` | Matching | 97.73% | 176 |

### `world/streamman`

10 matching, 0 partial, 1 not started (11 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cStreamMan::cStreamMan(void)` | Matching | 100.00% | 208 |
| `cStreamMan::~cStreamMan(void)` | Matching | 100.00% | 120 |
| `cStreamMan::reset` | Matching | 100.00% | 96 |
| `cStreamMan::purge` | Matching | 100.00% | 80 |
| `cStreamMan::addStreamRequest(unsigned int, unsigned int, unsigned int)` | Matching | 100.00% | 136 |
| `cStreamMan::setBandWidthLimit(int)` | Matching | 99.94% | 64 |
| `cStreamMan::update` | Matching | 98.95% | 384 |
| `cStreamMan::cancelStreamRequest(unsigned int)` | Matching | 94.44% | 72 |
| `cStreamMan::init(char const *, cWorldCache *)` | Matching | 92.50% | 64 |
| `cStreamMan::decompressChunk(char *, int, char const *)` | Matching | 87.50% | 32 |

### `world/world`

16 matching, 0 partial, 3 not started (19 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cWorld::resetMap` | Matching | 100.00% | 296 |
| `cWorld::getWScriptHeaderId(tInstanceRecord const *, int) const` | Matching | 100.00% | 48 |
| `cWorld::getSphereTreeInfo(tInstanceRecord const *)` | Matching | 100.00% | 16 |
| `cWorld::getPolyModelInfo(tInstanceRecord const *)` | Matching | 100.00% | 16 |
| `cWorld::getWScriptScript(tResourceID const &)` | Matching | 100.00% | 56 |
| `cWorld::cWorld(void)` | Matching | 97.80% | 184 |
| `cWorld::~cWorld(void)` | Matching | 97.45% | 160 |
| `cWorld::load(char const *, nash::Nash *)` | Matching | 97.37% | 152 |
| `cWorld::getNumGlobalScripts(unsigned int) const` | Matching | 91.67% | 48 |
| `cWorld::getGlobalScripts(unsigned int) const` | Matching | 91.67% | 48 |
| `cWorld::getNumProcessScripts(unsigned int) const` | Matching | 91.67% | 48 |
| `cWorld::getProcessScripts(unsigned int) const` | Matching | 91.67% | 48 |
| `cWorld::getNumMissionScripts(unsigned int) const` | Matching | 91.67% | 48 |
| `cWorld::getMissionScripts(unsigned int) const` | Matching | 91.67% | 48 |
| `cWorld::init` | Matching | 87.50% | 32 |
| `cWorld::update` | Matching | 87.50% | 32 |

### `world/worldcache`

34 matching, 2 partial, 4 not started (40 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cWorldBlockAllocator::releaseBlock(tWorldMemBlock *)` | Matching | 100.00% | 32 |
| `cWorldMemoryMan::~cWorldMemoryMan(void)` | Matching | 100.00% | 112 |
| `cWorldMemoryMan::deactivateSectionMem(unsigned int)` | Matching | 100.00% | 64 |
| `cWorldCacheTable::~cWorldCacheTable(void)` | Matching | 100.00% | 80 |
| `cWorldCache::reset` | Matching | 100.00% | 48 |
| `cWorldCache::update` | Matching | 100.00% | 56 |
| `cWorldCache::purgePage(unsigned int)` | Matching | 100.00% | 240 |
| `cWorldCache::isPageEmpty(unsigned int)` | Matching | 100.00% | 24 |
| `cWorldCache::signalPageLoadComplete(unsigned int)` | Matching | 100.00% | 24 |
| `cWorldCache::flushInActivePages` | Matching | 99.99% | 288 |
| `cWorldCache::cWorldCache(void)` | Matching | 99.92% | 104 |
| `cWorldCache::updatePages` | Matching | 99.91% | 576 |
| `cWorldCacheTable::cWorldCacheTable(short *)` | Matching | 99.84% | 248 |
| `cWorldBlockAllocator::init(unsigned int, unsigned int)` | Matching | 99.73% | 296 |
| `cWorldMemoryMan::activateSectionMem(unsigned int, eWorldBlockMemType)` | Matching | 99.69% | 128 |
| `cWorldCache::init(char const *, nash::Nash *)` | Matching | 99.59% | 488 |
| `cWorldCache::addBxStreamDataSubmit(unsigned int, eBxStreamDataType, tResourceID, char *)` | Matching | 98.80% | 336 |
| `cWorldCache::resetPageMap` | Matching | 98.43% | 280 |
| `cWorldCache::purge` | Matching | 98.39% | 248 |
| `cWorldCache::addBxStreamDataTest(unsigned int, eBxStreamDataType, tResourceID, unsigned int)` | Partial | 97.81% | 576 |
| `cWorldBlockAllocator::~cWorldBlockAllocator(void)` | Matching | 97.62% | 168 |
| `cWorldMemoryMan::cWorldMemoryMan(void)` | Matching | 97.06% | 136 |
| `cWorldCache::touchPage(unsigned int, float)` | Matching | 96.84% | 128 |
| `cWorldCache::activateSectionMem(unsigned int, eWorldBlockMemType)` | Matching | 96.76% | 136 |
| `cWorldCache::initPageMap` | Matching | 96.15% | 104 |
| `cSectionBlockAllocator::releaseBlocks` | Matching | 95.83% | 96 |
| `cWorldCache::~cWorldCache(void)` | Matching | 95.83% | 96 |
| `cWorldCache::deactivateSectionMem(unsigned int)` | Matching | 95.83% | 96 |
| `cHullPage::~cHullPage(void)` | Matching | 95.45% | 88 |
| `cHullPage::cHullPage(tBxBSPHull const *)` | Matching | 95.00% | 88 |
| `cSectionBlockAllocator::~cSectionBlockAllocator(void)` | Matching | 94.44% | 72 |
| `cWorldCache::removeBxStreamData(unsigned int, eBxStreamDataType, tResourceID)` | Partial | 92.48% | 240 |
| `cWorldCache::flushPage(unsigned int)` | Matching | 91.58% | 48 |
| `cSectionBlockAllocator::cSectionBlockAllocator(cWorldBlockAllocator *, unsigned int)` | Matching | 87.50% | 32 |
| `cWorldCache::isPageLoaded(unsigned int)` | Matching | 87.50% | 32 |
| `cWorldCache::setPageLock(unsigned int, bool)` | Matching | 83.33% | 24 |

### `world/worldview`

21 matching, 0 partial, 7 not started (28 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cWorldCache::activateSectionPatches(unsigned int)` | Matching | 100.00% | 112 |
| `cWorldView::init(tStreamDataHeader *, cWorldCache *)` | Matching | 100.00% | 384 |
| `cWorldView::purge` | Matching | 100.00% | 8 |
| `cWorldView::recursiveFlushPages(tBxBSPNode *)` | Matching | 100.00% | 104 |
| `cWorldView::recursiveIsEmptyPages(tBxBSPNode *, bool &)` | Matching | 100.00% | 152 |
| `cWorldView::setFocus(eStreamFocusID, t4Vector const &, float)` | Matching | 100.00% | 136 |
| `cWorldView::getFocus(eStreamFocusID, t4Vector &, float &)` | Matching | 100.00% | 144 |
| `cWorldView::getTestFocus(eStreamFocusID, t4Vector &, float &)` | Matching | 100.00% | 144 |
| `cWorldView::isSectionLoaded(unsigned int)` | Matching | 100.00% | 56 |
| `cWorldView::activateSection(unsigned int)` | Matching | 100.00% | 112 |
| `cWorldView::loadSection(unsigned int, float)` | Matching | 99.72% | 144 |
| `cWorldView::refreshStreamFocus(eStreamFocusID)` | Matching | 98.32% | 240 |
| `cWorldView::reset` | Matching | 98.08% | 208 |
| `cWorldView::unloadSection(unsigned int)` | Matching | 96.56% | 128 |
| `cWorldView::~cWorldView(void)` | Matching | 94.44% | 72 |
| `cWorldView::cWorldView(void)` | Matching | 92.86% | 56 |
| `cWorldView::getSectionName(unsigned int)` | Matching | 92.86% | 56 |
| `cWorldView::isSectionUnLoaded(unsigned int)` | Matching | 92.86% | 56 |
| `cWorldView::getNumSections` | Matching | 87.50% | 32 |
| `cWorldView::getHull(unsigned int) const` | Matching | 83.33% | 24 |
| `cWorldView::getNumHull(void) const` | Matching | 75.00% | 16 |

### `world/wscriptcache`

5 matching, 0 partial, 3 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cWScriptCache::getScriptBase(unsigned int) const` | Matching | 100.00% | 24 |
| `cWScriptCache::~cWScriptCache(void)` | Matching | 99.97% | 144 |
| `cWScriptCache::init(int)` | Matching | 99.83% | 240 |
| `cWScriptCache::cWScriptCache(cWorld *)` | Matching | 92.86% | 56 |
| `cWScriptCacheEntry::cWScriptCacheEntry(void)` | Matching | 87.50% | 32 |

### `worldpainter/quadtree`

2 matching, 1 partial, 8 not started (11 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cQuadTree::resolve` | Matching | 100.00% | 16 |
| `cQuadTree::getLeaf(float, float) const` | Matching | 100.00% | 208 |
| `cQuadTree::func_002C17D0` | Partial | 92.97% | 280 |

### `worldpainter/worldpainterman`

10 matching, 0 partial, 8 not started (18 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cWorldPainterLayer::getQuadTreeContents(float, float) const` | Matching | 100.00% | 32 |
| `cWorldPainterMan::~cWorldPainterMan(void)` | Matching | 100.00% | 144 |
| `cWorldPainterSection::unload` | Matching | 100.00% | 72 |
| `cWorldPainterSection::resolve` | Matching | 100.00% | 200 |
| `cWorldPainterMan::init(int)` | Matching | 99.83% | 232 |
| `cWorldPainterLayer::resolve` | Matching | 97.06% | 136 |
| `cWorldPainterSection::~cWorldPainterSection(void)` | Matching | 95.83% | 96 |
| `operator!=(tWPNameField const &, tWPNameField const &)` | Matching | 91.67% | 48 |
| `cWorldPainterSection::cWorldPainterSection(void)` | Matching | 87.50% | 32 |
| `cWorldPainterMan::cWorldPainterMan(void)` | Matching | 75.00% | 16 |

### `worldpainter/worldpainterquery`

154 matching, 0 partial, 21 not started (175 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `tWPInGameData_MusicTrigger::debugBlend` | Matching | 100.00% | 8 |
| `tWPInGameData_Mix::debugBlend` | Matching | 100.00% | 8 |
| `tWPInGameData_Ambience::debugBlend` | Matching | 100.00% | 8 |
| `tWPInGameData_Speech::debugBlend` | Matching | 100.00% | 8 |
| `tWPInGameData_Camera::debugBlend` | Matching | 100.00% | 8 |
| `tWPInGameData_Fog::debugBlend` | Matching | 100.00% | 8 |
| `tWPInGameData_LightGlow::debugBlend` | Matching | 100.00% | 8 |
| `tWPInGameData_ScreenTint::debugBlend` | Matching | 100.00% | 8 |
| `tWPInGameData_SkyBox::debugBlend` | Matching | 100.00% | 8 |
| `tWPInGameData_Sun::debugBlend` | Matching | 100.00% | 8 |
| `tWPInGameData_Surface::debugBlend` | Matching | 100.00% | 8 |
| `tWPInGameData_Lighting::debugBlend` | Matching | 100.00% | 8 |
| `tWPInGameData_Weather::debugBlend` | Matching | 100.00% | 8 |
| `tWPInGameData_Danger::debugBlend` | Matching | 100.00% | 8 |
| `tWPInGameData_LightGlow::isEqual(tWPData const *)` | Matching | 100.00% | 168 |
| `tWPInGameData_Lighting::isEqual(tWPData const *)` | Matching | 100.00% | 176 |
| `tWPInGameData_Weather::isEqual(tWPData const *)` | Matching | 100.00% | 408 |
| `tWPInGameData_Mix::setDefaults` | Matching | 100.00% | 16 |
| `tWPInGameData_Ambience::setDefaults` | Matching | 100.00% | 16 |
| `tWPInGameData_Speech::setDefaults` | Matching | 100.00% | 16 |
| `tWPInGameData_ScreenTint::setDefaults` | Matching | 100.00% | 40 |
| `tWPInGameData_Danger::setDefaults` | Matching | 100.00% | 16 |
| `cWorldPainterQuery::lookupRegion(cWorldPainterLayer *, float, float)` | Matching | 100.00% | 72 |
| `tWPInGameData::func_002C0AA0(int &, int const &, float)` | Matching | 100.00% | 80 |
| `tWPInGameData::func_002C0AF0(float &, float const &, float)` | Matching | 100.00% | 64 |
| `func_002C1458()` | Matching | 100.00% | 8 |
| `tWPInGameData_MusicTrigger::Type` | Matching | 100.00% | 8 |
| `tWPInGameData_MusicTrigger::Value` | Matching | 100.00% | 8 |
| `tWPInGameData_Mix::MixPreset` | Matching | 100.00% | 8 |
| `tWPInGameData_Ambience::BankID` | Matching | 100.00% | 8 |
| `tWPInGameData_Speech::SpeechID` | Matching | 100.00% | 8 |
| `tWPInGameData_Camera::DrawDistance` | Matching | 100.00% | 8 |
| `tWPInGameData_Fog::FogDensity` | Matching | 100.00% | 8 |
| `tWPInGameData_Fog::FogNear` | Matching | 100.00% | 8 |
| `tWPInGameData_Fog::FogFar` | Matching | 100.00% | 8 |
| `tWPInGameData_Fog::FogColourR` | Matching | 100.00% | 8 |
| `tWPInGameData_Fog::FogColourG` | Matching | 100.00% | 8 |
| `tWPInGameData_Fog::FogColourB` | Matching | 100.00% | 8 |
| `tWPInGameData_LightGlow::LightGlowCutoff` | Matching | 100.00% | 8 |
| `tWPInGameData_LightGlow::LightGlowCutoffScale` | Matching | 100.00% | 8 |
| `tWPInGameData_LightGlow::LightGlowCopyIntensity` | Matching | 100.00% | 8 |
| `tWPInGameData_LightGlow::LightGlowSourceIntensity` | Matching | 100.00% | 8 |
| `tWPInGameData_LightGlow::LightGlowFrameIntensity` | Matching | 100.00% | 8 |
| `tWPInGameData_LightGlow::LightGlowBlend2` | Matching | 100.00% | 8 |
| `tWPInGameData_LightGlow::LightGlowBlend3` | Matching | 100.00% | 8 |
| `tWPInGameData_ScreenTint::ScreenTintScaleR` | Matching | 100.00% | 8 |
| `tWPInGameData_ScreenTint::ScreenTintScaleG` | Matching | 100.00% | 8 |
| `tWPInGameData_ScreenTint::ScreenTintScaleB` | Matching | 100.00% | 8 |
| `tWPInGameData_ScreenTint::ScreenTintOffsetR` | Matching | 100.00% | 8 |
| `tWPInGameData_ScreenTint::ScreenTintOffsetG` | Matching | 100.00% | 8 |
| `tWPInGameData_ScreenTint::ScreenTintOffsetB` | Matching | 100.00% | 8 |
| `tWPInGameData_SkyBox::SkyBoxRotation` | Matching | 100.00% | 8 |
| `tWPInGameData_Sun::SunPitchOffset` | Matching | 100.00% | 8 |
| `tWPInGameData_Sun::SunYawOffset` | Matching | 100.00% | 8 |
| `tWPInGameData_Sun::SunColorR` | Matching | 100.00% | 8 |
| `tWPInGameData_Sun::SunColorG` | Matching | 100.00% | 8 |
| `tWPInGameData_Sun::SunColorB` | Matching | 100.00% | 8 |
| `tWPInGameData_Sun::SunIntensity` | Matching | 100.00% | 8 |
| `tWPInGameData_Sun::SunType` | Matching | 100.00% | 8 |
| `tWPInGameData_Sun::LensIntensity` | Matching | 100.00% | 8 |
| `tWPInGameData_Sun::SunRadius` | Matching | 100.00% | 8 |
| `tWPInGameData_Surface::SnowSparkleDensity` | Matching | 100.00% | 8 |
| `tWPInGameData_Lighting::LightIrradianceName` | Matching | 100.00% | 8 |
| `tWPInGameData_Lighting::ShadowIrradianceName` | Matching | 100.00% | 8 |
| `tWPInGameData_Lighting::TunnelIrradianceName` | Matching | 100.00% | 8 |
| `tWPInGameData_Lighting::ObjectIrradianceName` | Matching | 100.00% | 8 |
| `tWPInGameData_Lighting::AmbientLightIntensityOffset` | Matching | 100.00% | 8 |
| `tWPInGameData_Lighting::RimLightIntensityOffset` | Matching | 100.00% | 8 |
| `tWPInGameData_Weather::SnowIntensity` | Matching | 100.00% | 8 |
| `tWPInGameData_Weather::FlakeSize` | Matching | 100.00% | 8 |
| `tWPInGameData_Weather::WindIntensity` | Matching | 100.00% | 8 |
| `tWPInGameData_Weather::WindRotation` | Matching | 100.00% | 8 |
| `tWPInGameData_Weather::PlayerWindIntensity` | Matching | 100.00% | 8 |
| `tWPInGameData_Weather::Temperature` | Matching | 100.00% | 8 |
| `tWPInGameData_Weather::SnowFlurries` | Matching | 100.00% | 8 |
| `tWPInGameData_Weather::SnowGravityMultiplier` | Matching | 100.00% | 8 |
| `tWPInGameData_Weather::SnowFluffItensity` | Matching | 100.00% | 8 |
| `tWPInGameData_Weather::SnowFluffWindIntensity` | Matching | 100.00% | 8 |
| `tWPInGameData_Weather::LightningChance` | Matching | 100.00% | 8 |
| `tWPInGameData_Weather::SnowFlakeColourA` | Matching | 100.00% | 8 |
| `tWPInGameData_Weather::SnowFlakeColourR` | Matching | 100.00% | 8 |
| `tWPInGameData_Weather::SnowFlakeColourG` | Matching | 100.00% | 8 |
| `tWPInGameData_Weather::SnowFlakeColourB` | Matching | 100.00% | 8 |
| `tWPInGameData_Weather::SnowFluffColourA` | Matching | 100.00% | 8 |
| `tWPInGameData_Weather::SnowFluffColourR` | Matching | 100.00% | 8 |
| `tWPInGameData_Weather::SnowFluffColourG` | Matching | 100.00% | 8 |
| `tWPInGameData_Weather::SnowFluffColourB` | Matching | 100.00% | 8 |
| `tWPInGameData_Danger::Level` | Matching | 100.00% | 8 |
| `tWPInGameData_Danger::PointRate` | Matching | 100.00% | 8 |
| `tWPInGameData_Weather::setDefaults` | Matching | 99.96% | 112 |
| `tWPInGameData_Camera::setDefaults` | Matching | 99.75% | 16 |
| `tWPInGameData_Lighting::setDefaults` | Matching | 99.67% | 96 |
| `tWPInGameData_Weather::readFromReplayFrame(cReplayFramePtr *)` | Matching | 99.64% | 1112 |
| `tWPInGameData_Weather::writeToReplayFrame(cReplayFramePtr *) const` | Matching | 99.64% | 1112 |
| `tWPInGameData_Sun::tWPInGameData_Sun(void)` | Matching | 99.61% | 112 |
| `tWPInGameData_LightGlow::tWPInGameData_LightGlow(void)` | Matching | 99.54% | 96 |
| `tWPInGameData_ScreenTint::tWPInGameData_ScreenTint(void)` | Matching | 99.50% | 88 |
| `tWPInGameData_Sun::readFromReplayFrame(cReplayFramePtr *)` | Matching | 99.28% | 552 |
| `tWPInGameData_Sun::writeToReplayFrame(cReplayFramePtr *) const` | Matching | 99.28% | 552 |
| `tWPInGameData_LightGlow::readFromReplayFrame(cReplayFramePtr *)` | Matching | 99.09% | 440 |
| `tWPInGameData_LightGlow::writeToReplayFrame(cReplayFramePtr *) const` | Matching | 99.09% | 440 |
| `tWPInGameData_MusicTrigger::tWPInGameData_MusicTrigger(void)` | Matching | 99.08% | 48 |
| `tWPInGameData_Danger::tWPInGameData_Danger(void)` | Matching | 99.08% | 48 |
| `tWPInGameData_Fog::readFromReplayFrame(cReplayFramePtr *)` | Matching | 98.96% | 384 |
| `tWPInGameData_ScreenTint::readFromReplayFrame(cReplayFramePtr *)` | Matching | 98.96% | 384 |
| `tWPInGameData_Lighting::readFromReplayFrame(cReplayFramePtr *)` | Matching | 98.96% | 384 |
| `tWPInGameData_Fog::writeToReplayFrame(cReplayFramePtr *) const` | Matching | 98.96% | 384 |
| `tWPInGameData_ScreenTint::writeToReplayFrame(cReplayFramePtr *) const` | Matching | 98.96% | 384 |
| `tWPInGameData_Lighting::writeToReplayFrame(cReplayFramePtr *) const` | Matching | 98.96% | 384 |
| `tWPInGameData_Mix::tWPInGameData_Mix(void)` | Matching | 98.90% | 40 |
| `tWPInGameData_Ambience::tWPInGameData_Ambience(void)` | Matching | 98.90% | 40 |
| `tWPInGameData_Speech::tWPInGameData_Speech(void)` | Matching | 98.90% | 40 |
| `tWPInGameData_SkyBox::tWPInGameData_SkyBox(void)` | Matching | 98.90% | 40 |
| `tWPInGameData_Camera::tWPInGameData_Camera(void)` | Matching | 98.80% | 40 |
| `tWPInGameData_Sun::isEqual(tWPData const *)` | Matching | 98.08% | 208 |
| `tWPInGameData_Weather::tWPInGameData_Weather(void)` | Matching | 97.93% | 216 |
| `tWPInGameData_MusicTrigger::readFromReplayFrame(cReplayFramePtr *)` | Matching | 97.50% | 160 |
| `tWPInGameData_Danger::readFromReplayFrame(cReplayFramePtr *)` | Matching | 97.50% | 160 |
| `tWPInGameData_MusicTrigger::writeToReplayFrame(cReplayFramePtr *) const` | Matching | 97.50% | 160 |
| `tWPInGameData_Danger::writeToReplayFrame(cReplayFramePtr *) const` | Matching | 97.50% | 160 |
| `tWPInGameData_Fog::isEqual(tWPData const *)` | Matching | 97.37% | 152 |
| `tWPInGameData_ScreenTint::isEqual(tWPData const *)` | Matching | 97.37% | 152 |
| `cWorldPainterQuery::~cWorldPainterQuery(void)` | Matching | 97.13% | 184 |
| `tWPInGameData_Mix::readFromReplayFrame(cReplayFramePtr *)` | Matching | 96.15% | 104 |
| `tWPInGameData_Ambience::readFromReplayFrame(cReplayFramePtr *)` | Matching | 96.15% | 104 |
| `tWPInGameData_Speech::readFromReplayFrame(cReplayFramePtr *)` | Matching | 96.15% | 104 |
| `tWPInGameData_Camera::readFromReplayFrame(cReplayFramePtr *)` | Matching | 96.15% | 104 |
| `tWPInGameData_SkyBox::readFromReplayFrame(cReplayFramePtr *)` | Matching | 96.15% | 104 |
| `tWPInGameData_Surface::readFromReplayFrame(cReplayFramePtr *)` | Matching | 96.15% | 104 |
| `tWPInGameData_Mix::writeToReplayFrame(cReplayFramePtr *) const` | Matching | 96.15% | 104 |
| `tWPInGameData_Ambience::writeToReplayFrame(cReplayFramePtr *) const` | Matching | 96.15% | 104 |
| `tWPInGameData_Speech::writeToReplayFrame(cReplayFramePtr *) const` | Matching | 96.15% | 104 |
| `tWPInGameData_Camera::writeToReplayFrame(cReplayFramePtr *) const` | Matching | 96.15% | 104 |
| `tWPInGameData_SkyBox::writeToReplayFrame(cReplayFramePtr *) const` | Matching | 96.15% | 104 |
| `tWPInGameData_Surface::writeToReplayFrame(cReplayFramePtr *) const` | Matching | 96.15% | 104 |
| `tWPInGameData_Fog::tWPInGameData_Fog(void)` | Matching | 95.54% | 104 |
| `cWorldPainterMan::getQuery(tWorldPainterRegionType const &)` | Matching | 93.89% | 72 |
| `cWorldPainterQuery::reset` | Matching | 93.62% | 64 |
| `tWPInGameData_Danger::isEqual(tWPData const *)` | Matching | 92.86% | 56 |
| `tWPInGameData_Sun::setDefaults` | Matching | 92.86% | 56 |
| `tWPInGameData_Fog::setDefaults` | Matching | 92.50% | 56 |
| `tWPInGameData_MusicTrigger::isEqual(tWPData const *)` | Matching | 91.67% | 48 |
| `tWPInGameData_LightGlow::setDefaults` | Matching | 91.67% | 48 |
| `tWPInGameData_Surface::tWPInGameData_Surface(void)` | Matching | 90.75% | 48 |
| `tWPInGameData_Camera::isEqual(tWPData const *)` | Matching | 90.00% | 40 |
| `tWPInGameData_SkyBox::isEqual(tWPData const *)` | Matching | 90.00% | 40 |
| `tWPInGameData_Surface::isEqual(tWPData const *)` | Matching | 90.00% | 40 |
| `cWorldPainterMan::reset` | Matching | 87.50% | 32 |
| `tWPInGameData_Mix::isEqual(tWPData const *)` | Matching | 83.33% | 24 |
| `tWPInGameData_Ambience::isEqual(tWPData const *)` | Matching | 83.33% | 24 |
| `tWPInGameData_Speech::isEqual(tWPData const *)` | Matching | 83.33% | 24 |
| `tWPInGameData_MusicTrigger::setDefaults` | Matching | 83.33% | 24 |
| `tWPInGameData_Surface::setDefaults` | Matching | 83.33% | 24 |
| `tWPInGameData_SkyBox::setDefaults` | Matching | 75.00% | 16 |

### `wscript/wscriptfunc`

1 matching, 0 partial, 84 not started (85 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `func_00303D88()` | Matching | 100.00% | 8 |

### `wscript/wscriptman`

88 matching, 1 partial, 20 not started (109 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cWScriptMan::purgeMissions` | Matching | 100.00% | 56 |
| `cWScriptMan::purgeSection(unsigned int)` | Matching | 100.00% | 112 |
| `cWScriptMan::startProcess(cWScriptProcess *)` | Matching | 100.00% | 72 |
| `cWScriptMan::stopProcess(cWScriptProcess *)` | Matching | 100.00% | 72 |
| `cWScriptMan::processStart(cWScriptProcess *)` | Matching | 100.00% | 64 |
| `cWScriptMan::isFunc(unsigned int, unsigned int) const` | Matching | 100.00% | 128 |
| `cWScriptMan::hasOnFocusScript(tInstanceRecord *) const` | Matching | 100.00% | 40 |
| `cWScriptMan::doOnFocusScript(tInstanceRecord *)` | Matching | 100.00% | 80 |
| `cWScriptMan::hasOnLoseFocusScript(tInstanceRecord *) const` | Matching | 100.00% | 40 |
| `cWScriptMan::doOnLoseFocusScript(tInstanceRecord *)` | Matching | 100.00% | 80 |
| `cWScriptMan::hasOnExpireScript(tInstanceRecord *) const` | Matching | 100.00% | 40 |
| `cWScriptMan::doOnExpireScript(tInstanceRecord *)` | Matching | 100.00% | 80 |
| `cWScriptMan::doOnFrameUpdateScript(tInstanceRecord *)` | Matching | 100.00% | 80 |
| `cWScriptMan::gotoTask(unsigned int)` | Matching | 100.00% | 40 |
| `cWScriptMan::advanceToTask(unsigned int)` | Matching | 100.00% | 40 |
| `cProcessList::deleteAll` | Matching | 100.00% | 80 |
| `cProcessList::addProcess(cWScriptProcess *)` | Matching | 100.00% | 16 |
| `cProcessList::addProcess(cWScriptMission *)` | Matching | 100.00% | 16 |
| `cProcessList::findProcess(unsigned int) const` | Matching | 100.00% | 48 |
| `cProcessList::findProcess(cWScriptProcess *) const` | Matching | 100.00% | 48 |
| `cWScriptMan::updateMissionHeight(int, tInstanceRecord *)` | Matching | 100.00% | 24 |
| `cWScriptMan::updateMissionTrick(tTrickNameDef const &)` | Matching | 100.00% | 32 |
| `cWScriptMan::isLocalMissionActive(void) const` | Matching | 100.00% | 104 |
| `cWScriptMan::collectPool(unsigned int, int)` | Matching | 100.00% | 120 |
| `cWScriptMan::readFromReplayFrame(cReplayFramePtr *)` | Matching | 100.00% | 456 |
| `cWScriptMan::readReplayProcessList(cProcessList &, cReplayFramePtr *)` | Matching | 100.00% | 216 |
| `cCollectPool::collect(tResourceID)` | Matching | 100.00% | 136 |
| `cCollectPool::collectCount` | Matching | 100.00% | 64 |
| `tMissionMenuQueue::tMissionMenuQueue(void)` | Matching | 100.00% | 40 |
| `tMissionMenuQueue::init` | Matching | 100.00% | 48 |
| `tMissionMenuQueue::empty` | Matching | 100.00% | 48 |
| `tMissionMenuQueue::addEntry(unsigned int, int, int)` | Matching | 100.00% | 96 |
| `cWScriptMan::getHeightCurr` | Matching | 99.98% | 224 |
| `cWScriptMan::collect(int, unsigned int, tResourceID)` | Matching | 99.98% | 224 |
| `cWScriptMan::~cWScriptMan(void)` | Matching | 99.98% | 176 |
| `cWScriptMan::startLocalMission` | Matching | 99.90% | 80 |
| `cWScriptMan::getCurrentTrick(int, int) const` | Matching | 99.88% | 336 |
| `cWScriptMan::restartLocalMission` | Matching | 99.88% | 96 |
| `cCollectPool::collectInst(tResourceID *, int)` | Matching | 99.88% | 544 |
| `cWScriptMan::runScriptCode(cWScriptTask *, char const *)` | Matching | 99.85% | 272 |
| `cWScriptMan::runScriptCode(cWScriptProcess *, char const *)` | Matching | 98.38% | 272 |
| `cWScriptMan::initMissions` | Matching | 98.28% | 232 |
| `cWScriptMan::downFocusScript(tInstanceRecord *)` | Matching | 98.28% | 232 |
| `cProcessList::unloadSection(unsigned int)` | Matching | 98.08% | 208 |
| `cWScriptMan::runFunc(unsigned int, unsigned int)` | Matching | 98.00% | 200 |
| `cWScriptMan::init` | Matching | 97.92% | 192 |
| `cWScriptMan::upFocusScript(tInstanceRecord *)` | Matching | 97.92% | 192 |
| `cWScriptMan::rebuildGlobalTables` | Matching | 97.83% | 184 |
| `cWScriptMan::addProcess(unsigned int, tWScriptMissionData const *, int, bool)` | Matching | 97.50% | 176 |
| `cWScriptMan::failActiveLocalMission` | Matching | 97.50% | 160 |
| `cWScriptMan::writeReplayProcessList(cProcessList const &, cReplayFramePtr *)` | Matching | 97.50% | 160 |
| `cWScriptMan::cancelLocalMission` | Matching | 97.38% | 160 |
| `cWScriptMan::quitLocalMission` | Matching | 97.38% | 160 |
| `cWScriptMan::runScript(tResourceID const &)` | Matching | 97.37% | 152 |
| `cWScriptMan::addProcess(unsigned int, tWScriptProcessData const *, bool)` | Matching | 97.25% | 160 |
| `cWScriptMan::isFocusInstance(tInstanceRecord *) const` | Matching | 97.22% | 144 |
| `cWScriptMan::activeSection(unsigned int)` | Matching | 96.88% | 128 |
| `cProcessList::~cProcessList(void)` | Matching | 96.88% | 128 |
| `cWScriptMan::eventTrick(tTrickNameDef const *)` | Matching | 96.67% | 120 |
| `cWScriptMan::processPass(cWScriptProcess *)` | Matching | 96.43% | 112 |
| `cWScriptMan::eventCollide(tResourceID)` | Matching | 96.15% | 104 |
| `cWScriptMan::eventJump` | Matching | 96.15% | 104 |
| `cWScriptMan::eventLand` | Matching | 96.15% | 104 |
| `cWScriptMan::eventWipeout` | Matching | 96.15% | 104 |
| `cWScriptMan::eventReset` | Matching | 96.15% | 104 |
| `cProcessList::findMission(unsigned int) const` | Matching | 96.15% | 104 |
| `cWScriptMan::processEnd(cWScriptProcess *)` | Matching | 95.83% | 96 |
| `cWScriptMan::allocateGlobalTable(unsigned int)` | Matching | 95.58% | 104 |
| `cWScriptMan::purgeGlobalTables` | Matching | 95.45% | 88 |
| `cWScriptMan::unloadSection(unsigned int)` | Matching | 95.00% | 80 |
| `cWScriptMan::getCurrentMission` | Matching | 95.00% | 80 |
| `cProcessList::appendProcess(cWScriptProcess *)` | Matching | 95.00% | 80 |
| `cProcessList::removeProcess(cWScriptProcess *)` | Matching | 95.00% | 80 |
| `cWScriptMan::collectCount(unsigned int)` | Matching | 94.44% | 72 |
| `cWScriptMan::collectInst(unsigned int, tResourceID *, int)` | Matching | 94.44% | 72 |
| `cWScriptMan::getScriptCode(tResourceID) const` | Matching | 92.86% | 56 |
| `cProcessList::getCount(void) const` | Matching | 92.86% | 56 |
| `cProcessList::findProcess(char const *) const` | Matching | 92.86% | 56 |
| `cProcessList::findMission(char const *) const` | Matching | 92.86% | 56 |
| `cCollectPool::writeToReplayFrame(cReplayFramePtr *)` | Matching | 92.86% | 56 |
| `cCollectPool::readFromReplayFrame(cReplayFramePtr *)` | Matching | 92.86% | 56 |
| `cWScriptMan::isProcessActive(cWScriptProcess *) const` | Matching | 90.00% | 40 |
| `cWScriptMan::loadSection(unsigned int)` | Matching | 87.50% | 32 |
| `cProcessList::removeHead` | Matching | 87.50% | 32 |
| `cWScriptMan::updateMissionPoints(int, int)` | Matching | 83.33% | 24 |
| `cWScriptMan::updateMissionCount(int, int)` | Matching | 83.33% | 24 |
| `cWScriptMan::updateMissionTicks(int, int)` | Matching | 83.33% | 24 |
| `cCollectPool::init` | Partial | 77.30% | 80 |
| `cProcessList::cProcessList(void)` | Matching | 75.00% | 16 |

### `wscript/wscriptmission`

8 matching, 0 partial, 0 not started (8 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cWScriptMission::cWScriptMission(cWScriptMan *, unsigned int, tWScriptMissionData const *, int)` | Matching | 100.00% | 160 |
| `cWScriptMission::~cWScriptMission(void)` | Matching | 100.00% | 40 |
| `cWScriptMission::missionFail` | Matching | 100.00% | 168 |
| `cWScriptMission::missionPass` | Matching | 99.97% | 440 |
| `cWScriptMission::processComplete` | Matching | 96.43% | 112 |
| `cWScriptMission::missionRestart` | Matching | 95.45% | 88 |
| `cWScriptMission::processStart` | Matching | 94.95% | 80 |
| `cWScriptMission::missionUpdateWorld` | Matching | 91.67% | 48 |

### `wscript/wscriptprocess`

46 matching, 0 partial, 0 not started (46 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cWScriptProcess::~cWScriptProcess(void)` | Matching | 100.00% | 192 |
| `cWScriptProcess::dispatchTaskEvent(tWScriptEvent const &)` | Matching | 100.00% | 80 |
| `cWScriptProcess::processEnd` | Matching | 100.00% | 72 |
| `cWScriptProcess::processComplete` | Matching | 100.00% | 72 |
| `cWScriptProcess::endTask` | Matching | 100.00% | 176 |
| `cWScriptProcess::gotoTask(unsigned int)` | Matching | 100.00% | 152 |
| `cWScriptTask::initTask(cWScriptProcess *, tWScriptTaskData *)` | Matching | 100.00% | 176 |
| `cWScriptTask::update` | Matching | 100.00% | 120 |
| `cWScriptTask::taskStart` | Matching | 100.00% | 64 |
| `cWScriptTask::taskEnd` | Matching | 100.00% | 64 |
| `cWScriptProcess::writeToReplayFrame(cReplayFramePtr *)` | Matching | 99.98% | 224 |
| `cWScriptProcess::cWScriptProcess(cWScriptMan *, unsigned int, tWScriptProcessData const *)` | Matching | 99.90% | 416 |
| `cWScriptProcess::readFromReplayFrame(cReplayFramePtr *)` | Matching | 99.84% | 272 |
| `cWScriptProcess::processStart` | Matching | 99.69% | 192 |
| `cWScriptTask::dispatchTaskEvent(tWScriptEvent const &)` | Matching | 98.55% | 304 |
| `cWScriptProcess::dispatchProcessEvent(tWScriptEvent const &)` | Matching | 98.43% | 280 |
| `cWScriptProcess::update` | Matching | 98.00% | 200 |
| `cWScriptProcess::advanceToTask(unsigned int)` | Matching | 97.92% | 192 |
| `cWScriptProcess::end` | Matching | 95.00% | 80 |
| `cWScriptTask::cWScriptTask(void)` | Matching | 95.00% | 80 |
| `cWScriptProcess::getRunningTaskId(void) const` | Matching | 92.86% | 56 |
| `cWScriptTask::writeToReplayFrame(cReplayFramePtr *)` | Matching | 92.86% | 56 |
| `cWScriptTask::readFromReplayFrame(cReplayFramePtr *)` | Matching | 92.86% | 56 |
| `cWScriptProcess::eventOnCollide` | Matching | 91.67% | 48 |
| `cWScriptProcess::eventOnJump` | Matching | 91.67% | 48 |
| `cWScriptProcess::eventOnLand` | Matching | 91.67% | 48 |
| `cWScriptProcess::eventOnTrick` | Matching | 91.67% | 48 |
| `cWScriptProcess::eventOnWipeout` | Matching | 91.67% | 48 |
| `cWScriptProcess::eventOnReset` | Matching | 91.67% | 48 |
| `cWScriptProcess::eventOnCollect` | Matching | 91.67% | 48 |
| `cWScriptProcess::eventOnEvent1` | Matching | 91.67% | 48 |
| `cWScriptProcess::eventOnEvent2` | Matching | 91.67% | 48 |
| `cWScriptProcess::eventOnEvent3` | Matching | 91.67% | 48 |
| `cWScriptProcess::processUpdate` | Matching | 91.67% | 48 |
| `cWScriptTask::eventOnCollide` | Matching | 91.67% | 48 |
| `cWScriptTask::eventOnJump` | Matching | 91.67% | 48 |
| `cWScriptTask::eventOnLand` | Matching | 91.67% | 48 |
| `cWScriptTask::eventOnTrick` | Matching | 91.67% | 48 |
| `cWScriptTask::eventOnWipeout` | Matching | 91.67% | 48 |
| `cWScriptTask::eventOnReset` | Matching | 91.67% | 48 |
| `cWScriptTask::eventOnCollect` | Matching | 91.67% | 48 |
| `cWScriptTask::eventOnEvent1` | Matching | 91.67% | 48 |
| `cWScriptTask::eventOnEvent2` | Matching | 91.67% | 48 |
| `cWScriptTask::eventOnEvent3` | Matching | 91.67% | 48 |
| `cWScriptTask::taskUpdate` | Matching | 91.67% | 48 |
| `cWScriptProcess::getScriptCode(tResourceID) const` | Matching | 87.50% | 32 |

### `wscript/wscripttask`

1 matching, 0 partial, 0 not started (1 total)

| Function | Status | Match % | Size |
|---|---|---|---|
| `cWScriptTask::~cWScriptTask(void)` | Matching | 100.00% | 48 |

