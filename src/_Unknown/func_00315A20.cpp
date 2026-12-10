#include "common.h"

INCLUDE_ASM("_Unknown/func_00315A20", func_00315A20__Fii);
#ifdef SKIP_ASM
// The static initialiser of the unit holding the tuning curves' defaults (DevvyDont: animation/gameanimmap.cpp).
// Its objects in retail order: the nine physics curves, cfm_sav's Render colours, 18 surface slip-friction curves,
// then cfm_sav's FE_HUD colours. Its symbol gets this name through config/static_inits.txt.
#include "vector.h"

// The physics tuning curves' defaults, four (x, y) keys each; ai/motion/groundmotion.cpp points kPowderTiltBwd and
// the others at them. PSP: cfm_def data for the names in the comments.
t2Vector D_004FE920[4] = { t2Vector(0.0f, 0.2f), t2Vector(0.4f, 0.4f), t2Vector(0.6f, 0.4f), t2Vector(1.0f, 0.2f) }; // Physics::BoardPress::kBPEasyBalanceRate
t2Vector D_004FE940[4] = { t2Vector(0.0f, 0.3f), t2Vector(0.4f, 1.2f), t2Vector(0.6f, 1.2f), t2Vector(1.0f, 0.3f) }; // Physics::BoardPress::kBPHardBalanceRate
t2Vector D_004FE960[4] = { t2Vector(0.0f, 0.2f), t2Vector(40.5176f, 0.805553f), t2Vector(50.9451f, 0.356078f), t2Vector(120.0f, 0.250163f) }; // Physics::Cruise::kPowderTiltBwd
t2Vector D_004FE980[4] = { t2Vector(0.0f, 1.75079f), t2Vector(49.3754f, 1.73486f), t2Vector(79.9712f, 1.75106f), t2Vector(120.0f, 0.885143f) }; // Physics::Turn::kDigMult
t2Vector D_004FE9A0[4] = { t2Vector(0.0f, 40.9596f), t2Vector(20.8278f, 10.0f), t2Vector(50.0837f, 10.0f), t2Vector(120.0f, 10.0f) }; // Physics::Turn::kMaxTurnKickAngle
t2Vector D_004FE9C0[4] = { t2Vector(0.0f, 1.06141f), t2Vector(20.6548f, 1.1026f), t2Vector(68.0f, 1.02288f), t2Vector(120.0f, 1.0f) }; // Physics::Turn::kKickAngleSpeed
t2Vector D_004FE9E0[4] = { t2Vector(0.0f, 0.0f), t2Vector(22.6156f, 0.0f), t2Vector(41.7135f, 0.0f), t2Vector(120.0f, 0.0f) }; // Physics::Turn::kLowSpeedRotation
t2Vector D_004FEA00[4] = { t2Vector(0.0f, 0.951111f), t2Vector(45.6113f, 0.952905f), t2Vector(100.227f, 0.950553f), t2Vector(120.0f, 0.903347f) }; // Physics::Turn::kSteerTuneMaxAttribEffect
t2Vector D_004FEA20[4] = { t2Vector(0.0f, 0.80397f), t2Vector(40.0975f, 0.764116f), t2Vector(90.9056f, 0.765603f), t2Vector(120.0f, 0.700026f) }; // Physics::Turn::kSteerTuneMinAttribEffect

#include "cfm_sav_render.h"

// The surface slip-friction curves (PSP <Surface>::cfm_def Surface_Physics_<X>_<X>SlipFriction data; the PSP has 19,
// Glass reusing Ice's, so the names are not assigned here).
t2Vector D_004FEB30[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) };
t2Vector D_004FEB50[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) };
t2Vector D_004FEB70[4] = { t2Vector(0.0f, 0.011993f), t2Vector(25.0f, 0.133337f), t2Vector(81.0f, 0.266671f), t2Vector(120.0f, 0.350004f) };
t2Vector D_004FEB90[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) };
t2Vector D_004FEBB0[4] = { t2Vector(0.0f, 0.0f), t2Vector(67.0f, 0.14641f), t2Vector(101.0f, 0.413075f), t2Vector(120.0f, 0.900004f) };
t2Vector D_004FEBD0[4] = { t2Vector(0.0f, 0.00385f), t2Vector(18.0f, 0.070517f), t2Vector(82.0f, 0.070517f), t2Vector(120.0f, 0.070517f) };
t2Vector D_004FEBF0[4] = { t2Vector(0.0f, 0.017f), t2Vector(67.0f, 0.256667f), t2Vector(97.0f, 0.756667f), t2Vector(120.0f, 1.67f) };
t2Vector D_004FEC10[4] = { t2Vector(0.0f, 0.0f), t2Vector(67.0f, 0.14641f), t2Vector(101.0f, 0.413075f), t2Vector(120.0f, 0.900004f) };
t2Vector D_004FEC30[4] = { t2Vector(0.0f, 0.0f), t2Vector(67.0f, 0.14641f), t2Vector(101.0f, 0.413075f), t2Vector(120.0f, 0.900004f) };
t2Vector D_004FEC50[4] = { t2Vector(0.0f, 0.0f), t2Vector(30.0f, 0.05f), t2Vector(80.0f, 0.116666f), t2Vector(120.0f, 0.133333f) };
t2Vector D_004FEC70[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) };
t2Vector D_004FEC90[4] = { t2Vector(0.0f, 0.012039f), t2Vector(28.0f, 0.133334f), t2Vector(83.0f, 0.266667f), t2Vector(120.0f, 0.316667f) };
t2Vector D_004FECB0[4] = { t2Vector(0.0f, 0.0566666f), t2Vector(50.0f, 0.0566666f), t2Vector(80.6f, 0.123333f), t2Vector(120.0f, 0.123333f) };
t2Vector D_004FECD0[4] = { t2Vector(0.0f, 0.0f), t2Vector(67.0f, 0.14641f), t2Vector(101.0f, 0.413075f), t2Vector(120.0f, 0.900004f) };
t2Vector D_004FECF0[4] = { t2Vector(0.0f, 0.0f), t2Vector(67.0f, 0.14641f), t2Vector(101.0f, 0.413075f), t2Vector(120.0f, 0.900004f) };
t2Vector D_004FED10[4] = { t2Vector(0.0f, 0.0f), t2Vector(67.0f, 0.14641f), t2Vector(101.0f, 0.413075f), t2Vector(120.0f, 0.900004f) };
t2Vector D_004FED30[4] = { t2Vector(0.0f, 0.004f), t2Vector(40.0f, 0.017f), t2Vector(80.0f, 0.04f), t2Vector(120.0f, 0.07f) };
t2Vector D_004FED50[4] = { t2Vector(0.0f, 0.0f), t2Vector(67.0f, 0.14641f), t2Vector(101.0f, 0.413075f), t2Vector(120.0f, 0.900004f) };

#include "cfm_sav.h"
#endif
