#include "common.h"
#include "visualfx/avalanche.h"

INCLUDE_ASM("visualfx/avalanche", func_002D5598);

INCLUDE_ASM("visualfx/avalanche", func_002D55C0);

INCLUDE_ASM("visualfx/avalanche", func_002D5658);

INCLUDE_ASM("visualfx/avalanche", func_002D56B0);

INCLUDE_ASM("visualfx/avalanche", func_002D5718);

INCLUDE_ASM("visualfx/avalanche", func_002D5750);

INCLUDE_ASM("visualfx/avalanche", tActiveAvalancheNode_getFrameData);

INCLUDE_ASM("visualfx/avalanche", func_002D6290);

INCLUDE_ASM("visualfx/avalanche", _$_10cAvalanche);

INCLUDE_ASM("visualfx/avalanche", init__10cAvalanche);

INCLUDE_ASM("visualfx/avalanche", func_002D64D8);

INCLUDE_ASM("visualfx/avalanche", calculate__14tAvalancheNodeP10tAvalanche);

INCLUDE_ASM("visualfx/avalanche", tActiveAvalancheNode_calculateScale);

INCLUDE_ASM("visualfx/avalanche", update__20tActiveAvalancheNodef);

INCLUDE_ASM("visualfx/avalanche", end__20tActiveAvalancheNodeb);

INCLUDE_ASM("visualfx/avalanche", tActiveAvalanche_buildArray);

INCLUDE_ASM("visualfx/avalanche", update__16tActiveAvalanche);

INCLUDE_ASM("visualfx/avalanche", end__16tActiveAvalanche);

INCLUDE_ASM("visualfx/avalanche", SaveData__10cAvalanche);
#ifdef SKIP_ASM
void cAvalanche::SaveData()
{
    SaveData(true, "xav");
    SaveData(true, "sav");
    SaveData(false, "gav");
}
#endif

INCLUDE_ASM("visualfx/avalanche", func_002D82A0);

INCLUDE_ASM("visualfx/avalanche", SaveData__10cAvalanchebPCc);

INCLUDE_ASM("visualfx/avalanche", LoadData__10cAvalanche);

INCLUDE_ASM("visualfx/avalanche", update__10cAvalanche);

INCLUDE_ASM("visualfx/avalanche", func_002D8A00);

INCLUDE_ASM("visualfx/avalanche", func_002D8EA8);

INCLUDE_ASM("visualfx/avalanche", render__10cAvalanche);

INCLUDE_ASM("visualfx/avalanche", cAvalanche_addAvalancheNode);

INCLUDE_ASM("visualfx/avalanche", func_002D9538);

INCLUDE_ASM("visualfx/avalanche", calculate__10tAvalanche);
#ifdef SKIP_ASM
void tAvalanche::calculate()
{
    for (tAvalancheNode* node = m_nodeList; node != 0; node = node->m_next) {
        node->calculate(this);
    }
}
#endif

INCLUDE_ASM("visualfx/avalanche", func_002D96B0);

INCLUDE_ASM("visualfx/avalanche", calculate__10cAvalanche);
#ifdef SKIP_ASM
// Recalculates every avalanche, then saves and reloads the data file.
void cAvalanche::calculate()
{
    end();
    for (tAvalanche* avalanche = m_avalancheList; avalanche; avalanche = avalanche->m_next) {
        avalanche->calculate();
    }
    SaveData();
    LoadData();
}
#endif

INCLUDE_ASM("visualfx/avalanche", func_002D9738);

INCLUDE_ASM("visualfx/avalanche", cAvalanche_triggerAvalanche);

INCLUDE_ASM("visualfx/avalanche", end__10cAvalanche);

INCLUDE_ASM("visualfx/avalanche", reset__10cAvalanche);

INCLUDE_ASM("visualfx/avalanche", func_002D9C00);

INCLUDE_ASM("visualfx/avalanche", func_002D9CB0);

INCLUDE_ASM("visualfx/avalanche", cAvalanche_readFromReplayFrame);

INCLUDE_ASM("visualfx/avalanche", resolve__10cAvalanchePv);
#ifdef SKIP_ASM
// Takes over a loaded data file, if it starts with the right cookie.
void cAvalanche::resolve(void* data)
{
    reset();
    if (m_filedata != 0 && m_fileDataDeleteable) {
        operator delete[](m_filedata);
    }
    m_filedata = data;
    m_fileDataDeleteable = false;
    // The file starts with a cookie word. (Reading it through a struct member loads it too early.)
    const int* cookie = (const int*)data;
    if (*cookie != 0x2BEEF00) {
        m_filedata = 0;
        m_badCookie = true;
    } else {
        m_badCookie = false;
        resolveDataPointers();
    }
}
#endif

INCLUDE_ASM("visualfx/avalanche", resolveDataPointers__10cAvalanche);

INCLUDE_RODATA("visualfx/avalanche", D_00487538);

INCLUDE_RODATA("visualfx/avalanche", D_00487548);

INCLUDE_RODATA("visualfx/avalanche", D_00487558);

INCLUDE_RODATA("visualfx/avalanche", D_00487568);

INCLUDE_RODATA("visualfx/avalanche", D_00487578);

