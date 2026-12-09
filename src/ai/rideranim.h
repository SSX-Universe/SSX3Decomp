#ifndef AI_RIDERANIM_H
#define AI_RIDERANIM_H

#pragma interface // animation/gameanimmap emits the out-of-line copies of cRiderAnimBase's inlines

#include "common.h"

class cAnimModel;
class cAnimSequence;
class cAnimSequencer;
class cReplayFramePtr;
class cAnimSequence;

// A rider animation's data slot. The names are the retail name table's (cGameAnimMap::GameAnimNames), which the PSP
// enumerators agree with.
enum tGameAnimDataID {
    kGAD_G_GATEROCK = 0,
    kGAD_G_SIT_CYC = 1,
    kGAD_G_SIT_INTO_CRUISE = 2,
    kGAD_FL_STAND_CYC = 3,
    kGAD_FL_CRUISE_INTO_STAND = 4,
    kGAD_RNORM_FWD_CYC = 5,
    kGAD_RNORM_TURN_TS_1_CYC = 6,
    kGAD_RNORM_TURN_TS_2_CYC = 7,
    kGAD_RNORM_TURN_HS_1_CYC = 8,
    kGAD_RNORM_TURN_HS_2_CYC = 9,
    kGAD_RCROUCH_FWD_CYC = 10,
    kGAD_RCROUCH_TURN_TS_1_CYC = 11,
    kGAD_RCROUCH_TURN_TS_2_CYC = 12,
    kGAD_RCROUCH_TURN_HS_1_CYC = 13,
    kGAD_RCROUCH_TURN_HS_2_CYC = 14,
    kGAD_RCROUCHSLOW_FWD_CYC = 15,
    kGAD_RCROUCHSLOW_TURN_TS_CYC = 16,
    kGAD_RCROUCHSLOW_TURN_HS_CYC = 17,
    kGAD_RFAST_FWD_CYC = 18,
    kGAD_RFAST_TURN_TS_1_CYC = 19,
    kGAD_RFAST_TURN_TS_2_CYC = 20,
    kGAD_RFAST_TURN_HS_1_CYC = 21,
    kGAD_RFAST_TURN_HS_2_CYC = 22,
    kGAD_RAIR_CROUCH_CYC = 23,
    kGAD_RAIR_NORM_CYC = 24,
    kGAD_RAIR_TS_CYC = 25,
    kGAD_RAIR_HS_CYC = 26,
    kGAD_RICE_FWD_CYC = 27,
    kGAD_RICECROUCH_FWD_CYC = 28,
    kGAD_RICE_TS_1_CYC = 29,
    kGAD_RICE_TS_2_CYC = 30,
    kGAD_RICE_HS_1_CYC = 31,
    kGAD_RICE_HS_2_CYC = 32,
    kGAD_R_BRAKE_FWD_CYC = 33,
    kGAD_R_BRAKE_TS2_CYC = 34,
    kGAD_R_BRAKE_TS_STOP_CYC = 35,
    kGAD_R_BRAKE_HS2_CYC = 36,
    kGAD_R_BRAKE_HS_STOP_CYC = 37,
    kGAD_R_SWITCH = 38,
    kGAD_R_GET_GOING = 39,
    kGAD_R_BUCKLEOFF = 40,
    kGAD_RNORM_BOB_HS_1_CYC = 41,
    kGAD_RNORM_BOB_TS_1_CYC = 42,
    kGAD_BP_NOSE_SWITCH = 43,
    kGAD_BP_NOSE_INTO = 44,
    kGAD_BP_NOSE_LAND = 45,
    kGAD_BP_NOSE_OLLIE = 46,
    kGAD_BP_NOSE_OUTOF = 47,
    kGAD_BP_NOSE_CYC = 48,
    kGAD_BP_NOSE_BAL_FWD_CYC = 49,
    kGAD_BP_NOSE_BAL_BWD_CYC = 50,
    kGAD_BP_NOSE_PIVOT_L = 51,
    kGAD_BP_NOSE_PIVOT_R = 52,
    kGAD_BP_TAIL_SWITCH = 53,
    kGAD_BP_TAIL_INTO = 54,
    kGAD_BP_TAIL_LAND = 55,
    kGAD_BP_TAIL_OLLIE = 56,
    kGAD_BP_TAIL_OUTOF = 57,
    kGAD_BP_TAIL_CYC = 58,
    kGAD_BP_TAIL_BAL_FWD_CYC = 59,
    kGAD_BP_TAIL_BAL_BWD_CYC = 60,
    kGAD_BP_TAIL_PIVOT_L = 61,
    kGAD_BP_TAIL_PIVOT_R = 62,
    kGAD_RS_FWD_CYC = 63,
    kGAD_RS_BAL_L_CYC = 64,
    kGAD_RS_BAL_R_CYC = 65,
    kGAD_RSFS_FWD_CYC = 66,
    kGAD_RSFS_BAL_L_CYC = 67,
    kGAD_RSFS_BAL_R_CYC = 68,
    kGAD_RSBS_FWD_CYC = 69,
    kGAD_RSBS_BAL_L_CYC = 70,
    kGAD_RSBS_BAL_R_CYC = 71,
    kGAD_RSREG_INTO_FS = 72,
    kGAD_RSREG_INTO_BS = 73,
    kGAD_RSFS_INTO_REG = 74,
    kGAD_RSFAKIE_INTO_FS = 75,
    kGAD_RSFAKIE_INTO_BS = 76,
    kGAD_RSBS_INTO_REG = 77,
    kGAD_B_FROM_BEHIND = 78,
    kGAD_B_FROM_FRONT = 79,
    kGAD_B_FROM_TS = 80,
    kGAD_B_HARD_FROM_TS = 81,
    kGAD_B_FROM_HS = 82,
    kGAD_B_HARD_FROM_HS = 83,
    kGAD_L_NORMAL = 84,
    kGAD_L_MEDIUM = 85,
    kGAD_L_MEDIUM_2 = 86,
    kGAD_L_HARD = 87,
    kGAD_L_SWITCH = 88,
    kGAD_L_SWITCH_HARD = 89,
    kGAD_L_RS_NORMAL = 90,
    kGAD_L_RSBS_NORMAL = 91,
    kGAD_L_RSFS_NORMAL = 92,
    kGAD_L_SPIN_180_CCW = 93,
    kGAD_L_SPIN_180_CW = 94,
    kGAD_PW_JUMP = 95,
    kGAD_PW_SPIN_BS = 96,
    kGAD_PW_SPIN_FS = 97,
    kGAD_PW_FLIP_BWD = 98,
    kGAD_PW_FLIP_FWD = 99,
    kGAD_PW_MISTY_BS = 100,
    kGAD_PW_MISTY_FS = 101,
    kGAD_PW_RODEO_BS = 102,
    kGAD_PW_RODEO_FS = 103,
    kGAD_PW_RS_SPIN_BS = 104,
    kGAD_PW_RS_SPIN_FS = 105,
    kGAD_PW_RS_FLIP_BWD = 106,
    kGAD_PW_RS_FLIP_FWD = 107,
    kGAD_PW_RSBS = 108,
    kGAD_PW_RSBS_SPIN_BS = 109,
    kGAD_PW_RSBS_SPIN_FS = 110,
    kGAD_PW_RSBS_FLIP_BWD = 111,
    kGAD_PW_RSBS_FLIP_FWD = 112,
    kGAD_PW_RSFS = 113,
    kGAD_PW_RSFS_SPIN_BS = 114,
    kGAD_PW_RSFS_SPIN_FS = 115,
    kGAD_PW_RSFS_FLIP_BWD = 116,
    kGAD_PW_RSFS_FLIP_FWD = 117,
    kGAD_A_INTO_AIR = 118,
    kGAD_A_INTO_SPIN_BS = 119,
    kGAD_A_INTO_SPIN_FS = 120,
    kGAD_A_INTO_FLIP_BWD = 121,
    kGAD_A_INTO_FLIP_FWD = 122,
    kGAD_A_INTO_MISTY_BS = 123,
    kGAD_A_INTO_MISTY_FS = 124,
    kGAD_A_INTO_RODEO_BS = 125,
    kGAD_A_INTO_RODEO_FS = 126,
    kGAD_A_INTO_RSBS_AIR = 127,
    kGAD_A_INTO_RSBS_SPIN_BS = 128,
    kGAD_A_INTO_RSBS_SPIN_FS = 129,
    kGAD_A_INTO_RSBS_FLIP_BWD = 130,
    kGAD_A_INTO_RSBS_FLIP_FWD = 131,
    kGAD_A_INTO_RSFS_AIR = 132,
    kGAD_A_INTO_RSFS_SPIN_BS = 133,
    kGAD_A_INTO_RSFS_SPIN_FS = 134,
    kGAD_A_INTO_RSFS_FLIP_BWD = 135,
    kGAD_A_INTO_RSFS_FLIP_FWD = 136,
    kGAD_A_CYC_1 = 137,
    kGAD_A_CYC_2 = 138,
    kGAD_A_SWITCH = 139,
    kGAD_A_SPIN_BS_CYC = 140,
    kGAD_A_SPIN_FS_CYC = 141,
    kGAD_A_FLIP_BWD_CYC = 142,
    kGAD_A_FLIP_FWD_CYC = 143,
    kGAD_A_MISTY_BS_CYC = 144,
    kGAD_A_MISTY_FS_CYC = 145,
    kGAD_A_RODEO_BS_CYC = 146,
    kGAD_A_RODEO_FS_CYC = 147,
    kGAD_A_OUTOF_AIR = 148,
    kGAD_A_OUTOF_SPIN_BS = 149,
    kGAD_A_OUTOF_SPIN_FS = 150,
    kGAD_A_OUTOF_FLIP_BWD = 151,
    kGAD_A_OUTOF_FLIP_FWD = 152,
    kGAD_A_OUTOF_MISTY_BS = 153,
    kGAD_A_OUTOF_MISTY_FS = 154,
    kGAD_A_OUTOF_RODEO_BS = 155,
    kGAD_A_OUTOF_RODEO_FS = 156,
    kGAD_AADJ_INTO_ROT_L = 157,
    kGAD_AADJ_INTO_ROT_R = 158,
    kGAD_AADJ_INTO_ROT_BWD = 159,
    kGAD_AADJ_INTO_ROT_FWD = 160,
    kGAD_AADJ_INTO_ROT_BWDL = 161,
    kGAD_AADJ_INTO_ROT_BWDR = 162,
    kGAD_AADJ_INTO_ROT_FWDL = 163,
    kGAD_AADJ_INTO_ROT_FWDR = 164,
    kGAD_AADJ_ROT_L_CYC = 165,
    kGAD_AADJ_ROT_R_CYC = 166,
    kGAD_AADJ_ROT_BWD_CYC = 167,
    kGAD_AADJ_ROT_FWD_CYC = 168,
    kGAD_AADJ_ROT_BWDL_CYC = 169,
    kGAD_AADJ_ROT_BWDR_CYC = 170,
    kGAD_AADJ_ROT_FWDL_CYC = 171,
    kGAD_AADJ_ROT_FWDR_CYC = 172,
    kGAD_G_CHICKEN_SALAD = 173,
    kGAD_G_INDY = 174,
    kGAD_G_LEIN = 175,
    kGAD_G_MELANCHOLY = 176,
    kGAD_G_METHOD = 177,
    kGAD_G_MUTE = 178,
    kGAD_G_NOSE_GRAB = 179,
    kGAD_G_SEATBELT = 180,
    kGAD_G_SHIFTY = 181,
    kGAD_G_SPAGHETTI = 182,
    kGAD_G_STALEFISH = 183,
    kGAD_G_STALEMASKY = 184,
    kGAD_G_STIFFY = 185,
    kGAD_G_SWISS_CHEESE = 186,
    kGAD_G_TAIL_GRAB = 187,
    kGAD_G_INDY_CYC = 188,
    kGAD_G_MUTE_CYC = 189,
    kGAD_G_METHOD_CYC = 190,
    kGAD_G_STALEFISH_CYC = 191,
    kGAD_G_NOSE_GRAB_CYC = 192,
    kGAD_G_TAIL_GRAB_CYC = 193,
    kGAD_TW_CHICKEN_SALAD = 194,
    kGAD_TW_INDY = 195,
    kGAD_TW_LEIN = 196,
    kGAD_TW_MELANCHOLY = 197,
    kGAD_TW_METHOD = 198,
    kGAD_TW_MUTE = 199,
    kGAD_TW_NOSE_GRAB = 200,
    kGAD_TW_SEATBELT = 201,
    kGAD_TW_SHIFTY = 202,
    kGAD_TW_SPAGHETTI = 203,
    kGAD_TW_STALEFISH = 204,
    kGAD_TW_STALEMASKY = 205,
    kGAD_TW_STIFFY = 206,
    kGAD_TW_SWISS_CHEESE = 207,
    kGAD_TW_TAIL_GRAB = 208,
    kGAD_TW_INDY_CYC = 209,
    kGAD_TW_MUTE_CYC = 210,
    kGAD_TW_METHOD_CYC = 211,
    kGAD_TW_STALEFISH_CYC = 212,
    kGAD_TW_NOSE_GRAB_CYC = 213,
    kGAD_TW_TAIL_GRAB_CYC = 214,
    kGAD_UBER_INDY_1_L1 = 215,
    kGAD_UBER_INDY_1_L2 = 216,
    kGAD_UBER_INDY_1_L3 = 217,
    kGAD_UBER_INDY_2_L1 = 218,
    kGAD_UBER_INDY_2_L2 = 219,
    kGAD_UBER_INDY_2_L3 = 220,
    kGAD_UBER_METHOD_1_L1 = 221,
    kGAD_UBER_METHOD_1_L2 = 222,
    kGAD_UBER_METHOD_1_L3 = 223,
    kGAD_UBER_METHOD_2_L1 = 224,
    kGAD_UBER_METHOD_2_L2 = 225,
    kGAD_UBER_METHOD_2_L3 = 226,
    kGAD_UBER_MUTE_1_L1 = 227,
    kGAD_UBER_MUTE_1_L2 = 228,
    kGAD_UBER_MUTE_1_L3 = 229,
    kGAD_UBER_MUTE_2_L1 = 230,
    kGAD_UBER_MUTE_2_L2 = 231,
    kGAD_UBER_MUTE_2_L3 = 232,
    kGAD_UBER_STALEFISH_1_L1 = 233,
    kGAD_UBER_STALEFISH_1_L2 = 234,
    kGAD_UBER_STALEFISH_1_L3 = 235,
    kGAD_UBER_STALEFISH_2_L1 = 236,
    kGAD_UBER_STALEFISH_2_L2 = 237,
    kGAD_UBER_STALEFISH_2_L3 = 238,
    kGAD_UBER_NOSEGRAB_1_L1 = 239,
    kGAD_UBER_NOSEGRAB_1_L2 = 240,
    kGAD_UBER_NOSEGRAB_1_L3 = 241,
    kGAD_UBER_NOSEGRAB_2_L1 = 242,
    kGAD_UBER_NOSEGRAB_2_L2 = 243,
    kGAD_UBER_NOSEGRAB_2_L3 = 244,
    kGAD_UBER_TAILGRAB_1_L1 = 245,
    kGAD_UBER_TAILGRAB_1_L2 = 246,
    kGAD_UBER_TAILGRAB_1_L3 = 247,
    kGAD_UBER_TAILGRAB_2_L1 = 248,
    kGAD_UBER_TAILGRAB_2_L2 = 249,
    kGAD_UBER_TAILGRAB_2_L3 = 250,
    kGAD_UBER_TAIL_MAC = 251,
    kGAD_UBER_TAIL_GROMMET = 252,
    kGAD_UBER_TAIL_ELISE = 253,
    kGAD_UBER_TAIL_KAORI = 254,
    kGAD_UBER_TAIL_PSYMON = 255,
    kGAD_UBER_NOSE_DEITER = 256,
    kGAD_UBER_NOSE_MOBY = 257,
    kGAD_UBER_NOSE_AERIEL = 258,
    kGAD_UBER_NOSE_ROCO = 259,
    kGAD_UBER_NOSE_ZOE = 260,
    kGAD_UBER_NOSE_SKELETON = 261,
    kGAD_UBER_NOSE_STRETCH = 262,
    kGAD_UBER_NOSE_BEAVER = 263,
    kGAD_UBER_TAIL_SNOWMAN = 264,
    kGAD_UBER_INDY_1_L1_CYC = 265,
    kGAD_UBER_INDY_1_L2_CYC = 266,
    kGAD_UBER_INDY_1_L3_CYC = 267,
    kGAD_UBER_INDY_2_L1_CYC = 268,
    kGAD_UBER_INDY_2_L2_CYC = 269,
    kGAD_UBER_INDY_2_L3_CYC = 270,
    kGAD_UBER_METHOD_1_L1_CYC = 271,
    kGAD_UBER_METHOD_1_L2_CYC = 272,
    kGAD_UBER_METHOD_1_L3_CYC = 273,
    kGAD_UBER_METHOD_2_L1_CYC = 274,
    kGAD_UBER_METHOD_2_L2_CYC = 275,
    kGAD_UBER_METHOD_2_L3_CYC = 276,
    kGAD_UBER_MUTE_1_L1_CYC = 277,
    kGAD_UBER_MUTE_1_L2_CYC = 278,
    kGAD_UBER_MUTE_1_L3_CYC = 279,
    kGAD_UBER_MUTE_2_L1_CYC = 280,
    kGAD_UBER_MUTE_2_L2_CYC = 281,
    kGAD_UBER_MUTE_2_L3_CYC = 282,
    kGAD_UBER_STALEFISH_1_L1_CYC = 283,
    kGAD_UBER_STALEFISH_1_L2_CYC = 284,
    kGAD_UBER_STALEFISH_1_L3_CYC = 285,
    kGAD_UBER_STALEFISH_2_L1_CYC = 286,
    kGAD_UBER_STALEFISH_2_L2_CYC = 287,
    kGAD_UBER_STALEFISH_2_L3_CYC = 288,
    kGAD_UBER_NOSEGRAB_1_L1_CYC = 289,
    kGAD_UBER_NOSEGRAB_1_L2_CYC = 290,
    kGAD_UBER_NOSEGRAB_1_L3_CYC = 291,
    kGAD_UBER_NOSEGRAB_2_L1_CYC = 292,
    kGAD_UBER_NOSEGRAB_2_L2_CYC = 293,
    kGAD_UBER_NOSEGRAB_2_L3_CYC = 294,
    kGAD_UBER_TAILGRAB_1_L1_CYC = 295,
    kGAD_UBER_TAILGRAB_1_L2_CYC = 296,
    kGAD_UBER_TAILGRAB_1_L3_CYC = 297,
    kGAD_UBER_TAILGRAB_2_L1_CYC = 298,
    kGAD_UBER_TAILGRAB_2_L2_CYC = 299,
    kGAD_UBER_TAILGRAB_2_L3_CYC = 300,
    kGAD_UBER_TAIL_MAC_CYC = 301,
    kGAD_UBER_TAIL_GROMMET_CYC = 302,
    kGAD_UBER_TAIL_ELISE_CYC = 303,
    kGAD_UBER_TAIL_KAORI_CYC = 304,
    kGAD_UBER_TAIL_PSYMON_CYC = 305,
    kGAD_UBER_NOSE_DEITER_CYC = 306,
    kGAD_UBER_NOSE_MOBY_CYC = 307,
    kGAD_UBER_NOSE_AERIEL_CYC = 308,
    kGAD_UBER_NOSE_ROCO_CYC = 309,
    kGAD_UBER_NOSE_ZOE_CYC = 310,
    kGAD_UBER_NOSE_SKELETON_CYC = 311,
    kGAD_UBER_NOSE_STRETCH_CYC = 312,
    kGAD_UBER_NOSE_BEAVER_CYC = 313,
    kGAD_UBER_TAIL_SNOWMAN_CYC = 314,
    kGAD_REACT_NEG = 315,
    kGAD_REACT_NEG_2 = 316,
    kGAD_REACT_NEG_3 = 317,
    kGAD_REACT_NEG_4 = 318,
    kGAD_REACT_NEG_5 = 319,
    kGAD_REACT_POS = 320,
    kGAD_REACT_POS_2 = 321,
    kGAD_REACT_POS_3 = 322,
    kGAD_REACT_POS_4 = 323,
    kGAD_REACT_POS_5 = 324,
    kGAD_HEADCHECK_HS = 325,
    kGAD_HEADCHECK_TS = 326,
    kGAD_BLOCK = 327,
    kGAD_PUNCH_TS = 328,
    kGAD_PUNCH_HS = 329,
    kGAD_BLOCK_CYC = 330,
    kGAD_PUNCH_TS_CYC = 331,
    kGAD_PUNCH_HS_CYC = 332,
    kGAD_TAUNT_BWD = 333,
    kGAD_TAUNT_BWD_2 = 334,
    kGAD_TAUNT_BWD_3 = 335,
    kGAD_TAUNT_BWD_4 = 336,
    kGAD_TAUNT_HS = 337,
    kGAD_TAUNT_HS_2 = 338,
    kGAD_TAUNT_HS_3 = 339,
    kGAD_TAUNT_HS_4 = 340,
    kGAD_TAUNT_TS = 341,
    kGAD_TAUNT_TS_2 = 342,
    kGAD_TAUNT_TS_3 = 343,
    kGAD_TAUNT_TS_4 = 344,
    kGAD_HPTS_INTO = 345,
    kGAD_HPTS_BAL_THROUGH = 346,
    kGAD_HPTS_BAL_REFLECT = 347,
    kGAD_HPTS_TRANS_REFLECT = 348,
    kGAD_HPTS_EXITBAL_THROUGH = 349,
    kGAD_HPTS_EXITBAL_REFLECT = 350,
    kGAD_HPHS_INTO = 351,
    kGAD_HPHS_BAL_THROUGH = 352,
    kGAD_HPHS_BAL_REFLECT = 353,
    kGAD_HPHS_TRANS_REFLECT = 354,
    kGAD_HPHS_EXITBAL_THROUGH = 355,
    kGAD_HPHS_EXITBAL_REFLECT = 356,
    kGAD_RSBS_INTO_FS_GRIND1 = 357,
    kGAD_RSREG_INTO_FS_GRIND1 = 358,
    kGAD_RSFAKIE_INTO_FS_GRIND1 = 359,
    kGAD_RSFS_INTO_FS_GRIND1 = 360,
    kGAD_RSFS_GRIND1_CYC = 361,
    kGAD_RSFS_GRIND1_BAL_L = 362,
    kGAD_RSFS_GRIND1_BAL_R = 363,
    kGAD_RSFS_GRIND1_LAND = 364,
    kGAD_RSFS_OUTOF_GRIND1 = 365,
    kGAD_RSBS_INTO_FS_GRIND2 = 366,
    kGAD_RSREG_INTO_FS_GRIND2 = 367,
    kGAD_RSFAKIE_INTO_FS_GRIND2 = 368,
    kGAD_RSFS_INTO_FS_GRIND2 = 369,
    kGAD_RSFS_GRIND2_CYC = 370,
    kGAD_RSFS_GRIND2_BAL_L = 371,
    kGAD_RSFS_GRIND2_BAL_R = 372,
    kGAD_RSFS_GRIND2_LAND = 373,
    kGAD_RSFS_OUTOF_GRIND2 = 374,
    kGAD_RSBS_INTO_FS_GRIND3 = 375,
    kGAD_RSREG_INTO_FS_GRIND3 = 376,
    kGAD_RSFAKIE_INTO_FS_GRIND3 = 377,
    kGAD_RSFS_INTO_FS_GRIND3 = 378,
    kGAD_RSFS_GRIND3_CYC = 379,
    kGAD_RSFS_GRIND3_BAL_L = 380,
    kGAD_RSFS_GRIND3_BAL_R = 381,
    kGAD_RSFS_GRIND3_LAND = 382,
    kGAD_RSFS_OUTOF_GRIND3 = 383,
    kGAD_RSBS_INTO_FS_GRIND4 = 384,
    kGAD_RSREG_INTO_FS_GRIND4 = 385,
    kGAD_RSFAKIE_INTO_FS_GRIND4 = 386,
    kGAD_RSFS_INTO_FS_GRIND4 = 387,
    kGAD_RSFS_GRIND4_CYC = 388,
    kGAD_RSFS_GRIND4_BAL_L = 389,
    kGAD_RSFS_GRIND4_BAL_R = 390,
    kGAD_RSFS_GRIND4_LAND = 391,
    kGAD_RSFS_OUTOF_GRIND4 = 392,
    kGAD_WH_GRND_FROM_LEFT_TO_ROLL_RIGHT_SIDE = 393,
    kGAD_WH_GRND_FROM_RIGHT_TO_ROLL_LEFT_SIDE = 394,
    kGAD_WH_GRND_FROM_BACK_TO_ROLL_FWD = 395,
    kGAD_WH_GRND_FROM_BACK_TO_FWD_FACE_DOWN = 396,
    kGAD_WH_GRND_FROM_FRONT_LOW_TO_CARTWHEEL_FWD = 397,
    kGAD_WH_GRND_FROM_FRONT_TO_CARTWHEEL_BWD = 398,
    kGAD_WH_GRND_FROM_FRONT_TO_FWD_FACE_UP = 399,
    kGAD_WH_GRND_FROM_FRONT_TO_BWD_FACE_UP = 400,
    kGAD_WH_GRND_FROM_FRONT_TO_ROLL_BWD = 401,
    kGAD_WH_GRND_FROM_FRONT_TO_BWD_FACE_DOWN = 402,
    kGAD_WH_AIR_FROM_LEFT_TO_ROLL_RIGHT_SIDE = 403,
    kGAD_WH_AIR_FROM_RIGHT_TO_ROLL_LEFT_SIDE = 404,
    kGAD_WH_AIR_FROM_BACK_TO_ROLL_FWD = 405,
    kGAD_WH_AIR_FROM_BACK_TO_FWD_FACE_DOWN = 406,
    kGAD_WH_AIR_FROM_FRONT_LOW_TO_CARTWHEEL_FWD = 407,
    kGAD_WH_AIR_FROM_FRONT_TO_BWD_FACE_UP = 408,
    kGAD_WH_AIR_FROM_FRONT_TO_BWD_FACE_DOWN = 409,
    kGAD_WH_AIR_FROM_FRONT_TO_ROLL_BWD = 410,
    kGAD_WH_AIR_FROM_FRONT_TO_CARTWHEEL_BWD = 411,
    kGAD_WH_AIR_FROM_FRONT_TO_FWD_FACE_UP = 412,
    kGAD_WH_LAND_TILT_FWD_TO_FWD_FACE_DOWN = 413,
    kGAD_WH_LAND_TILT_BWD_TO_BWD_FACE_DOWN = 414,
    kGAD_WH_LAND_ON_HEAD_TO_ROLL_FWD = 415,
    kGAD_WH_LAND_ON_FEET_TO_CARTWHEEL_FWD = 416,
    kGAD_WH_LAND_ON_FEET_TO_BWD_FACE_UP = 417,
    kGAD_WH_LAND_ON_FEET_TO_FWD_FACE_DOWN = 418,
    kGAD_WH_LAND_ON_FACE_TO_FWD_FACE_DOWN = 419,
    kGAD_WH_LAND_ON_BACK_TO_FWD_FACE_UP = 420,
    kGAD_WH_LAND_ON_LEFT_TO_ROLL_LEFT_SIDE = 421,
    kGAD_WH_LAND_ON_RIGHT_TO_ROLL_RIGHT_SIDE = 422,
    kGAD_WH_BP_NOSE_FWD_TO_FWD_FACE_DOWN = 423,
    kGAD_WH_BP_TAIL_BWD_TO_FWD_FACE_UP = 424,
    kGAD_WH_LB_FROM_FRONT_LOW_TO_FWD_FACE_DOWN = 425,
    kGAD_WH_NB_FWD_FACE_DOWN = 426,
    kGAD_WG_ROLL_RIGHT_SIDE = 427,
    kGAD_WG_ROLL_LEFT_SIDE = 428,
    kGAD_WG_ROLL_FWD = 429,
    kGAD_WG_ROLL_BWD = 430,
    kGAD_WG_CARTWHEEL_FWD = 431,
    kGAD_WG_CARTWHEEL_BWD = 432,
    kGAD_WG_FWD_FACE_DOWN = 433,
    kGAD_WG_BWD_FACE_DOWN = 434,
    kGAD_WG_FWD_FACE_UP = 435,
    kGAD_WG_BWD_FACE_UP = 436,
    kGAD_WG_NB_FWD_FACE_DOWN = 437,
    kGAD_WGI_FWD_FACE_DOWN = 438,
    kGAD_WGI_BWD_FACE_DOWN = 439,
    kGAD_WGI_FWD_FACE_UP = 440,
    kGAD_WGI_BWD_FACE_UP = 441,
    kGAD_WGI_NB_FWD_FACE_DOWN = 442,
    kGAD_WA_ROLL_RIGHT_SIDE = 443,
    kGAD_WA_ROLL_LEFT_SIDE = 444,
    kGAD_WA_ROLL_FWD = 445,
    kGAD_WA_ROLL_BWD = 446,
    kGAD_WA_CARTWHEEL_FWD = 447,
    kGAD_WA_CARTWHEEL_BWD = 448,
    kGAD_WA_FWD_FACE_DOWN = 449,
    kGAD_WA_FWD_FACE_UP = 450,
    kGAD_WA_BWD_FACE_DOWN = 451,
    kGAD_WA_BWD_FACE_UP = 452,
    kGAD_WA_NB_FWD_FACE_DOWN = 453,
    kGAD_WGR_FROM_ROLL_RIGHT_SIDE = 454,
    kGAD_WGR_FROM_ROLL_LEFT_SIDE = 455,
    kGAD_WGR_FROM_ROLL_FWD = 456,
    kGAD_WGR_FROM_ROLL_BWD = 457,
    kGAD_WGR_FROM_CARTWHEEL_FWD = 458,
    kGAD_WGR_FROM_CARTWHEEL_BWD = 459,
    kGAD_WGR_FROM_FWD_FACE_DOWN = 460,
    kGAD_WGR_FROM_BWD_FACE_DOWN = 461,
    kGAD_WGR_FROM_FWD_FACE_UP = 462,
    kGAD_WGR_FROM_BWD_FACE_UP = 463,
    kGAD_WAR_FROM_ROLL_RIGHT_SIDE = 464,
    kGAD_WAR_FROM_ROLL_LEFT_SIDE = 465,
    kGAD_WAR_FROM_ROLL_FWD = 466,
    kGAD_WAR_FROM_ROLL_BWD = 467,
    kGAD_WAR_FROM_CARTWHEEL_FWD = 468,
    kGAD_WAR_FROM_CARTWHEEL_BWD = 469,
    kGAD_WAR_FROM_FWD_FACE_DOWN = 470,
    kGAD_WAR_FROM_FWD_FACE_UP = 471,
    kGAD_WAR_FROM_BWD_FACE_DOWN = 472,
    kGAD_WAR_FROM_BWD_FACE_UP = 473,
    kGAD_WS_NB_FWD_FACE_DOWN = 474,
    kGAD_WS_FWD_FACE_DOWN = 475,
    kGAD_SH_STOP_CYC = 476,
    kGAD_SH_UP_CYC = 477,
    kGAD_SH_DOWN_CYC = 478,
    kGAD_SH_LEFT_CYC = 479,
    kGAD_SH_RIGHT_CYC = 480,
    kGAD_SH_FWD_CYC = 481,
    kGAD_SH_BWD_CYC = 482,
    kGAD_ST_STOP_CYC = 483,
    kGAD_ST_UP_CYC = 484,
    kGAD_ST_DOWN_CYC = 485,
    kGAD_ST_LEFT_CYC = 486,
    kGAD_ST_RIGHT_CYC = 487,
    kGAD_ST_FWD_CYC = 488,
    kGAD_ST_BWD_CYC = 489,
    kGAD_SL_STOP_CYC = 490,
    kGAD_SL_UP_CYC = 491,
    kGAD_SL_DOWN_CYC = 492,
    kGAD_SL_LEFT_CYC = 493,
    kGAD_SL_RIGHT_CYC = 494,
    kGAD_SL_FWD_CYC = 495,
    kGAD_SL_BWD_CYC = 496,
    kGAD_FE_A_CYC = 497,
    kGAD_FE_GEAR_ELISE_CYC = 498,
    kGAD_FE_GEAR_MOBY_CYC = 499,
    kGAD_FE_GEAR_MAC_CYC = 500,
    kGAD_FE_GEAR_GROMMET_CYC = 501,
    kGAD_FE_GEAR_ZOE_CYC = 502,
    kGAD_FE_GEAR_KAORI_CYC = 503,
    kGAD_FE_GEAR_ARIELLE_CYC = 504,
    kGAD_FE_GEAR_PSYMON_CYC = 505,
    kGAD_FE_GEAR_DEITER_CYC = 506,
    kGAD_FE_GEAR_ROCCO_CYC = 507,
    kGAD_FE_CHARSEL_ALLEGRA = 508,
    kGAD_FE_CHARSEL_ELISE = 509,
    kGAD_FE_CHARSEL_GRIFF = 510,
    kGAD_FE_CHARSEL_KAORI = 511,
    kGAD_FE_CHARSEL_MAC = 512,
    kGAD_FE_CHARSEL_MOBY = 513,
    kGAD_FE_CHARSEL_NATE = 514,
    kGAD_FE_CHARSEL_PSYMON = 515,
    kGAD_FE_CHARSEL_VIGGO = 516,
    kGAD_FE_CHARSEL_ZOE = 517,
    kGAD_Num = 518,
    kGAD_Invalid = 519, // 804 in the PSP build
};
#include "animation/animmodel.h"
class cRider;
struct tAnimID;

// One texture a front-end rider holds (PSP name and layout). Size 0xC.
struct tTextureRef {
    /* 0x0 */ int TextureID; // below 0: none
    /* 0x4 */ char Name[8];
};

// The bones a front-end rider maps (PSP name and values); the index into cFERider::mBoneMap.
enum tBoneID {
    kBone_Head = 0,
    kBone_Hip = 1,
    kBone_LHand = 2,
    kBone_LForearm = 3,
    kBone_LThigh = 4,
    kBone_LShin = 5,
    kBone_LFoot = 6,
    kBone_RHand = 7,
    kBone_RForearm = 8,
    kBone_RThigh = 9,
    kBone_RShin = 10,
    kBone_RFoot = 11,
    kBone_BoardRoot = 12,
    kBone_BoardChild = 13,
    kBone_Num = 14,
};

class cAttachedEmitterFX;
class cBoltOnFXInterface;
class cBEProfileLib;

// A front-end rider. The member names are the PSP build's; the PS2 has bools of one word and two more
// effect pointers before the bone map. Only what decompiled code uses is declared. Size 0xCE0.
class cFERider {
public:
    cFERider();
    ~cFERider();
    void setProfileIndex(int index) { mProfileIndex = index; } // PSP name
    unsigned int getAnimFilter() const { return mAnimFilter; }
    bool isLoaded() const
    {
        return static_cast<unsigned int>(mCharID) < 10 && mDoneLoadingTextures && mCompiledModel;
    }
    // Looks up the skeleton index of each bone the front end uses (parts 0 the rider, 1 the board).
    void initBoneMap();
    void setVisible(bool visible);
    void setCharID(int charID, bool loadAll);
    bool init(int profileIndex, int charID, bool loadAll);
    void purge();
    void cancelAllFiles();
    void queueLoadExtraTextures();
    // PSP names (all_in_one_fe DWARF; see docs/unnamed_symbols.md); the func_ ones have no PSP method that fits.
    void compileModel();
    void render();
    void update();
    void updateModelPose();
    void translate(const t4Vector& offset);
    void rotate(const t4Vector& axis, float angle);
    void translateBoard(const t4Vector& offset);
    void rotateBoard(const t4Vector& axis, float angle);
    const t4Vector& getBonePosition(tBoneID bone) const;
    void setBonePosition(tBoneID bone, const t4Vector& position);
    const tQuaternion& getBoneQuaternion(tBoneID bone) const;
    void setBoneQuaternion(tBoneID bone, const tQuaternion& rotation);
    int getAnimID(); // a tAIAnimID (declared below this class)
    float getAnimPercent();
    void updateAnimModelParts();
    bool func_0019FD58();  // loads the textures of the equipped items; true once all are in
    bool func_001A0100();  // adds the model parts of the equipped items; true once all are in
    int getTextureID(const char* name);
    void addTextureFile(void* file, bool replace); // adds a shape file's images as textures
    void setPose(const tPose& pose);      // PSP name
    void setBoardPose(const tPose& pose); // PSP name
    void speak(); // clears mCustomized (else mSelected), telling cSSXAudio
    void func_0019FA78(cBEProfileLib* career); // null: the rider's own career
    void loadTextures(cBEProfileLib* profile, int unknown1, int unknown2);
    void loadModels(cBEProfileLib* career, struct tBEProfileSlot* previous, bool loadAll, int unknown);

    /* 0x000 */ int mCharID; // below 0: nothing loaded
    /* 0x004 */ int mProfileIndex;
    /* 0x008 */ cAnimModel* mpAnimModel;
    /* 0x00C */ class cRiderAnim* mpRiderAnim;
    /* 0x010 */ bool mLoadAll;
    /* 0x014 */ bool mRiderIsPosed;
    /* 0x018 */ int mNumTextureRefs;
    /* 0x01C */ tTextureRef mTextureRefs[256];
    /* 0xC1C */ bool mCustomized;
    /* 0xC20 */ bool mSelected;
    /* 0xC24 */ int mNewCharID;
    /* 0xC28 */ bool mNewLoadAll;
    /* 0xC2C */ unsigned int mDrawLayer; // eGMDrawLayer; below 0: attached emitters use layer 0x16, otherwise this + 1
    /* 0xC30 */ tPose mPose;
    /* 0xC50 */ tPose mBoardPose;
    /* 0xC70 */ cAttachedEmitterFX* mpAttachedEmitterFX; // no PSP member
    /* 0xC74 */ cBoltOnFXInterface* mpBoltOnFX;          // no PSP member
    /* 0xC78 */ int mBoltPoints;
    /* 0xC7C */ int mBoneMap[kBone_Num];
    /* 0xCB4 */ bool mCompiledModel;
    /* 0xCB8 */ bool mDoneLoadingTextures;
    /* 0xCBC */ bool mDoneLoadingModels;
    /* 0xCC0 */ bool mDoneUpdatingModelParts;
    /* 0xCC4 */ bool mSetVisible;
    /* 0xCC8 */ bool mVisible; // nonzero: render the attached emitters
    /* 0xCCC */ bool mAnimateBoard;
    /* 0xCD0 */ bool mUberIrradiance;
    /* 0xCD4 */ int mSafeRenderCount; // below 0: not waiting for the frames in flight
    /* 0xCD8 */ unsigned int mAnimFilter;
};

// From the PSP debug build.
enum tAIAnimSequencerID {
    kSEQR_GraftCycle = 0,
    kSEQR_Graft = 1,
    kSEQR_Body = 2,
    kSEQR_HeadRel2nd = 3,
    kSEQR_TorsoRel2nd = 4,
    kSEQR_LegsRel2nd = 5,
    kSEQR_Num = 6,
};

// A rider animation. Only the values used by decompiled code are listed. The PS2 values differ from the
// PSP ones (kAID_AirCycle is 0xDB there). IDs with no PSP name are written as raw values where used.
enum tAIAnimID {
    kAID_FinishStand = 3, // PSP name and value
    kAID_CruiseFwd = 5, // same value as the PSP build
    // PSP names, placed by cCruiseControl::update choosing between them the same way in both builds.
    kAID_CruiseCrouch = 6,
    kAID_CruiseCrouchSlow = 7,
    kAID_CruiseFast = 8,
    kAID_CruiseAirFwd = 9,     // PSP names, from cNaturalAirControl::update
    kAID_CruiseAirCrouch = 0xA,
    kAID_CruiseBrake = 0xB,
    kAID_CruiseBrakeStopTS = 0xC,
    kAID_CruiseBrakeStopHS = 0xD,
    kAID_CruiseIce = 0xE,
    kAID_CruiseCrouchIce = 0xF,
    kAID_CruiseBobbleHS = 0x10,
    kAID_CruiseBobbleTS = 0x11,
    kAID_ChangeFakie = 0x15,
    kAID_GetGoing = 0x16,
    kAID_AirCycle = 0x11F,
    // PSP names, from cRider::checkForPunch.
    kAID_Block = 0x142,
    kAID_PunchTS = 0x143,
    kAID_PunchHS = 0x144,
    kAID_BlockCycle = 0x145,
    kAID_PunchTSCycle = 0x146,
    kAID_PunchHSCycle = 0x147,
    kAID_ScripterBody = 0x1B0, // PSP name (0x29B in the PSP build); cRider::DoInSeqAnimUpdate
    kAID_Invalid = 0x1B6, // no animation (0x29E in the PSP build)
};

// PSP names. The PS2 has no ChangeFakie, GetGoing or Idle category: the runs of cAIAnimEventMap::AnimPlayAttr
// line up with the PSP table once those three are taken out (docs/data_sections.md).
enum tAIAnimCategoryID {
    kANCAT_None = 0,
    kANCAT_AirAdj = 1,
    kANCAT_AirCycle = 2,
    kANCAT_Block = 3,
    kANCAT_BoardPress = 4,
    kANCAT_Bobble = 5,
    kANCAT_Bump = 6,
    kANCAT_Cruise = 7,
    kANCAT_Handplant = 8,
    kANCAT_IntoAir = 9,
    kANCAT_Land = 0xA,
    kANCAT_OutOfAir = 0xB,
    kANCAT_Prewind = 0xC,
    kANCAT_Punch = 0xD,
    kANCAT_RailSpin = 0xE,
    kANCAT_Railslide = 0xF,
    kANCAT_Reaction = 0x10,
    kANCAT_Taunt = 0x11,
    kANCAT_Grab = 0x12,
    kANCAT_Tweak = 0x13,
    kANCAT_Uber = 0x14,
    kANCAT_UberGrind = 0x15,
    kANCAT_WHitNoBoard = 0x16,
    kANCAT_WHitLoseBoard = 0x17,
    kANCAT_WTumbleNoBoard = 0x18,
    kANCAT_WSlideNoBoard = 0x19,
    kANCAT_WStuckNoBoard = 0x1A,
    kANCAT_WHit = 0x1B,
    kANCAT_WTumble = 0x1C,
    kANCAT_WSlide = 0x1D,
    kANCAT_WRecover = 0x1E,
    kANCAT_WStuck = 0x1F,
    kANCAT_Num = 0x20,
    kANCAT_All = 0x21,
};

// How one rider animation plays. Size 0x1C.
struct tAIAnimPlayAttr {
    /* 0x00 */ tAIAnimCategoryID AnimCategory;
    /* 0x04 */ int UpdateRule; // PSP names; the PS2 values are unnamed (2 loops)
    /* 0x08 */ int ExpireRule;
    /* 0x0C */ tAIAnimSequencerID SequencerID;
    /* 0x10 */ float BlendInTime;
    /* 0x14 */ float EmptySeqrBlendInTime;
    /* 0x18 */ float BlendOutTime;
};

// The run of probability variants that belongs to one AI animation (PSP names). Size 0x4.
struct tAnimVariantIndex {
    /* 0x0 */ short StartIndex;
    /* 0x2 */ short NumVar;
};

// The AI animation of each probability variant, in order (see docs/unnamed_symbols.md). No source name.
struct tUnknownAnimVariantList {
    int AIDs[472];
};

// One weighted game animation an AI animation can map to (PSP name; the PSP filter is 64 bits). Size 0xC.
struct tAnimProbVariant {
    /* 0x0 */ tGameAnimDataID GameAnim;
    /* 0x4 */ int Prob;
    /* 0x8 */ unsigned int Filter;
};

// The table of every rider animation's play attributes.
class cAIAnimEventMap {
public:
    static tAIAnimPlayAttr* getAnimPlayAttr(tAIAnimID anim);
    static const char* func_00311860(tAIAnimID anim); // the animation's name; "--error--" in retail
    static tAIAnimCategoryID getCategory(tAIAnimID anim) { return getAnimPlayAttr(anim)->AnimCategory; }
    static tAIAnimSequencerID getSequencerID(tAIAnimID anim) { return getAnimPlayAttr(anim)->SequencerID; }
    static float getBlendInTime(tAIAnimID anim) { return getAnimPlayAttr(anim)->BlendInTime; }
    static int getUpdateRule(tAIAnimID anim) { return getAnimPlayAttr(anim)->UpdateRule; }
    static int getExpireRule(tAIAnimID anim) { return getAnimPlayAttr(anim)->ExpireRule; }
    static float getEmptySeqrBlendInTime(tAIAnimID anim) { return getAnimPlayAttr(anim)->EmptySeqrBlendInTime; }
    static float getBlendOutTime(tAIAnimID anim) { return getAnimPlayAttr(anim)->BlendOutTime; }
    void initMaps();
    tGameAnimDataID mapAIDToGAD(tAIAnimID anim, unsigned int filter) const;

    static tAIAnimPlayAttr AnimPlayAttr[];
    static tAnimProbVariant AnimProbVar[];

    /* 0x000 */ tAnimVariantIndex AIDProbVarIndex[437]; // 669 entries and two more arrays in the PSP build
};

// Names from the SSX On Tour (PSP) debug info. The PS2 members sit 0x10 lower than the PSP build's.
// Only the members decompiled so far are declared.
class cRiderAnimBase {
public:
    cRiderAnimBase();
    void reset();
    void clearGraftingMask() { GraftingMask = ~0ul; }
    void setIsFlipped(bool flipped) { IsFlipped = flipped; }
    void setHeadingOffset(float heading)
    {
        OrientationOffset.P = t4Vector::Origin;
        tquat rotation;
        rotation.setAxisAngle(t4Vector::ZAxis, -heading);
        OrientationOffset.Q = rotation;
    }
    float getFrameRateFactor() const;
    unsigned long getGraftingMask() const;
    const tPose& getOrientationOffset() const;
    bool isFlipped() const;
    void setFrameRateFactor(float factor) { FrameRateFactor = factor; } // PSP name; inline on the PS2
    void setGraftingMask(unsigned long mask);
    void updateAnimation(float timeWarp, bool minimalOnly);
    void setupAnimation(bool minimalOnly);
    void expireAnimation();
    void blendOutAll(tAIAnimSequencerID sequencer, float blendTime);
    static void initAIAnimEventMap();
    static void purgeAIAnimEventMap();
    cAnimSequencer* getSequencer(tAIAnimSequencerID sequencer);
    const char* getAIAnimSequencerName(tAIAnimID anim) const;
    const char* getAIAnimName(tAIAnimID anim) const;
    void changeIsFlipped(bool flipped);
    void removeAll(tAIAnimSequencerID sequencer);
    cAnimSequence* getCurrentAnimSequence(tAIAnimSequencerID sequencer);
    tAIAnimID playInto(cAnimSequencer* sequencer, cAnimSequence* sequence, tAIAnimID anim);
    tAIAnimID play(tAIAnimID anim, bool restart, float blendTime);
    bool isCurrentAnimEndFlag(tAIAnimSequencerID sequencer) const;
    tAIAnimID getCurrentAnimID(tAIAnimSequencerID sequencer) const;
    float getCurrentAnimFramePercent(tAIAnimSequencerID sequencer) const;
    void playFromAnimID(tAIAnimID anim, tAnimID animID, float blendIn);
    // Starts anim on sequencer; returns the AI anim now playing there.
    tAIAnimID onInput(cAnimSequencer* sequencer, tAIAnimID anim, tAnimID animID, bool restart, float blendIn,
                      int priority);
    // The first blend frame of anim at the given time (animID invalid: the game's map picks the animation).
    tAnimBlendFrame getAIAnimFrame(tAIAnimID anim, float time, tAnimID animID);
    tAIAnimID playBlendIn(cAnimSequencer* sequencer, cAnimSequence* sequence, tAIAnimID anim);
    tAIAnimCategoryID getCurrentAnimCategory(tAIAnimSequencerID sequencer) const;

    /* 0x00 */ tAIAnimID CurrentAnimID[kSEQR_Num];
    /* 0x18 */ bool IsFlipped;
    /* 0x1C */ float FrameRateFactor;
    /* 0x20 */ unsigned long GraftingMask; // 64 bits, all set when nothing is grafted
    /* 0x28 */ char Unknown28[0x8];
    /* 0x30 */ tPose OrientationOffset;
    /* 0x50 */ cAnimSequencer* Sequencer;
    /* 0x54 */ cAnimModel* AnimModel;
    /* 0x58 */ // vtable pointer (0x0048D7D8)
    virtual ~cRiderAnimBase();
    // Advances one playing sequence by time (the PSP name and signature; cRiderAnim overrides it).
    virtual void updateRule(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    // Reacts to a sequence that has reached its end (the PSP name; cRiderAnim overrides it).
    virtual void expireRule(cAnimSequencer* sequencer, cAnimSequence* sequence);
    virtual tGameAnimDataID mapAIDToGAD(tAIAnimID anim) const;
    float getAIAnimDuration(tAIAnimID anim) const;
    float getAIAnimEventTime(tAIAnimID anim, int tag) const;
    void changeHeadingOffset(float heading);
    void changeOrientationOffset(const tPose& offset);
    void setOrientationOffset(const tPose& offset);

    // The one map from AI animations to events (small data).
    static cAIAnimEventMap* AIAnimEventMap;
};

// Drives a rider's animations, linked either to an in-game cRider or to a front-end cFERider.
class cRiderAnim : public cRiderAnimBase {
public:
    void checkForSoundEvents(cAnimSequence* sequence); // PSP name
    cRiderAnim();
    void linkToRider(cRider* rider);
    void linkToFERider(cFERider* rider);
    virtual void updateRule(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    virtual void expireRule(cAnimSequencer* sequencer, cAnimSequence* sequence);
    void writeToReplayFrame(cReplayFramePtr* frame);
    void readFromReplayFrame(cReplayFramePtr* frame);
    tGameAnimDataID mapAIDToGAD(tAIAnimID anim) const;
    void triggerAnimSound(unsigned short tag);
    tAIAnimID onExpireINTO_SPIN_CYC(cAnimSequencer* sequencer, cAnimSequence* sequence);
    tAIAnimID onExpireINTO_FL_STAND(cAnimSequencer* sequencer, cAnimSequence* sequence);
    tAIAnimID onExpireINTO_AIR(cAnimSequencer* sequencer, cAnimSequence* sequence);
    tAIAnimID onExpireINTO_CRUISE(cAnimSequencer* sequencer, cAnimSequence* sequence);
    tAIAnimID onExpireBLENDTO_AIR(cAnimSequencer* sequencer, cAnimSequence* sequence);
    tAIAnimID onExpireBLENDTO_CRUISE(cAnimSequencer* sequencer, cAnimSequence* sequence);
    tAIAnimID onExpireBLENDTO_GEAR_CYC(cAnimSequencer* sequencer, cAnimSequence* sequence);
    tAIAnimID onExpireBLENDTO_RAIL(cAnimSequencer* sequencer, cAnimSequence* sequence);
    tAIAnimID onExpireINTO_RSFS(cAnimSequencer* sequencer, cAnimSequence* sequence);
    tAIAnimID onExpireINTO_PRESS(cAnimSequencer* sequencer, cAnimSequence* sequence);
    tAIAnimID onExpireNOP(cAnimSequencer* sequencer, cAnimSequence* sequence);
    int updateIntoCycle(cAnimSequencer* sequencer, cAnimSequence* sequence, float time, tGameAnimDataID first,
                         tGameAnimDataID second);
    int updatePosNegSlider(cAnimSequencer* sequencer, cAnimSequence* sequence, float time, tGameAnimDataID first,
                            tGameAnimDataID second, float slider);
    int onUpdateCYCLE(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateASYNC_GATEROCK(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateASYNC_PREWIND(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateFWD(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateHOLD_LAST(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateASYNC_HANDPLANT(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int update3Cycle(cAnimSequencer* sequencer, cAnimSequence* sequence, float time, tGameAnimDataID first,
                      tGameAnimDataID second, tGameAnimDataID third, float value);
    int onUpdateASYNC_UBERGRIND(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateASYNC_AIR_ADJ(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateASYNC_CRUISE3(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateASYNC_CRUISE5(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int update5Cycle(cAnimSequencer* sequencer, cAnimSequence* sequence, float time, tGameAnimDataID first,
                      tGameAnimDataID second, tGameAnimDataID third, tGameAnimDataID fourth, tGameAnimDataID fifth,
                      float value);
    int onUpdateASYNC_BRAKE(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateASYNC_RAIL(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateASYNC_AIR_CYC(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateASYNC_BP_BAL(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateASYNC_BP_INTO(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);
    int onUpdateASYNC_BP_PIVOT(cAnimSequencer* sequencer, cAnimSequence* sequence, float time);

    /* 0x60 */ cRider* Rider;
    /* 0x64 */ cFERider* FERider;
};


// Out-of-line copies in inline/rideranim_144610 (#pragma implementation).

inline cRiderAnim::cRiderAnim()
{
    Rider = 0;
    FERider = 0;
}

#endif /* AI_RIDERANIM_H */
