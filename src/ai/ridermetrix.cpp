#include "common.h"
#include <stdio.h>
#include "ai/ridermetrix.h"
#include "eamath.h"

INCLUDE_ASM("ai/ridermetrix", func_00116FA8);

INCLUDE_ASM("ai/ridermetrix", func_00116FB8);

INCLUDE_ASM("ai/ridermetrix", copyDispStr__6cHUDFXPCc);
#ifdef SKIP_ASM
void cHUDFX::copyDispStr(const char* text)
{
    char* dest = DisplayStr;
    if (text)
    {
        while (*text)
        {
            *dest++ = *text++;
        }
    }
    *dest = 0;
}
#endif

INCLUDE_ASM("ai/ridermetrix", set__6cHUDFX8eHUDFXIDPCcfi);
#ifdef SKIP_ASM
void cHUDFX::set(eHUDFXID id, const char* text, float decay, int data)
{
    copyDispStr(text);
    ID = id;
    MaxDecay = decay;
    Data = data;
    CurDecay = 0.0f;
    DisplayInt = 0;
}
#endif

INCLUDE_ASM("ai/ridermetrix", set__6cHUDFX8eHUDFXIDifi);
#ifdef SKIP_ASM
// gGenIntStr in the PSP build; inlined on PS2.
static inline const char* gGenIntStr(int value)
{
    static char buffer[16];
    sprintf(buffer, "%d", value);
    return buffer;
}

void cHUDFX::set(eHUDFXID id, int value, float decay, int data)
{
    copyDispStr(gGenIntStr(value));
    DisplayInt = value;
    ID = id;
    MaxDecay = decay;
    Data = data;
    CurDecay = 0.0f;
}
#endif

INCLUDE_ASM("ai/ridermetrix", func_00117138);

INCLUDE_ASM("ai/ridermetrix", func_001171A8);

INCLUDE_ASM("ai/ridermetrix", __12cRiderMetrix);
#ifdef SKIP_ASM
cRiderMetrix::cRiderMetrix()
{
    Rider = 0;
    HUDfx = 0;
    NumHUDfx = 0;
    mPointsTotalInitial = 0;
    mPointsMultiplier = 1.0f;
    reset();
}
#endif

INCLUDE_ASM("ai/ridermetrix", _$_12cRiderMetrix);
#ifdef SKIP_ASM
cRiderMetrix::~cRiderMetrix()
{
    if (HUDfx)
    {
        delete[] HUDfx;
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", linkToRider__12cRiderMetrixP6cRider);

INCLUDE_ASM("ai/ridermetrix", resetHUDfx__12cRiderMetrix);
#ifdef SKIP_ASM
void cRiderMetrix::resetHUDfx()
{
    if (HUDfx)
    {
        for (int i = 0; i < NumHUDfx; i++)
        {
            HUDfx[i].ID = kHFX_Null;
        }
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", func_00117400);

INCLUDE_ASM("ai/ridermetrix", func_001174B0);

INCLUDE_ASM("ai/ridermetrix", func_001174E8);

INCLUDE_ASM("ai/ridermetrix", setInitialPointsTotal__12cRiderMetrixi);
#ifdef SKIP_ASM
void cRiderMetrix::setInitialPointsTotal(int total)
{
    int previous = mPointsTotalInitial;
    mPointsTotalInitial = total;
    Totals.TotalPoints += total - previous;
}
#endif

INCLUDE_ASM("ai/ridermetrix", reset__12cRiderMetrix);
#ifdef SKIP_ASM
void cRiderMetrix::reset()
{
    resetTotals();
    resetHUDfx();
    MEM_fill(TrickHistory, 0, sizeof(TrickHistory));
    TrickHistoryPtr = 0;
    resetCurTrick();
    resetComboChain();
    CurAvgSpeedCPS = 0.0f;
    ComboResetDelay = -1.0f;
    MEM_fill(ActiveFXListCache, 0, sizeof(ActiveFXListCache));
    IsActiveFXListCacheInvalid = true;
}
#endif

INCLUDE_ASM("ai/ridermetrix", resetTotals__12cRiderMetrix);
#ifdef SKIP_ASM
void cRiderMetrix::resetTotals()
{
    MEM_fill(&Totals, 0, sizeof(Totals));
    Totals.BestTrickPoints = -1;
    Totals.TotalPoints = mPointsTotalInitial;
}
#endif

INCLUDE_ASM("ai/ridermetrix", resetComboChain__12cRiderMetrix);
#ifdef SKIP_ASM
void cRiderMetrix::resetComboChain()
{
    removeHUDfx(kHFX_PotentialComboPoints);
    NumCombos = 0;
    ComboPoints = 0;
    ComboResetDelay = -1.0f;
}
#endif

INCLUDE_ASM("ai/ridermetrix", addToComboChain__12cRiderMetrixi);

INCLUDE_ASM("ai/ridermetrix", cancelComboChainReset__12cRiderMetrix);
#ifdef SKIP_ASM
void cRiderMetrix::cancelComboChainReset()
{
    ComboResetDelay = -1.0f;
}
#endif

INCLUDE_ASM("ai/ridermetrix", delayComboChainReset__12cRiderMetrixf);
#ifdef SKIP_ASM
void cRiderMetrix::delayComboChainReset(float delay)
{
    ComboResetDelay = EA::Math::fMax(ComboResetDelay, delay);
}
#endif

INCLUDE_ASM("ai/ridermetrix", func_00117718);

INCLUDE_ASM("ai/ridermetrix", resetCurTrick__12cRiderMetrix);

INCLUDE_ASM("ai/ridermetrix", func_00117900);

INCLUDE_ASM("ai/ridermetrix", func_00117908);

INCLUDE_ASM("ai/ridermetrix", func_00117948);

INCLUDE_ASM("ai/ridermetrix", func_00117990);

INCLUDE_ASM("ai/ridermetrix", removeHUDfx__12cRiderMetrix8eHUDFXID);
#ifdef SKIP_ASM
// Effects below kHFX_UniqueFXNum have their own slot; the others share the slots after it.
void cRiderMetrix::removeHUDfx(eHUDFXID id)
{
    if (HUDfx)
    {
        if (id < kHFX_UniqueFXNum)
        {
            HUDfx[id].ID = kHFX_Null;
        }
        else
        {
            for (int i = kHFX_UniqueFXNum + 1; i < NumHUDfx; i++)
            {
                if (HUDfx[i].ID == id)
                {
                    HUDfx[i].ID = kHFX_Null;
                }
            }
        }
    }
}
#endif

INCLUDE_ASM("ai/ridermetrix", allocHUDfx__12cRiderMetrix8eHUDFXID);
#ifdef SKIP_ASM
// A shared effect takes a free slot, or else the one closest to fading out.
int cRiderMetrix::allocHUDfx(eHUDFXID id)
{
    if (id < kHFX_UniqueFXNum)
    {
        return id;
    }
    int best = -1;
    float bestDecay = 1.0f;
    for (int i = kHFX_UniqueFXNum + 1; i < NumHUDfx; i++)
    {
        if (HUDfx[i].isFree())
        {
            return i;
        }
        float decay = HUDfx[i].CurDecay / HUDfx[i].MaxDecay;
        if (decay < bestDecay)
        {
            bestDecay = decay;
            best = i;
        }
    }
    return best;
}
#endif

INCLUDE_ASM("ai/ridermetrix", addHUDfx__12cRiderMetrix8eHUDFXIDPCcfi);
#ifdef SKIP_ASM
int cRiderMetrix::addHUDfx(eHUDFXID id, const char* text, float decay, int data)
{
    if (!HUDfx)
    {
        return -1;
    }
    int slot = allocHUDfx(id);
    HUDfx[slot].set(id, text, decay, data);
    return slot;
}
#endif

INCLUDE_ASM("ai/ridermetrix", addHUDfx__12cRiderMetrix8eHUDFXIDifi);
#ifdef SKIP_ASM
int cRiderMetrix::addHUDfx(eHUDFXID id, int value, float decay, int data)
{
    if (!HUDfx)
    {
        return -1;
    }
    int slot = allocHUDfx(id);
    HUDfx[slot].set(id, value, decay, data);
    return slot;
}
#endif

INCLUDE_ASM("ai/ridermetrix", func_00117C28);

INCLUDE_ASM("ai/ridermetrix", func_00117FE0);

INCLUDE_ASM("ai/ridermetrix", func_00118FF8);

INCLUDE_ASM("ai/ridermetrix", func_00119068);

INCLUDE_ASM("ai/ridermetrix", func_001190F0);

INCLUDE_ASM("ai/ridermetrix", func_00119210);

INCLUDE_ASM("ai/ridermetrix", func_00119310);

INCLUDE_ASM("ai/ridermetrix", func_00119368);

INCLUDE_ASM("ai/ridermetrix", func_001193E0);

INCLUDE_ASM("ai/ridermetrix", func_00119400);

INCLUDE_ASM("ai/ridermetrix", func_00119448);

INCLUDE_ASM("ai/ridermetrix", func_001194C0);

INCLUDE_ASM("ai/ridermetrix", func_001195A8);

INCLUDE_ASM("ai/ridermetrix", func_001195D8);

INCLUDE_ASM("ai/ridermetrix", func_00119608);

INCLUDE_ASM("ai/ridermetrix", func_00119708);

INCLUDE_ASM("ai/ridermetrix", func_001197D8);

INCLUDE_ASM("ai/ridermetrix", func_00119898);

INCLUDE_ASM("ai/ridermetrix", func_001198D8);

INCLUDE_ASM("ai/ridermetrix", func_00119918);

INCLUDE_ASM("ai/ridermetrix", func_00119938);

INCLUDE_ASM("ai/ridermetrix", func_00119958);

INCLUDE_ASM("ai/ridermetrix", func_001199F8);

INCLUDE_ASM("ai/ridermetrix", func_00119A38);

INCLUDE_ASM("ai/ridermetrix", func_00119AD8);

INCLUDE_ASM("ai/ridermetrix", func_00119B08);

INCLUDE_ASM("ai/ridermetrix", func_00119BB0);

INCLUDE_ASM("ai/ridermetrix", func_00119BF0);

INCLUDE_ASM("ai/ridermetrix", func_00119C38);

INCLUDE_ASM("ai/ridermetrix", func_00119C98);

INCLUDE_ASM("ai/ridermetrix", func_00119D40);

INCLUDE_ASM("ai/ridermetrix", func_00119E38);

INCLUDE_RODATA("ai/ridermetrix", D_00457820);

INCLUDE_RODATA("ai/ridermetrix", D_00457830);

INCLUDE_RODATA("ai/ridermetrix", D_00457840);

INCLUDE_RODATA("ai/ridermetrix", D_00457850);

INCLUDE_RODATA("ai/ridermetrix", D_00457860);

INCLUDE_ASM("ai/ridermetrix", func_00119EF8);

INCLUDE_ASM("ai/ridermetrix", evAutoResetSurface__12cRiderMetrix);
#ifdef SKIP_ASM
float cRiderMetrix::evAutoResetSurface()
{
    addHUDfx(kHFX_WrongWay, "Wrong Way!", 1.5f, 0);
    return 0.0f;
}
#endif

INCLUDE_RODATA("ai/ridermetrix", D_00457888);

