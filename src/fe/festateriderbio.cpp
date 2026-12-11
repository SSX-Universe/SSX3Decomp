#include "common.h"
#include "fe/festateriderbio.h"
#include "be/be.h"
#include "be/beintcharacter.h"
#include "bx/hashname.h"
#include "ui/uiscreen.h"
#include "ui/uitextscroll.h"
#include "ui/uiengine.h"
#include "ui/uilistbox.h"
#include "be/beintplayer.h"
#include <stdio.h>
#include "ui/uitext.h"
#include "fe/fereal.h"
#include "fe/fecustom.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A1610[] = "DNAText";
char D_004A1618[] = "QNAText";
char D_004A1620[] = "moby";
char D_004A1628[] = "kaori";
char D_004A1630[] = "aeriel";
char D_004A1638[] = "mac";
char D_004A1640[] = "zoe";
char D_004A1648[] = "grommet";
char D_004A1650[] = "elise";
char D_004A1658[] = "roco";
char D_004A1660[] = "psymon";
char D_004A1668[] = "deiter";
char D_004A1670[] = "%s_s";
char D_004A1678[] = "DNA%d";
char D_004A1680[] = "FAVES%d";
char D_004A1688[] = "QNA%d";
#endif

INCLUDE_ASM("fe/festateriderbio", __16cFEStateRiderBioP9cUIEnginec);
#ifdef SKIP_ASM
cFEStateRiderBio::cFEStateRiderBio(cUIEngine* engine, char userNum) : cFEState(engine)
{
    setHashName(0xF);
    mUserNum = userNum;
    mCtrlBits = static_cast<cFECustom*>(getEngine()->getCustomInterface())->getPlayerCtrlMask(userNum);
}
#endif

INCLUDE_ASM("fe/festateriderbio", onCreateScreen__16cFEStateRiderBio);
#ifdef SKIP_ASM
// The list box holds the four page headings.
void cFEStateRiderBio::onCreateScreen()
{
    mpScreen = getEngine()->addScreenByHashName(this, GetHashValue32("14rid_prof"), 0);
    if (mpScreen) {
        mpScreen->playFrame(0, cUIThread::kTHREAD_PRIMARY);
    }
    cUIListBox* headings = static_cast<cUIListBox*>(mpScreen->getObjectByHashName(GetHashValue32("ListBox0000")));
    if (headings) {
        headings->addEntryByStringID(GetHashValue32("kT_14Heading1"), 0);
        headings->addEntryByStringID(GetHashValue32("kT_14Heading2"), 0);
        headings->addEntryByStringID(GetHashValue32("kT_14Heading3"), 0);
        headings->addEntryByStringID(GetHashValue32("kT_14Heading4"), 0);
    }
    cBENewPlayerInterface* player =
        static_cast<cBENewPlayerInterface*>(cBE::getBE()->getInterface(kInt_Newplayer));
    mCharID = player->getPlayerCharID(mUserNum);
    player->discard();
    mScreen = 0;
    setupBioScreen();
    setupCharPics();
}
#endif

INCLUDE_ASM("fe/festateriderbio", setupBioScreen__16cFEStateRiderBio);
#ifdef SKIP_ASM
// Shows the objects of the chosen page (mScreen: 0 DNA, 1 favourites, 2 questions and answers, 3 biography),
// hides the others' and fills the page.
void cFEStateRiderBio::setupBioScreen()
{
    switch (mScreen) {
    case 0:
        showObjSafe("DNALabels");
        showObjSafe("DNAText");
        hideObjSafe("FavesLabels");
        hideObjSafe("FavesText");
        hideObjSafe("QNALabels");
        hideObjSafe("QNAText");
        hideObjSafe("BIOAutoScrollText");
        showObjSafe("vertical dash");
        showObjSafe("horizontal dash");
        fillDNAInfo();
        break;
    case 1:
        hideObjSafe("DNALabels");
        hideObjSafe("DNAText");
        showObjSafe("FavesLabels");
        showObjSafe("FavesText");
        hideObjSafe("QNALabels");
        hideObjSafe("QNAText");
        hideObjSafe("BIOAutoScrollText");
        showObjSafe("vertical dash");
        showObjSafe("horizontal dash");
        fillFavesInfo();
        break;
    case 2:
        hideObjSafe("DNALabels");
        hideObjSafe("DNAText");
        hideObjSafe("FavesLabels");
        hideObjSafe("FavesText");
        showObjSafe("QNALabels");
        showObjSafe("QNAText");
        hideObjSafe("BIOAutoScrollText");
        hideObjSafe("vertical dash");
        hideObjSafe("horizontal dash");
        fillQnAInfo();
        break;
    case 3:
        hideObjSafe("DNALabels");
        hideObjSafe("DNAText");
        hideObjSafe("FavesLabels");
        hideObjSafe("FavesText");
        hideObjSafe("QNALabels");
        hideObjSafe("QNAText");
        showObjSafe("BIOAutoScrollText");
        hideObjSafe("vertical dash");
        hideObjSafe("horizontal dash");
        fillBioInfo();
        break;
    }
}
#endif

INCLUDE_ASM("fe/festateriderbio", setupCharPics__16cFEStateRiderBio);
#ifdef SKIP_ASM
// Shows the chosen rider's screen object and its "_s" partner, and hides the other riders'.
void cFEStateRiderBio::setupCharPics()
{
    char* riderNames[10] = {"moby", "kaori",   "aeriel", "mac",    "zoe",
                            "grommet", "elise", "roco",   "psymon", "deiter"};
    for (int i = 0; i < 10; i++) {
        char otherName[32];
        sprintf(otherName, "%s_s", riderNames[i]);
        if (i == mCharID) {
            showObjSafe(riderNames[i]);
            showObjSafe(otherName);
        } else {
            hideObjSafe(riderNames[i]);
            hideObjSafe(otherName);
        }
    }
}
#endif

INCLUDE_ASM("fe/festateriderbio", fillDNAInfo__16cFEStateRiderBio);
#ifdef SKIP_ASM
// Fills the eight lines of the DNA page for the chosen rider.
void cFEStateRiderBio::fillDNAInfo()
{
    const char* stringIDs[10][8] = {
        {"kT_DNA1Moby", "kT_DNA2Moby", "kT_DNA3Moby", "kT_DNA4Moby",
         "kT_DNA5Moby", "kT_DNA6Moby", "kT_DNA7Moby", "kT_DNA8Moby"},
        {"kT_DNA1Kaori", "kT_DNA2Kaori", "kT_DNA3Kaori", "kT_DNA4Kaori",
         "kT_DNA5Kaori", "kT_DNA6Kaori", "kT_DNA7Kaori", "kT_DNA8Kaori"},
        {"kT_DNA1Allegra", "kT_DNA2Allegra", "kT_DNA3Allegra", "kT_DNA4Allegra",
         "kT_DNA5Allegra", "kT_DNA6Allegra", "kT_DNA7Allegra", "kT_DNA8Allegra"},
        {"kT_DNA1Mac", "kT_DNA2Mac", "kT_DNA3Mac", "kT_DNA4Mac",
         "kT_DNA5Mac", "kT_DNA6Mac", "kT_DNA7Mac", "kT_DNA8Mac"},
        {"kT_DNA1Zoe", "kT_DNA2Zoe", "kT_DNA3Zoe", "kT_DNA4Zoe",
         "kT_DNA5Zoe", "kT_DNA6Zoe", "kT_DNA7Zoe", "kT_DNA8Zoe"},
        {"kT_DNA1Griff", "kT_DNA2Griff", "kT_DNA3Griff", "kT_DNA4Griff",
         "kT_DNA5Griff", "kT_DNA6Griff", "kT_DNA7Griff", "kT_DNA8Griff"},
        {"kT_DNA1Elise", "kT_DNA2Elise", "kT_DNA3Elise", "kT_DNA4Elise",
         "kT_DNA5Elise", "kT_DNA6Elise", "kT_DNA7Elise", "kT_DNA8Elise"},
        {"kT_DNA1Nate", "kT_DNA2Nate", "kT_DNA3Nate", "kT_DNA4Nate",
         "kT_DNA5Nate", "kT_DNA6Nate", "kT_DNA7Nate", "kT_DNA8Nate"},
        {"kT_DNA1Psymon", "kT_DNA2Psymon", "kT_DNA3Psymon", "kT_DNA4Psymon",
         "kT_DNA5Psymon", "kT_DNA6Psymon", "kT_DNA7Psymon", "kT_DNA8Psymon"},
        {"kT_DNA1Viggo", "kT_DNA2Viggo", "kT_DNA3Viggo", "kT_DNA4Viggo",
         "kT_DNA5Viggo", "kT_DNA6Viggo", "kT_DNA7Viggo", "kT_DNA8Viggo"},
    };
    for (int i = 0; i < 8; i++) {
        char textName[16];
        sprintf(textName, "DNA%d", i + 1);
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(textName)));
        if (text) {
            text->setUnicodeStringByID(GetHashValue32(stringIDs[mCharID][i]));
        }
    }
}
#endif

INCLUDE_ASM("fe/festateriderbio", fillFavesInfo__16cFEStateRiderBio);
#ifdef SKIP_ASM
// Fills the twelve lines of the favourites page for the chosen rider.
void cFEStateRiderBio::fillFavesInfo()
{
    const char* stringIDs[10][12] = {
        {"kT_FAVES1Moby", "kT_FAVES2Moby", "kT_FAVES3Moby", "kT_FAVES4Moby",
         "kT_FAVES5Moby", "kT_FAVES6Moby", "kT_FAVES7Moby", "kT_FAVES8Moby",
         "kT_FAVES9Moby", "kT_FAVES10Moby", "kT_FAVES11Moby", "kT_FAVES12Moby"},
        {"kT_FAVES1Kaori", "kT_FAVES2Kaori", "kT_FAVES3Kaori", "kT_FAVES4Kaori",
         "kT_FAVES5Kaori", "kT_FAVES6Kaori", "kT_FAVES7Kaori", "kT_FAVES8Kaori",
         "kT_FAVES9Kaori", "kT_FAVES10Kaori", "kT_FAVES11Kaori", "kT_FAVES12Kaori"},
        {"kT_FAVES1Allegra", "kT_FAVES2Allegra", "kT_FAVES3Allegra", "kT_FAVES4Allegra",
         "kT_FAVES5Allegra", "kT_FAVES6Allegra", "kT_FAVES7Allegra", "kT_FAVES8Allegra",
         "kT_FAVES9Allegra", "kT_FAVES10Allegra", "kT_FAVES11Allegra", "kT_FAVES12Allegra"},
        {"kT_FAVES1Mac", "kT_FAVES2Mac", "kT_FAVES3Mac", "kT_FAVES4Mac",
         "kT_FAVES5Mac", "kT_FAVES6Mac", "kT_FAVES7Mac", "kT_FAVES8Mac",
         "kT_FAVES9Mac", "kT_FAVES10Mac", "kT_FAVES11Mac", "kT_FAVES12Mac"},
        {"kT_FAVES1Zoe", "kT_FAVES2Zoe", "kT_FAVES3Zoe", "kT_FAVES4Zoe",
         "kT_FAVES5Zoe", "kT_FAVES6Zoe", "kT_FAVES7Zoe", "kT_FAVES8Zoe",
         "kT_FAVES9Zoe", "kT_FAVES10Zoe", "kT_FAVES11Zoe", "kT_FAVES12Zoe"},
        {"kT_FAVES1Griff", "kT_FAVES2Griff", "kT_FAVES3Griff", "kT_FAVES4Griff",
         "kT_FAVES5Griff", "kT_FAVES6Griff", "kT_FAVES7Griff", "kT_FAVES8Griff",
         "kT_FAVES9Griff", "kT_FAVES10Griff", "kT_FAVES11Griff", "kT_FAVES12Griff"},
        {"kT_FAVES1Elise", "kT_FAVES2Elise", "kT_FAVES3Elise", "kT_FAVES4Elise",
         "kT_FAVES5Elise", "kT_FAVES6Elise", "kT_FAVES7Elise", "kT_FAVES8Elise",
         "kT_FAVES9Elise", "kT_FAVES10Elise", "kT_FAVES11Elise", "kT_FAVES12Elise"},
        {"kT_FAVES1Nate", "kT_FAVES2Nate", "kT_FAVES3Nate", "kT_FAVES4Nate",
         "kT_FAVES5Nate", "kT_FAVES6Nate", "kT_FAVES7Nate", "kT_FAVES8Nate",
         "kT_FAVES9Nate", "kT_FAVES10Nate", "kT_FAVES11Nate", "kT_FAVES12Nate"},
        {"kT_FAVES1Psymon", "kT_FAVES2Psymon", "kT_FAVES3Psymon", "kT_FAVES4Psymon",
         "kT_FAVES5Psymon", "kT_FAVES6Psymon", "kT_FAVES7Psymon", "kT_FAVES8Psymon",
         "kT_FAVES9Psymon", "kT_FAVES10Psymon", "kT_FAVES11Psymon", "kT_FAVES12Psymon"},
        {"kT_FAVES1Viggo", "kT_FAVES2Viggo", "kT_FAVES3Viggo", "kT_FAVES4Viggo",
         "kT_FAVES5Viggo", "kT_FAVES6Viggo", "kT_FAVES7Viggo", "kT_FAVES8Viggo",
         "kT_FAVES9Viggo", "kT_FAVES10Viggo", "kT_FAVES11Viggo", "kT_FAVES12Viggo"},
    };
    for (int i = 0; i < 12; i++) {
        char textName[16];
        sprintf(textName, "FAVES%d", i + 1);
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(textName)));
        if (text) {
            text->setUnicodeStringByID(GetHashValue32(stringIDs[mCharID][i]));
        }
    }
}
#endif

INCLUDE_ASM("fe/festateriderbio", fillQnAInfo__16cFEStateRiderBio);
#ifdef SKIP_ASM
// Fills the four lines of the question and answer page for the chosen rider.
void cFEStateRiderBio::fillQnAInfo()
{
    const char* stringIDs[10][4] = {
        {"kT_QNA1Moby", "kT_QNA2Moby", "kT_QNA3Moby", "kT_QNA4Moby"},
        {"kT_QNA1Kaori", "kT_QNA2Kaori", "kT_QNA3Kaori", "kT_QNA4Kaori"},
        {"kT_QNA1Allegra", "kT_QNA2Allegra", "kT_QNA3Allegra", "kT_QNA4Allegra"},
        {"kT_QNA1Mac", "kT_QNA2Mac", "kT_QNA3Mac", "kT_QNA4Mac"},
        {"kT_QNA1Zoe", "kT_QNA2Zoe", "kT_QNA3Zoe", "kT_QNA4Zoe"},
        {"kT_QNA1Griff", "kT_QNA2Griff", "kT_QNA3Griff", "kT_QNA4Griff"},
        {"kT_QNA1Elise", "kT_QNA2Elise", "kT_QNA3Elise", "kT_QNA4Elise"},
        {"kT_QNA1Nate", "kT_QNA2Nate", "kT_QNA3Nate", "kT_QNA4Nate"},
        {"kT_QNA1Psymon", "kT_QNA2Psymon", "kT_QNA3Psymon", "kT_QNA4Psymon"},
        {"kT_QNA1Viggo", "kT_QNA2Viggo", "kT_QNA3Viggo", "kT_QNA4Viggo"},
    };
    for (int i = 0; i < 4; i++) {
        char textName[16];
        sprintf(textName, "QNA%d", i + 1);
        cUIText* text = static_cast<cUIText*>(mpScreen->getObjectByHashName(GetHashValue32(textName)));
        if (text) {
            text->setUnicodeStringByID(GetHashValue32(stringIDs[mCharID][i]));
        }
    }
}
#endif

INCLUDE_ASM("fe/festateriderbio", fillBioInfo__16cFEStateRiderBio);
#ifdef SKIP_ASM
void cFEStateRiderBio::fillBioInfo()
{
    cUITextScroll* bio = static_cast<cUITextScroll*>(
        mpScreen->getObjectByHashName(GetHashValue32("BIOAutoScrollText")));
    if (bio) {
        cBECharacterInterface* character =
            static_cast<cBECharacterInterface*>(cBE::getBE()->getInterface(kInt_Character));
        char stringName[64];
        sprintf(stringName, "kT_FULLBIO1%s", character->getShortNameByCharacter(mCharID, 0));
        bio->clearBuffer();
        bio->addUnicodeStringByID(GetHashValue32(stringName));
    }
}
#endif

INCLUDE_RODATA("fe/festateriderbio", D_0045E398);

INCLUDE_RODATA("fe/festateriderbio", D_0045E3A8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E3B8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E3C8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E3D8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E3E8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E3F8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E408);

INCLUDE_RODATA("fe/festateriderbio", D_0045E418);

INCLUDE_RODATA("fe/festateriderbio", D_0045E428);

INCLUDE_RODATA("fe/festateriderbio", D_0045E438);

INCLUDE_RODATA("fe/festateriderbio", D_0045E450);

INCLUDE_RODATA("fe/festateriderbio", D_0045E460);

INCLUDE_RODATA("fe/festateriderbio", D_0045E470);

INCLUDE_RODATA("fe/festateriderbio", D_0045E498);

INCLUDE_RODATA("fe/festateriderbio", D_0045E4A8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E4B8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E4C8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E4D8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E4E8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E4F8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E508);

INCLUDE_RODATA("fe/festateriderbio", D_0045E518);

INCLUDE_RODATA("fe/festateriderbio", D_0045E528);

INCLUDE_RODATA("fe/festateriderbio", D_0045E538);

INCLUDE_RODATA("fe/festateriderbio", D_0045E548);

INCLUDE_RODATA("fe/festateriderbio", D_0045E558);

INCLUDE_RODATA("fe/festateriderbio", D_0045E568);

INCLUDE_RODATA("fe/festateriderbio", D_0045E578);

INCLUDE_RODATA("fe/festateriderbio", D_0045E588);

INCLUDE_RODATA("fe/festateriderbio", D_0045E598);

INCLUDE_RODATA("fe/festateriderbio", D_0045E5A8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E5B8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E5C8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E5D8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E5E8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E5F8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E608);

INCLUDE_RODATA("fe/festateriderbio", D_0045E618);

INCLUDE_RODATA("fe/festateriderbio", D_0045E628);

INCLUDE_RODATA("fe/festateriderbio", D_0045E638);

INCLUDE_RODATA("fe/festateriderbio", D_0045E648);

INCLUDE_RODATA("fe/festateriderbio", D_0045E658);

INCLUDE_RODATA("fe/festateriderbio", D_0045E668);

INCLUDE_RODATA("fe/festateriderbio", D_0045E678);

INCLUDE_RODATA("fe/festateriderbio", D_0045E688);

INCLUDE_RODATA("fe/festateriderbio", D_0045E698);

INCLUDE_RODATA("fe/festateriderbio", D_0045E6A8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E6B8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E6C8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E6D8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E6E8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E6F8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E708);

INCLUDE_RODATA("fe/festateriderbio", D_0045E718);

INCLUDE_RODATA("fe/festateriderbio", D_0045E728);

INCLUDE_RODATA("fe/festateriderbio", D_0045E738);

INCLUDE_RODATA("fe/festateriderbio", D_0045E748);

INCLUDE_RODATA("fe/festateriderbio", D_0045E758);

INCLUDE_RODATA("fe/festateriderbio", D_0045E768);

INCLUDE_RODATA("fe/festateriderbio", D_0045E778);

INCLUDE_RODATA("fe/festateriderbio", D_0045E788);

INCLUDE_RODATA("fe/festateriderbio", D_0045E798);

INCLUDE_RODATA("fe/festateriderbio", D_0045E7A8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E7B8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E7C8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E7D8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E7E8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E7F8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E808);

INCLUDE_RODATA("fe/festateriderbio", D_0045E818);

INCLUDE_RODATA("fe/festateriderbio", D_0045E828);

INCLUDE_RODATA("fe/festateriderbio", D_0045E838);

INCLUDE_RODATA("fe/festateriderbio", D_0045E848);

INCLUDE_RODATA("fe/festateriderbio", D_0045E858);

INCLUDE_RODATA("fe/festateriderbio", D_0045E868);

INCLUDE_RODATA("fe/festateriderbio", D_0045E878);

INCLUDE_RODATA("fe/festateriderbio", D_0045E888);

INCLUDE_RODATA("fe/festateriderbio", D_0045E898);

INCLUDE_RODATA("fe/festateriderbio", D_0045E8A8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E8B8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E8C8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E8D8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E8E8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E8F8);

INCLUDE_RODATA("fe/festateriderbio", D_0045E908);

INCLUDE_RODATA("fe/festateriderbio", D_0045E918);

INCLUDE_RODATA("fe/festateriderbio", D_0045E928);

INCLUDE_RODATA("fe/festateriderbio", D_0045E938);

INCLUDE_RODATA("fe/festateriderbio", D_0045E948);

INCLUDE_RODATA("fe/festateriderbio", D_0045E958);

INCLUDE_RODATA("fe/festateriderbio", D_0045E968);

INCLUDE_RODATA("fe/festateriderbio", D_0045E978);

INCLUDE_RODATA("fe/festateriderbio", D_0045E988);

INCLUDE_RODATA("fe/festateriderbio", D_0045E998);

INCLUDE_RODATA("fe/festateriderbio", D_0045EAD8);

INCLUDE_RODATA("fe/festateriderbio", D_0045EAE8);

INCLUDE_RODATA("fe/festateriderbio", D_0045EAF8);

INCLUDE_RODATA("fe/festateriderbio", D_0045EB08);

INCLUDE_RODATA("fe/festateriderbio", D_0045EB18);

INCLUDE_RODATA("fe/festateriderbio", D_0045EB28);

INCLUDE_RODATA("fe/festateriderbio", D_0045EB38);

INCLUDE_RODATA("fe/festateriderbio", D_0045EB48);

INCLUDE_RODATA("fe/festateriderbio", D_0045EB58);

INCLUDE_RODATA("fe/festateriderbio", D_0045EB68);

INCLUDE_RODATA("fe/festateriderbio", D_0045EB78);

INCLUDE_RODATA("fe/festateriderbio", D_0045EB88);

INCLUDE_RODATA("fe/festateriderbio", D_0045EB98);

INCLUDE_RODATA("fe/festateriderbio", D_0045EBA8);

INCLUDE_RODATA("fe/festateriderbio", D_0045EBB8);

INCLUDE_RODATA("fe/festateriderbio", D_0045EBC8);

INCLUDE_RODATA("fe/festateriderbio", D_0045EBD8);

INCLUDE_RODATA("fe/festateriderbio", D_0045EBE8);

INCLUDE_RODATA("fe/festateriderbio", D_0045EBF8);

INCLUDE_RODATA("fe/festateriderbio", D_0045EC08);

INCLUDE_RODATA("fe/festateriderbio", D_0045EC18);

INCLUDE_RODATA("fe/festateriderbio", D_0045EC28);

INCLUDE_RODATA("fe/festateriderbio", D_0045EC38);

INCLUDE_RODATA("fe/festateriderbio", D_0045EC48);

INCLUDE_RODATA("fe/festateriderbio", D_0045EC58);

INCLUDE_RODATA("fe/festateriderbio", D_0045EC70);

INCLUDE_RODATA("fe/festateriderbio", D_0045EC88);

INCLUDE_RODATA("fe/festateriderbio", D_0045ECA0);

INCLUDE_RODATA("fe/festateriderbio", D_0045ECB8);

INCLUDE_RODATA("fe/festateriderbio", D_0045ECD0);

INCLUDE_RODATA("fe/festateriderbio", D_0045ECE8);

INCLUDE_RODATA("fe/festateriderbio", D_0045ED00);

INCLUDE_RODATA("fe/festateriderbio", D_0045ED18);

INCLUDE_RODATA("fe/festateriderbio", D_0045ED30);

INCLUDE_RODATA("fe/festateriderbio", D_0045ED48);

INCLUDE_RODATA("fe/festateriderbio", D_0045ED60);

INCLUDE_RODATA("fe/festateriderbio", D_0045ED78);

INCLUDE_RODATA("fe/festateriderbio", D_0045ED88);

INCLUDE_RODATA("fe/festateriderbio", D_0045ED98);

INCLUDE_RODATA("fe/festateriderbio", D_0045EDA8);

INCLUDE_RODATA("fe/festateriderbio", D_0045EDB8);

INCLUDE_RODATA("fe/festateriderbio", D_0045EDC8);

INCLUDE_RODATA("fe/festateriderbio", D_0045EDD8);

INCLUDE_RODATA("fe/festateriderbio", D_0045EDE8);

INCLUDE_RODATA("fe/festateriderbio", D_0045EDF8);

INCLUDE_RODATA("fe/festateriderbio", D_0045EE08);

INCLUDE_RODATA("fe/festateriderbio", D_0045EE18);

INCLUDE_RODATA("fe/festateriderbio", D_0045EE28);

INCLUDE_RODATA("fe/festateriderbio", D_0045EE38);

INCLUDE_RODATA("fe/festateriderbio", D_0045EE48);

INCLUDE_RODATA("fe/festateriderbio", D_0045EE58);

INCLUDE_RODATA("fe/festateriderbio", D_0045EE68);

INCLUDE_RODATA("fe/festateriderbio", D_0045EE78);

INCLUDE_RODATA("fe/festateriderbio", D_0045EE88);

INCLUDE_RODATA("fe/festateriderbio", D_0045EE98);

INCLUDE_RODATA("fe/festateriderbio", D_0045EEA8);

INCLUDE_RODATA("fe/festateriderbio", D_0045EEB8);

INCLUDE_RODATA("fe/festateriderbio", D_0045EEC8);

INCLUDE_RODATA("fe/festateriderbio", D_0045EED8);

INCLUDE_RODATA("fe/festateriderbio", D_0045EEE8);

INCLUDE_RODATA("fe/festateriderbio", D_0045EEF8);

INCLUDE_RODATA("fe/festateriderbio", D_0045EF08);

INCLUDE_RODATA("fe/festateriderbio", D_0045EF18);

INCLUDE_RODATA("fe/festateriderbio", D_0045EF28);

INCLUDE_RODATA("fe/festateriderbio", D_0045EF38);

INCLUDE_RODATA("fe/festateriderbio", D_0045EF48);

INCLUDE_RODATA("fe/festateriderbio", D_0045EF58);

INCLUDE_RODATA("fe/festateriderbio", D_0045EF68);

INCLUDE_RODATA("fe/festateriderbio", D_0045EF78);

INCLUDE_RODATA("fe/festateriderbio", D_0045EF88);

INCLUDE_RODATA("fe/festateriderbio", D_0045EF98);

INCLUDE_RODATA("fe/festateriderbio", D_0045EFA8);

INCLUDE_RODATA("fe/festateriderbio", D_0045EFB8);

INCLUDE_RODATA("fe/festateriderbio", D_0045EFC8);

INCLUDE_RODATA("fe/festateriderbio", D_0045EFD8);

INCLUDE_RODATA("fe/festateriderbio", D_0045EFE8);

INCLUDE_RODATA("fe/festateriderbio", D_0045EFF8);

INCLUDE_RODATA("fe/festateriderbio", D_0045F008);

INCLUDE_RODATA("fe/festateriderbio", D_0045F018);

INCLUDE_RODATA("fe/festateriderbio", D_0045F028);

INCLUDE_RODATA("fe/festateriderbio", D_0045F038);

INCLUDE_RODATA("fe/festateriderbio", D_0045F048);

INCLUDE_RODATA("fe/festateriderbio", D_0045F058);

INCLUDE_RODATA("fe/festateriderbio", D_0045F068);

INCLUDE_RODATA("fe/festateriderbio", D_0045F078);

INCLUDE_RODATA("fe/festateriderbio", D_0045F088);

INCLUDE_RODATA("fe/festateriderbio", D_0045F098);

INCLUDE_RODATA("fe/festateriderbio", D_0045F0A8);

INCLUDE_RODATA("fe/festateriderbio", D_0045F0B8);

INCLUDE_RODATA("fe/festateriderbio", D_0045F0C8);

INCLUDE_RODATA("fe/festateriderbio", D_0045F0D8);

INCLUDE_RODATA("fe/festateriderbio", D_0045F0E8);

INCLUDE_RODATA("fe/festateriderbio", D_0045F0F8);

INCLUDE_RODATA("fe/festateriderbio", D_0045F108);

INCLUDE_RODATA("fe/festateriderbio", D_0045F118);

INCLUDE_RODATA("fe/festateriderbio", D_0045F128);

INCLUDE_RODATA("fe/festateriderbio", D_0045F138);

INCLUDE_RODATA("fe/festateriderbio", D_0045F148);

INCLUDE_RODATA("fe/festateriderbio", D_0045F158);

INCLUDE_RODATA("fe/festateriderbio", D_0045F168);

INCLUDE_RODATA("fe/festateriderbio", D_0045F178);

INCLUDE_RODATA("fe/festateriderbio", D_0045F188);

INCLUDE_RODATA("fe/festateriderbio", D_0045F198);

INCLUDE_RODATA("fe/festateriderbio", D_0045F1A8);

INCLUDE_RODATA("fe/festateriderbio", D_0045F1B8);

INCLUDE_RODATA("fe/festateriderbio", D_0045F1C8);

INCLUDE_RODATA("fe/festateriderbio", D_0045F1E0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F1F8);

INCLUDE_RODATA("fe/festateriderbio", D_0045F210);

INCLUDE_RODATA("fe/festateriderbio", D_0045F220);

INCLUDE_RODATA("fe/festateriderbio", D_0045F230);

INCLUDE_RODATA("fe/festateriderbio", D_0045F240);

INCLUDE_RODATA("fe/festateriderbio", D_0045F250);

INCLUDE_RODATA("fe/festateriderbio", D_0045F260);

INCLUDE_RODATA("fe/festateriderbio", D_0045F270);

INCLUDE_RODATA("fe/festateriderbio", D_0045F280);

INCLUDE_RODATA("fe/festateriderbio", D_0045F290);

INCLUDE_RODATA("fe/festateriderbio", D_0045F2A0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F2B0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F2C0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F2D0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F4B0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F4C0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F4D0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F4E0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F4F0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F500);

INCLUDE_RODATA("fe/festateriderbio", D_0045F510);

INCLUDE_RODATA("fe/festateriderbio", D_0045F520);

INCLUDE_RODATA("fe/festateriderbio", D_0045F530);

INCLUDE_RODATA("fe/festateriderbio", D_0045F540);

INCLUDE_RODATA("fe/festateriderbio", D_0045F550);

INCLUDE_RODATA("fe/festateriderbio", D_0045F560);

INCLUDE_RODATA("fe/festateriderbio", D_0045F570);

INCLUDE_RODATA("fe/festateriderbio", D_0045F580);

INCLUDE_RODATA("fe/festateriderbio", D_0045F590);

INCLUDE_RODATA("fe/festateriderbio", D_0045F5A0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F5B0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F5C0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F5D0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F5E0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F5F0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F600);

INCLUDE_RODATA("fe/festateriderbio", D_0045F610);

INCLUDE_RODATA("fe/festateriderbio", D_0045F620);

INCLUDE_RODATA("fe/festateriderbio", D_0045F630);

INCLUDE_RODATA("fe/festateriderbio", D_0045F640);

INCLUDE_RODATA("fe/festateriderbio", D_0045F650);

INCLUDE_RODATA("fe/festateriderbio", D_0045F660);

INCLUDE_RODATA("fe/festateriderbio", D_0045F670);

INCLUDE_RODATA("fe/festateriderbio", D_0045F680);

INCLUDE_RODATA("fe/festateriderbio", D_0045F690);

INCLUDE_RODATA("fe/festateriderbio", D_0045F6A0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F6B0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F6C0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F6D0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F6E0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F6F0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F700);

INCLUDE_RODATA("fe/festateriderbio", D_0045F710);

INCLUDE_RODATA("fe/festateriderbio", D_0045F720);

INCLUDE_RODATA("fe/festateriderbio", D_0045F730);

INCLUDE_RODATA("fe/festateriderbio", D_0045F7D0);

INCLUDE_ASM("fe/festateriderbio", onWidgetEvent__16cFEStateRiderBioP8cUIThingUi);
#ifdef SKIP_ASM
// On event 6, goes back to whichever state the front end says precedes the item; when the page list box changes,
// shows the chosen page.
void cFEStateRiderBio::onWidgetEvent(cUIThing* widget, unsigned int event)
{
    if (widget) {
        switch (event) {
        case cUIState::kONPREV: {
            cUIState* prev = getEngine()->mpCustomInterface->getPrevState(this, widget->getMiscData());
            if (prev != 0) {
                getEngine()->mStateStack.push(prev);
            }
            break;
        }
        case cUIState::kONCHANGE:
            mScreen = static_cast<cUIListBox*>(widget)->mCurrentEntry;
            setupBioScreen();
            break;
        }
    }
}
#endif

INCLUDE_RODATA("fe/festateriderbio", D_0045F7E0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F7F0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F800);

INCLUDE_RODATA("fe/festateriderbio", D_0045F810);

INCLUDE_RODATA("fe/festateriderbio", D_0045F830);

INCLUDE_RODATA("fe/festateriderbio", D_0045F848);

INCLUDE_RODATA("fe/festateriderbio", D_0045F858);

INCLUDE_RODATA("fe/festateriderbio", D_0045F870);

INCLUDE_RODATA("fe/festateriderbio", D_0045F888);

INCLUDE_RODATA("fe/festateriderbio", D_0045F8A0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F8B8);

INCLUDE_RODATA("fe/festateriderbio", D_0045F8D0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F8E8);

INCLUDE_RODATA("fe/festateriderbio", D_0045F8F8);

INCLUDE_RODATA("fe/festateriderbio", D_0045F910);

INCLUDE_RODATA("fe/festateriderbio", D_0045F928);

INCLUDE_RODATA("fe/festateriderbio", D_0045F940);

INCLUDE_RODATA("fe/festateriderbio", D_0045F958);

INCLUDE_RODATA("fe/festateriderbio", D_0045F970);

INCLUDE_RODATA("fe/festateriderbio", D_0045F988);

INCLUDE_RODATA("fe/festateriderbio", D_0045F9A0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F9B8);

INCLUDE_RODATA("fe/festateriderbio", D_0045F9D0);

INCLUDE_RODATA("fe/festateriderbio", D_0045F9E8);

INCLUDE_RODATA("fe/festateriderbio", D_0045FA00);

INCLUDE_RODATA("fe/festateriderbio", D_0045FA10);

INCLUDE_RODATA("fe/festateriderbio", D_0045FA20);

INCLUDE_RODATA("fe/festateriderbio", D_0045FA38);

INCLUDE_RODATA("fe/festateriderbio", D_0045FA50);

INCLUDE_RODATA("fe/festateriderbio", D_0045FA68);

