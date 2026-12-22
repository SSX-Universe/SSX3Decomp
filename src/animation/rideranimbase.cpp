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

// The weighted game animations of each AI animation; cAIAnimEventMap::AIDProbVarIndex has each one's run.
tAnimProbVariant cAIAnimEventMap::AnimProbVar[] = {
    { kGAD_G_GATEROCK, 100, 0xFFFFFFFF },
    { kGAD_G_SIT_CYC, 100, 0xFFFFFFFF },
    { kGAD_G_SIT_INTO_CRUISE, 100, 0xFFFFFFFF },
    { kGAD_FL_STAND_CYC, 100, 0xFFFFFFFF },
    { kGAD_FL_CRUISE_INTO_STAND, 100, 0xFFFFFFFF },
    { kGAD_RNORM_FWD_CYC, 100, 0xFFFFFFFF },
    { kGAD_RCROUCH_FWD_CYC, 100, 0xFFFFFFFF },
    { kGAD_RCROUCHSLOW_FWD_CYC, 100, 0xFFFFFFFF },
    { kGAD_RFAST_FWD_CYC, 100, 0xFFFFFFFF },
    { kGAD_RAIR_NORM_CYC, 100, 0xFFFFFFFF },
    { kGAD_RAIR_CROUCH_CYC, 100, 0xFFFFFFFF },
    { kGAD_R_BRAKE_FWD_CYC, 100, 0xFFFFFFFF },
    { kGAD_R_BRAKE_TS_STOP_CYC, 100, 0xFFFFFFFF },
    { kGAD_R_BRAKE_HS_STOP_CYC, 100, 0xFFFFFFFF },
    { kGAD_RICE_FWD_CYC, 100, 0xFFFFFFFF },
    { kGAD_RICECROUCH_FWD_CYC, 100, 0xFFFFFFFF },
    { kGAD_R_BUCKLEOFF, 100, 0xFFFFFFFF },
    { kGAD_RNORM_BOB_HS_1_CYC, 100, 0xFFFFFFFF },
    { kGAD_RNORM_BOB_TS_1_CYC, 100, 0xFFFFFFFF },
    { kGAD_RS_FWD_CYC, 100, 0xFFFFFFFF },
    { kGAD_RSFS_FWD_CYC, 100, 0xFFFFFFFF },
    { kGAD_RSBS_FWD_CYC, 100, 0xFFFFFFFF },
    { kGAD_R_SWITCH, 100, 0xFFFFFFFF },
    { kGAD_R_GET_GOING, 100, 0xFFFFFFFF },
    { kGAD_BP_NOSE_SWITCH, 100, 0xFFFFFFFF },
    { kGAD_BP_NOSE_INTO, 100, 0xFFFFFFFF },
    { kGAD_BP_NOSE_OUTOF, 100, 0xFFFFFFFF },
    { kGAD_BP_NOSE_LAND, 100, 0xFFFFFFFF },
    { kGAD_BP_NOSE_OLLIE, 100, 0xFFFFFFFF },
    { kGAD_BP_NOSE_CYC, 100, 0xFFFFFFFF },
    { kGAD_BP_NOSE_PIVOT_L, 100, 0xFFFFFFFF },
    { kGAD_BP_NOSE_PIVOT_R, 100, 0xFFFFFFFF },
    { kGAD_BP_TAIL_SWITCH, 100, 0xFFFFFFFF },
    { kGAD_BP_TAIL_INTO, 100, 0xFFFFFFFF },
    { kGAD_BP_TAIL_OUTOF, 100, 0xFFFFFFFF },
    { kGAD_BP_TAIL_LAND, 100, 0xFFFFFFFF },
    { kGAD_BP_TAIL_OLLIE, 100, 0xFFFFFFFF },
    { kGAD_BP_TAIL_CYC, 100, 0xFFFFFFFF },
    { kGAD_BP_TAIL_PIVOT_L, 100, 0xFFFFFFFF },
    { kGAD_BP_TAIL_PIVOT_R, 100, 0xFFFFFFFF },
    { kGAD_HPTS_INTO, 100, 0xFFFFFFFF },
    { kGAD_HPTS_BAL_REFLECT, 100, 0xFFFFFFFF },
    { kGAD_HPTS_TRANS_REFLECT, 100, 0xFFFFFFFF },
    { kGAD_HPTS_EXITBAL_THROUGH, 100, 0xFFFFFFFF },
    { kGAD_HPTS_EXITBAL_REFLECT, 100, 0xFFFFFFFF },
    { kGAD_HPHS_INTO, 100, 0xFFFFFFFF },
    { kGAD_HPHS_BAL_REFLECT, 100, 0xFFFFFFFF },
    { kGAD_HPHS_TRANS_REFLECT, 100, 0xFFFFFFFF },
    { kGAD_HPHS_EXITBAL_THROUGH, 100, 0xFFFFFFFF },
    { kGAD_HPHS_EXITBAL_REFLECT, 100, 0xFFFFFFFF },
    { kGAD_RSREG_INTO_FS, 100, 0xFFFFFFFF },
    { kGAD_RSREG_INTO_BS, 100, 0xFFFFFFFF },
    { kGAD_RSFS_INTO_REG, 100, 0xFFFFFFFF },
    { kGAD_RSFAKIE_INTO_FS, 100, 0xFFFFFFFF },
    { kGAD_RSFAKIE_INTO_BS, 100, 0xFFFFFFFF },
    { kGAD_RSBS_INTO_REG, 100, 0xFFFFFFFF },
    { kGAD_B_FROM_BEHIND, 100, 0xFFFFFFFF },
    { kGAD_B_FROM_FRONT, 100, 0xFFFFFFFF },
    { kGAD_B_FROM_TS, 100, 0xFFFFFFFF },
    { kGAD_B_HARD_FROM_TS, 100, 0xFFFFFFFF },
    { kGAD_B_FROM_HS, 100, 0xFFFFFFFF },
    { kGAD_B_HARD_FROM_HS, 100, 0xFFFFFFFF },
    { kGAD_L_NORMAL, 100, 0xFFFFFFFF },
    { kGAD_L_NORMAL, 100, 0xFFFFFFFF },
    { kGAD_L_MEDIUM, 100, 0xFFFFFFFF },
    { kGAD_L_MEDIUM_2, 100, 0xFFFFFFFF },
    { kGAD_L_HARD, 100, 0xFFFFFFFF },
    { kGAD_L_SWITCH, 100, 0xFFFFFFFF },
    { kGAD_L_SWITCH_HARD, 100, 0xFFFFFFFF },
    { kGAD_L_SPIN_180_CCW, 100, 0xFFFFFFFF },
    { kGAD_L_SPIN_180_CW, 100, 0xFFFFFFFF },
    { kGAD_L_RS_NORMAL, 100, 0xFFFFFFFF },
    { kGAD_L_RSBS_NORMAL, 100, 0xFFFFFFFF },
    { kGAD_L_RSFS_NORMAL, 100, 0xFFFFFFFF },
    { kGAD_G_CHICKEN_SALAD, 100, 0xFFFFFFFF },
    { kGAD_G_INDY, 100, 0xFFFFFFFF },
    { kGAD_G_LEIN, 100, 0xFFFFFFFF },
    { kGAD_G_MELANCHOLY, 100, 0xFFFFFFFF },
    { kGAD_G_METHOD, 100, 0xFFFFFFFF },
    { kGAD_G_MUTE, 100, 0xFFFFFFFF },
    { kGAD_G_NOSE_GRAB, 100, 0xFFFFFFFF },
    { kGAD_G_SEATBELT, 100, 0xFFFFFFFF },
    { kGAD_G_SHIFTY, 100, 0xFFFFFFFF },
    { kGAD_G_SPAGHETTI, 100, 0xFFFFFFFF },
    { kGAD_G_STALEFISH, 100, 0xFFFFFFFF },
    { kGAD_G_STALEMASKY, 100, 0xFFFFFFFF },
    { kGAD_G_STIFFY, 100, 0xFFFFFFFF },
    { kGAD_G_SWISS_CHEESE, 100, 0xFFFFFFFF },
    { kGAD_G_TAIL_GRAB, 100, 0xFFFFFFFF },
    { kGAD_G_INDY_CYC, 100, 0xFFFFFFFF },
    { kGAD_G_METHOD_CYC, 100, 0xFFFFFFFF },
    { kGAD_G_MUTE_CYC, 100, 0xFFFFFFFF },
    { kGAD_G_STALEFISH_CYC, 100, 0xFFFFFFFF },
    { kGAD_G_NOSE_GRAB_CYC, 100, 0xFFFFFFFF },
    { kGAD_G_TAIL_GRAB_CYC, 100, 0xFFFFFFFF },
    { kGAD_TW_CHICKEN_SALAD, 100, 0xFFFFFFFF },
    { kGAD_TW_INDY, 100, 0xFFFFFFFF },
    { kGAD_TW_LEIN, 100, 0xFFFFFFFF },
    { kGAD_TW_MELANCHOLY, 100, 0xFFFFFFFF },
    { kGAD_TW_METHOD, 100, 0xFFFFFFFF },
    { kGAD_TW_MUTE, 100, 0xFFFFFFFF },
    { kGAD_TW_NOSE_GRAB, 100, 0xFFFFFFFF },
    { kGAD_TW_SEATBELT, 100, 0xFFFFFFFF },
    { kGAD_TW_SHIFTY, 100, 0xFFFFFFFF },
    { kGAD_TW_SPAGHETTI, 100, 0xFFFFFFFF },
    { kGAD_TW_STALEFISH, 100, 0xFFFFFFFF },
    { kGAD_TW_STALEMASKY, 100, 0xFFFFFFFF },
    { kGAD_TW_STIFFY, 100, 0xFFFFFFFF },
    { kGAD_TW_SWISS_CHEESE, 100, 0xFFFFFFFF },
    { kGAD_TW_TAIL_GRAB, 100, 0xFFFFFFFF },
    { kGAD_TW_INDY_CYC, 100, 0xFFFFFFFF },
    { kGAD_TW_METHOD_CYC, 100, 0xFFFFFFFF },
    { kGAD_TW_MUTE_CYC, 100, 0xFFFFFFFF },
    { kGAD_TW_STALEFISH_CYC, 100, 0xFFFFFFFF },
    { kGAD_TW_NOSE_GRAB_CYC, 100, 0xFFFFFFFF },
    { kGAD_TW_TAIL_GRAB_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_INDY_1_L1, 100, 0xFFFFFFFF },
    { kGAD_UBER_INDY_1_L2, 100, 0xFFFFFFFF },
    { kGAD_UBER_INDY_1_L3, 100, 0xFFFFFFFF },
    { kGAD_UBER_INDY_2_L1, 100, 0xFFFFFFFF },
    { kGAD_UBER_INDY_2_L2, 100, 0xFFFFFFFF },
    { kGAD_UBER_INDY_2_L3, 100, 0xFFFFFFFF },
    { kGAD_UBER_METHOD_1_L1, 100, 0xFFFFFFFF },
    { kGAD_UBER_METHOD_1_L2, 100, 0xFFFFFFFF },
    { kGAD_UBER_METHOD_1_L3, 100, 0xFFFFFFFF },
    { kGAD_UBER_METHOD_2_L1, 100, 0xFFFFFFFF },
    { kGAD_UBER_METHOD_2_L2, 100, 0xFFFFFFFF },
    { kGAD_UBER_METHOD_2_L3, 100, 0xFFFFFFFF },
    { kGAD_UBER_MUTE_1_L1, 100, 0xFFFFFFFF },
    { kGAD_UBER_MUTE_1_L2, 100, 0xFFFFFFFF },
    { kGAD_UBER_MUTE_1_L3, 100, 0xFFFFFFFF },
    { kGAD_UBER_MUTE_2_L1, 100, 0xFFFFFFFF },
    { kGAD_UBER_MUTE_2_L2, 100, 0xFFFFFFFF },
    { kGAD_UBER_MUTE_2_L3, 100, 0xFFFFFFFF },
    { kGAD_UBER_STALEFISH_1_L1, 100, 0xFFFFFFFF },
    { kGAD_UBER_STALEFISH_1_L2, 100, 0xFFFFFFFF },
    { kGAD_UBER_STALEFISH_1_L3, 100, 0xFFFFFFFF },
    { kGAD_UBER_STALEFISH_2_L1, 100, 0xFFFFFFFF },
    { kGAD_UBER_STALEFISH_2_L2, 100, 0xFFFFFFFF },
    { kGAD_UBER_STALEFISH_2_L3, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSEGRAB_1_L1, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSEGRAB_1_L2, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSEGRAB_1_L3, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSEGRAB_2_L1, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSEGRAB_2_L2, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSEGRAB_2_L3, 100, 0xFFFFFFFF },
    { kGAD_UBER_TAILGRAB_1_L1, 100, 0xFFFFFFFF },
    { kGAD_UBER_TAILGRAB_1_L2, 100, 0xFFFFFFFF },
    { kGAD_UBER_TAILGRAB_1_L3, 100, 0xFFFFFFFF },
    { kGAD_UBER_TAILGRAB_2_L1, 100, 0xFFFFFFFF },
    { kGAD_UBER_TAILGRAB_2_L2, 100, 0xFFFFFFFF },
    { kGAD_UBER_TAILGRAB_2_L3, 100, 0xFFFFFFFF },
    { kGAD_UBER_TAIL_MAC, 100, 0xFFFFFFFF },
    { kGAD_UBER_TAIL_GROMMET, 100, 0xFFFFFFFF },
    { kGAD_UBER_TAIL_ELISE, 100, 0xFFFFFFFF },
    { kGAD_UBER_TAIL_KAORI, 100, 0xFFFFFFFF },
    { kGAD_UBER_TAIL_PSYMON, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSE_DEITER, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSE_MOBY, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSE_AERIEL, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSE_ROCO, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSE_ZOE, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSE_SKELETON, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSE_STRETCH, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSE_BEAVER, 100, 0xFFFFFFFF },
    { kGAD_UBER_TAIL_SNOWMAN, 100, 0xFFFFFFFF },
    { kGAD_UBER_INDY_1_L1_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_INDY_1_L2_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_INDY_1_L3_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_INDY_2_L1_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_INDY_2_L2_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_INDY_2_L3_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_METHOD_1_L1_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_METHOD_1_L2_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_METHOD_1_L3_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_METHOD_2_L1_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_METHOD_2_L2_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_METHOD_2_L3_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_MUTE_1_L1_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_MUTE_1_L2_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_MUTE_1_L3_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_MUTE_2_L1_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_MUTE_2_L2_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_MUTE_2_L3_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_STALEFISH_1_L1_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_STALEFISH_1_L2_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_STALEFISH_1_L3_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_STALEFISH_2_L1_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_STALEFISH_2_L2_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_STALEFISH_2_L3_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSEGRAB_1_L1_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSEGRAB_1_L2_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSEGRAB_1_L3_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSEGRAB_2_L1_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSEGRAB_2_L2_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSEGRAB_2_L3_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_TAILGRAB_1_L1_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_TAILGRAB_1_L2_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_TAILGRAB_1_L3_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_TAILGRAB_2_L1_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_TAILGRAB_2_L2_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_TAILGRAB_2_L3_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_TAIL_MAC_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_TAIL_GROMMET_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_TAIL_ELISE_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_TAIL_KAORI_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_TAIL_PSYMON_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSE_DEITER_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSE_MOBY_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSE_AERIEL_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSE_ROCO_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSE_ZOE_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSE_SKELETON_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSE_STRETCH_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_NOSE_BEAVER_CYC, 100, 0xFFFFFFFF },
    { kGAD_UBER_TAIL_SNOWMAN_CYC, 100, 0xFFFFFFFF },
    { kGAD_RSBS_INTO_FS_GRIND1, 100, 0xFFFFFFFF },
    { kGAD_RSREG_INTO_FS_GRIND1, 100, 0xFFFFFFFF },
    { kGAD_RSFAKIE_INTO_FS_GRIND1, 100, 0xFFFFFFFF },
    { kGAD_RSFS_INTO_FS_GRIND1, 100, 0xFFFFFFFF },
    { kGAD_RSFS_GRIND1_CYC, 100, 0xFFFFFFFF },
    { kGAD_RSFS_GRIND1_BAL_L, 100, 0xFFFFFFFF },
    { kGAD_RSFS_GRIND1_LAND, 100, 0xFFFFFFFF },
    { kGAD_RSFS_OUTOF_GRIND1, 100, 0xFFFFFFFF },
    { kGAD_RSBS_INTO_FS_GRIND2, 100, 0xFFFFFFFF },
    { kGAD_RSREG_INTO_FS_GRIND2, 100, 0xFFFFFFFF },
    { kGAD_RSFAKIE_INTO_FS_GRIND2, 100, 0xFFFFFFFF },
    { kGAD_RSFS_INTO_FS_GRIND2, 100, 0xFFFFFFFF },
    { kGAD_RSFS_GRIND2_CYC, 100, 0xFFFFFFFF },
    { kGAD_RSFS_GRIND2_BAL_L, 100, 0xFFFFFFFF },
    { kGAD_RSFS_GRIND2_LAND, 100, 0xFFFFFFFF },
    { kGAD_RSFS_OUTOF_GRIND2, 100, 0xFFFFFFFF },
    { kGAD_RSBS_INTO_FS_GRIND3, 100, 0xFFFFFFFF },
    { kGAD_RSREG_INTO_FS_GRIND3, 100, 0xFFFFFFFF },
    { kGAD_RSFAKIE_INTO_FS_GRIND3, 100, 0xFFFFFFFF },
    { kGAD_RSFS_INTO_FS_GRIND3, 100, 0xFFFFFFFF },
    { kGAD_RSFS_GRIND3_CYC, 100, 0xFFFFFFFF },
    { kGAD_RSFS_GRIND3_BAL_L, 100, 0xFFFFFFFF },
    { kGAD_RSFS_GRIND3_LAND, 100, 0xFFFFFFFF },
    { kGAD_RSFS_OUTOF_GRIND3, 100, 0xFFFFFFFF },
    { kGAD_RSBS_INTO_FS_GRIND4, 100, 0xFFFFFFFF },
    { kGAD_RSREG_INTO_FS_GRIND4, 100, 0xFFFFFFFF },
    { kGAD_RSFAKIE_INTO_FS_GRIND4, 100, 0xFFFFFFFF },
    { kGAD_RSFS_INTO_FS_GRIND4, 100, 0xFFFFFFFF },
    { kGAD_RSFS_GRIND4_CYC, 100, 0xFFFFFFFF },
    { kGAD_RSFS_GRIND4_BAL_L, 100, 0xFFFFFFFF },
    { kGAD_RSFS_GRIND4_LAND, 100, 0xFFFFFFFF },
    { kGAD_RSFS_OUTOF_GRIND4, 100, 0xFFFFFFFF },
    { kGAD_PW_JUMP, 100, 0xFFFFFFFF },
    { kGAD_PW_SPIN_BS, 100, 0xFFFFFFFF },
    { kGAD_PW_SPIN_FS, 100, 0xFFFFFFFF },
    { kGAD_PW_FLIP_BWD, 100, 0xFFFFFFFF },
    { kGAD_PW_FLIP_FWD, 100, 0xFFFFFFFF },
    { kGAD_PW_MISTY_BS, 100, 0xFFFFFFFF },
    { kGAD_PW_MISTY_FS, 100, 0xFFFFFFFF },
    { kGAD_PW_RODEO_BS, 100, 0xFFFFFFFF },
    { kGAD_PW_RODEO_FS, 100, 0xFFFFFFFF },
    { kGAD_PW_RS_SPIN_BS, 100, 0xFFFFFFFF },
    { kGAD_PW_RS_SPIN_FS, 100, 0xFFFFFFFF },
    { kGAD_PW_RS_FLIP_BWD, 100, 0xFFFFFFFF },
    { kGAD_PW_RS_FLIP_FWD, 100, 0xFFFFFFFF },
    { kGAD_PW_RSBS, 100, 0xFFFFFFFF },
    { kGAD_PW_RSBS_SPIN_BS, 100, 0xFFFFFFFF },
    { kGAD_PW_RSBS_SPIN_FS, 100, 0xFFFFFFFF },
    { kGAD_PW_RSBS_FLIP_BWD, 100, 0xFFFFFFFF },
    { kGAD_PW_RSBS_FLIP_FWD, 100, 0xFFFFFFFF },
    { kGAD_PW_RSFS, 100, 0xFFFFFFFF },
    { kGAD_PW_RSFS_SPIN_BS, 100, 0xFFFFFFFF },
    { kGAD_PW_RSFS_SPIN_FS, 100, 0xFFFFFFFF },
    { kGAD_PW_RSFS_FLIP_BWD, 100, 0xFFFFFFFF },
    { kGAD_PW_RSFS_FLIP_FWD, 100, 0xFFFFFFFF },
    { kGAD_A_INTO_AIR, 100, 0xFFFFFFFF },
    { kGAD_A_INTO_SPIN_BS, 100, 0xFFFFFFFF },
    { kGAD_A_INTO_SPIN_FS, 100, 0xFFFFFFFF },
    { kGAD_A_INTO_FLIP_BWD, 100, 0xFFFFFFFF },
    { kGAD_A_INTO_FLIP_FWD, 100, 0xFFFFFFFF },
    { kGAD_A_INTO_MISTY_BS, 100, 0xFFFFFFFF },
    { kGAD_A_INTO_MISTY_FS, 100, 0xFFFFFFFF },
    { kGAD_A_INTO_RODEO_BS, 100, 0xFFFFFFFF },
    { kGAD_A_INTO_RODEO_FS, 100, 0xFFFFFFFF },
    { kGAD_A_INTO_RSBS_AIR, 100, 0xFFFFFFFF },
    { kGAD_A_INTO_RSBS_SPIN_BS, 100, 0xFFFFFFFF },
    { kGAD_A_INTO_RSBS_SPIN_FS, 100, 0xFFFFFFFF },
    { kGAD_A_INTO_RSBS_FLIP_BWD, 100, 0xFFFFFFFF },
    { kGAD_A_INTO_RSBS_FLIP_FWD, 100, 0xFFFFFFFF },
    { kGAD_A_INTO_RSFS_AIR, 100, 0xFFFFFFFF },
    { kGAD_A_INTO_RSFS_SPIN_BS, 100, 0xFFFFFFFF },
    { kGAD_A_INTO_RSFS_SPIN_FS, 100, 0xFFFFFFFF },
    { kGAD_A_INTO_RSFS_FLIP_BWD, 100, 0xFFFFFFFF },
    { kGAD_A_INTO_RSFS_FLIP_FWD, 100, 0xFFFFFFFF },
    { kGAD_A_CYC_1, 100, 0xFFFFFFFF },
    { kGAD_A_SWITCH, 100, 0xFFFFFFFF },
    { kGAD_A_SPIN_BS_CYC, 100, 0xFFFFFFFF },
    { kGAD_A_SPIN_FS_CYC, 100, 0xFFFFFFFF },
    { kGAD_A_FLIP_BWD_CYC, 100, 0xFFFFFFFF },
    { kGAD_A_FLIP_FWD_CYC, 100, 0xFFFFFFFF },
    { kGAD_A_MISTY_BS_CYC, 100, 0xFFFFFFFF },
    { kGAD_A_MISTY_FS_CYC, 100, 0xFFFFFFFF },
    { kGAD_A_RODEO_BS_CYC, 100, 0xFFFFFFFF },
    { kGAD_A_RODEO_FS_CYC, 100, 0xFFFFFFFF },
    { kGAD_AADJ_INTO_ROT_L, 100, 0xFFFFFFFF },
    { kGAD_AADJ_INTO_ROT_FWDL, 100, 0xFFFFFFFF },
    { kGAD_AADJ_INTO_ROT_FWD, 100, 0xFFFFFFFF },
    { kGAD_AADJ_INTO_ROT_FWDR, 100, 0xFFFFFFFF },
    { kGAD_AADJ_INTO_ROT_R, 100, 0xFFFFFFFF },
    { kGAD_AADJ_INTO_ROT_BWDR, 100, 0xFFFFFFFF },
    { kGAD_AADJ_INTO_ROT_BWD, 100, 0xFFFFFFFF },
    { kGAD_AADJ_INTO_ROT_BWDL, 100, 0xFFFFFFFF },
    { kGAD_A_OUTOF_AIR, 100, 0xFFFFFFFF },
    { kGAD_A_OUTOF_SPIN_BS, 100, 0xFFFFFFFF },
    { kGAD_A_OUTOF_SPIN_FS, 100, 0xFFFFFFFF },
    { kGAD_A_OUTOF_FLIP_BWD, 100, 0xFFFFFFFF },
    { kGAD_A_OUTOF_FLIP_FWD, 100, 0xFFFFFFFF },
    { kGAD_A_OUTOF_MISTY_BS, 100, 0xFFFFFFFF },
    { kGAD_A_OUTOF_MISTY_FS, 100, 0xFFFFFFFF },
    { kGAD_A_OUTOF_RODEO_BS, 100, 0xFFFFFFFF },
    { kGAD_A_OUTOF_RODEO_FS, 100, 0xFFFFFFFF },
    { kGAD_REACT_NEG, 100, 0xFFFFFFFF },
    { kGAD_REACT_NEG_2, 100, 0xFFFFFFFF },
    { kGAD_REACT_NEG_3, 100, 0xFFFFFFFF },
    { kGAD_REACT_NEG_4, 100, 0xFFFFFFFF },
    { kGAD_REACT_NEG_5, 100, 0xFFFFFFFF },
    { kGAD_REACT_POS, 100, 0xFFFFFFFF },
    { kGAD_REACT_POS_2, 100, 0xFFFFFFFF },
    { kGAD_REACT_POS_3, 100, 0xFFFFFFFF },
    { kGAD_REACT_POS_4, 100, 0xFFFFFDFB },
    { kGAD_REACT_POS_5, 100, 0xFFFFFFFF },
    { kGAD_HEADCHECK_TS, 100, 0xFFFFFFFF },
    { kGAD_HEADCHECK_HS, 100, 0xFFFFFFFF },
    { kGAD_TAUNT_BWD, 100, 0xFFFFFFFF },
    { kGAD_TAUNT_BWD_2, 100, 0xFFFFFFFF },
    { kGAD_TAUNT_BWD_3, 100, 0xFFFFFFFB },
    { kGAD_TAUNT_BWD_4, 100, 0xFFFFFFFF },
    { kGAD_TAUNT_TS, 100, 0xFFFFFDFB },
    { kGAD_TAUNT_TS_2, 100, 0xFFFFFFFF },
    { kGAD_TAUNT_TS_3, 100, 0xFFFFFFFF },
    { kGAD_TAUNT_TS_4, 100, 0xFFFFFFFF },
    { kGAD_TAUNT_HS, 100, 0xFFFFFFFB },
    { kGAD_TAUNT_HS_2, 100, 0xFFFFFFFF },
    { kGAD_TAUNT_HS_3, 100, 0xFFFFFFFF },
    { kGAD_TAUNT_HS_4, 100, 0xFFFFFFFF },
    { kGAD_BLOCK, 100, 0xFFFFFFFF },
    { kGAD_PUNCH_TS, 100, 0xFFFFFFFF },
    { kGAD_PUNCH_HS, 100, 0xFFFFFFFF },
    { kGAD_BLOCK_CYC, 100, 0xFFFFFFFF },
    { kGAD_PUNCH_TS_CYC, 100, 0xFFFFFFFF },
    { kGAD_PUNCH_HS_CYC, 100, 0xFFFFFFFF },
    { kGAD_WH_GRND_FROM_LEFT_TO_ROLL_RIGHT_SIDE, 100, 0xFFFFFFFF },
    { kGAD_WH_GRND_FROM_RIGHT_TO_ROLL_LEFT_SIDE, 100, 0xFFFFFFFF },
    { kGAD_WH_GRND_FROM_BACK_TO_ROLL_FWD, 100, 0xFFFFFFFF },
    { kGAD_WH_GRND_FROM_BACK_TO_FWD_FACE_DOWN, 100, 0xFFFFFFFF },
    { kGAD_WH_GRND_FROM_FRONT_LOW_TO_CARTWHEEL_FWD, 100, 0xFFFFFFFF },
    { kGAD_WH_GRND_FROM_FRONT_TO_CARTWHEEL_BWD, 100, 0xFFFFFFFF },
    { kGAD_WH_GRND_FROM_FRONT_TO_FWD_FACE_UP, 100, 0xFFFFFFFF },
    { kGAD_WH_GRND_FROM_FRONT_TO_BWD_FACE_UP, 100, 0xFFFFFFFF },
    { kGAD_WH_GRND_FROM_FRONT_TO_ROLL_BWD, 100, 0xFFFFFFFF },
    { kGAD_WH_GRND_FROM_FRONT_TO_BWD_FACE_DOWN, 100, 0xFFFFFFFF },
    { kGAD_WH_AIR_FROM_LEFT_TO_ROLL_RIGHT_SIDE, 100, 0xFFFFFFFF },
    { kGAD_WH_AIR_FROM_RIGHT_TO_ROLL_LEFT_SIDE, 100, 0xFFFFFFFF },
    { kGAD_WH_AIR_FROM_BACK_TO_ROLL_FWD, 100, 0xFFFFFFFF },
    { kGAD_WH_AIR_FROM_BACK_TO_FWD_FACE_DOWN, 100, 0xFFFFFFFF },
    { kGAD_WH_AIR_FROM_FRONT_LOW_TO_CARTWHEEL_FWD, 100, 0xFFFFFFFF },
    { kGAD_WH_AIR_FROM_FRONT_TO_BWD_FACE_UP, 100, 0xFFFFFFFF },
    { kGAD_WH_AIR_FROM_FRONT_TO_BWD_FACE_DOWN, 100, 0xFFFFFFFF },
    { kGAD_WH_AIR_FROM_FRONT_TO_ROLL_BWD, 100, 0xFFFFFFFF },
    { kGAD_WH_AIR_FROM_FRONT_TO_CARTWHEEL_BWD, 100, 0xFFFFFFFF },
    { kGAD_WH_AIR_FROM_FRONT_TO_FWD_FACE_UP, 100, 0xFFFFFFFF },
    { kGAD_WH_LAND_TILT_FWD_TO_FWD_FACE_DOWN, 100, 0xFFFFFFFF },
    { kGAD_WH_LAND_TILT_BWD_TO_BWD_FACE_DOWN, 100, 0xFFFFFFFF },
    { kGAD_WH_LAND_ON_HEAD_TO_ROLL_FWD, 100, 0xFFFFFFFF },
    { kGAD_WH_LAND_ON_FEET_TO_CARTWHEEL_FWD, 100, 0xFFFFFFFF },
    { kGAD_WH_LAND_ON_FEET_TO_BWD_FACE_UP, 100, 0xFFFFFFFF },
    { kGAD_WH_LAND_ON_FEET_TO_FWD_FACE_DOWN, 100, 0xFFFFFFFF },
    { kGAD_WH_LAND_ON_FACE_TO_FWD_FACE_DOWN, 100, 0xFFFFFFFF },
    { kGAD_WH_LAND_ON_BACK_TO_FWD_FACE_UP, 100, 0xFFFFFFFF },
    { kGAD_WH_LAND_ON_LEFT_TO_ROLL_LEFT_SIDE, 100, 0xFFFFFFFF },
    { kGAD_WH_LAND_ON_RIGHT_TO_ROLL_RIGHT_SIDE, 100, 0xFFFFFFFF },
    { kGAD_WH_BP_NOSE_FWD_TO_FWD_FACE_DOWN, 100, 0xFFFFFFFF },
    { kGAD_WH_BP_TAIL_BWD_TO_FWD_FACE_UP, 100, 0xFFFFFFFF },
    { kGAD_WH_LB_FROM_FRONT_LOW_TO_FWD_FACE_DOWN, 100, 0xFFFFFFFF },
    { kGAD_WH_NB_FWD_FACE_DOWN, 100, 0xFFFFFFFF },
    { kGAD_WG_ROLL_RIGHT_SIDE, 100, 0xFFFFFFFF },
    { kGAD_WG_ROLL_LEFT_SIDE, 100, 0xFFFFFFFF },
    { kGAD_WG_ROLL_FWD, 100, 0xFFFFFFFF },
    { kGAD_WG_ROLL_BWD, 100, 0xFFFFFFFF },
    { kGAD_WG_CARTWHEEL_FWD, 100, 0xFFFFFFFF },
    { kGAD_WG_CARTWHEEL_BWD, 100, 0xFFFFFFFF },
    { kGAD_WG_FWD_FACE_DOWN, 100, 0xFFFFFFFF },
    { kGAD_WG_BWD_FACE_DOWN, 100, 0xFFFFFFFF },
    { kGAD_WG_FWD_FACE_UP, 100, 0xFFFFFFFF },
    { kGAD_WG_BWD_FACE_UP, 100, 0xFFFFFFFF },
    { kGAD_WG_NB_FWD_FACE_DOWN, 100, 0xFFFFFFFF },
    { kGAD_WGI_FWD_FACE_DOWN, 100, 0xFFFFFFFF },
    { kGAD_WGI_BWD_FACE_DOWN, 100, 0xFFFFFFFF },
    { kGAD_WGI_FWD_FACE_UP, 100, 0xFFFFFFFF },
    { kGAD_WGI_BWD_FACE_UP, 100, 0xFFFFFFFF },
    { kGAD_WGI_NB_FWD_FACE_DOWN, 100, 0xFFFFFFFF },
    { kGAD_WA_ROLL_RIGHT_SIDE, 100, 0xFFFFFFFF },
    { kGAD_WA_ROLL_LEFT_SIDE, 100, 0xFFFFFFFF },
    { kGAD_WA_ROLL_FWD, 100, 0xFFFFFFFF },
    { kGAD_WA_ROLL_BWD, 100, 0xFFFFFFFF },
    { kGAD_WA_CARTWHEEL_FWD, 100, 0xFFFFFFFF },
    { kGAD_WA_CARTWHEEL_BWD, 100, 0xFFFFFFFF },
    { kGAD_WA_FWD_FACE_DOWN, 100, 0xFFFFFFFF },
    { kGAD_WA_BWD_FACE_DOWN, 100, 0xFFFFFFFF },
    { kGAD_WA_FWD_FACE_UP, 100, 0xFFFFFFFF },
    { kGAD_WA_BWD_FACE_UP, 100, 0xFFFFFFFF },
    { kGAD_WA_NB_FWD_FACE_DOWN, 100, 0xFFFFFFFF },
    { kGAD_WGR_FROM_ROLL_RIGHT_SIDE, 100, 0xFFFFFFFF },
    { kGAD_WGR_FROM_ROLL_LEFT_SIDE, 100, 0xFFFFFFFF },
    { kGAD_WGR_FROM_ROLL_FWD, 100, 0xFFFFFFFF },
    { kGAD_WGR_FROM_ROLL_BWD, 100, 0xFFFFFFFF },
    { kGAD_WGR_FROM_CARTWHEEL_FWD, 100, 0xFFFFFFFF },
    { kGAD_WGR_FROM_CARTWHEEL_BWD, 100, 0xFFFFFFFF },
    { kGAD_WGR_FROM_FWD_FACE_DOWN, 100, 0xFFFFFFFF },
    { kGAD_WGR_FROM_BWD_FACE_DOWN, 100, 0xFFFFFFFF },
    { kGAD_WGR_FROM_FWD_FACE_UP, 100, 0xFFFFFFFF },
    { kGAD_WGR_FROM_BWD_FACE_UP, 100, 0xFFFFFFFF },
    { kGAD_WAR_FROM_ROLL_RIGHT_SIDE, 100, 0xFFFFFFFF },
    { kGAD_WAR_FROM_ROLL_LEFT_SIDE, 100, 0xFFFFFFFF },
    { kGAD_WAR_FROM_ROLL_FWD, 100, 0xFFFFFFFF },
    { kGAD_WAR_FROM_ROLL_BWD, 100, 0xFFFFFFFF },
    { kGAD_WAR_FROM_CARTWHEEL_FWD, 100, 0xFFFFFFFF },
    { kGAD_WAR_FROM_CARTWHEEL_BWD, 100, 0xFFFFFFFF },
    { kGAD_WAR_FROM_FWD_FACE_DOWN, 100, 0xFFFFFFFF },
    { kGAD_WAR_FROM_BWD_FACE_DOWN, 100, 0xFFFFFFFF },
    { kGAD_WAR_FROM_FWD_FACE_UP, 100, 0xFFFFFFFF },
    { kGAD_WAR_FROM_BWD_FACE_UP, 100, 0xFFFFFFFF },
    { kGAD_WS_NB_FWD_FACE_DOWN, 100, 0xFFFFFFFF },
    { kGAD_WS_FWD_FACE_DOWN, 100, 0xFFFFFFFF },
    { kGAD_SH_STOP_CYC, 100, 0xFFFFFFFF },
    { kGAD_SH_UP_CYC, 100, 0xFFFFFFFF },
    { kGAD_SH_DOWN_CYC, 100, 0xFFFFFFFF },
    { kGAD_SH_LEFT_CYC, 100, 0xFFFFFFFF },
    { kGAD_SH_RIGHT_CYC, 100, 0xFFFFFFFF },
    { kGAD_SH_FWD_CYC, 100, 0xFFFFFFFF },
    { kGAD_SH_BWD_CYC, 100, 0xFFFFFFFF },
    { kGAD_ST_STOP_CYC, 100, 0xFFFFFFFF },
    { kGAD_ST_UP_CYC, 100, 0xFFFFFFFF },
    { kGAD_ST_DOWN_CYC, 100, 0xFFFFFFFF },
    { kGAD_ST_LEFT_CYC, 100, 0xFFFFFFFF },
    { kGAD_ST_RIGHT_CYC, 100, 0xFFFFFFFF },
    { kGAD_ST_FWD_CYC, 100, 0xFFFFFFFF },
    { kGAD_ST_BWD_CYC, 100, 0xFFFFFFFF },
    { kGAD_SL_STOP_CYC, 100, 0xFFFFFFFF },
    { kGAD_SL_UP_CYC, 100, 0xFFFFFFFF },
    { kGAD_SL_DOWN_CYC, 100, 0xFFFFFFFF },
    { kGAD_SL_LEFT_CYC, 100, 0xFFFFFFFF },
    { kGAD_SL_RIGHT_CYC, 100, 0xFFFFFFFF },
    { kGAD_SL_FWD_CYC, 100, 0xFFFFFFFF },
    { kGAD_SL_BWD_CYC, 100, 0xFFFFFFFF },
    { kGAD_FE_GEAR_ELISE_CYC, 100, 0x200 },
    { kGAD_FE_GEAR_MOBY_CYC, 100, 0x1 },
    { kGAD_FE_GEAR_MAC_CYC, 100, 0x2 },
    { kGAD_FE_GEAR_GROMMET_CYC, 100, 0x100 },
    { kGAD_FE_GEAR_ZOE_CYC, 100, 0x8 },
    { kGAD_FE_GEAR_KAORI_CYC, 100, 0x4 },
    { kGAD_FE_GEAR_ARIELLE_CYC, 100, 0x20 },
    { kGAD_FE_GEAR_PSYMON_CYC, 100, 0x10 },
    { kGAD_FE_GEAR_DEITER_CYC, 100, 0x40 },
    { kGAD_FE_GEAR_ROCCO_CYC, 100, 0x80 },
    { kGAD_FE_A_CYC, 100, 0xFFFFFFFF },
    { kGAD_FE_CHARSEL_ELISE, 100, 0x200 },
    { kGAD_FE_CHARSEL_MOBY, 100, 0x1 },
    { kGAD_FE_CHARSEL_MAC, 100, 0x2 },
    { kGAD_FE_CHARSEL_GRIFF, 100, 0x100 },
    { kGAD_FE_CHARSEL_ZOE, 100, 0x8 },
    { kGAD_FE_CHARSEL_KAORI, 100, 0x4 },
    { kGAD_FE_CHARSEL_ALLEGRA, 100, 0x20 },
    { kGAD_FE_CHARSEL_PSYMON, 100, 0x10 },
    { kGAD_FE_CHARSEL_VIGGO, 100, 0x40 },
    { kGAD_FE_CHARSEL_NATE, 100, 0x80 },
};

// The sequencers' names, by tAIAnimSequencerID (defined at the end of the file, where retail has its strings).
extern const char* kRiderSequencerNames[kSEQR_Num];

INCLUDE_ASM("animation/rideranimbase", getAnimPlayAttr__15cAIAnimEventMap9tAIAnimID);
#ifdef SKIP_ASM
tAIAnimPlayAttr* cAIAnimEventMap::getAnimPlayAttr(tAIAnimID anim)
{
    return &AnimPlayAttr[anim];
}
#endif

INCLUDE_ASM("animation/rideranimbase", initMaps__15cAIAnimEventMap);
#ifdef SKIP_ASM
// Records where each AI animation's variants start and how many there are. The list keeps one animation's
// variants together: the AI animation of each entry of AnimProbVar, in its order (the values with no PSP name are
// written as numbers).
void cAIAnimEventMap::initMaps()
{
    tAnimVariantList variants = { {
        kAID_GateRock, kAID_SitCycle, kAID_SitToCruiseFwd, kAID_FinishStand, kAID_FinishCruiseToStand,
        kAID_CruiseFwd, kAID_CruiseCrouch, kAID_CruiseCrouchSlow, kAID_CruiseFast, kAID_CruiseAirFwd,
        kAID_CruiseAirCrouch, kAID_CruiseBrake, kAID_CruiseBrakeStopTS, kAID_CruiseBrakeStopHS,
        kAID_CruiseIce, kAID_CruiseCrouchIce, kAID_CruiseBuckleBindings, kAID_CruiseBobbleHS,
        kAID_CruiseBobbleTS, kAID_RSBalance, kAID_RSFSBalance, kAID_RSBSBalance, kAID_ChangeFakie,
        kAID_GetGoing, kAID_NoseChangeFakie, kAID_NoseInto, kAID_NoseOutof, kAID_NoseLand,
        kAID_NoseOllie, kAID_NoseBalance, kAID_NosePivotL, kAID_NosePivotR, kAID_TailChangeFakie,
        kAID_TailInto, kAID_TailOutof, kAID_TailLand, kAID_TailOllie, kAID_TailBalance, kAID_TailPivotL,
        kAID_TailPivotR, kAID_HPTS_Into, kAID_HPTS_Balance, kAID_HPTS_TransReflect, kAID_HPTS_ExitBalanceThrough,
        kAID_HPTS_ExitBalanceReflect, kAID_HPHS_Into, kAID_HPHS_Balance, kAID_HPHS_TransReflect,
        kAID_HPHS_ExitBalanceThrough, kAID_HPHS_ExitBalanceReflect, kAID_RSReg2FS, kAID_RSReg2BS,
        kAID_RSFS2Reg, kAID_RSFakie2FS, kAID_RSFakie2BS, kAID_RSBS2Reg, kAID_BumpFromBehind,
        kAID_BumpFromFront, kAID_BumpFromTS, kAID_BumpHardFromTS, kAID_BumpFromHS, kAID_BumpHardFromHS,
        kAID_LandNormal, kAID_LandMedium, kAID_LandMedium, kAID_LandMedium, kAID_LandHard,
        kAID_LandChangeFakie, kAID_LandChangeFakieHard, kAID_LandSpin180CCW, kAID_LandSpin180CW,
        kAID_RSLandNormal, kAID_RSBSLandNormal, kAID_RSFSLandNormal, 71, kAID_GrabIndy, 73,
        74, kAID_GrabMethod, kAID_GrabMute, kAID_GrabNoseGrab, 78, kAID_GrabShifty,
        80, kAID_GrabStalefish, 82, 83, 84, kAID_GrabTailGrab,
        kAID_GrabIndyCycle, kAID_GrabMethodCycle, kAID_GrabMuteCycle, kAID_GrabStalefishCycle,
        kAID_GrabNoseGrabCycle, kAID_GrabTailGrabCycle, 92, kAID_TweakIndy, 94, 95,
        kAID_TweakMethod, kAID_TweakMute, kAID_TweakNoseGrab, 99, kAID_TweakShifty, 101,
        kAID_TweakStalefish, 103, 104, 105, kAID_TweakTailGrab, kAID_TweakIndyCycle,
        kAID_TweakMethodCycle, kAID_TweakMuteCycle, kAID_TweakStalefishCycle, kAID_TweakNoseGrabCycle,
        kAID_TweakTailGrabCycle, kAID_UberIndy_1L1, kAID_UberIndy_1L2, 115, kAID_UberIndy_2L1,
        kAID_UberIndy_2L2, 118, kAID_UberMethod_1L1, kAID_UberMethod_1L2, 121, kAID_UberMethod_2L1,
        kAID_UberMethod_2L2, 124, kAID_UberMute_1L1, kAID_UberMute_1L2, 127, kAID_UberMute_2L1,
        kAID_UberMute_2L2, 130, kAID_UberStalefish_1L1, kAID_UberStalefish_1L2, 133, kAID_UberStalefish_2L1,
        kAID_UberStalefish_2L2, 136, kAID_UberNoseGrab_1L1, kAID_UberNoseGrab_1L2, 139, kAID_UberNoseGrab_2L1,
        kAID_UberNoseGrab_2L2, 142, kAID_UberTailGrab_1L1, kAID_UberTailGrab_1L2, 145, kAID_UberTailGrab_2L1,
        kAID_UberTailGrab_2L2, 148, 149, 150, 151, 152,
        153, 154, 155, 156, 157, 158,
        159, 160, 161, 162, kAID_UberIndy_1L1_Cycle, kAID_UberIndy_1L2_Cycle,
        165, kAID_UberIndy_2L1_Cycle, kAID_UberIndy_2L2_Cycle, 168, kAID_UberMethod_1L1_Cycle,
        kAID_UberMethod_1L2_Cycle, 171, kAID_UberMethod_2L1_Cycle, kAID_UberMethod_2L2_Cycle,
        174, kAID_UberMute_1L1_Cycle, kAID_UberMute_1L2_Cycle, 177, kAID_UberMute_2L1_Cycle,
        kAID_UberMute_2L2_Cycle, 180, kAID_UberStalefish_1L1_Cycle, kAID_UberStalefish_1L2_Cycle,
        183, kAID_UberStalefish_2L1_Cycle, kAID_UberStalefish_2L2_Cycle, 186, kAID_UberNoseGrab_1L1_Cycle,
        kAID_UberNoseGrab_1L2_Cycle, 189, kAID_UberNoseGrab_2L1_Cycle, kAID_UberNoseGrab_2L2_Cycle,
        192, kAID_UberTailGrab_1L1_Cycle, kAID_UberTailGrab_1L2_Cycle, 195, kAID_UberTailGrab_2L1_Cycle,
        kAID_UberTailGrab_2L2_Cycle, 198, 199, 200, 201, 202,
        203, 204, 205, 206, 207, 208,
        209, 210, 211, 212, kAID_RSBS2FSGrind1, kAID_RSReg2FSGrind1,
        kAID_RSFakie2FSGrind1, kAID_RSFS2FSGrind1, kAID_RSFSGrind1Cycle, kAID_RSFSGrind1Bal,
        kAID_RSFSGrind1Land, kAID_RSFSOutofGrind1, kAID_RSBS2FSGrind2, kAID_RSReg2FSGrind2,
        kAID_RSFakie2FSGrind2, kAID_RSFS2FSGrind2, kAID_RSFSGrind2Cycle, kAID_RSFSGrind2Bal,
        kAID_RSFSGrind2Land, kAID_RSFSOutofGrind2, kAID_RSBS2FSGrind3, kAID_RSReg2FSGrind3,
        kAID_RSFakie2FSGrind3, kAID_RSFS2FSGrind3, kAID_RSFSGrind3Cycle, kAID_RSFSGrind3Bal,
        kAID_RSFSGrind3Land, kAID_RSFSOutofGrind3, kAID_RSBS2FSGrind4, kAID_RSReg2FSGrind4,
        kAID_RSFakie2FSGrind4, kAID_RSFS2FSGrind4, kAID_RSFSGrind4Cycle, kAID_RSFSGrind4Bal,
        kAID_RSFSGrind4Land, kAID_RSFSOutofGrind4, kAID_PrewindJump, kAID_PrewindSpinBS, kAID_PrewindSpinFS,
        kAID_PrewindFlipBwd, kAID_PrewindFlipFwd, kAID_PrewindMistyBS, kAID_PrewindMistyFS,
        kAID_PrewindRodeoBS, kAID_PrewindRodeoFS, kAID_RSPrewindSpinBS, kAID_RSPrewindSpinFS,
        kAID_RSPrewindFlipBwd, kAID_RSPrewindFlipFwd, kAID_RSBSPrewindJump, kAID_RSBSPrewindSpinBS,
        kAID_RSBSPrewindSpinFS, kAID_RSBSPrewindFlipBwd, kAID_RSBSPrewindFlipFwd, kAID_RSFSPrewindJump,
        kAID_RSFSPrewindSpinBS, kAID_RSFSPrewindSpinFS, kAID_RSFSPrewindFlipBwd, kAID_RSFSPrewindFlipFwd,
        kAID_IntoAir, kAID_IntoSpinBS, kAID_IntoSpinFS, kAID_IntoFlipBwd, kAID_IntoFlipFwd,
        kAID_IntoMistyBS, kAID_IntoMistyFS, kAID_IntoRodeoBS, kAID_IntoRodeoFS, kAID_RSBSIntoAir,
        kAID_RSBSIntoSpinBS, kAID_RSBSIntoSpinFS, kAID_RSBSIntoFlipBwd, kAID_RSBSIntoFlipFwd,
        kAID_RSFSIntoAir, kAID_RSFSIntoSpinBS, kAID_RSFSIntoSpinFS, kAID_RSFSIntoFlipBwd, kAID_RSFSIntoFlipFwd,
        kAID_AirCycle, kAID_ChangeFakieAir, kAID_SpinBSCycle, kAID_SpinFSCycle, kAID_FlipBwdCycle,
        kAID_FlipFwdCycle, kAID_MistyBSCycle, kAID_MistyFSCycle, kAID_RodeoBSCycle, kAID_RodeoFSCycle,
        kAID_IntoAirAdjL, kAID_IntoAirAdjFwdL, kAID_IntoAirAdjFwd, kAID_IntoAirAdjFwdR, kAID_IntoAirAdjR,
        kAID_IntoAirAdjBwdR, kAID_IntoAirAdjBwd, kAID_IntoAirAdjBwdL, kAID_OutOfAir, kAID_OutOfSpinBS,
        kAID_OutOfSpinFS, kAID_OutOfFlipBwd, kAID_OutOfFlipFwd, kAID_OutOfMistyBS, kAID_OutOfMistyFS,
        kAID_OutOfRodeoBS, kAID_OutOfRodeoFS, kAID_ReactNegative, kAID_ReactNegative, kAID_ReactNegative, kAID_ReactNegative,
        kAID_ReactNegative, kAID_ReactPositive, kAID_ReactPositive, kAID_ReactPositive, kAID_ReactPositive, kAID_ReactPositive,
        kAID_HeadCheckTS, kAID_HeadCheckHS, kAID_TauntBwd, kAID_TauntBwd, kAID_TauntBwd, kAID_TauntBwd,
        kAID_TauntTS, kAID_TauntTS, kAID_TauntTS, kAID_TauntTS, kAID_TauntHS, kAID_TauntHS,
        kAID_TauntHS, kAID_TauntHS, kAID_Block, kAID_PunchTS, kAID_PunchHS, kAID_BlockCycle,
        kAID_PunchTSCycle, kAID_PunchHSCycle, kAID_WH_GrndFromLeft2RollRight, kAID_WH_GrndFromRight2RollLeft,
        kAID_WH_GrndFromBack2RollFwd, kAID_WH_GrndFromBack2FwdFaceDown, kAID_WH_GrndFromFrontLow2CartFwd,
        kAID_WH_GrndFromFront2CartBwd, kAID_WH_GrndFromFront2FwdFaceUp, kAID_WH_GrndFromFront2BwdFaceUp,
        kAID_WH_GrndFromFront2RollBwd, kAID_WH_GrndFromFront2BwdFaceDown, kAID_WH_AirFromLeft2RollRight,
        kAID_WH_AirFromRight2RollLeft, kAID_WH_AirFromBack2RollFwd, kAID_WH_AirFromBack2FwdFaceDown,
        kAID_WH_AirFromFrontLow2CartFwd, kAID_WH_AirFromFront2BwdFaceUp, kAID_WH_AirFromFront2BwdFaceDown,
        kAID_WH_AirFromFront2RollBwd, kAID_WH_AirFromFront2CartBwd, kAID_WH_AirFromFront2FwdFaceUp,
        kAID_WH_LandTiltFwd2FwdFaceDown, kAID_WH_LandTiltBwd2BwdFaceDown, kAID_WH_LandOnHead2RollFwd,
        kAID_WH_LandOnFeet2CartFwd, kAID_WH_LandOnFeet2BwdFaceUp, kAID_WH_LandOnFeet2FwdFaceDown,
        kAID_WH_LandOnFace2FwdFaceDown, kAID_WH_LandOnBack2FwdFaceUp, kAID_WH_LandOnLeft2RollLeft,
        kAID_WH_LandOnRight2RollRight, kAID_WH_NoseFwd2FwdFaceDown, kAID_WH_TailBwd2FwdFaceUp,
        kAID_WH_LB_FromFront2FwdFaceDown, kAID_WH_NB_LandOnFace2FwdFaceDown, kAID_WG_RollRight,
        kAID_WG_RollLeft, kAID_WG_RollFwd, kAID_WG_RollBwd, kAID_WG_CartFwd, kAID_WG_CartBwd,
        kAID_WG_FwdFaceDown, kAID_WG_BwdFaceDown, kAID_WG_FwdFaceUp, kAID_WG_BwdFaceUp, kAID_WG_NB_FwdFaceDown,
        kAID_WGI_FwdFaceDown, kAID_WGI_BwdFaceDown, kAID_WGI_FwdFaceUp, kAID_WGI_BwdFaceUp,
        kAID_WGI_NB_FwdFaceDown, kAID_WA_RollRight, kAID_WA_RollLeft, kAID_WA_RollFwd, kAID_WA_RollBwd,
        kAID_WA_CartFwd, kAID_WA_CartBwd, kAID_WA_FwdFaceDown, kAID_WA_BwdFaceDown, kAID_WA_FwdFaceUp,
        kAID_WA_BwdFaceUp, kAID_WA_NB_FwdFaceDown, kAID_WGR_FromRollRight, kAID_WGR_FromRollLeft,
        kAID_WGR_FromRollFwd, kAID_WGR_FromRollBwd, kAID_WGR_FromCartFwd, kAID_WGR_FromCartBwd,
        kAID_WGR_FromFwdFaceDown, kAID_WGR_FromBwdFaceDown, kAID_WGR_FromFwdFaceUp, kAID_WGR_FromBwdFaceUp,
        kAID_WAR_FromRollRight, kAID_WAR_FromRollLeft, kAID_WAR_FromRollFwd, kAID_WAR_FromRollBwd,
        kAID_WAR_FromCartFwd, kAID_WAR_FromCartBwd, kAID_WAR_FromFwdFaceDown, kAID_WAR_FromBwdFaceDown,
        kAID_WAR_FromFwdFaceUp, kAID_WAR_FromBwdFaceUp, kAID_WS_NB_FwdFaceDown, kAID_WS_FwdFaceDown,
        411, 412, 413, 414, 415, 416,
        417, 418, 419, 420, 421, 422,
        423, 424, 425, 426, 427, 428,
        429, 430, 431, 434, 434, 434,
        434, 434, 434, 434, 434, 434,
        434, 436, 435, 435, 435, 435,
        435, 435, 435, 435, 435, 435,
    } };
    for (int i = 0; i < kAID_Num; i++) {
        AIDProbVarIndex[i].NumVar = 0;
    }
    int anim = kAID_Invalid;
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
tGameAnimDataID cAIAnimEventMap::mapAIDToGAD(tAIAnimID anid, unsigned int filterMask) const
{
    int vStart = AIDProbVarIndex[anid].StartIndex;
    int num = AIDProbVarIndex[anid].NumVar;
    if (num == 1) {
        return AnimProbVar[vStart].GAD;
    }
    int end = vStart + num;
    int total = 0;
    for (int i = vStart; i < end; i++) {
        if ((AnimProbVar[i].FilterMask & filterMask) == filterMask) {
            total += AnimProbVar[i].ChooseProb;
        }
    }
    int pick = _AIrand() % total;
    for (int i = vStart; i < end; i++) {
        if ((AnimProbVar[i].FilterMask & filterMask) == filterMask) {
            pick -= AnimProbVar[i].ChooseProb;
            if (pick <= 0) {
                return AnimProbVar[i].GAD;
            }
        }
    }
    return AnimProbVar[end - 1].GAD;
}
#endif

INCLUDE_ASM("animation/rideranimbase", getAnimName__15cAIAnimEventMap9tAIAnimID);
#ifdef SKIP_ASM
// A global, not a literal: animation/gameanimmap's cGameAnimMap::getAnimName returns it too.
const char D_0048A4C0[] = "--error--";

const char* cAIAnimEventMap::getAnimName(tAIAnimID anim)
{
    return D_0048A4C0;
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
extern const char* kRiderSequencerNames[kSEQR_Num]; // the sequencers' names

const char* cRiderAnimBase::getAIAnimSequencerName(tAIAnimID anim) const
{
    tAIAnimSequencerID sequencer = cAIAnimEventMap::getSequencerID(anim);
    return kRiderSequencerNames[sequencer];
}
#endif

INCLUDE_ASM("animation/rideranimbase", getAIAnimName__C14cRiderAnimBase9tAIAnimID);
#ifdef SKIP_ASM
const char* cRiderAnimBase::getAIAnimName(tAIAnimID anim) const
{
    return cAIAnimEventMap::getAnimName(anim);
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
tAIAnimCategoryID cRiderAnimBase::getCurrentAnimCategory(tAIAnimSequencerID sid) const
{
    if (CurrentAnimID[sid] == kAID_Invalid) {
        return kANCAT_None;
    }
    return cAIAnimEventMap::getCategory(CurrentAnimID[sid]);
}
#endif

INCLUDE_ASM("animation/rideranimbase", getCurrentAnimSequence__14cRiderAnimBase18tAIAnimSequencerID);
#ifdef SKIP_ASM
// The newest sequence playing on one of the rider's sequencers.
cAnimSequence* cRiderAnimBase::getCurrentAnimSequence(tAIAnimSequencerID sid)
{
    return Sequencer[sid].getSequence(0);
}
#endif

INCLUDE_ASM("animation/rideranimbase", changeHeadingOffset__14cRiderAnimBasef);
#ifdef SKIP_ASM
// Turns the orientation offset about the vertical axis.
void cRiderAnimBase::changeHeadingOffset(float angle)
{
    tPose offset;
    offset.P = t4Vector::Origin;
    tquat rotation;
    rotation.setAxisAngle(t4Vector::ZAxis, -angle);
    offset.Q = rotation;
    changeOrientationOffset(offset);
}
#endif

INCLUDE_ASM("animation/rideranimbase", changeOrientationOffset__14cRiderAnimBaseRC5tPose);
#ifdef SKIP_ASM
// Applies offset on top of the orientation offset of every playing sequence.
void cRiderAnimBase::changeOrientationOffset(const tPose& delta)
{
    for (int i = 0; i < kSEQR_Num; i++) {
        int j = 0;
        if (j < Sequencer[i].NumPlaying) {
            do {
                cAnimSequence* current = Sequencer[i].getSequence(j);
                cAnimSequence* result = Sequencer[i].getSequence(j);
                result->OrientationOffset = delta * current->OrientationOffset;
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
void cRiderAnimBase::blendOutAll(tAIAnimSequencerID sid, float blendOut)
{
    Sequencer[sid].removeAllEndTriggers(0x3F);
    Sequencer[sid].fadeOutAndExpireAll(blendOut);
    CurrentAnimID[sid] = kAID_Invalid;
}
#endif

INCLUDE_ASM("animation/rideranimbase", onInput__14cRiderAnimBaseP14cAnimSequencer9tAIAnimIDG7tAnimIDbfi);
#ifdef SKIP_ASM
// Starts anim on sequencer, tagging it from the animation file and cross-fading from what was playing. A
// matching sequence still fading out hands its sub-animations and weight to the new one.
tAIAnimID cRiderAnimBase::onInput(cAnimSequencer* pSeqr, tAIAnimID anid, tAnimID animid, bool isDupSeqAllowed,
                                  float blendIn, int priority)
{
    if (blendIn == 0.0f) {
        pSeqr->expireAll();
    }
    cAnimSequence* seq;
    if (cAIAnimEventMap::getUpdateRule(anid) == 2) {
        seq = pSeqr->playAndLoop(anid, animid, 0.0f);
    } else {
        seq = pSeqr->playAndHold(anid, animid, 0.0f);
        if (cAIAnimEventMap::getUpdateRule(anid) == 0 || cAIAnimEventMap::getExpireRule(anid) != 0) {
            seq->addEndTrigger(63);
        }
    }
    seq->IsFlipped = IsFlipped;
    seq->OrientationOffset = OrientationOffset;
    seq->Mask = GraftingMask;
    seq->TimeScale = FrameRateFactor;
    seq->setWeight(1.0f);
    seq->EndFadeTime = cAIAnimEventMap::getBlendOutTime(anid);
    seq->Priority = priority;
    int numTags = cAnimDataBase::getAnimDataBase()->getNumTags(animid);
    for (int i = 0; i < numTags; i++) {
        seq->addTrigger(cAnimDataBase::getAnimDataBase()->getTagTime(animid, i), i);
    }
    if (pSeqr->NumPlaying == 1) {
        float emptyBlendIn = cAIAnimEventMap::getEmptySeqrBlendInTime(anid);
        if (emptyBlendIn != 0.0f) {
            seq->setWeight(0.0f);
            seq->fadeWeight(1.0f, emptyBlendIn);
        }
    } else if (blendIn != 0.0f) {
        cAnimSequence* match = 0;
        for (int i = 1; i < pSeqr->NumPlaying; i++) {
            cAnimSequence* old = pSeqr->getSequence(i);
            old->removeEndTrigger(63);
            old->fadeOutAndExpire(blendIn);
            int rule = cAIAnimEventMap::getUpdateRule(anid);
            bool replaceable =
                old->SubAnims[0].AnimID == seq->SubAnims[0].AnimID || (rule != 0 && rule != 2 && rule != 1);
            if (replaceable) {
                if (old->SequenceID == seq->SequenceID && old->Mask == seq->Mask
                    && old->IsFlipped == seq->IsFlipped
                    && old->OrientationOffset == seq->OrientationOffset) {
                    match = old;
                }
            }
        }
        if (match != 0 && !isDupSeqAllowed) {
            for (int j = 0; j < 3; j++) {
                if (match->SubAnims[j].IsActive) {
                    seq->setSubAnim(j, match->SubAnims[j].AnimID);
                    seq->setSubAnimTime(j, match->SubAnims[j].Time);
                    seq->setSubAnimWeight(j, match->SubAnims[j].Weight);
                }
            }
            seq->setWeight(match->CurrentWeight);
            if (match->CurrentWeight < 1.0f) {
                seq->fadeWeight(1.0f, blendIn * (1.0f - match->CurrentWeight));
            }
            pSeqr->expire(match);
        } else {
            seq->setWeight(0.0f);
            seq->fadeWeight(1.0f, blendIn);
        }
    }
    return anid;
}
#endif

INCLUDE_ASM("animation/rideranimbase", updateAnimation__14cRiderAnimBasefb);
#ifdef SKIP_ASM
void cRiderAnimBase::updateAnimation(float timescale, bool animMinParts)
{
    for (int i = 0; i < kSEQR_Num; i++) {
        cAnimSequence* sequence = Sequencer[i].getSequence(0);
        while (sequence) {
            // Read first: the rule may expire the sequence.
            cAnimSequence* next = sequence->Next;
            updateRule(&Sequencer[i], sequence, timescale);
            sequence = next;
        }
    }
    setupAnimation(animMinParts);
}
#endif

INCLUDE_ASM("animation/rideranimbase", expireAnimation__14cRiderAnimBase);
#ifdef SKIP_ASM
// A finished sequence and the sequencer that plays it.
struct tExpiredSequence {
    cAnimSequence* Sequence;
    cAnimSequencer* Sequencer;
};

void cRiderAnimBase::expireAnimation()
{
    int numExpired = 0;
    tExpiredSequence expired[32];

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
void cRiderAnimBase::setupAnimation(bool animMinParts)
{
    int numFrames = 0;
    tAnimBlendFrame frames[64];
    for (int i = 0; i < kSEQR_Num; i++) {
        numFrames += Sequencer[i].getAnimBlendFrames(&frames[numFrames], 64 - numFrames);
    }
    AnimModel->blend(numFrames, frames, animMinParts);
}
#endif

INCLUDE_ASM("animation/rideranimbase", getAIAnimFrame__14cRiderAnimBase9tAIAnimIDfG7tAnimID);
#ifdef SKIP_ASM
tAnimBlendFrame cRiderAnimBase::getAIAnimFrame(tAIAnimID anid, float startFrameTime, tAnimID animid)
{
    tAnimBlendFrame frames[64];
    cAnimSequencer sequencer;
    sequencer.init();
    if (reinterpret_cast<unsigned int&>(animid) == reinterpret_cast<unsigned int&>(kAnimIDInvalid)) {
        tGameAnimDataID data = mapAIDToGAD(anid);
        animid = cGameAnimMap::TheGameAnimMap->getMap(data);
    }
    onInput(&sequencer, anid, animid, true, 0.0f, 0);
    sequencer.getSequence(0)->setSubAnimTime(0, startFrameTime);
    sequencer.getAnimBlendFrames(frames, 64);
    sequencer.expireAll();
    return frames[0];
}
#endif

INCLUDE_ASM("animation/rideranimbase", getAIAnimDuration__C14cRiderAnimBase9tAIAnimID);
#ifdef SKIP_ASM
float cRiderAnimBase::getAIAnimDuration(tAIAnimID aid) const
{
    tGameAnimDataID id = mapAIDToGAD(aid);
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
float cRiderAnimBase::getAIAnimEventTime(tAIAnimID aid, int eventID) const
{
    tGameAnimDataID id = mapAIDToGAD(aid);
    if (id == kGAD_Invalid) {
        return 0.0f;
    }
    tAnimID animID = cGameAnimMap::TheGameAnimMap->getMap(id);
    float time;
    if (eventID < cAnimDataBase::TheAnimDataBase->getNumTags(animID)) {
        time = cAnimDataBase::TheAnimDataBase->getTagTime(animID, eventID);
    } else {
        time = -1.0f;
    }
    return time;
}
#endif

INCLUDE_ASM("animation/rideranimbase", play__14cRiderAnimBase9tAIAnimIDbf);
#ifdef SKIP_ASM
// Each sequencer's priority (see docs/unnamed_symbols.md).
extern const int kSequencerPriority[];

// Plays anim on its own sequencer; a negative blend time takes the animation's own.
tAIAnimID cRiderAnimBase::play(tAIAnimID anid, bool isDupSeqAllowed, float blendIn)
{
    tGameAnimDataID data = mapAIDToGAD(anid);
    if (data == kGAD_Invalid) {
        return kAID_Invalid;
    }
    if (blendIn < 0.0f) {
        blendIn = cAIAnimEventMap::getBlendInTime(anid);
    }
    tAnimID animID = cGameAnimMap::TheGameAnimMap->getMap(data);
    tAIAnimSequencerID sequencer = cAIAnimEventMap::getSequencerID(anid);
    CurrentAnimID[sequencer] =
        onInput(&Sequencer[sequencer], anid, animID, isDupSeqAllowed, blendIn, kSequencerPriority[sequencer]);
    return CurrentAnimID[sequencer];
}
#endif

INCLUDE_ASM("animation/rideranimbase", playFromAnimID__14cRiderAnimBase9tAIAnimIDG7tAnimIDf);
#ifdef SKIP_ASM
// Plays a particular animation under an AI anim ID. A negative blendIn uses the anim's own blend-in time.
void cRiderAnimBase::playFromAnimID(tAIAnimID anid, tAnimID animid, float blendIn)
{
    tAIAnimSequencerID sequencer = cAIAnimEventMap::getSequencerID(anid);
    if (blendIn < 0.0f) {
        blendIn = cAIAnimEventMap::getBlendInTime(anid);
    }
    CurrentAnimID[sequencer] = onInput(&Sequencer[sequencer], anid, animid, true, blendIn, kSequencerPriority[sequencer]);
}
#endif

INCLUDE_RODATA("animation/rideranimbase", D_00489D60);

INCLUDE_RODATA("animation/rideranimbase", D_0048A4C0);

INCLUDE_RODATA("animation/rideranimbase", D_0048A4D0);

INCLUDE_RODATA("animation/rideranimbase", D_0048A4E0);

INCLUDE_ASM("animation/rideranimbase", getCurrentAnimID__C14cRiderAnimBase18tAIAnimSequencerID);
#ifdef SKIP_ASM
tAIAnimID cRiderAnimBase::getCurrentAnimID(tAIAnimSequencerID sid) const
{
    return CurrentAnimID[sid];
}
#endif

INCLUDE_ASM("animation/rideranimbase", getCurrentAnimFramePercent__C14cRiderAnimBase18tAIAnimSequencerID);
#ifdef SKIP_ASM
float cRiderAnimBase::getCurrentAnimFramePercent(tAIAnimSequencerID sid) const
{
    cAnimSequence* pSeq = Sequencer[sid].getSequence(0);
    return pSeq->getTime(0) / pSeq->getTotalTime(0);
}
#endif

INCLUDE_ASM("animation/rideranimbase", isCurrentAnimEndFlag__C14cRiderAnimBase18tAIAnimSequencerID);
#ifdef SKIP_ASM
bool cRiderAnimBase::isCurrentAnimEndFlag(tAIAnimSequencerID sid) const
{
    return Sequencer[sid].getSequence(0)->isEndEventSet();
}
#endif

INCLUDE_ASM("animation/rideranimbase", playInto__14cRiderAnimBaseP14cAnimSequencerP13cAnimSequence9tAIAnimID);
#ifdef SKIP_ASM
// Replaces the sequence with anim, which takes over its weight and any fade still running.
tAIAnimID cRiderAnimBase::playInto(cAnimSequencer* pSeqr, cAnimSequence* pSeq, tAIAnimID intoAnim)
{
    float currentWeight = pSeq->CurrentWeight;
    float targetWeight = pSeq->TargetWeight;
    float weightTimer = pSeq->WeightTimer;
    pSeqr->expire(pSeq);
    play(intoAnim, false, -1.0f);
    cAnimSequence* next = pSeqr->getSequence(0);
    next->TargetWeight = currentWeight;
    next->CurrentWeight = currentWeight;
    if (weightTimer != 0.0f) {
        next->fadeWeight(targetWeight, weightTimer);
    }
    return intoAnim;
}
#endif

INCLUDE_ASM("animation/rideranimbase", playBlendIn__14cRiderAnimBaseP14cAnimSequencerP13cAnimSequence9tAIAnimID);
#ifdef SKIP_ASM
tAIAnimID cRiderAnimBase::playBlendIn(cAnimSequencer* pSeqr, cAnimSequence* pSeq, tAIAnimID intoAnim)
{
    pSeq->clearEvent(63);
    return play(intoAnim, false, -1.0f);
}
#endif

#ifdef SKIP_ASM
const char* kRiderSequencerNames[kSEQR_Num] = {
    "GraftCycle", "Graft", "Body", "HeadRel2nd", "TorsoRel2nd", "LegsRel2nd",
};
#else
// The asm build already has the four long names in D_0048A4E0 ("Sequencers" and then these), included above;
// literals would put them in .rodata a second time (the PAL asm build links this object).
extern char D_0048A4E0[];
const char* kRiderSequencerNames[kSEQR_Num] = {
    D_0048A4E0 + 0x10, "Graft", "Body", D_0048A4E0 + 0x20, D_0048A4E0 + 0x30, D_0048A4E0 + 0x40,
};
#endif
