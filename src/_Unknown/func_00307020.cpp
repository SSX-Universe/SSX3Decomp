#include "common.h"
#include "wscript/wscriptargs.h"
#include "fe/messagecenter.h"

// ShowMessageIconFunc's arguments (PSP layout, DevvyDont's tShowMessageIconData). Size 0xC.
struct tShowMessageIconData {
    tShowMessageIconData() {}
    tShowMessageIconData(const WScriptNullType& null)
    {
        TitleId = 0;
        MsgId = 0;
        Null = null;
    }

    /* 0x0 */ unsigned int TitleId;
    /* 0x4 */ unsigned int MsgId;
    /* 0x8 */ WScriptNullType Null;
};

INCLUDE_ASM("_Unknown/func_00307020", ShowMessageIconFunc__FiPQ24luno9cLunoCArg);
#ifdef SKIP_ASM
// Script function (no source name; ShowMessageIconFunc in DevvyDont's decomp): shows a message icon, returning whether
// the message center could take one.
luno::cLunoVar ShowMessageIconFunc(int numArgs, luno::cLunoCArg* args)
{
    static tShowMessageIconData sDefaults = tShowMessageIconData(WScriptNullType());
    static const luno::eLunoVarType sTypes[] = {luno::kLunoVarInt, luno::kLunoVarInt};
    tShowMessageIconData data;
    tShowMessageIconData* params = &data;
    GET_SCRIPT_ARGS(params, &sDefaults, sTypes, numArgs, args);

    bool shown = canPostMessage(params->TitleId, params->MsgId) != 0;
    return luno::cLunoVar(static_cast<int>(shown));
}
#endif
