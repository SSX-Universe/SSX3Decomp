#ifndef AI_CONTROL_PREWINDCONTROL_H
#define AI_CONTROL_PREWINDCONTROL_H

#include "common.h"
#include "ai/riderstates.h"
#include "ai/rider.h"
#include "ai/rideranim.h"

struct tPrewindCmd;

// One of cRiderHandler's control states (PSP name). Like every motion and control class it derives from cRider
// virtually; its pointer to the shared cRider comes after its own state. Size 0x10 on the PS2 (without cRider).
class cPrewindControl : virtual public cRider {
public:
    void update(const tPrewindCmd& cmd);
    void gainFocus(eControlState prev);
    // Picks the prewind animation from the table (the PSP setupPrewind takes no argument).
    void setupPrewind(const tAIAnimID* animTable);
    void loseFocus(eControlState next);
    float getFlipSpinInputAng(bool& noInput) const;
};

#endif /* AI_CONTROL_PREWINDCONTROL_H */
