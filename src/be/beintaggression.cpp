#include "common.h"
#include "be/beintaggression.h"
#include "bx/memman.h"
#include "be/belibrary.h"
#include "be/beintnewrace.h"
#include "replay/frameptr.h"

// Called when player one's rider gets angrier at a character (see docs/unnamed_symbols.md).
void func_001E2A08(int character, int tick);

INCLUDE_ASM("be/beintaggression", getThis__22cBEAggressionInterface);
#ifdef SKIP_ASM
cBEAggressionInterface* cBEAggressionInterface::getThis()
{
    if (instance == 0) {
        instance = new ("BEAggressionInt", 0, 0) cBEAggressionInterface;
        instance->bIsActive = false;
    }
    return instance;
}
#endif

INCLUDE_ASM("be/beintaggression", submit__22cBEAggressionInterface);
#ifdef SKIP_ASM
void cBEAggressionInterface::submit() {}
#endif

INCLUDE_ASM("be/beintaggression", discard__22cBEAggressionInterface);
#ifdef SKIP_ASM
void cBEAggressionInterface::discard() {}
#endif

INCLUDE_ASM("be/beintaggression", getState__22cBEAggressionInterfaceii);
#ifdef SKIP_ASM
// The aggression state of victim's character toward attacker's: always 2 for the race rival.
int cBEAggressionInterface::getState(int attacker, int victim)
{
    int profile = cBELibrary::getProfileIndex(victim);
    int attackerCharacter = cBELibrary::getCharacterID(attacker);
    int victimCharacter = cBELibrary::getCharacterID(victim);
    if (cBENewRaceInterface::getThis()->getRival() == attackerCharacter) {
        return 2;
    }
    return cBELibrary::profileLib[profile][victimCharacter].mAggression[attackerCharacter].aggState;
}
#endif

INCLUDE_ASM("be/beintaggression", getAggression__22cBEAggressionInterfaceii);
#ifdef SKIP_ASM
// How angry victim's character is at attacker's: always 3 for the race rival.
int cBEAggressionInterface::getAggression(int attacker, int victim)
{
    int profile = cBELibrary::getProfileIndex(victim);
    int attackerCharacter = cBELibrary::getCharacterID(attacker);
    int victimCharacter = cBELibrary::getCharacterID(victim);
    if (cBENewRaceInterface::getThis()->getRival() == attackerCharacter) {
        return 3;
    }
    return cBELibrary::profileLib[profile][victimCharacter].mAggression[attackerCharacter].aggLevel;
}
#endif

INCLUDE_ASM("be/beintaggression", applyAggression__22cBEAggressionInterfaceii15eBEAggBehaviors);
#ifdef SKIP_ASM
// Adds the hit's points to how the attacker's career feels about the victim: five points make a level,
// which the state limits.
void cBEAggressionInterface::applyAggression(int attacker, int victim, eBEAggBehaviors behavior)
{
    int profile = cBELibrary::getProfileIndex(attacker);
    int character = cBELibrary::getCharacterID(attacker);
    int other = cBELibrary::getCharacterID(victim);
    int level = cBELibrary::profileLib[profile][character].mAggression[other].aggLevel;
    int tick = cBELibrary::profileLib[profile][character].mAggression[other].tick;
    int points = 0;
    int state = cBELibrary::profileLib[profile][character].mAggression[other].aggState;
    switch (behavior) {
    case kAGG_MILDCONTACT:
        points = 1;
        break;
    case kAGG_MODCONTACT:
        points = 2;
        break;
    case kAGG_HARDCONTACT:
        points = 4;
        break;
    case kAGG_BERTUZZI:
        points = 6;
        break;
    }
    tick += points;
    int newLevel = tick / 5;
    int result = newLevel;
    if (level < result) {
        if (attacker == 0 && cBELibrary::raceDB.cGamePath == 0) {
            func_001E2A08(other, tick);
        }
        switch (state) {
        case 0:
            if (newLevel >= 3) {
                result = 2;
                tick = 10;
            }
            break;
        case 1:
            if (newLevel >= 4) {
                result = 2;
                tick = 10;
                state = 3;
            }
            break;
        case 2:
            if (newLevel <= 0) {
                result = 1;
                tick = 5;
            } else if (newLevel >= 4) {
                result = 3;
                tick = 15;
            }
            break;
        case 3:
            if (newLevel <= 0) {
                result = 1;
                tick = 5;
            } else if (newLevel >= 5) {
                result = 4;
                tick = 20;
            }
            break;
        }
    }
    cBELibrary::profileLib[profile][character].mAggression[other].tick = tick;
    cBELibrary::profileLib[profile][character].mAggression[other].aggLevel = result;
    cBELibrary::profileLib[profile][character].mAggression[other].aggState = state;
}
#endif

INCLUDE_ASM("be/beintaggression", regressAggression__22cBEAggressionInterface);
#ifdef SKIP_ASM
// Cools every rider's aggression toward each character by three points and recomputes the level, which the
// state limits.
void cBEAggressionInterface::regressAggression()
{
    for (int rider = 0; rider < cBELibrary::raceDB.iNumberRiders; rider++) {
        int profile = cBELibrary::getProfileIndex(rider);
        for (int other = 0; other < 10; other++) {
            int character = cBELibrary::getCharacterID(rider);
            int tick = cBELibrary::profileLib[profile][character].mAggression[other].tick - 3;
            int state = cBELibrary::profileLib[profile][character].mAggression[other].aggState;
            if (tick < 0) {
                tick = 0;
            }
            int level = tick / 5;
            if (cBELibrary::raceDB.cGamePath == 0) {
                func_001E2A08(other, tick);
            }
            switch (state) {
            case 0:
                if (level >= 3) {
                    level = 2;
                    tick = 10;
                }
                break;
            case 1:
                if (level >= 4) {
                    level = 2;
                    tick = 10;
                    state = 3;
                }
                break;
            case 2:
                if (level <= 0) {
                    level = 1;
                } else if (level >= 4) {
                    level = 3;
                    tick = 15;
                }
                break;
            case 3:
                if (level == 0) {
                    state = 1;
                    level = 3;
                    tick = 15;
                } else if (level >= 5) {
                    level = 4;
                    tick = 20;
                }
                break;
            }
            cBELibrary::profileLib[profile][character].mAggression[other].aggState = state;
            cBELibrary::profileLib[profile][character].mAggression[other].tick = tick;
            cBELibrary::profileLib[profile][character].mAggression[other].aggLevel = level;
        }
    }
}
#endif

INCLUDE_ASM("be/beintaggression", writeToReplayFrame__22cBEAggressionInterfaceP15cReplayFramePtr);
#ifdef SKIP_ASM
// Saves the rider count, then every rider's feelings toward each character.
void cBEAggressionInterface::writeToReplayFrame(cReplayFramePtr* frame)
{
    int numRiders = cBELibrary::raceDB.iNumberRiders;
    frame->write(reinterpret_cast<const char*>(&numRiders), sizeof(numRiders));
    for (int rider = 0; rider < numRiders; rider++) {
        int profile = cBELibrary::getProfileIndex(rider);
        for (int other = 0; other < 10; other++) {
            int character = cBELibrary::getCharacterID(rider);
            frame->write(reinterpret_cast<const char*>(&cBELibrary::profileLib[profile][character].mAggression[other]),
                         sizeof(tBERelationDB));
        }
    }
}
#endif

INCLUDE_ASM("be/beintaggression", readFromReplayFrame__22cBEAggressionInterfaceP15cReplayFramePtr);
#ifdef SKIP_ASM
// Loads what writeToReplayFrame saved.
void cBEAggressionInterface::readFromReplayFrame(cReplayFramePtr* frame)
{
    int numRiders;
    frame->read(reinterpret_cast<char*>(&numRiders), sizeof(numRiders));
    for (int rider = 0; rider < numRiders; rider++) {
        int profile = cBELibrary::getProfileIndex(rider);
        for (int other = 0; other < 10; other++) {
            int character = cBELibrary::getCharacterID(rider);
            frame->read(reinterpret_cast<char*>(&cBELibrary::profileLib[profile][character].mAggression[other]),
                        sizeof(tBERelationDB));
        }
    }
}
#endif

INCLUDE_RODATA("be/beintaggression", D_0045A898);

