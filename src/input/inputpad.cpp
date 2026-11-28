#include "common.h"
#include "realmem.h"
#include "input/inputpad.h"

INCLUDE_ASM("input/inputpad", update__9cInputPadiPCf);
#ifdef SKIP_ASM
// Takes a new set of axis values. A button only changes state after three updates, and repeats after 24
// updates held, then every 12.
void cInputPad::update(int numButtons, const float* values)
{
    if (NumButtons < numButtons) {
        MEM_fill(&Buttons[NumButtons], 0, (numButtons - NumButtons) * sizeof(tButton));
    }
    NumButtons = numButtons;
    for (int i = 0; i < numButtons; i++) {
        Buttons[i].Value = values[i];
        if (Buttons[i].DebounceCount < 3) {
            Buttons[i].IsPressed = false;
            Buttons[i].IsReleased = false;
            Buttons[i].DebounceCount++;
        } else {
            bool held = Buttons[i].Value > 0.0f;
            if (held == Buttons[i].IsHeld) {
                Buttons[i].IsPressed = false;
                Buttons[i].IsReleased = false;
            } else {
                Buttons[i].IsHeld = held;
                if (held) {
                    Buttons[i].IsPressed = true;
                    Buttons[i].IsReleased = false;
                } else {
                    Buttons[i].IsPressed = false;
                    Buttons[i].IsReleased = true;
                }
                Buttons[i].DebounceCount = 0;
            }
        }
        if (Buttons[i].IsHeld) {
            if (Buttons[i].RepeatCount == 0) {
                Buttons[i].IsRepeated = true;
                Buttons[i].RepeatCount = 24;
            } else if (--Buttons[i].RepeatCount <= 0) {
                Buttons[i].IsRepeated = true;
                Buttons[i].RepeatCount = 12;
            } else {
                Buttons[i].IsRepeated = false;
            }
        } else {
            Buttons[i].IsRepeated = false;
            Buttons[i].RepeatCount = 0;
        }
    }
}
#endif

