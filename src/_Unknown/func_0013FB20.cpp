#include "common.h"
#include "cfm_def.h"

INCLUDE_ASM("_Unknown/func_0013FB20", func_0013FB20);
#ifdef SKIP_ASM
// The AI's static initialiser (PSP __sti__all_in_one_ai_cpp; the PSP all-in-one unit builds more objects). Its
// objects are defined here in retail order: cfm_sav.h's colours, kRiderBoxOffset, kAnimIDInvalid,
// worldpainterquery.h's statics, the speed thresholds, the terminal velocity table, the cfm tuning curves and the
// spin control angles. Its symbol gets this name through config/static_inits.txt.
#include "cfm_sav.h"
#include "ai/focusbox.h"
#include "animation/animsequencer.h"
#include "path/pathsys.h"
#include "eamath.h"
#include "ai/control/spincontrol.h"

const t4Vector kRiderBoxOffset(15000.0f, 15000.0f, 15000.0f, 0.0f);
static tAnimID kAnimIDInvalid(-1, -1);

#include "worldpainter/worldpainterquery.h"

void initTerminalVelocityTable(); // builds gTerminalVelocityTable (ai/rider.cpp)

// 80 km/h in cm/s.
float kHighSpeedCollideThresh = kph2cps(80.0f);

// PSP cTerminalVelocityTableStaticInitializer: a file-static object whose constructor builds the table.
struct cTerminalVelocityTableStaticInitializer {
    cTerminalVelocityTableStaticInitializer() { initTerminalVelocityTable(); }
};
static cTerminalVelocityTableStaticInitializer sTerminalVelocityTableStaticInitializer;

// PSP nFinishLineControl::kFinishStopThreshCPS (10 km/h in cm/s).
float kFinishStopThreshCPS = kph2cps(10.0f);

// The cfm tuning curves' data: four (x, y) keys each. PSP names cfm_def...<Physics::...>::data, in this order:
// BoardPress kBPEasyBalanceRate, kBPHardBalanceRate; Cruise kPowderTiltBwd; Turn kMaxTurnKickAngle,
// kKickAngleSpeed, kDigMult, kSteerTuneMinAttribEffect, kSteerTuneMaxAttribEffect, kLowSpeedRotation.
t2Vector cfm_def::Physics_BoardPress_kBPEasyBalanceRate_data[4] = { t2Vector(0.0f, 0.2f), t2Vector(0.4f, 0.4f), t2Vector(0.6f, 0.4f), t2Vector(1.0f, 0.2f) };
t2Vector cfm_def::Physics_BoardPress_kBPHardBalanceRate_data[4] = { t2Vector(0.0f, 0.3f), t2Vector(0.4f, 1.2f), t2Vector(0.6f, 1.2f), t2Vector(1.0f, 0.3f) };

float kSpinOutOfAng = deg2rad(45.0f);
float kIntoSpinAbortAng = deg2rad(5.0f);
const float kMaxAdjSpinAng = deg2rad(100.0f);
const float kMaxAdjFlipAng = deg2rad(100.0f);
float kMaxPressFlipAng = deg2rad(20.0f);
float kSpinNoDecayThresh = deg2rad(360.0f);
float kFlipNoDecayThresh = deg2rad(360.0f);
float kAirAdjFwdMaxAng = deg2rad(45.0f);

t2Vector cfm_def::Physics_Cruise_kPowderTiltBwd_data[4] = { t2Vector(0.0f, 0.2f), t2Vector(16.0f, 0.2f), t2Vector(80.0f, 1.0f), t2Vector(120.0f, 1.0f) };
t2Vector cfm_def::Physics_Turn_kMaxTurnKickAngle_data[4] = { t2Vector(0.0f, 30.498f), t2Vector(20.0f, 30.498f), t2Vector(50.0f, 30.498f), t2Vector(120.0f, 30.498f) };
t2Vector cfm_def::Physics_Turn_kKickAngleSpeed_data[4] = { t2Vector(0.0f, 1.0f), t2Vector(20.0f, 1.0f), t2Vector(50.0f, 1.0f), t2Vector(120.0f, 1.0f) };
t2Vector cfm_def::Physics_Turn_kDigMult_data[4] = { t2Vector(0.0f, 0.2f), t2Vector(20.0f, 0.7f), t2Vector(50.0f, 0.8f), t2Vector(120.0f, 1.0f) };
t2Vector cfm_def::Physics_Turn_kSteerTuneMinAttribEffect_data[4] = { t2Vector(0.0f, 0.68162f), t2Vector(20.0f, 0.68162f), t2Vector(50.0f, 0.68162f), t2Vector(120.0f, 0.68162f) };
t2Vector cfm_def::Physics_Turn_kSteerTuneMaxAttribEffect_data[4] = { t2Vector(0.0f, 0.81286f), t2Vector(20.0f, 0.81286f), t2Vector(50.0f, 0.81286f), t2Vector(120.0f, 0.81286f) };
t2Vector cfm_def::Physics_Turn_kLowSpeedRotation_data[4] = { t2Vector(0.0f, 1.0f), t2Vector(20.0f, 1.0f), t2Vector(50.0f, 1.0f), t2Vector(120.0f, 1.0f) };
#endif
