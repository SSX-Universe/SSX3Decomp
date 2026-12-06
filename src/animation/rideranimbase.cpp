#include "common.h"
#include "bx/memman.h"
#include "bx/bxutil.h"
#include "ai/rideranim.h"
#include "animation/animmodel.h"
#include "animation/animsequencer.h"
#include "animation/animdatabase.h"
#include "animation/gameanimmap.h"

// How each AI animation plays, indexed by tAIAnimID.
tAIAnimPlayAttr cAIAnimEventMap::AnimPlayAttr[] = {
    { kANCAT_Cruise, 8, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Cruise, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Cruise, 0, 4, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Cruise, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Cruise, 0, 7, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Cruise, 4, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Cruise, 4, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Cruise, 3, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Cruise, 4, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Cruise, 3, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Cruise, 3, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Cruise, 6, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Cruise, 2, 0, kSEQR_Body, 0.4f, 0.0f, 0.0f },
    { kANCAT_Cruise, 2, 0, kSEQR_Body, 0.4f, 0.0f, 0.0f },
    { kANCAT_Cruise, 4, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Cruise, 4, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Bobble, 0, 4, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_Bobble, 0, 4, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_Railslide, 5, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Railslide, 5, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Railslide, 5, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Cruise, 0, 3, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Cruise, 0, 3, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_BoardPress, 0, 9, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_BoardPress, 14, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_BoardPress, 14, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Land, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_IntoAir, 0, 1, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_BoardPress, 15, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_BoardPress, 13, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_BoardPress, 13, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_BoardPress, 0, 9, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_BoardPress, 14, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_BoardPress, 14, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Land, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_IntoAir, 0, 1, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_BoardPress, 15, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_BoardPress, 13, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_BoardPress, 13, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Handplant, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Handplant, 9, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Handplant, 1, 0, kSEQR_Body, 0.0f, 0.0f, 0.0f },
    { kANCAT_Handplant, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Handplant, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Handplant, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Handplant, 9, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Handplant, 1, 0, kSEQR_Body, 0.0f, 0.0f, 0.0f },
    { kANCAT_Handplant, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Handplant, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_RailSpin, 0, 6, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_RailSpin, 0, 6, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_RailSpin, 0, 6, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_RailSpin, 0, 6, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_RailSpin, 0, 6, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_RailSpin, 0, 6, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Bump, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_Bump, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_Bump, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_Bump, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_Bump, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_Bump, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_Land, 0, 4, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_Land, 0, 4, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_Land, 0, 4, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_Land, 0, 4, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_Land, 0, 4, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_Land, 0, 4, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_Land, 0, 4, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_Land, 0, 6, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_Land, 0, 6, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_Land, 0, 6, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_Grab, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Grab, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Grab, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Grab, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Grab, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Grab, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Grab, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Grab, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Grab, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Grab, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Grab, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Grab, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Grab, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Grab, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Grab, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Grab, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Grab, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Grab, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Grab, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Grab, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Grab, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Tweak, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Tweak, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Tweak, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Tweak, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Tweak, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Tweak, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Tweak, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Tweak, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Tweak, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Tweak, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Tweak, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Tweak, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Tweak, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Tweak, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Tweak, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Tweak, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Tweak, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Tweak, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Tweak, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Tweak, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Tweak, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 0, 5, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_Uber, 2, 0, kSEQR_Graft, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 10, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 0, 8, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 10, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 0, 8, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 10, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 0, 8, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 10, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_UberGrind, 0, 8, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Prewind, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Prewind, 7, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Prewind, 7, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Prewind, 7, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Prewind, 7, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Prewind, 7, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Prewind, 7, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Prewind, 7, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Prewind, 7, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Prewind, 7, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Prewind, 7, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Prewind, 7, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Prewind, 7, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Prewind, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Prewind, 7, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Prewind, 7, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Prewind, 7, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Prewind, 7, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Prewind, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Prewind, 7, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Prewind, 7, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Prewind, 7, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Prewind, 7, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_IntoAir, 0, 1, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_IntoAir, 0, 2, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_IntoAir, 0, 2, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_IntoAir, 0, 2, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_IntoAir, 0, 2, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_IntoAir, 0, 2, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_IntoAir, 0, 2, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_IntoAir, 0, 2, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_IntoAir, 0, 2, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_IntoAir, 0, 1, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_IntoAir, 0, 2, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_IntoAir, 0, 2, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_IntoAir, 0, 2, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_IntoAir, 0, 2, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_IntoAir, 0, 1, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_IntoAir, 0, 2, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_IntoAir, 0, 2, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_IntoAir, 0, 2, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_IntoAir, 0, 2, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_AirCycle, 12, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_AirCycle, 0, 1, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_AirCycle, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_AirCycle, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_AirCycle, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_AirCycle, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_AirCycle, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_AirCycle, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_AirCycle, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_AirCycle, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_AirAdj, 11, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_AirAdj, 11, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_AirAdj, 11, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_AirAdj, 11, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_AirAdj, 11, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_AirAdj, 11, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_AirAdj, 11, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_AirAdj, 11, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_OutOfAir, 1, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_OutOfAir, 0, 1, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_OutOfAir, 0, 1, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_OutOfAir, 0, 1, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_OutOfAir, 0, 1, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_OutOfAir, 0, 1, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_OutOfAir, 0, 1, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_OutOfAir, 0, 1, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_OutOfAir, 0, 1, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_Reaction, 0, 0, kSEQR_Graft, 0.23f, 0.23f, 0.33f },
    { kANCAT_Reaction, 0, 0, kSEQR_Graft, 0.23f, 0.23f, 0.33f },
    { kANCAT_Reaction, 0, 0, kSEQR_Graft, 0.23f, 0.23f, 0.33f },
    { kANCAT_Reaction, 0, 0, kSEQR_Graft, 0.23f, 0.23f, 0.33f },
    { kANCAT_Reaction, 0, 0, kSEQR_Graft, 0.23f, 0.23f, 0.33f },
    { kANCAT_Taunt, 0, 0, kSEQR_Graft, 0.23f, 0.23f, 0.33f },
    { kANCAT_Taunt, 0, 0, kSEQR_Graft, 0.23f, 0.23f, 0.33f },
    { kANCAT_Taunt, 0, 0, kSEQR_Graft, 0.23f, 0.23f, 0.33f },
    { kANCAT_Block, 0, 0, kSEQR_Graft, 0.23f, 0.23f, 0.33f },
    { kANCAT_Punch, 0, 0, kSEQR_Graft, 0.23f, 0.23f, 0.33f },
    { kANCAT_Punch, 0, 0, kSEQR_Graft, 0.23f, 0.23f, 0.33f },
    { kANCAT_Block, 2, 0, kSEQR_GraftCycle, 0.23f, 0.0f, 0.0f },
    { kANCAT_Punch, 2, 0, kSEQR_GraftCycle, 0.23f, 0.0f, 0.0f },
    { kANCAT_Punch, 2, 0, kSEQR_GraftCycle, 0.23f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHit, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHitLoseBoard, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WHitNoBoard, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WTumble, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_WTumble, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_WTumble, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_WTumble, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_WTumble, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_WTumble, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_WSlide, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_WSlide, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_WSlide, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_WSlide, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_WSlideNoBoard, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_WTumble, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_WTumble, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_WTumble, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_WTumble, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_WTumble, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_WTumble, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_WSlide, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_WSlide, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_WSlide, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_WSlide, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_WSlideNoBoard, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_WSlide, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WSlide, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WSlide, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WSlide, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WSlideNoBoard, 1, 0, kSEQR_Body, 0.1f, 0.0f, 0.0f },
    { kANCAT_WRecover, 1, 0, kSEQR_Body, 0.0f, 0.0f, 0.0f },
    { kANCAT_WRecover, 1, 0, kSEQR_Body, 0.0f, 0.0f, 0.0f },
    { kANCAT_WRecover, 1, 0, kSEQR_Body, 0.0f, 0.0f, 0.0f },
    { kANCAT_WRecover, 1, 0, kSEQR_Body, 0.0f, 0.0f, 0.0f },
    { kANCAT_WRecover, 1, 0, kSEQR_Body, 0.0f, 0.0f, 0.0f },
    { kANCAT_WRecover, 1, 0, kSEQR_Body, 0.0f, 0.0f, 0.0f },
    { kANCAT_WRecover, 1, 0, kSEQR_Body, 0.0f, 0.0f, 0.0f },
    { kANCAT_WRecover, 1, 0, kSEQR_Body, 0.0f, 0.0f, 0.0f },
    { kANCAT_WRecover, 1, 0, kSEQR_Body, 0.0f, 0.0f, 0.0f },
    { kANCAT_WRecover, 1, 0, kSEQR_Body, 0.0f, 0.0f, 0.0f },
    { kANCAT_WRecover, 1, 0, kSEQR_Body, 0.0f, 0.0f, 0.0f },
    { kANCAT_WRecover, 1, 0, kSEQR_Body, 0.0f, 0.0f, 0.0f },
    { kANCAT_WRecover, 1, 0, kSEQR_Body, 0.0f, 0.0f, 0.0f },
    { kANCAT_WRecover, 1, 0, kSEQR_Body, 0.0f, 0.0f, 0.0f },
    { kANCAT_WRecover, 1, 0, kSEQR_Body, 0.0f, 0.0f, 0.0f },
    { kANCAT_WRecover, 1, 0, kSEQR_Body, 0.0f, 0.0f, 0.0f },
    { kANCAT_WRecover, 1, 0, kSEQR_Body, 0.0f, 0.0f, 0.0f },
    { kANCAT_WRecover, 1, 0, kSEQR_Body, 0.0f, 0.0f, 0.0f },
    { kANCAT_WRecover, 1, 0, kSEQR_Body, 0.0f, 0.0f, 0.0f },
    { kANCAT_WRecover, 1, 0, kSEQR_Body, 0.0f, 0.0f, 0.0f },
    { kANCAT_WStuckNoBoard, 1, 0, kSEQR_Body, 0.0f, 0.0f, 0.0f },
    { kANCAT_WStuck, 1, 0, kSEQR_Body, 0.0f, 0.0f, 0.0f },
    { kANCAT_Num, 2, 0, kSEQR_HeadRel2nd, 0.23f, 0.0f, 0.0f },
    { kANCAT_Num, 2, 0, kSEQR_HeadRel2nd, 0.23f, 0.0f, 0.0f },
    { kANCAT_Num, 2, 0, kSEQR_HeadRel2nd, 0.23f, 0.0f, 0.0f },
    { kANCAT_Num, 2, 0, kSEQR_HeadRel2nd, 0.23f, 0.0f, 0.0f },
    { kANCAT_Num, 2, 0, kSEQR_HeadRel2nd, 0.23f, 0.0f, 0.0f },
    { kANCAT_Num, 2, 0, kSEQR_HeadRel2nd, 0.23f, 0.0f, 0.0f },
    { kANCAT_Num, 2, 0, kSEQR_HeadRel2nd, 0.23f, 0.0f, 0.0f },
    { kANCAT_Num, 2, 0, kSEQR_TorsoRel2nd, 0.23f, 0.0f, 0.0f },
    { kANCAT_Num, 2, 0, kSEQR_TorsoRel2nd, 0.23f, 0.0f, 0.0f },
    { kANCAT_Num, 2, 0, kSEQR_TorsoRel2nd, 0.23f, 0.0f, 0.0f },
    { kANCAT_Num, 2, 0, kSEQR_TorsoRel2nd, 0.23f, 0.0f, 0.0f },
    { kANCAT_Num, 2, 0, kSEQR_TorsoRel2nd, 0.23f, 0.0f, 0.0f },
    { kANCAT_Num, 2, 0, kSEQR_TorsoRel2nd, 0.23f, 0.0f, 0.0f },
    { kANCAT_Num, 2, 0, kSEQR_TorsoRel2nd, 0.23f, 0.0f, 0.0f },
    { kANCAT_Num, 2, 0, kSEQR_LegsRel2nd, 0.23f, 0.0f, 0.0f },
    { kANCAT_Num, 2, 0, kSEQR_LegsRel2nd, 0.23f, 0.0f, 0.0f },
    { kANCAT_Num, 2, 0, kSEQR_LegsRel2nd, 0.23f, 0.0f, 0.0f },
    { kANCAT_Num, 2, 0, kSEQR_LegsRel2nd, 0.23f, 0.0f, 0.0f },
    { kANCAT_Num, 2, 0, kSEQR_LegsRel2nd, 0.23f, 0.0f, 0.0f },
    { kANCAT_Num, 2, 0, kSEQR_LegsRel2nd, 0.23f, 0.0f, 0.0f },
    { kANCAT_Num, 2, 0, kSEQR_LegsRel2nd, 0.23f, 0.0f, 0.0f },
    { kANCAT_None, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_None, 2, 0, kSEQR_Graft, 0.23f, 0.23f, 0.0f },
    { kANCAT_None, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_None, 0, 10, kSEQR_Body, 0.23f, 0.0f, 0.0f },
    { kANCAT_None, 2, 0, kSEQR_Body, 0.23f, 0.0f, 0.0f },
};

INCLUDE_ASM("animation/rideranimbase", getAnimPlayAttr__15cAIAnimEventMap9tAIAnimID);
#ifdef SKIP_ASM
tAIAnimPlayAttr* cAIAnimEventMap::getAnimPlayAttr(tAIAnimID anim)
{
    return &AnimPlayAttr[anim];
}
#endif

INCLUDE_ASM("animation/rideranimbase", initMaps__15cAIAnimEventMap);
#ifdef SKIP_ASM
extern const tUnknownAnimVariantList D_00489D60;

// Records where each AI animation's variants start and how many there are. The list keeps one animation's
// variants together.
void cAIAnimEventMap::initMaps()
{
    tUnknownAnimVariantList variants = D_00489D60;
    for (int i = 0; i < 437; i++) {
        AIDProbVarIndex[i].NumVar = 0;
    }
    int anim = 438; // not an animation
    for (int i = 0; i < 472; i++) {
        if (variants.AIDs[i] != anim) {
            anim = variants.AIDs[i];
            AIDProbVarIndex[anim].StartIndex = i;
        }
        AIDProbVarIndex[anim].NumVar++;
    }
}
#endif

INCLUDE_ASM("animation/rideranimbase", mapAIDToGAD__C15cAIAnimEventMap9tAIAnimIDUi);
#ifdef SKIP_ASM
// Picks one of the AI animation's variants that passes the filter, weighted by probability.
tGameAnimDataID cAIAnimEventMap::mapAIDToGAD(tAIAnimID anim, unsigned int filter) const
{
    int start = AIDProbVarIndex[anim].StartIndex;
    int num = AIDProbVarIndex[anim].NumVar;
    if (num == 1) {
        return AnimProbVar[start].GameAnim;
    }
    int end = start + num;
    int total = 0;
    for (int i = start; i < end; i++) {
        if ((AnimProbVar[i].Filter & filter) == filter) {
            total += AnimProbVar[i].Prob;
        }
    }
    int pick = AIrand() % total;
    for (int i = start; i < end; i++) {
        if ((AnimProbVar[i].Filter & filter) == filter) {
            pick -= AnimProbVar[i].Prob;
            if (pick <= 0) {
                return AnimProbVar[i].GameAnim;
            }
        }
    }
    return AnimProbVar[end - 1].GameAnim;
}
#endif

INCLUDE_ASM("animation/rideranimbase", func_00311860__15cAIAnimEventMap9tAIAnimID);
#ifdef SKIP_ASM
const char* cAIAnimEventMap::func_00311860(tAIAnimID anim)
{
    return "--error--";
}
#endif

INCLUDE_ASM("animation/rideranimbase", initAIAnimEventMap__14cRiderAnimBase);
#ifdef SKIP_ASM
void cRiderAnimBase::initAIAnimEventMap()
{
    AIAnimEventMap = new ("AIAnimEventMap", 0, 0) cAIAnimEventMap;
    AIAnimEventMap->initMaps();
}
#endif

INCLUDE_ASM("animation/rideranimbase", purgeAIAnimEventMap__14cRiderAnimBase);
#ifdef SKIP_ASM
void cRiderAnimBase::purgeAIAnimEventMap()
{
    delete AIAnimEventMap;
    AIAnimEventMap = 0;
}
#endif

INCLUDE_ASM("animation/rideranimbase", __14cRiderAnimBase);
#ifdef SKIP_ASM
cRiderAnimBase::cRiderAnimBase()
{
    AnimModel = 0;
    Sequencer = new ("Sequencers", 0, 0) cAnimSequencer[kSEQR_Num];
    for (int i = 0; i < kSEQR_Num; i++) {
        Sequencer[i].init();
    }
    reset();
}
#endif

INCLUDE_ASM("animation/rideranimbase", _$_14cRiderAnimBase);
#ifdef SKIP_ASM
cRiderAnimBase::~cRiderAnimBase()
{
    for (int i = 0; i < kSEQR_Num; i++) {
        Sequencer[i].expireAll();
    }
    delete[] Sequencer;
}
#endif

INCLUDE_ASM("animation/rideranimbase", getSequencer__14cRiderAnimBase18tAIAnimSequencerID);
#ifdef SKIP_ASM
cAnimSequencer* cRiderAnimBase::getSequencer(tAIAnimSequencerID sequencer)
{
    return &Sequencer[sequencer];
}
#endif

INCLUDE_ASM("animation/rideranimbase", getAIAnimSequencerName__C14cRiderAnimBase9tAIAnimID);
#ifdef SKIP_ASM
extern const char* D_0044AF80[kSEQR_Num]; // the sequencers' names

const char* cRiderAnimBase::getAIAnimSequencerName(tAIAnimID anim) const
{
    tAIAnimSequencerID sequencer = cAIAnimEventMap::getSequencerID(anim);
    return D_0044AF80[sequencer];
}
#endif

INCLUDE_ASM("animation/rideranimbase", getAIAnimName__C14cRiderAnimBase9tAIAnimID);
#ifdef SKIP_ASM
const char* cRiderAnimBase::getAIAnimName(tAIAnimID anim) const
{
    return cAIAnimEventMap::func_00311860(anim);
}
#endif

INCLUDE_ASM("animation/rideranimbase", reset__14cRiderAnimBase);
#ifdef SKIP_ASM
void cRiderAnimBase::reset()
{
    for (int i = 0; i < kSEQR_Num; i++) {
        Sequencer[i].expireAll();
        CurrentAnimID[i] = kAID_Invalid;
    }
    IsFlipped = false;
    FrameRateFactor = 1.0f;
    OrientationOffset = tPose::Identity;
    clearGraftingMask();
}
#endif

INCLUDE_ASM("animation/rideranimbase", getCurrentAnimCategory__C14cRiderAnimBase18tAIAnimSequencerID);
#ifdef SKIP_ASM
tAIAnimCategoryID cRiderAnimBase::getCurrentAnimCategory(tAIAnimSequencerID sequencer) const
{
    if (CurrentAnimID[sequencer] == kAID_Invalid) {
        return kANCAT_None;
    }
    return cAIAnimEventMap::getCategory(CurrentAnimID[sequencer]);
}
#endif

INCLUDE_ASM("animation/rideranimbase", getCurrentAnimSequence__14cRiderAnimBase18tAIAnimSequencerID);
#ifdef SKIP_ASM
// The newest sequence playing on one of the rider's sequencers.
cAnimSequence* cRiderAnimBase::getCurrentAnimSequence(tAIAnimSequencerID sequencer)
{
    return Sequencer[sequencer].getSequence(0);
}
#endif

INCLUDE_ASM("animation/rideranimbase", changeHeadingOffset__14cRiderAnimBasef);
#ifdef SKIP_ASM
// Turns the orientation offset about the vertical axis.
void cRiderAnimBase::changeHeadingOffset(float heading)
{
    tPose offset;
    offset.P = t4Vector::Origin;
    tquat rotation;
    rotation.setAxisAngle(t4Vector::ZAxis, -heading);
    offset.Q = rotation;
    changeOrientationOffset(offset);
}
#endif

INCLUDE_ASM("animation/rideranimbase", changeOrientationOffset__14cRiderAnimBaseRC5tPose);
#ifdef SKIP_ASM
// Applies offset on top of the orientation offset of every playing sequence.
void cRiderAnimBase::changeOrientationOffset(const tPose& offset)
{
    for (int i = 0; i < kSEQR_Num; i++) {
        int j = 0;
        if (j < Sequencer[i].NumPlaying) {
            do {
                cAnimSequence* current = Sequencer[i].getSequence(j);
                cAnimSequence* result = Sequencer[i].getSequence(j);
                result->OrientationOffset = offset * current->OrientationOffset;
                j++;
            } while (j < Sequencer[i].NumPlaying);
        }
    }
}
#endif

INCLUDE_ASM("animation/rideranimbase", changeIsFlipped__14cRiderAnimBaseb);
#ifdef SKIP_ASM
void cRiderAnimBase::changeIsFlipped(bool flipped)
{
    for (int i = 0; i < kSEQR_Num; i++) {
        int j = 0;
        if (j < Sequencer[i].NumPlaying) {
            do {
                Sequencer[i].getSequence(j++)->IsFlipped = flipped;
            } while (j < Sequencer[i].NumPlaying);
        }
    }
}
#endif

INCLUDE_ASM("animation/rideranimbase", removeAll__14cRiderAnimBase18tAIAnimSequencerID);
#ifdef SKIP_ASM
void cRiderAnimBase::removeAll(tAIAnimSequencerID sequencer)
{
    Sequencer[sequencer].expireAll();
    CurrentAnimID[sequencer] = kAID_Invalid;
}
#endif

INCLUDE_ASM("animation/rideranimbase", blendOutAll__14cRiderAnimBase18tAIAnimSequencerIDf);
#ifdef SKIP_ASM
void cRiderAnimBase::blendOutAll(tAIAnimSequencerID sequencer, float blendTime)
{
    Sequencer[sequencer].removeAllEndTriggers(0x3F);
    Sequencer[sequencer].fadeOutAndExpireAll(blendTime);
    CurrentAnimID[sequencer] = kAID_Invalid;
}
#endif

INCLUDE_ASM("animation/rideranimbase", onInput__14cRiderAnimBaseP14cAnimSequencer9tAIAnimIDG7tAnimIDbfi);
#ifdef SKIP_ASM
// Starts anim on sequencer, tagging it from the animation file and cross-fading from what was playing. A
// matching sequence still fading out hands its sub-animations and weight to the new one.
tAIAnimID cRiderAnimBase::onInput(cAnimSequencer* sequencer, tAIAnimID anim, tAnimID animID, bool restart,
                                  float blendIn, int priority)
{
    if (blendIn == 0.0f) {
        sequencer->expireAll();
    }
    cAnimSequence* sequence;
    if (cAIAnimEventMap::getUpdateRule(anim) == 2) {
        sequence = sequencer->playAndLoop(anim, animID, 0.0f);
    } else {
        sequence = sequencer->playAndHold(anim, animID, 0.0f);
        if (cAIAnimEventMap::getUpdateRule(anim) == 0 || cAIAnimEventMap::getExpireRule(anim) != 0) {
            sequence->addEndTrigger(63);
        }
    }
    sequence->IsFlipped = IsFlipped;
    sequence->OrientationOffset = OrientationOffset;
    sequence->Mask = GraftingMask;
    sequence->TimeScale = FrameRateFactor;
    sequence->setWeight(1.0f);
    sequence->EndFadeTime = cAIAnimEventMap::getBlendOutTime(anim);
    sequence->Priority = priority;
    int numTags = cAnimDataBase::getAnimDataBase()->getNumTags(animID);
    for (int i = 0; i < numTags; i++) {
        sequence->addTrigger(cAnimDataBase::getAnimDataBase()->getTagTime(animID, i), i);
    }
    if (sequencer->NumPlaying == 1) {
        float emptyBlendIn = cAIAnimEventMap::getEmptySeqrBlendInTime(anim);
        if (emptyBlendIn != 0.0f) {
            sequence->setWeight(0.0f);
            sequence->fadeWeight(1.0f, emptyBlendIn);
        }
    } else if (blendIn != 0.0f) {
        cAnimSequence* match = 0;
        for (int i = 1; i < sequencer->NumPlaying; i++) {
            cAnimSequence* old = sequencer->getSequence(i);
            old->removeEndTrigger(63);
            old->fadeOutAndExpire(blendIn);
            int rule = cAIAnimEventMap::getUpdateRule(anim);
            bool replaceable =
                old->SubAnims[0].AnimID == sequence->SubAnims[0].AnimID || (rule != 0 && rule != 2 && rule != 1);
            if (replaceable) {
                if (old->SequenceID == sequence->SequenceID && old->Mask == sequence->Mask
                    && old->IsFlipped == sequence->IsFlipped
                    && old->OrientationOffset == sequence->OrientationOffset) {
                    match = old;
                }
            }
        }
        if (match != 0 && !restart) {
            for (int j = 0; j < 3; j++) {
                if (match->SubAnims[j].IsActive) {
                    sequence->setSubAnim(j, match->SubAnims[j].AnimID);
                    sequence->setSubAnimTime(j, match->SubAnims[j].Time);
                    sequence->setSubAnimWeight(j, match->SubAnims[j].Weight);
                }
            }
            sequence->setWeight(match->CurrentWeight);
            if (match->CurrentWeight < 1.0f) {
                sequence->fadeWeight(1.0f, blendIn * (1.0f - match->CurrentWeight));
            }
            sequencer->expire(match);
        } else {
            sequence->setWeight(0.0f);
            sequence->fadeWeight(1.0f, blendIn);
        }
    }
    return anim;
}
#endif

INCLUDE_ASM("animation/rideranimbase", updateAnimation__14cRiderAnimBasefb);
#ifdef SKIP_ASM
void cRiderAnimBase::updateAnimation(float timeWarp, bool minimalOnly)
{
    for (int i = 0; i < kSEQR_Num; i++) {
        cAnimSequence* sequence = Sequencer[i].getSequence(0);
        while (sequence) {
            // Read first: the rule may expire the sequence.
            cAnimSequence* next = sequence->Next;
            updateRule(&Sequencer[i], sequence, timeWarp);
            sequence = next;
        }
    }
    setupAnimation(minimalOnly);
}
#endif

INCLUDE_ASM("animation/rideranimbase", expireAnimation__14cRiderAnimBase);
#ifdef SKIP_ASM
// A finished sequence and the sequencer that plays it.
struct tUnknownExpiredSequence {
    cAnimSequence* Sequence;
    cAnimSequencer* Sequencer;
};

void cRiderAnimBase::expireAnimation()
{
    int numExpired = 0;
    tUnknownExpiredSequence expired[32];

    // Collect first: the rules change the play lists.
    for (int i = 0; i < kSEQR_Num; i++) {
        for (cAnimSequence* sequence = Sequencer[i].getSequence(0); sequence; sequence = sequence->Next) {
            if (sequence->isEventSet(0x3F)) { // the end event
                expired[numExpired].Sequence = sequence;
                expired[numExpired].Sequencer = &Sequencer[i];
                numExpired++;
            }
        }
    }
    for (int j = 0; j < numExpired; j++) {
        expireRule(expired[j].Sequencer, expired[j].Sequence);
    }
}
#endif

INCLUDE_ASM("animation/rideranimbase", setupAnimation__14cRiderAnimBaseb);
#ifdef SKIP_ASM
// Gathers every sequencer's blend frames and poses the model with them.
void cRiderAnimBase::setupAnimation(bool minimalOnly)
{
    int numFrames = 0;
    tAnimBlendFrame frames[64];
    for (int i = 0; i < kSEQR_Num; i++) {
        numFrames += Sequencer[i].getAnimBlendFrames(&frames[numFrames], 64 - numFrames);
    }
    AnimModel->blend(numFrames, frames, minimalOnly);
}
#endif

INCLUDE_ASM("animation/rideranimbase", getAIAnimFrame__14cRiderAnimBase9tAIAnimIDfG7tAnimID);
#ifdef SKIP_ASM
tAnimBlendFrame cRiderAnimBase::getAIAnimFrame(tAIAnimID anim, float time, tAnimID animID)
{
    tAnimBlendFrame frames[64];
    cAnimSequencer sequencer;
    sequencer.init();
    if (reinterpret_cast<unsigned int&>(animID) == reinterpret_cast<unsigned int&>(D_004A5950)) {
        tGameAnimDataID data = mapAIDToGAD(anim);
        animID = cGameAnimMap::TheGameAnimMap->getMap(data);
    }
    onInput(&sequencer, anim, animID, true, 0.0f, 0);
    sequencer.getSequence(0)->setSubAnimTime(0, time);
    sequencer.getAnimBlendFrames(frames, 64);
    sequencer.expireAll();
    return frames[0];
}
#endif

INCLUDE_ASM("animation/rideranimbase", getAIAnimDuration__C14cRiderAnimBase9tAIAnimID);
#ifdef SKIP_ASM
float cRiderAnimBase::getAIAnimDuration(tAIAnimID anim) const
{
    tGameAnimDataID id = mapAIDToGAD(anim);
    float duration;
    if (id != kGAD_Invalid) {
        duration = cAnimDataBase::TheAnimDataBase->getLength(cGameAnimMap::TheGameAnimMap->getMap(id));
    } else {
        duration = 0.0f;
    }
    return duration;
}
#endif

INCLUDE_ASM("animation/rideranimbase", getAIAnimEventTime__C14cRiderAnimBase9tAIAnimIDi);
#ifdef SKIP_ASM
// The time of a tag of an AI anim's animation: 0 if the anim has no animation, -1 if it lacks the tag.
float cRiderAnimBase::getAIAnimEventTime(tAIAnimID anim, int tag) const
{
    tGameAnimDataID id = mapAIDToGAD(anim);
    if (id == kGAD_Invalid) {
        return 0.0f;
    }
    tAnimID animID = cGameAnimMap::TheGameAnimMap->getMap(id);
    float time;
    if (tag < cAnimDataBase::TheAnimDataBase->getNumTags(animID)) {
        time = cAnimDataBase::TheAnimDataBase->getTagTime(animID, tag);
    } else {
        time = -1.0f;
    }
    return time;
}
#endif

INCLUDE_ASM("animation/rideranimbase", play__14cRiderAnimBase9tAIAnimIDbf);
#ifdef SKIP_ASM
// Each sequencer's priority (see docs/unnamed_symbols.md).
extern const int D_0048D808[];

// Plays anim on its own sequencer; a negative blend time takes the animation's own.
tAIAnimID cRiderAnimBase::play(tAIAnimID anim, bool restart, float blendTime)
{
    tGameAnimDataID data = mapAIDToGAD(anim);
    if (data == kGAD_Invalid) {
        return kAID_Invalid;
    }
    if (blendTime < 0.0f) {
        blendTime = cAIAnimEventMap::getBlendInTime(anim);
    }
    tAnimID animID = cGameAnimMap::TheGameAnimMap->getMap(data);
    tAIAnimSequencerID sequencer = cAIAnimEventMap::getSequencerID(anim);
    CurrentAnimID[sequencer] =
        onInput(&Sequencer[sequencer], anim, animID, restart, blendTime, D_0048D808[sequencer]);
    return CurrentAnimID[sequencer];
}
#endif

INCLUDE_ASM("animation/rideranimbase", playFromAnimID__14cRiderAnimBase9tAIAnimIDG7tAnimIDf);
#ifdef SKIP_ASM
// Plays a particular animation under an AI anim ID. A negative blendIn uses the anim's own blend-in time.
void cRiderAnimBase::playFromAnimID(tAIAnimID anim, tAnimID animID, float blendIn)
{
    tAIAnimSequencerID sequencer = cAIAnimEventMap::getSequencerID(anim);
    if (blendIn < 0.0f) {
        blendIn = cAIAnimEventMap::getBlendInTime(anim);
    }
    CurrentAnimID[sequencer] = onInput(&Sequencer[sequencer], anim, animID, true, blendIn, D_0048D808[sequencer]);
}
#endif

INCLUDE_RODATA("animation/rideranimbase", D_00489D60);

INCLUDE_RODATA("animation/rideranimbase", D_0048A4C0);

INCLUDE_RODATA("animation/rideranimbase", D_0048A4D0);

INCLUDE_RODATA("animation/rideranimbase", D_0048A4E0);

INCLUDE_ASM("animation/rideranimbase", getCurrentAnimID__C14cRiderAnimBase18tAIAnimSequencerID);
#ifdef SKIP_ASM
tAIAnimID cRiderAnimBase::getCurrentAnimID(tAIAnimSequencerID sequencer) const
{
    return CurrentAnimID[sequencer];
}
#endif

INCLUDE_ASM("animation/rideranimbase", getCurrentAnimFramePercent__C14cRiderAnimBase18tAIAnimSequencerID);
#ifdef SKIP_ASM
float cRiderAnimBase::getCurrentAnimFramePercent(tAIAnimSequencerID sequencer) const
{
    cAnimSequence* sequence = Sequencer[sequencer].getSequence(0);
    return sequence->getTime(0) / sequence->getTotalTime(0);
}
#endif

INCLUDE_ASM("animation/rideranimbase", isCurrentAnimEndFlag__C14cRiderAnimBase18tAIAnimSequencerID);
#ifdef SKIP_ASM
bool cRiderAnimBase::isCurrentAnimEndFlag(tAIAnimSequencerID sequencer) const
{
    return Sequencer[sequencer].getSequence(0)->isEndEventSet();
}
#endif

INCLUDE_ASM("animation/rideranimbase", playInto__14cRiderAnimBaseP14cAnimSequencerP13cAnimSequence9tAIAnimID);
#ifdef SKIP_ASM
// Replaces the sequence with anim, which takes over its weight and any fade still running.
tAIAnimID cRiderAnimBase::playInto(cAnimSequencer* sequencer, cAnimSequence* sequence, tAIAnimID anim)
{
    float currentWeight = sequence->CurrentWeight;
    float targetWeight = sequence->TargetWeight;
    float weightTimer = sequence->WeightTimer;
    sequencer->expire(sequence);
    play(anim, false, -1.0f);
    cAnimSequence* next = sequencer->getSequence(0);
    next->TargetWeight = currentWeight;
    next->CurrentWeight = currentWeight;
    if (weightTimer != 0.0f) {
        next->fadeWeight(targetWeight, weightTimer);
    }
    return anim;
}
#endif

INCLUDE_ASM("animation/rideranimbase", playBlendIn__14cRiderAnimBaseP14cAnimSequencerP13cAnimSequence9tAIAnimID);
#ifdef SKIP_ASM
tAIAnimID cRiderAnimBase::playBlendIn(cAnimSequencer* sequencer, cAnimSequence* sequence, tAIAnimID anim)
{
    sequence->clearEvent(63);
    return play(anim, false, -1.0f);
}
#endif

