#include "common.h"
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

INCLUDE_ASM("visualfx/boltonfx", __11tBoltOnSlot);
#ifdef SKIP_ASM
tBoltOnSlot::tBoltOnSlot()
{
    mEmitterSlot = -1;
}
#endif

INCLUDE_ASM("visualfx/boltonfx", __18cBoltOnFXInterfaceP6cRiderP18cAttachedEmitterFX);
#ifdef SKIP_ASM
cBoltOnFXInterface::cBoltOnFXInterface(cRider* rider, cAttachedEmitterFX* emitters)
    : mBoltOnsUpdated(1), mRider(rider), mFERider(0), mAttachedEmitterFX(emitters)
{
    resetSlots();
}
#endif

INCLUDE_ASM("visualfx/boltonfx", __18cBoltOnFXInterfaceP8cFERiderP18cAttachedEmitterFX);
#ifdef SKIP_ASM
cBoltOnFXInterface::cBoltOnFXInterface(cFERider* rider, cAttachedEmitterFX* emitters)
    : mBoltOnsUpdated(1), mRider(0), mFERider(rider), mAttachedEmitterFX(emitters)
{
    resetSlots();
}
#endif

INCLUDE_ASM("visualfx/boltonfx", resetSlots__18cBoltOnFXInterface);
#ifdef SKIP_ASM
void cBoltOnFXInterface::resetSlots()
{
    for (int i = 0; i < 15; i++) {
        mSlots[i].mEmitterSlot = -1;
    }
}
#endif

INCLUDE_ASM("visualfx/boltonfx", _$_18cBoltOnFXInterface);
#ifdef SKIP_ASM
cBoltOnFXInterface::~cBoltOnFXInterface()
{
    for (int i = 0; i < 15; i++) {
        if (mSlots[i].mEmitterSlot != -1) {
            mAttachedEmitterFX->removeEmitter(mSlots[i].mEmitterSlot);
            mSlots[i].mEmitterSlot = -1;
        }
    }
}
#endif

INCLUDE_ASM("visualfx/boltonfx", findSlot__18cBoltOnFXInterfaceii);
#ifdef SKIP_ASM
int cBoltOnFXInterface::findSlot(int type, int unknown)
{
    for (int i = 0; i < 15; i++) {
        if (mSlots[i].mEmitterSlot != -1 && mSlots[i].mBone == unknown && mSlots[i].mType == type) {
            return i;
        }
    }
    return addSlot(type, unknown);
}
#endif

INCLUDE_ASM("visualfx/boltonfx", addSlot__18cBoltOnFXInterfaceii);
#ifdef SKIP_ASM
int cBoltOnFXInterface::addSlot(int type, int unknown)
{
    for (int i = 0; i < 15; i++) {
        if (mSlots[i].mEmitterSlot == -1) {
            mSlots[i].mEmitterSlot = mAttachedEmitterFX->addEmitter(type, unknown);
            mSlots[i].mBone = unknown;
            mSlots[i].mType = type;
            return i;
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("visualfx/boltonfx", assignCharBolts__18cBoltOnFXInterface);
#ifdef SKIP_ASM

void cBoltOnFXInterface::assignCharBolts()
{
    int used[15];
    for (int z = 14; z >= 0; z--) {
        used[z] = 0;
    }
    cBEBoltInterface* bolts = cBEBoltInterface::getThis();
    cBEProfileLib* career = 0;
    int charID = -1;
    if (mRider) {
        career = bolts->getCareer(mRider->getAIIndex());
        charID = mRider->getCheatIdentity();
        if (charID < 10) {
            charID = mRider->getIdentity();
        }
    } else if (mFERider) {
        cUIState* state = SSXApp->getAptFE()->getUI()->getStateStack()->getCurrentState();
        career = bolts->getCareer(state->getUserNum(), mFERider->mCharID);
        charID = mFERider->mCharID;
    }
    cBEBoltDB* db = cBEBoltInterface::getBoltDB();
    int count;
    tBoltOnSlot* slots = mSlots;
    count = db->getNumCharBolts(charID);
    tCharBolt* bolt = db->getCharBolts(charID);
    for (int i = 0; i < count; i++, bolt++) {
        int kind = bolt->SpecialID;
        if (kind == -1) {
            continue;
        }
        tBEProfileSlot* slot = career->findSlot(bolt->BoltID);
        if (charID < 10 && !(slot->Flags & 0x10)) {
            continue;
        }
        for (int j = 0; j < 2; j++) {
            int item = bolt->SpecialIDs[j];
            if (item == -1) {
                continue;
            }
            if (kind >= 50) {
                used[findSlot(kind - 50, item)] = 1;
                used[findSlot(kind - 49, item)] = 1;
            } else {
                used[findSlot(kind, item)] = 1;
            }
        }
    }
    for (int k = 0; k < 15; k++) {
        if (slots[k].mEmitterSlot != -1 && !used[k]) {
            mAttachedEmitterFX->removeEmitter(slots[k].mEmitterSlot);
            slots[k].mEmitterSlot = -1;
        }
    }
    mBoltOnsUpdated = 0;
}
#endif

INCLUDE_ASM("visualfx/boltonfx", updateBoltOnFX__FPv);
#ifdef SKIP_ASM

// Calls assignCharBolts on the object when its first word is set.
void updateBoltOnFX(void* object)
{
    if (*(int*)object) {
        static_cast<cBoltOnFXInterface*>(object)->assignCharBolts();
    }
}
#endif
