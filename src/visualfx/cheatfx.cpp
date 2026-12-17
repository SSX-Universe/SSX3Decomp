#include "common.h"
#include "visualfx/cheatfx.h"
#include <string.h>
#include "main/ssxapp.h"
#include "be/be.h"
#include "be/beintnetwork.h"
#include "replay/frameptr.h"


// File name from the prototype builds' file list (src/readme.md); the range is cCheatFX's methods
// (the PSP has eleven, from the constructor to resetStates). See docs/notes/unconfirmed_file_names.md.

// The count the cheat input must reach at each of its nine steps (see cCheatFX::updateState).
char cCheatFX::m_cheatStateEnterCounts[9] = { 5, 1, 0, 4, 1, 0, 3, 1, 0 };

int cCheatFX::m_resetStates = 0;

INCLUDE_ASM("visualfx/cheatfx", __8cCheatFXi);
#ifdef SKIP_ASM
cCheatFX::cCheatFX()
{
    resetStates();
}
#endif

INCLUDE_ASM("visualfx/cheatfx", _$_8cCheatFX);
#ifdef SKIP_ASM
cCheatFX::~cCheatFX()
{
}
#endif

INCLUDE_ASM("visualfx/cheatfx", reset__8cCheatFX);
#ifdef SKIP_ASM
void cCheatFX::reset() {}
#endif

INCLUDE_ASM("visualfx/cheatfx", resetStates__8cCheatFX);
#ifdef SKIP_ASM
void cCheatFX::resetStates()
{
    memset(&m_cheatState, 0, sizeof(m_cheatState));
}
#endif

INCLUDE_ASM("visualfx/cheatfx", update__8cCheatFX);
#ifdef SKIP_ASM
void cCheatFX::update()
{
    if (isComputer()) {
        return;
    }
    if (m_resetStates >= 2) {
        resetStates();
        m_resetStates--;
    }
    updateState();
    if (static_cast<cBENetworkInterface*>(SSXApp->getBE()->getInterface(kInt_Network))->getIsNetworkGame()) {
        m_cheatState.m_state = 0;
    }
    if (m_cheatState.m_state == 1) {
        UberState = eUS_UltraUber;
        mAllowNaturalAir = (static_cast<unsigned char>(m_cheatState.m_misc) >> 1) & 1;
        BoostPowerBar = 1.0f;
        UberStateSec = 60.0f;
        TrickBoostSec = 60.0f;
        SpeedBoostSec = 60.0f;
        mBoostMode = kBOOST_Unlimited;
    } else {
        mAllowNaturalAir = 1;
        if (UberState == eUS_UltraUber) {
            UberState = eUS_None;
            BoostPowerBar = 0.0f;
            UberStateSec = 0.0f;
            TrickBoostSec = 0.0f;
            SpeedBoostSec = 0.0f;
            mBoostMode = kBOOST_Normal;
        }
    }
    if (UberState == eUS_UltraUber && BoostWarp > 0.0f) {
        float speed = ~Velocity;
        if (speed < mMinUltraBoostVelocity && speed != 0.0f) {
            Velocity = !Velocity;
            Velocity *= mMinUltraBoostVelocity * mUltraBoostAccelerationRate + speed * (1.0f - mUltraBoostAccelerationRate);
            speed = ~Velocity;
        }
        if (mUltraTightTurningRate != 0.0f) {
            if (~SlipDir > 0.001f && ~Velocity > 0.0001f) {
                Velocity = !SlipDir * (speed * mUltraTightTurningRate)
                           + !Velocity * (speed * (1.0f - mUltraTightTurningRate));
                if (Velocity.Vector.X < 0.0f && Velocity.Vector.X >= 0.0f) {
                    Velocity = t4Vector::Origin;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("visualfx/cheatfx", render__8cCheatFX);
#ifdef SKIP_ASM
void cCheatFX::render() {}
#endif

INCLUDE_ASM("visualfx/cheatfx", updateState__8cCheatFX);
#ifdef SKIP_ASM
void cCheatFX::updateState()
{
    int input = getInput();
    clearInput();
    if (!input) {
        m_cheatState.m_misc &= ~1;
        return;
    }
    if (m_cheatState.m_misc & 1) {
        return;
    }
    m_cheatState.m_misc |= 1;
    switch (m_cheatState.m_state) {
    case -1:
        if (input & 0x40) {
            m_cheatState.m_state = 0;
            m_cheatState.m_count = 0;
            m_cheatState.m_index = 0;
            m_cheatState.m_misc = 0;
        }
        break;
    case 0:
        if (input & 0x10) {
            m_cheatState.m_count++;
        } else if (input & 0x20) {
            if (m_cheatState.m_count == m_cheatStateEnterCounts[m_cheatState.m_index]) {
                m_cheatState.m_count = 0;
                m_cheatState.m_index++;
                if (static_cast<unsigned char>(m_cheatState.m_index) == 9) {
                    m_cheatState.m_state = 1;
                    m_cheatState.m_count = 0;
                    m_cheatState.m_index = 0;
                }
            } else {
                m_cheatState.m_state = -1;
            }
        }
        break;
    case 1:
        if (input == 0x60) {
            m_resetStates = 8;
        } else if (input & 0x40) {
            m_cheatState.m_misc ^= 2;
        }
        break;
    }
}
#endif

INCLUDE_ASM("visualfx/cheatfx", writeToReplayFrame__8cCheatFXP15cReplayFramePtr);
#ifdef SKIP_ASM
void cCheatFX::writeToReplayFrame(cReplayFramePtr* data)
{
    data->write(reinterpret_cast<const char*>(&m_cheatState), sizeof(m_cheatState));
}
#endif

INCLUDE_ASM("visualfx/cheatfx", readFromReplayFrame__8cCheatFXP15cReplayFramePtr);
#ifdef SKIP_ASM
void cCheatFX::readFromReplayFrame(cReplayFramePtr* data)
{
    data->read(reinterpret_cast<char*>(&m_cheatState), sizeof(m_cheatState));
}
#endif

INCLUDE_ASM("visualfx/cheatfx", setCheatInput__8cCheatFXi);
#ifdef SKIP_ASM
void cCheatFX::setCheatInput(int flag)
{
    switch (flag) {
    case 0:
        m_cheatState.m_misc |= 0x10;
        break;
    case 1:
        m_cheatState.m_misc |= 0x20;
        break;
    case 2:
        m_cheatState.m_misc |= 0x40;
        break;
    }
}
#endif

INCLUDE_ASM("visualfx/cheatfx", clearInput__8cCheatFX);
#ifdef SKIP_ASM
void cCheatFX::clearInput()
{
    m_cheatState.m_misc &= ~0x70;
}
#endif

INCLUDE_ASM("visualfx/cheatfx", getInput__8cCheatFX);
#ifdef SKIP_ASM
int cCheatFX::getInput()
{
    return m_cheatState.m_misc & 0x70;
}
#endif

INCLUDE_ASM("visualfx/cheatfx", func_002F6B48__Fie);
#ifdef SKIP_ASM
int func_002F6B48(int value, ...)
{
    return value;
}
#endif
