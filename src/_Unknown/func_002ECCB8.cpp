#include "common.h"

INCLUDE_ASM("_Unknown/func_002ECCB8", func_002ECCB8__18cBoltOnFXInterface);
#ifdef SKIP_ASM
#include "visualfx/boltonfxinterface.h"
#include "visualfx/attachedemitterfx.h"
#include "be/beintbolt.h"
#include "be/bedbbolt.h"
#include "be/belibrary.h"
#include "ai/rider.h"
#include "ai/rideranim.h"
#include "main/ssxapp.h"
#include "fe/fereal.h"
#include "ui/uiengine.h"
#include "ui/uistatestack.h"
#include "ui/uistate.h"

cBEInterface* func_0014ABE0();

void cBoltOnFXInterface::func_002ECCB8()
{
    int used[15];
    for (int z = 14; z >= 0; z--) {
        used[z] = 0;
    }
    cBEBoltInterface* bolts = static_cast<cBEBoltInterface*>(func_0014ABE0());
    cBEProfileLib* career = 0;
    int charID = -1;
    if (mRider) {
        career = bolts->func_0014AD50(mRider->getAIIndex());
        charID = mRider->getCheatIdentity();
        if (charID < 10) {
            charID = mRider->getIdentity();
        }
    } else if (mFERider) {
        cUIState* state = SSXApp->getAptFE()->getUI()->getStateStack()->getCurrentState();
        career = bolts->func_0014AD28(state->getUserNum(), mFERider->mCharID);
        charID = mFERider->mCharID;
    }
    cUnknownBoltDB* db = cBEBoltInterface::func_0014BDB8();
    int count;
    tUnknownBoltOnSlot* slots = mSlots;
    count = db->func_0014D988(charID);
    tUnknownCharBolt* bolt = db->func_0014D998(charID);
    for (int i = 0; i < count; i++, bolt++) {
        int kind = bolt->Unknown11;
        if (kind == -1) {
            continue;
        }
        tBEProfileSlot* slot = career->findSlot(bolt->BoltID);
        if (charID < 10 && !(slot->Unknown2 & 0x10)) {
            continue;
        }
        for (int j = 0; j < 2; j++) {
            int item = bolt->Unknown12[j];
            if (item == -1) {
                continue;
            }
            if (kind >= 50) {
                used[func_002ECBC0(kind - 50, item)] = 1;
                used[func_002ECBC0(kind - 49, item)] = 1;
            } else {
                used[func_002ECBC0(kind, item)] = 1;
            }
        }
    }
    for (int k = 0; k < 15; k++) {
        if (slots[k].mEmitterSlot != -1 && !used[k]) {
            mEmitters->func_002F2218(slots[k].mEmitterSlot);
            slots[k].mEmitterSlot = -1;
        }
    }
    Unknown00 = 0;
}
#endif
