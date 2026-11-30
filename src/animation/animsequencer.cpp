#include "common.h"
#include "bx/memman.h"
#include "animation/animsequencer.h"
#include "replay/frameptr.h"
#include "animation/animdatabase.h"
#include "eamath.h"

INCLUDE_ASM("animation/animsequencer", __13cAnimSequencei);
#ifdef SKIP_ASM
cAnimSequence::cAnimSequence(int sequenceID)
{
    SequenceID = sequenceID;
    for (int i = 0; i < 3; i++) {
        SubAnims[i].IsActive = false;
    }
    OrientationOffset = tPose::Identity;
    IsFlipped = false;
    Priority = 0;
    Mask = static_cast<unsigned long>(-1);
    TimeScale = 1.0f;
    WeightTimer = 0.0f;
    CurrentWeight = 1.0f;
    TargetWeight = 1.0f;
    IsFadeOutExpire = false;
    EndFadeTime = 0.0f;
    StartFadeTime = 0.0f;
    EventFlags.IsJustChanged = 0;
    EventFlags.IsSet = 0;
    Triggers = 0;
    EndEvent = false;
    CheckTriggersAtCurrentFrame = false;
}
#endif

INCLUDE_ASM("animation/animsequencer", updateSubAnim__13cAnimSequenceif);
#ifdef SKIP_ASM
// Advances one sub-animation, holding at its ends or wrapping round them. The first one drives the sequence's
// triggers. Always returns false.
bool cAnimSequence::updateSubAnim(int index, float timeStep)
{
    float oldTime = SubAnims[index].Time;
    float totalTime = SubAnims[index].TotalTime;
    float time = oldTime + SubAnims[index].TimeScale * TimeScale * timeStep;
    if (index == 0) {
        EventFlags.clearJustChanged();
        EndEvent = false;
        if (CheckTriggersAtCurrentFrame) {
            checkTriggersAtTime(oldTime);
            CheckTriggersAtCurrentFrame = false;
        }
    }
    if (SubAnims[index].Type == kSequenceHold) {
        if (time <= 0.0f) {
            time = 0.0f;
            if (index == 0) {
                setEndTriggers();
            }
        } else if (totalTime <= time) {
            time = totalTime;
            if (index == 0) {
                setEndTriggers();
            }
        }
        if (index == 0) {
            checkTriggers(oldTime, time);
        }
    } else if (time < 0.0f || totalTime <= time) {
        int loops = static_cast<int>(EA::Math::fFloor(time / totalTime));
        time -= totalTime * loops;
        if (index == 0) {
            setEndTriggers();
            if (loops > 1) {
                checkTriggers(0.0f, totalTime);
            } else if (loops < -1) {
                checkTriggers(totalTime, 0.0f);
            } else if (loops == 1) {
                if (oldTime <= time) {
                    checkTriggers(0.0f, totalTime);
                } else {
                    checkTriggers(oldTime, totalTime);
                    checkTriggers(0.0f, time);
                }
            } else if (loops == -1) {
                if (time <= oldTime) {
                    checkTriggers(totalTime, 0.0f);
                } else {
                    checkTriggers(oldTime, 0.0f);
                    checkTriggers(totalTime, time);
                }
            }
        }
    } else {
        if (index == 0) {
            checkTriggers(oldTime, time);
        }
    }
    SubAnims[index].Time = time;
    return false;
}
#endif

INCLUDE_ASM("animation/animsequencer", updateWeight__13cAnimSequencef);
#ifdef SKIP_ASM
// Moves the sequence's weight towards its target. True once a fade-out that expires the sequence ends.
bool cAnimSequence::updateWeight(float timeStep)
{
    if (WeightTimer != 0.0f) {
        if (WeightTimer <= timeStep) {
            CurrentWeight = TargetWeight;
            WeightTimer = 0.0f;
            if (IsFadeOutExpire) {
                return true;
            }
        } else {
            CurrentWeight += timeStep / WeightTimer * (TargetWeight - CurrentWeight);
            WeightTimer -= timeStep;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("animation/animsequencer", checkTriggers__13cAnimSequenceff);
#ifdef SKIP_ASM
// Fires the non-end triggers passed going from one time to the other: (from, to], or [to, from) when playing
// backwards.
void cAnimSequence::checkTriggers(float from, float to)
{
    if (from == to) {
        return;
    }
    bool forward = from <= to;
    for (tTrigger* t = Triggers; t != 0; t = t->Next) {
        if (!t->IsEndTrigger) {
            float time = t->TriggerTime;
            if (forward ? (from < time && time <= to) : (to <= time && time < from)) {
                unsigned long bit = static_cast<unsigned long>(1) << t->ID;
                EventFlags.IsJustChanged |= bit & ~EventFlags.IsSet;
                EventFlags.IsSet |= bit;
            }
        }
    }
}
#endif

INCLUDE_ASM("animation/animsequencer", checkTriggersAtTime__13cAnimSequencef);
#ifdef SKIP_ASM
// Fires the non-end triggers set at exactly this time.
void cAnimSequence::checkTriggersAtTime(float time)
{
    for (tTrigger* t = Triggers; t != 0; t = t->Next) {
        if (!t->IsEndTrigger && t->TriggerTime == time) {
            unsigned long bit = static_cast<unsigned long>(1) << t->ID;
            EventFlags.IsJustChanged |= bit & ~EventFlags.IsSet;
            EventFlags.IsSet |= bit;
        }
    }
}
#endif

INCLUDE_ASM("animation/animsequencer", setEndTriggers__13cAnimSequence);
#ifdef SKIP_ASM
// Marks the sequence as ended and fires its end triggers.
void cAnimSequence::setEndTriggers()
{
    EndEvent = true;
    for (tTrigger* t = Triggers; t != 0; t = t->Next) {
        if (t->IsEndTrigger) {
            unsigned long bit = static_cast<unsigned long>(1) << t->ID;
            EventFlags.IsJustChanged |= bit & ~EventFlags.IsSet;
            EventFlags.IsSet |= bit;
        }
    }
}
#endif

INCLUDE_ASM("animation/animsequencer", fadeWeight__13cAnimSequenceff);
#ifdef SKIP_ASM
void cAnimSequence::fadeWeight(float target, float time)
{
    TargetWeight = target;
    WeightTimer = time;
    IsFadeOutExpire = false;
}
#endif

INCLUDE_ASM("animation/animsequencer", fadeOutAndExpire__13cAnimSequencef);
#ifdef SKIP_ASM
// Starts fading the sequence out and marks it to be removed once the fade ends. An already running, shorter
// fade-out keeps its time.
void cAnimSequence::fadeOutAndExpire(float time)
{
    if (TargetWeight != 0.0f || WeightTimer == 0.0f || time < WeightTimer) {
        WeightTimer = time;
    }
    TargetWeight = 0.0f;
    IsFadeOutExpire = true;
}
#endif

INCLUDE_ASM("animation/animsequencer", addTrigger__13cAnimSequencefi);
#ifdef SKIP_ASM
void cAnimSequence::addTrigger(float time, int trigger)
{
    tTrigger* t = new ("AnimTrigger", 0x20000000, 0) tTrigger;
    t->ID = trigger;
    t->IsEndTrigger = false;
    t->TriggerTime = time;
    t->Next = Triggers;
    Triggers = t;
}
#endif

INCLUDE_ASM("animation/animsequencer", addEndTrigger__13cAnimSequencei);
#ifdef SKIP_ASM
void cAnimSequence::addEndTrigger(int trigger)
{
    tTrigger* t = new ("AnimTrigger", 0x20000000, 0) tTrigger;
    t->ID = trigger;
    t->IsEndTrigger = true;
    t->TriggerTime = 0.0f;
    t->Next = Triggers;
    Triggers = t;
}
#endif

INCLUDE_ASM("animation/animsequencer", removeTrigger__13cAnimSequencefi);
#ifdef SKIP_ASM
// Removes the first ordinary trigger with this ID and time.
void cAnimSequence::removeTrigger(float time, int trigger)
{
    for (tTrigger** link = &Triggers; *link != 0; link = &(*link)->Next) {
        tTrigger* t = *link;
        if (t->ID == trigger && t->TriggerTime == time && !t->IsEndTrigger) {
            *link = t->Next;
            delete t;
            return;
        }
    }
}
#endif

INCLUDE_ASM("animation/animsequencer", removeEndTrigger__13cAnimSequencei);
#ifdef SKIP_ASM
// Removes the first end trigger with this ID.
void cAnimSequence::removeEndTrigger(int trigger)
{
    for (tTrigger** link = &Triggers; *link != 0; link = &(*link)->Next) {
        if ((*link)->ID == trigger) {
            tTrigger* t = *link;
            if (t->IsEndTrigger) {
                *link = t->Next;
                delete t;
                return;
            }
        }
    }
}
#endif

INCLUDE_ASM("animation/animsequencer", removeAllTriggers__13cAnimSequence);
#ifdef SKIP_ASM
void cAnimSequence::removeAllTriggers()
{
    while (Triggers) {
        tTrigger* trigger = Triggers;
        Triggers = trigger->Next;
        delete trigger;
    }
}
#endif

INCLUDE_ASM("animation/animsequencer", setSubAnim__13cAnimSequenceiG7tAnimID);
#ifdef SKIP_ASM
// Puts an animation in a sub-animation slot; a slot that wasn't playing starts from the beginning.
void cAnimSequence::setSubAnim(int index, tAnimID anim)
{
    SubAnims[index].AnimID = anim;
    SubAnims[index].TotalTime = cAnimDataBase::TheAnimDataBase->getLength(anim);
    if (!SubAnims[index].IsActive) {
        SubAnims[index].Time = 0.0f;
        SubAnims[index].TimeScale = 1.0f;
        SubAnims[index].Weight = 1.0f;
        SubAnims[index].IsActive = true;
        SubAnims[index].Type = kSequenceHold;
        CheckTriggersAtCurrentFrame = true;
    }
}
#endif

INCLUDE_ASM("animation/animsequencer", setSubAnimTime__13cAnimSequenceif);
#ifdef SKIP_ASM
void cAnimSequence::setSubAnimTime(int index, float time)
{
    SubAnims[index].Time = time;
    CheckTriggersAtCurrentFrame = true;
}
#endif

INCLUDE_ASM("animation/animsequencer", setSubAnimTimeScale__13cAnimSequenceif);
#ifdef SKIP_ASM
void cAnimSequence::setSubAnimTimeScale(int index, float scale)
{
    SubAnims[index].TimeScale = scale;
}
#endif

INCLUDE_ASM("animation/animsequencer", setSubAnimWeight__13cAnimSequenceif);
#ifdef SKIP_ASM
void cAnimSequence::setSubAnimWeight(int index, float weight)
{
    SubAnims[index].Weight = weight;
}
#endif

INCLUDE_ASM("animation/animsequencer", setSubAnimType__13cAnimSequenceiQ213cAnimSequence13eSequenceType);
#ifdef SKIP_ASM
void cAnimSequence::setSubAnimType(int index, eSequenceType type)
{
    SubAnims[index].Type = type;
}
#endif

INCLUDE_ASM("animation/animsequencer", resetSubAnim__13cAnimSequencei);
#ifdef SKIP_ASM
void cAnimSequence::resetSubAnim(int index)
{
    SubAnims[index].IsActive = false;
}
#endif

INCLUDE_ASM("animation/animsequencer", getNetWeight__13cAnimSequencei);
#ifdef SKIP_ASM
// A sub-animation's blend weight, faded near its start and end.
float cAnimSequence::getNetWeight(int index)
{
    float weight = CurrentWeight * SubAnims[index].Weight;
    float totalTime = SubAnims[index].TotalTime;
    float time = SubAnims[index].Time;
    if (time < StartFadeTime) {
        weight = EA::Math::fMin(time / StartFadeTime, weight);
    }
    if (totalTime - time < EndFadeTime) {
        weight = EA::Math::fMin((totalTime - time) / EndFadeTime, weight);
    }
    return weight;
}
#endif

INCLUDE_ASM("animation/animsequencer", writeToReplayFrame__13cAnimSequenceP14cBxReplayFrame);
#ifdef SKIP_ASM
// The members, then the trigger count and the triggers.
void cAnimSequence::writeToReplayFrame(cBxReplayFrame* data)
{
    data->write(reinterpret_cast<const char*>(&SequenceID), sizeof(SequenceID));
    data->write(reinterpret_cast<const char*>(SubAnims), sizeof(SubAnims));
    data->write(reinterpret_cast<const char*>(&OrientationOffset), sizeof(OrientationOffset));
    data->write(reinterpret_cast<const char*>(&IsFlipped), sizeof(IsFlipped));
    data->write(reinterpret_cast<const char*>(&Priority), sizeof(Priority));
    data->write(reinterpret_cast<const char*>(&Mask), sizeof(Mask));
    data->write(reinterpret_cast<const char*>(&TimeScale), sizeof(TimeScale));
    data->write(reinterpret_cast<const char*>(&CurrentWeight), sizeof(CurrentWeight));
    data->write(reinterpret_cast<const char*>(&TargetWeight), sizeof(TargetWeight));
    data->write(reinterpret_cast<const char*>(&WeightTimer), sizeof(WeightTimer));
    data->write(reinterpret_cast<const char*>(&IsFadeOutExpire), sizeof(IsFadeOutExpire));
    data->write(reinterpret_cast<const char*>(&EndFadeTime), sizeof(EndFadeTime));
    data->write(reinterpret_cast<const char*>(&StartFadeTime), sizeof(StartFadeTime));
    data->write(reinterpret_cast<const char*>(&EventFlags), sizeof(EventFlags));
    data->write(reinterpret_cast<const char*>(&EndEvent), sizeof(EndEvent));
    data->write(reinterpret_cast<const char*>(&CheckTriggersAtCurrentFrame), sizeof(CheckTriggersAtCurrentFrame));
    int numTriggers = 0;
    tTrigger* trigger;
    for (trigger = Triggers; trigger; trigger = trigger->Next) {
        numTriggers++;
    }
    data->write(reinterpret_cast<const char*>(&numTriggers), sizeof(numTriggers));
    for (trigger = Triggers; trigger; trigger = trigger->Next) {
        data->write(reinterpret_cast<const char*>(trigger), sizeof(tTrigger));
    }
}
#endif

INCLUDE_ASM("animation/animsequencer", readFromReplayFrame__13cAnimSequenceP14cBxReplayFrame);
#ifdef SKIP_ASM
// Reads what writeToReplayFrame saved, rebuilding the trigger list in order.
void cAnimSequence::readFromReplayFrame(cBxReplayFrame* data)
{
    data->read(reinterpret_cast<char*>(&SequenceID), sizeof(SequenceID));
    data->read(reinterpret_cast<char*>(SubAnims), sizeof(SubAnims));
    data->read(reinterpret_cast<char*>(&OrientationOffset), sizeof(OrientationOffset));
    data->read(reinterpret_cast<char*>(&IsFlipped), sizeof(IsFlipped));
    data->read(reinterpret_cast<char*>(&Priority), sizeof(Priority));
    data->read(reinterpret_cast<char*>(&Mask), sizeof(Mask));
    data->read(reinterpret_cast<char*>(&TimeScale), sizeof(TimeScale));
    data->read(reinterpret_cast<char*>(&CurrentWeight), sizeof(CurrentWeight));
    data->read(reinterpret_cast<char*>(&TargetWeight), sizeof(TargetWeight));
    data->read(reinterpret_cast<char*>(&WeightTimer), sizeof(WeightTimer));
    data->read(reinterpret_cast<char*>(&IsFadeOutExpire), sizeof(IsFadeOutExpire));
    data->read(reinterpret_cast<char*>(&EndFadeTime), sizeof(EndFadeTime));
    data->read(reinterpret_cast<char*>(&StartFadeTime), sizeof(StartFadeTime));
    data->read(reinterpret_cast<char*>(&EventFlags), sizeof(EventFlags));
    data->read(reinterpret_cast<char*>(&EndEvent), sizeof(EndEvent));
    data->read(reinterpret_cast<char*>(&CheckTriggersAtCurrentFrame), sizeof(CheckTriggersAtCurrentFrame));
    int numTriggers;
    data->read(reinterpret_cast<char*>(&numTriggers), sizeof(numTriggers));
    tTrigger* last = Triggers;
    for (int i = 0; i < numTriggers; i++) {
        tTrigger* trigger = new ("AnimTrigger", 0x20000000, 0) tTrigger;
        data->read(reinterpret_cast<char*>(trigger), sizeof(tTrigger));
        if (Triggers) {
            last->Next = trigger;
        } else {
            Triggers = trigger;
        }
        last = trigger;
    }
}
#endif

INCLUDE_ASM("animation/animsequencer", init__14cAnimSequencer);
#ifdef SKIP_ASM
void cAnimSequencer::init()
{
    NumPlaying = 0;
    PlayList = 0;
}
#endif

INCLUDE_ASM("animation/animsequencer", newSequence__14cAnimSequenceri);
#ifdef SKIP_ASM
cAnimSequence* cAnimSequencer::newSequence(int sequenceID)
{
    cAnimSequence* sequence = new ("AnimSequence", 0x20000000, 0) cAnimSequence(sequenceID);
    sequence->Next = PlayList;
    PlayList = sequence;
    NumPlaying++;
    return sequence;
}
#endif

INCLUDE_ASM("animation/animsequencer", appendSequence__14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
void cAnimSequencer::appendSequence(cAnimSequence* sequence)
{
    if (PlayList) {
        cAnimSequence* last = PlayList;
        while (last->Next) {
            last = last->Next;
        }
        last->Next = sequence;
    } else {
        PlayList = sequence;
    }
    sequence->Next = 0;
    NumPlaying++;
}
#endif

INCLUDE_ASM("animation/animsequencer", removeSequence__14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
// Takes a sequence off the play list without deleting it.
void cAnimSequencer::removeSequence(cAnimSequence* sequence)
{
    if (PlayList == sequence) {
        PlayList = sequence->Next;
    } else {
        cAnimSequence* previous = PlayList;
        while (previous && previous->Next != sequence) {
            previous = previous->Next;
        }
        previous->Next = sequence->Next;
    }
    sequence->Next = 0;
    NumPlaying--;
}
#endif

INCLUDE_ASM("animation/animsequencer", getAnimBlendFrames__14cAnimSequencerP15tAnimBlendFramei);
#ifdef SKIP_ASM
// maxFrames isn't checked on the PS2.
int cAnimSequencer::getAnimBlendFrames(tAnimBlendFrame* frames, int maxFrames)
{
    int numFrames = 0;
    for (cAnimSequence* sequence = PlayList; sequence != 0; sequence = sequence->Next) {
        for (int i = 0; i < 3; i++) {
            if (sequence->SubAnims[i].IsActive) {
                tAnimBlendFrame& frame = frames[numFrames];
                frame.SourceFrame.AnimID = sequence->SubAnims[i].AnimID;
                frame.SourceFrame.Time = sequence->SubAnims[i].Time;
                frame.OrientationOffset = sequence->OrientationOffset;
                frame.IsFlipped = sequence->IsFlipped;
                frame.Priority = sequence->Priority;
                frame.Weight = sequence->getNetWeight(i);
                frame.Mask = sequence->Mask;
                numFrames++;
            }
        }
    }
    return numFrames;
}
#endif

INCLUDE_ASM("animation/animsequencer", playAndHold__14cAnimSequenceriG7tAnimIDf);
#ifdef SKIP_ASM
cAnimSequence* cAnimSequencer::playAndHold(int priority, tAnimID anim, float time)
{
    cAnimSequence* sequence = newSequence(priority);
    sequence->setSubAnim(0, anim);
    sequence->setSubAnimTime(0, time);
    sequence->setSubAnimType(0, cAnimSequence::kSequenceHold);
    return sequence;
}
#endif

INCLUDE_ASM("animation/animsequencer", playAndLoop__14cAnimSequenceriG7tAnimIDf);
#ifdef SKIP_ASM
// Starts a new sequence that loops an animation from the given time.
cAnimSequence* cAnimSequencer::playAndLoop(int priority, tAnimID anim, float time)
{
    cAnimSequence* sequence = newSequence(priority);
    sequence->setSubAnim(0, anim);
    sequence->setSubAnimTime(0, time);
    sequence->setSubAnimType(0, cAnimSequence::kSequenceLoop);
    return sequence;
}
#endif

INCLUDE_ASM("animation/animsequencer", expire__14cAnimSequencerP13cAnimSequence);
#ifdef SKIP_ASM
void cAnimSequencer::expire(cAnimSequence* sequence)
{
    for (cAnimSequence** link = &PlayList; *link; link = &(*link)->Next)
    {
        cAnimSequence* current = *link;
        if (current == sequence)
        {
            *link = current->Next;
            delete current;
            NumPlaying--;
            return;
        }
    }
}
#endif

INCLUDE_ASM("animation/animsequencer", expireAll__14cAnimSequencer);
#ifdef SKIP_ASM
void cAnimSequencer::expireAll()
{
    while (PlayList)
    {
        cAnimSequence* sequence = PlayList;
        PlayList = sequence->Next;
        delete sequence;
        NumPlaying--;
    }
}
#endif

INCLUDE_ASM("animation/animsequencer", fadeOutAndExpireAll__14cAnimSequencerf);
#ifdef SKIP_ASM
void cAnimSequencer::fadeOutAndExpireAll(float time)
{
    for (cAnimSequence* sequence = PlayList; sequence != 0; sequence = sequence->Next) {
        sequence->fadeOutAndExpire(time);
    }
}
#endif

INCLUDE_ASM("animation/animsequencer", removeAllEndTriggers__14cAnimSequenceri);
#ifdef SKIP_ASM
void cAnimSequencer::removeAllEndTriggers(int trigger)
{
    for (cAnimSequence* sequence = PlayList; sequence != 0; sequence = sequence->Next) {
        sequence->removeEndTrigger(trigger);
    }
}
#endif

INCLUDE_ASM("animation/animsequencer", getSequence__14cAnimSequenceri);
#ifdef SKIP_ASM
// Returns the sequence at a position in the play list, or 0 if the list is shorter.
cAnimSequence* cAnimSequencer::getSequence(int index)
{
    cAnimSequence* sequence = PlayList;
    while (sequence != 0 && index-- > 0) {
        sequence = sequence->Next;
    }
    return sequence;
}
#endif

INCLUDE_ASM("animation/animsequencer", isPlaying__14cAnimSequenceri);
#ifdef SKIP_ASM
bool cAnimSequencer::isPlaying(int sequenceID)
{
    for (cAnimSequence* sequence = PlayList; sequence; sequence = sequence->Next) {
        if (sequence->SequenceID == sequenceID) {
            return true;
        }
    }
    return false;
}
#endif

INCLUDE_ASM("animation/animsequencer", getPosition__14cAnimSequenceri);
#ifdef SKIP_ASM
// The sequence's place on the play list, or -1 if it isn't playing.
int cAnimSequencer::getPosition(int sequenceID)
{
    int position = 0;
    for (cAnimSequence* sequence = PlayList; sequence; sequence = sequence->Next) {
        if (sequence->SequenceID == sequenceID) {
            return position;
        }
        position++;
    }
    return -1;
}
#endif

INCLUDE_ASM("animation/animsequencer", writeToReplayFrame__14cAnimSequencerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAnimSequencer::writeToReplayFrame(cBxReplayFrame* data)
{
    data->write(reinterpret_cast<const char*>(this), sizeof(int));
    cAnimSequence* sequence = PlayList;
    for (int i = 0; i < NumPlaying; i++) {
        sequence->writeToReplayFrame(data);
        sequence = sequence->Next;
    }
}
#endif

INCLUDE_ASM("animation/animsequencer", readFromReplayFrame__14cAnimSequencerP14cBxReplayFrame);
#ifdef SKIP_ASM
void cAnimSequencer::readFromReplayFrame(cBxReplayFrame* data)
{
    int numPlaying;
    data->read(reinterpret_cast<char*>(&numPlaying), sizeof(int));
    NumPlaying = 0;
    for (int i = 0; i < numPlaying; i++) {
        cAnimSequence* sequence = new ("AnimSequence", 0x20000000, 0) cAnimSequence;
        sequence->readFromReplayFrame(data);
        appendSequence(sequence);
    }
}
#endif

INCLUDE_RODATA("animation/animsequencer", D_0048A5B0);

INCLUDE_RODATA("animation/animsequencer", D_0048A5C0);

