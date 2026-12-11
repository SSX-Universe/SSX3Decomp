// Out-of-line copies of the inlines in lobbyman.h (see docs/decomp_workflow.md, "Inline copies").
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "lobbyman.h"
#endif
#include "online/lobbyman.h"

// The account record's constructor (LobbyMan's constructor builds the two at +0x260 and +0x2B0).
INCLUDE_ASM("inline/lobbyman_268890", __18tUnknownNetAccount);
#ifdef SKIP_ASM
tUnknownNetAccount::tUnknownNetAccount() {}
#endif

// A second copy of cPrivateMessage's destructor (the named one is at 0x1DCAF0); config/copy_names.txt gives it
// the retail placeholder name.
INCLUDE_ASM("inline/lobbyman_268890", func_002688E0);

// cChallenger's destructor (its two strings); its vtable _vt$11cChallenger comes right before cPrivateMessage's.
INCLUDE_ASM("inline/lobbyman_268890", _$_11cChallenger);
#ifdef SKIP_ASM
cChallenger::~cChallenger()
{
}
#endif

// BuddyMan's destructor (its string and two vectors).
INCLUDE_ASM("inline/lobbyman_268890", _$_8BuddyMan);
#ifdef SKIP_ASM
BuddyMan::~BuddyMan()
{
}
#endif

// Two copies of a one-line getter that returns the word at offset 0 of its object. The classes are unknown
// (nothing calls them directly; the online classes are not in the PSP build), so each gets a placeholder.
#ifdef SKIP_ASM
struct tUnknownLobbyWordA {
    /* 0x0 */ int Unknown00;
    int getUnknown00() const;
};
struct tUnknownLobbyWordB {
    /* 0x0 */ int Unknown00;
    int getUnknown00() const;
};
#endif

INCLUDE_ASM("inline/lobbyman_268890", getUnknown00__C18tUnknownLobbyWordA);
#ifdef SKIP_ASM
int tUnknownLobbyWordA::getUnknown00() const { return Unknown00; }
#endif

INCLUDE_ASM("inline/lobbyman_268890", getUnknown00__C18tUnknownLobbyWordB);
#ifdef SKIP_ASM
int tUnknownLobbyWordB::getUnknown00() const { return Unknown00; }
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onroomlistupdate__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onroomlistupdate>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onuserlistupdate__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onuserlistupdate>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onranklistupdate__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onranklistupdate>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_39onincomingmsg__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onincomingmsg>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_35onchatmsg__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onchatmsg>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_41onconnectionmsg__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onconnectionmsg>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_35onplaymsg__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onplaymsg>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_40onlobbyconnect__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onlobbyconnect>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onaccountcreated__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onaccountcreated>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_41onaccountedited__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onaccountedited>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_50onlostaccountrequestsent__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onlostaccountrequestsent>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_51onlostpasswordrequestsent__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onlostpasswordrequestsent>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onauthentication__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onauthentication>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_43onpersonaselected__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onpersonaselected>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onpersonacreated__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onpersonacreated>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_42onpersonadeleted__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onpersonadeleted>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_40onroomselected__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onroomselected>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_39onRoomCreated__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onRoomCreated>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_40onPingReceived__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onPingReceived>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_47onAbuseReportReceived__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onAbuseReportReceived>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_41onNewsRetrieved__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onNewsRetrieved>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_45onRanklistRetrieved__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onRanklistRetrieved>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_39onPlayerFound__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onPlayerFound>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_46onQuickMatchResponse__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onQuickMatchResponse>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_45onchallengeresponse__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onchallengeresponse>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_49onresultsreportresponse__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onresultsreportresponse>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_43onchallengestatus__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onchallengestatus>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_47onPrivateMessageReply__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onPrivateMessageReply>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28LobbyMant12LobbyFunctor1PM8LobbyManFP8LobbyManP12LobbyApiMsgT_v0_m1_38onRoomJoined__8LobbyManP12LobbyApiMsgTP12LobbyApiRefTP12LobbyApiMsgTPv);
#ifdef SKIP_ASM
template void LobbyMan::LobbyFunctor<&LobbyMan::onRoomJoined>::invoke(LobbyApiRefT*, LobbyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_35onconnect__8BuddyManP12BuddyApiMsgTP12BuddyApiRefTP12BuddyApiMsgTPv);
#ifdef SKIP_ASM
template void BuddyMan::BuddyFunctor<&BuddyMan::onconnect>::invoke(BuddyApiRefT*, BuddyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_42onReceiveMessage__8BuddyManP12BuddyApiMsgTP12BuddyApiRefTP12BuddyApiMsgTPv);
#ifdef SKIP_ASM
template void BuddyMan::BuddyFunctor<&BuddyMan::onReceiveMessage>::invoke(BuddyApiRefT*, BuddyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_40onrosterupdate__8BuddyManP12BuddyApiMsgTP12BuddyApiRefTP12BuddyApiMsgTPv);
#ifdef SKIP_ASM
template void BuddyMan::BuddyFunctor<&BuddyMan::onrosterupdate>::invoke(BuddyApiRefT* ref, BuddyApiMsgT* msg, void* user);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_39onBuddyDelete__8BuddyManP12BuddyApiMsgTP12BuddyApiRefTP12BuddyApiMsgTPv);
#ifdef SKIP_ASM
template void BuddyMan::BuddyFunctor<&BuddyMan::onBuddyDelete>::invoke(BuddyApiRefT*, BuddyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_36onBuddyAdd__8BuddyManP12BuddyApiMsgTP12BuddyApiRefTP12BuddyApiMsgTPv);
#ifdef SKIP_ASM
template void BuddyMan::BuddyFunctor<&BuddyMan::onBuddyAdd>::invoke(BuddyApiRefT*, BuddyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268890", invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_37onBuddySend__8BuddyManP12BuddyApiMsgTP12BuddyApiRefTP12BuddyApiMsgTPv);
#ifdef SKIP_ASM
template void BuddyMan::BuddyFunctor<&BuddyMan::onBuddySend>::invoke(BuddyApiRefT*, BuddyApiMsgT*, void*);
#endif
