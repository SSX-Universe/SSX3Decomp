#include "common.h"
#include "visualfx/boltonfxinterface.h"
#include "visualfx/attachedemitterfx.h"

INCLUDE_ASM("visualfx/boltonfx", __18tUnknownBoltOnSlot);
#ifdef SKIP_ASM
tUnknownBoltOnSlot::tUnknownBoltOnSlot()
{
    mEmitterSlot = -1;
}
#endif

INCLUDE_ASM("visualfx/boltonfx", __18cBoltOnFXInterfaceP6cRiderP18cAttachedEmitterFX);
#ifdef SKIP_ASM
cBoltOnFXInterface::cBoltOnFXInterface(cRider* rider, cAttachedEmitterFX* emitters)
    : Unknown00(1), mRider(rider), mFERider(0), mEmitters(emitters)
{
    func_002ECAF0();
}
#endif

INCLUDE_ASM("visualfx/boltonfx", __18cBoltOnFXInterfaceP8cFERiderP18cAttachedEmitterFX);
#ifdef SKIP_ASM
cBoltOnFXInterface::cBoltOnFXInterface(cFERider* rider, cAttachedEmitterFX* emitters)
    : Unknown00(1), mRider(0), mFERider(rider), mEmitters(emitters)
{
    func_002ECAF0();
}
#endif

INCLUDE_ASM("visualfx/boltonfx", func_002ECAF0__18cBoltOnFXInterface);
#ifdef SKIP_ASM
void cBoltOnFXInterface::func_002ECAF0()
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
            mEmitters->func_002F2218(mSlots[i].mEmitterSlot);
            mSlots[i].mEmitterSlot = -1;
        }
    }
}
#endif

INCLUDE_ASM("visualfx/boltonfx", func_002ECBC0__18cBoltOnFXInterfaceii);
#ifdef SKIP_ASM
int cBoltOnFXInterface::func_002ECBC0(int type, int unknown)
{
    for (int i = 0; i < 15; i++) {
        if (mSlots[i].mEmitterSlot != -1 && mSlots[i].Unknown4 == unknown && mSlots[i].mType == type) {
            return i;
        }
    }
    return func_002ECC28(type, unknown);
}
#endif

INCLUDE_ASM("visualfx/boltonfx", func_002ECC28__18cBoltOnFXInterfaceii);
#ifdef SKIP_ASM
int cBoltOnFXInterface::func_002ECC28(int type, int unknown)
{
    for (int i = 0; i < 15; i++) {
        if (mSlots[i].mEmitterSlot == -1) {
            mSlots[i].mEmitterSlot = mEmitters->func_002F2130(type, unknown);
            mSlots[i].Unknown4 = unknown;
            mSlots[i].mType = type;
            return i;
        }
    }
    return 0;
}
#endif

