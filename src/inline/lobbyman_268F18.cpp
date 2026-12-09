// Out-of-line copies of the inlines in lobbyman.h (see docs/decomp_workflow.md, "Inline copies"). In retail they
// follow _Unknown/func_00268EF0.
#include "common.h"
#ifdef SKIP_ASM
#pragma implementation "lobbyman.h"
#endif
#include "online/lobbyman.h"

INCLUDE_ASM("inline/lobbyman_268F18", invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_35onconnect__8BuddyManP12BuddyApiMsgTP12BuddyApiRefTP12BuddyApiMsgTPv);
#ifdef SKIP_ASM
template void BuddyMan::BuddyFunctor<&BuddyMan::onconnect>::invoke(BuddyApiRefT*, BuddyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268F18", invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_42onReceiveMessage__8BuddyManP12BuddyApiMsgTP12BuddyApiRefTP12BuddyApiMsgTPv);
#ifdef SKIP_ASM
template void BuddyMan::BuddyFunctor<&BuddyMan::onReceiveMessage>::invoke(BuddyApiRefT*, BuddyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268F18", invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_40onrosterupdate__8BuddyManP12BuddyApiMsgTP12BuddyApiRefTP12BuddyApiMsgTPv);
#ifdef SKIP_ASM
template void BuddyMan::BuddyFunctor<&BuddyMan::onrosterupdate>::invoke(BuddyApiRefT* ref, BuddyApiMsgT* msg, void* user);
#endif

INCLUDE_ASM("inline/lobbyman_268F18", invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_39onBuddyDelete__8BuddyManP12BuddyApiMsgTP12BuddyApiRefTP12BuddyApiMsgTPv);
#ifdef SKIP_ASM
template void BuddyMan::BuddyFunctor<&BuddyMan::onBuddyDelete>::invoke(BuddyApiRefT*, BuddyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268F18", invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_36onBuddyAdd__8BuddyManP12BuddyApiMsgTP12BuddyApiRefTP12BuddyApiMsgTPv);
#ifdef SKIP_ASM
template void BuddyMan::BuddyFunctor<&BuddyMan::onBuddyAdd>::invoke(BuddyApiRefT*, BuddyApiMsgT*, void*);
#endif

INCLUDE_ASM("inline/lobbyman_268F18", invoke__Q28BuddyMant12BuddyFunctor1PM8BuddyManFP8BuddyManP12BuddyApiMsgT_v0_m1_37onBuddySend__8BuddyManP12BuddyApiMsgTP12BuddyApiRefTP12BuddyApiMsgTPv);
#ifdef SKIP_ASM
template void BuddyMan::BuddyFunctor<&BuddyMan::onBuddySend>::invoke(BuddyApiRefT*, BuddyApiMsgT*, void*);
#endif
