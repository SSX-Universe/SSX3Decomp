#include "common.h"
#include "animation/animsequencer.h"

INCLUDE_ASM("animation/animsequencer", func_00313508);

INCLUDE_ASM("animation/animsequencer", func_003135B0);

INCLUDE_ASM("animation/animsequencer", func_00313800);

INCLUDE_ASM("animation/animsequencer", func_00313868);

INCLUDE_ASM("animation/animsequencer", func_00313938);

INCLUDE_ASM("animation/animsequencer", func_003139A8);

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

INCLUDE_ASM("animation/animsequencer", func_00313A70);

INCLUDE_ASM("animation/animsequencer", func_00313AD8);

INCLUDE_ASM("animation/animsequencer", func_00313B38);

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

INCLUDE_ASM("animation/animsequencer", func_00313C50);

INCLUDE_ASM("animation/animsequencer", func_00313CF0);

INCLUDE_ASM("animation/animsequencer", func_00313D10);

INCLUDE_ASM("animation/animsequencer", func_00313D28);

INCLUDE_ASM("animation/animsequencer", func_00313D40);

INCLUDE_ASM("animation/animsequencer", func_00313D58);

INCLUDE_ASM("animation/animsequencer", func_00313D70);

INCLUDE_ASM("animation/animsequencer", func_00313DD0);

INCLUDE_ASM("animation/animsequencer", func_00314050);

INCLUDE_ASM("animation/animsequencer", init__14cAnimSequencer);
#ifdef SKIP_ASM
void cAnimSequencer::init()
{
    NumPlaying = 0;
    PlayList = 0;
}
#endif

INCLUDE_ASM("animation/animsequencer", func_003142F8);

INCLUDE_ASM("animation/animsequencer", func_00314368);

INCLUDE_ASM("animation/animsequencer", func_003143C8);

INCLUDE_ASM("animation/animsequencer", func_00314418);

INCLUDE_ASM("animation/animsequencer", func_00314518);

INCLUDE_ASM("animation/animsequencer", func_00314588);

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

INCLUDE_ASM("animation/animsequencer", func_00314788);

INCLUDE_ASM("animation/animsequencer", func_003147B8);

INCLUDE_ASM("animation/animsequencer", func_003147F0);

INCLUDE_ASM("animation/animsequencer", func_00314880);

INCLUDE_RODATA("animation/animsequencer", D_0048A5B0);

INCLUDE_RODATA("animation/animsequencer", D_0048A5C0);

