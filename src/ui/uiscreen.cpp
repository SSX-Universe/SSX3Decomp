#include "common.h"
#include "ui/uiengine.h"
#include "bx/memman.h"
#include "ui/uithing.h"
#include "ui/uiscreen.h"
#include "ui/uiprogress.h"
#include "ui/uianimation.h"
#include "ui/uiicon.h"
#include "ui/uimenu.h"
#include "ui/uilistbox.h"
#include "ui/uipair.h"
#include "ui/uislider.h"
#include "ui/uitext.h"
#include "ui/uitextscroll.h"
#include "ui/uivector.h"
#include "refpack.h"
#include "realmem.h"

#ifndef SKIP_ASM
// This unit's .sdata string literals, for its functions linked from asm.
char D_004A4788[] = "UIIcon";
char D_004A4790[] = "UIMenu";
char D_004A4798[] = "UIPair";
char D_004A47A0[] = "UIText";
#endif

INCLUDE_ASM("ui/uiscreen", deleteThread__9cUIThread);
#ifdef SKIP_ASM
void cUIThread::deleteThread()
{
    removeFromList();
    delete this;
}
#endif

INCLUDE_ASM("ui/uiscreen", _$_9cUIScreen);
#ifdef SKIP_ASM
cUIScreen::~cUIScreen()
{
    delete[] mppObjectList;
    if (mpBuffer && mAttrScreen.mBufferAlloc) {
        delete[] mpBuffer;
    }
}
#endif

INCLUDE_ASM("ui/uiscreen", setData__9cUIScreenP15tUIScreenHeader);
#ifdef SKIP_ASM
// Takes the screen's data, unpacking it into a buffer of its own if it is packed.
void cUIScreen::setData(tUIScreenHeader* pScreenHeader)
{
    char* data;
    int size = unpacksizez(pScreenHeader);
    if (size) {
        mpBuffer = new ("UIScreenData", 0x100, 0) char[size];
        data = mpBuffer;
        unpack(pScreenHeader, data);
        mAttrScreen.mBufferAlloc = true;
    } else {
        data = reinterpret_cast<char*>(pScreenHeader);
        mAttrScreen.mBufferAlloc = false;
    }
    mpScreenHeader = reinterpret_cast<tUIScreenHeader*>(data);
    mpKeyframeBlock = reinterpret_cast<tUIKeyframeBlock*>(data + mpScreenHeader->mFrameBlockOffset);
    mpObjectBlock = reinterpret_cast<tUIObjectBlock*>(data + mpScreenHeader->mObjectBlockOffset);
}
#endif

INCLUDE_ASM("ui/uiscreen", getFrameByIndex__9cUIScreenUs);
#ifdef SKIP_ASM
tUIFrameHeader* cUIScreen::getFrameByIndex(unsigned short index)
{
    tUIKeyframeBlock* block = mpKeyframeBlock;
    tUIFrameHeader* frame = reinterpret_cast<tUIFrameHeader*>(block + 1);
    for (unsigned int i = 0; i < block->mNumFrames; i++) {
        if (frame->mFrameNumber == index) {
            return frame;
        }
        frame = reinterpret_cast<tUIFrameHeader*>(reinterpret_cast<char*>(frame) + frame->mByteSize);
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uiscreen", getFrameByLabel__9cUIScreenUi);
#ifdef SKIP_ASM
// Returns the frame number of the keyframe labelled hashname, or 0xFFFF.
unsigned short cUIScreen::getFrameByLabel(unsigned int hashname)
{
    tUIKeyframeBlock* block = mpKeyframeBlock;
    tUIFrameHeader* frame = (tUIFrameHeader*)(block + 1);
    for (unsigned int i = 0; i < block->mNumFrames; i++) {
        if (frame->mHashID == hashname) {
            return frame->mFrameNumber;
        }
        frame = (tUIFrameHeader*)((char*)frame + frame->mByteSize);
    }
    return 0xFFFF;
}
#endif

INCLUDE_ASM("ui/uiscreen", getPrimaryThread__9cUIScreen);
#ifdef SKIP_ASM
cUIThread* cUIScreen::getPrimaryThread()
{
    cUIThread* thread = static_cast<cUIThread*>(mThreads.first());
    if (thread != 0) {
        for (; !thread->isSentinel(); thread = static_cast<cUIThread*>(thread->next())) {
            if (thread->isPrimary()) {
                return thread;
            }
        }
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uiscreen", jumpToFrame__9cUIScreenUs);
#ifdef SKIP_ASM
// Restarts the screen's animation at the given frame.
void cUIScreen::jumpToFrame(unsigned short frame)
{
    cUIThread* thread = getPrimaryThread();
    if (thread) {
        thread->deleteThread();
    }
    playFrame(frame, cUIThread::kTHREAD_PRIMARY);
}
#endif

INCLUDE_ASM("ui/uiscreen", playFrame__9cUIScreenUsQ29cUIThread5tType);
#ifdef SKIP_ASM
// Starts a thread playing from a frame. A new primary thread replaces the old one.
cUIThread* cUIScreen::playFrame(unsigned short frame, cUIThread::tType ThreadType)
{
    if (ThreadType == cUIThread::kTHREAD_PRIMARY) {
        cUIThread* primary = getPrimaryThread();
        if (primary != 0) {
            primary->deleteThread();
        }
    }
    cUIThread* pNewThread = new ("UIThread", 0x100, 0) cUIThread;
    pNewThread->setFrameIncrement(1);
    pNewThread->setCurrentFrameNumber(frame);
    pNewThread->setLastFrameNumber(0xFFFF);
    pNewThread->setStopFrameNumber(0xFFFF);
    pNewThread->setActive(true);
    pNewThread->setPrimary(ThreadType == cUIThread::kTHREAD_PRIMARY);
    mThreads.addToEnd(pNewThread);
    return pNewThread;
}
#endif

INCLUDE_RODATA("ui/uiscreen", D_00493E00);

INCLUDE_RODATA("ui/uiscreen", D_00493E10);

INCLUDE_ASM("ui/uiscreen", playFrameByThread__9cUIScreenP9cUIThread);
#ifdef SKIP_ASM
// Steps the thread towards its stop frame (or on, without one) and runs the packets of the frame it was on.
void cUIScreen::playFrameByThread(cUIThread* pThread)
{
    unsigned short frameNumber = pThread->getCurrentFrameNumber();
    pThread->setLastFrameNumber(pThread->getCurrentFrameNumber());
    if (pThread->getStopFrameNumber() != 0xFFFF) {
        if (pThread->getFrameIncrement() > 0) {
            if (pThread->getCurrentFrameNumber() < pThread->getStopFrameNumber()) {
                pThread->setCurrentFrameNumber(pThread->getCurrentFrameNumber() + pThread->getFrameIncrement());
            }
        } else if (pThread->getFrameIncrement() < 0) {
            if (pThread->getCurrentFrameNumber() > pThread->getStopFrameNumber()) {
                pThread->setCurrentFrameNumber(pThread->getCurrentFrameNumber() + pThread->getFrameIncrement());
            }
        }
    } else {
        pThread->setCurrentFrameNumber(pThread->getCurrentFrameNumber() + pThread->getFrameIncrement());
    }
    tUIFrameHeader* frame = getFrameByIndex(frameNumber);
    if (frame) {
        tUIKCPBase* packet = reinterpret_cast<tUIKCPBase*>(frame + 1);
        for (unsigned int i = 0; i < frame->mNumKCP; i++) {
            // The packet tags have no names in the PSP build; each is named by its parser.
            switch (packet->mTag) {
            case 0x10:
                parseKeyframePause(frame, packet, pThread);
                break;
            case 0x11:
                parseKeyframeJump(frame, packet, pThread);
                break;
            case 0x12:
                parseKeyframeSpawn(frame, packet, pThread);
                break;
            case 0x20:
                parseObjectAnim(frame, packet, pThread);
                break;
            case 0x21:
                parseObjectSetPos(frame, packet, pThread);
                break;
            case 0x22:
                parseObjectVisible(frame, packet, pThread);
                break;
            case 0x30:
                parseEventTrigger(frame, packet, pThread);
                break;
            case 0x31:
                parseEventAudio(frame, packet, pThread);
                break;
            case 0x40:
                parseScreenStart(frame, packet, pThread);
                break;
            case 0x41:
                parseScreenEnd(frame, packet, pThread);
                break;
            case 0x42:
                parseScreenFocusGain(frame, packet, pThread);
                break;
            case 0x43:
                parseScreenFocusLose(frame, packet, pThread);
                break;
            }
            packet = reinterpret_cast<tUIKCPBase*>(reinterpret_cast<char*>(packet) + packet->mPacketSize);
        }
    }
}
#endif

INCLUDE_ASM("ui/uiscreen", parseKeyframePause__9cUIScreenP14tUIFrameHeaderP10tUIKCPBaseP9cUIThread);
#ifdef SKIP_ASM
// A pause keyframe stops the thread that reached it.
void cUIScreen::parseKeyframePause(tUIFrameHeader* pFrame, tUIKCPBase* pKCP, cUIThread* pThread)
{
    pThread->setActive(false);
}
#endif

INCLUDE_ASM("ui/uiscreen", parseKeyframeJump__9cUIScreenP14tUIFrameHeaderP10tUIKCPBaseP9cUIThread);
#ifdef SKIP_ASM
// A jump keyframe sends the thread to the frame with the packet's label.
void cUIScreen::parseKeyframeJump(tUIFrameHeader* pFrame, tUIKCPBase* pKCP, cUIThread* pThread)
{
    tUIKCPKeyframeJump* pPacket = static_cast<tUIKCPKeyframeJump*>(pKCP);
    tUIFrameHeader* pFindFrame = reinterpret_cast<tUIFrameHeader*>(mpKeyframeBlock + 1);
    for (unsigned int i = 0; i < mpKeyframeBlock->mNumFrames; i++) {
        if (pFindFrame->mHashID == pPacket->mFrameHashName) {
            pThread->setCurrentFrameNumber(pFindFrame->mFrameNumber);
            return;
        }
        pFindFrame = reinterpret_cast<tUIFrameHeader*>(reinterpret_cast<char*>(pFindFrame) + pFindFrame->mByteSize);
    }
}
#endif

INCLUDE_ASM("ui/uiscreen", parseKeyframeSpawn__9cUIScreenP14tUIFrameHeaderP10tUIKCPBaseP9cUIThread);
#ifdef SKIP_ASM
// A spawn keyframe starts a new thread at the frame with the packet's label.
void cUIScreen::parseKeyframeSpawn(tUIFrameHeader* pFrame, tUIKCPBase* pKCP, cUIThread* pThread)
{
    tUIKCPKeyframeSpawn* spawn = static_cast<tUIKCPKeyframeSpawn*>(pKCP);
    tUIFrameHeader* frame = reinterpret_cast<tUIFrameHeader*>(mpKeyframeBlock + 1);
    for (unsigned int i = 0; i < mpKeyframeBlock->mNumFrames; i++) {
        if (frame->mHashID == spawn->mFrameHashName) {
            playFrame(frame->mFrameNumber, cUIThread::kTHREAD_NORMAL);
            return;
        }
        frame = reinterpret_cast<tUIFrameHeader*>(reinterpret_cast<char*>(frame) + frame->mByteSize);
    }
}
#endif

INCLUDE_ASM("ui/uiscreen", parseObjectAnim__9cUIScreenP14tUIFrameHeaderP10tUIKCPBaseP9cUIThread);
#ifdef SKIP_ASM
// Starts the packet's animation on its object from the keyframe's frame.
void cUIScreen::parseObjectAnim(tUIFrameHeader* pFrame, tUIKCPBase* pKCP, cUIThread* pThread)
{
    tUIKCPObjectAnim* objectAnim = static_cast<tUIKCPObjectAnim*>(pKCP);
    cUIThing* thing = getObjectByHashName(objectAnim->mObjectHashID);
    if (thing) {
        cUIAnimation* anim = getEngine()->getAnimBank()->getAnimationByHashName(objectAnim->mAnimHashID);
        if (anim) {
            thing->playAnimation(anim, objectAnim->mPlayback, pFrame->mFrameNumber, false);
        }
    }
}
#endif

INCLUDE_ASM("ui/uiscreen", parseObjectSetPos__9cUIScreenP14tUIFrameHeaderP10tUIKCPBaseP9cUIThread);
#ifdef SKIP_ASM
void cUIScreen::parseObjectSetPos(tUIFrameHeader* pFrame, tUIKCPBase* pKCP, cUIThread* pThread)
{
    tUIKCPObjectSetPos* setPos = static_cast<tUIKCPObjectSetPos*>(pKCP);
    cUIThing* thing = getObjectByHashName(setPos->mObjectHashID);
    if (thing) {
        thing->deleteAnimation();
        thing->setChannelDataKCP(setPos->mNumChannels, reinterpret_cast<short*>(setPos + 1));
    }
}
#endif

INCLUDE_ASM("ui/uiscreen", parseObjectVisible__9cUIScreenP14tUIFrameHeaderP10tUIKCPBaseP9cUIThread);
#ifdef SKIP_ASM
// Not used on the PS2.
void cUIScreen::parseObjectVisible(tUIFrameHeader* pFrame, tUIKCPBase* pKCP, cUIThread* pThread)
{
}
#endif

INCLUDE_ASM("ui/uiscreen", parseEventAudio__9cUIScreenP14tUIFrameHeaderP10tUIKCPBaseP9cUIThread);
#ifdef SKIP_ASM
// Not used on the PS2.
void cUIScreen::parseEventAudio(tUIFrameHeader* pFrame, tUIKCPBase* pKCP, cUIThread* pThread)
{
}
#endif

INCLUDE_ASM("ui/uiscreen", parseEventTrigger__9cUIScreenP14tUIFrameHeaderP10tUIKCPBaseP9cUIThread);
#ifdef SKIP_ASM
// Offers the event to the parent state first, then to the game's custom interface.
void cUIScreen::parseEventTrigger(tUIFrameHeader* pFrame, tUIKCPBase* pKCP, cUIThread* pThread)
{
    tUIKCPEventTrigger* trigger = static_cast<tUIKCPEventTrigger*>(pKCP);
    if (!getParentState()->onScreenEvent(this, trigger->mEvent)) {
        cUICustomInterface* custom = getEngine()->getCustomInterface();
        if (custom) {
            custom->onScreenEvent(this, trigger->mEvent);
        }
    }
}
#endif

INCLUDE_ASM("ui/uiscreen", parseScreenFocusGain__9cUIScreenP14tUIFrameHeaderP10tUIKCPBaseP9cUIThread);
#ifdef SKIP_ASM
void cUIScreen::parseScreenFocusGain(tUIFrameHeader* pFrame, tUIKCPBase* pKCP, cUIThread* pThread)
{
    if (mpState) {
        mpState->setMode(cUIState::kGAINFOCUS);
    }
}
#endif

INCLUDE_ASM("ui/uiscreen", parseScreenFocusLose__9cUIScreenP14tUIFrameHeaderP10tUIKCPBaseP9cUIThread);
#ifdef SKIP_ASM
void cUIScreen::parseScreenFocusLose(tUIFrameHeader* pFrame, tUIKCPBase* pKCP, cUIThread* pThread)
{
    mRootGroup.setFocus(false);
    if (mpState) {
        mpState->setMode(cUIState::kLOSETRANSITION);
    }
}
#endif

INCLUDE_ASM("ui/uiscreen", parseScreenStart__9cUIScreenP14tUIFrameHeaderP10tUIKCPBaseP9cUIThread);
#ifdef SKIP_ASM
// Not used on the PS2.
void cUIScreen::parseScreenStart(tUIFrameHeader* pFrame, tUIKCPBase* pKCP, cUIThread* pThread)
{
}
#endif

INCLUDE_ASM("ui/uiscreen", parseScreenEnd__9cUIScreenP14tUIFrameHeaderP10tUIKCPBaseP9cUIThread);
#ifdef SKIP_ASM
void cUIScreen::parseScreenEnd(tUIFrameHeader* pFrame, tUIKCPBase* pKCP, cUIThread* pThread)
{
    pThread->setActive(false);
    if (mpState) {
        mpState->setMode(cUIState::kLOSEFOCUS);
    }
}
#endif

INCLUDE_ASM("ui/uiscreen", createAllObjects__9cUIScreen);
#ifdef SKIP_ASM
// Makes the screen's objects from its object block (records of varying size), then tells the state about each.
void cUIScreen::createAllObjects()
{
    tUIBaseObject* pObject = reinterpret_cast<tUIBaseObject*>(mpObjectBlock + 1);
    if (mpObjectBlock->mNumObjects) {
        mppObjectList = new ("UIScreenObjs", 0x20000000, 0) cUIThing*[mpObjectBlock->mNumObjects];
        MEM_fill(mppObjectList, 0, mpObjectBlock->mNumObjects * sizeof(cUIThing*));
    }

    cUIThing** pObjectPtr = mppObjectList;
    for (unsigned int i = 0; i < mpObjectBlock->mNumObjects; i++) {
        cUIThing* thing = createObjectByStruct(pObject);
        if (thing) {
            *pObjectPtr++ = thing;
            thing->setHashName(pObject->mHashID);
            rootGroupPushBack(thing);
        }
        pObject = reinterpret_cast<tUIBaseObject*>(reinterpret_cast<char*>(pObject) + pObject->mByteSize);
    }

    for (unsigned int j = 0; j < mpObjectBlock->mNumObjects; j++) {
        if (mppObjectList[j]) {
            getParentState()->onWidgetCreate(mppObjectList[j]);
        }
    }
}
#endif

INCLUDE_ASM("ui/uiscreen", createObjectByHashName__9cUIScreenUi);
#ifdef SKIP_ASM
cUIThing* cUIScreen::createObjectByHashName(unsigned int hashname)
{
    char* entry = reinterpret_cast<char*>(mpObjectBlock) + 4;
    for (unsigned int i = 0; i < mpObjectBlock->mNumObjects; i++) {
        tUIBaseObject* data = reinterpret_cast<tUIBaseObject*>(entry);
        if (data->mHashID == hashname) {
            cUIThing* thing = createObjectByStruct(data);
            thing->setHashName(hashname);
            return thing;
        }
        entry += data->mByteSize;
    }
    return 0;
}
#endif

INCLUDE_RODATA("ui/uiscreen", D_00493EF0);

INCLUDE_RODATA("ui/uiscreen", D_00493F00);

INCLUDE_RODATA("ui/uiscreen", D_00493F10);

INCLUDE_RODATA("ui/uiscreen", D_00493F20);

INCLUDE_RODATA("ui/uiscreen", D_00493F30);

INCLUDE_RODATA("ui/uiscreen", D_00493F40);

INCLUDE_RODATA("ui/uiscreen", D_00493F50);

INCLUDE_RODATA("ui/uiscreen", D_00493F60);

INCLUDE_ASM("ui/uiscreen", createObjectByStruct__9cUIScreenP13tUIBaseObject);
#ifdef SKIP_ASM
// Creates the UI thing a screen-data record describes. Groups, menus and text scrolls take the things their records
// name as children; pairs, progress bars, scroll bars and sliders take theirs as parts.
cUIThing* cUIScreen::createObjectByStruct(tUIBaseObject* pObject)
{
    switch (pObject->mTag) {
    case 0x11: {
        cUIIcon* icon = new ("UIIcon", 0x20000000, 0) cUIIcon(this, 0);
        icon->setUIData(pObject);
        return icon;
    }
    case 0x10: {
        cUIGroup* group = new ("cUIGroup", 0x20000000, 0) cUIGroup(this, 0);
        unsigned int* pHash = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pObject) + 0x24);
        for (unsigned int i = 0; i < *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pObject) + 0x20); i++) {
            cUIThing* thing = getObjectByHashName(*pHash);
            if (thing) {
                thing->removeFromList();
                thing->setParent(group);
                group->addToEnd(thing);
            }
            pHash++;
        }
        group->setUIData(pObject);
        return group;
    }
    case 0x12: {
        cUIListBox* listBox = new ("UIListBox", 0x20000000, 0) cUIListBox(this, 0);
        listBox->setUIData(pObject);
        return listBox;
    }
    case 0x13: {
        cUIMenu* menu = new ("UIMenu", 0x20000000, 0) cUIMenu(this, 0);
        unsigned int* pHash = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pObject) + 0x24);
        for (unsigned int i = 0; i < *(reinterpret_cast<unsigned char*>(pObject) + 0x20); i++) {
            cUIThing* thing = getObjectByHashName(*pHash);
            if (thing) {
                thing->removeFromList();
                thing->setParent(menu);
                menu->addToEnd(thing);
            }
            pHash++;
        }
        menu->setUIData(pObject);
        return menu;
    }
    case 0x15: {
        cUIPair* pair = new ("UIPair", 0x20000000, 0) cUIPair(this, 0);
        pair->setUIData(pObject);
        unsigned int* pHash = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pObject) + 0x20);
        cUIThing* entry = getObjectByHashName(*pHash);
        if (entry) {
            entry->removeFromList();
            entry->setParent(pair);
            pair->setEntry(entry);
        }
        pHash++;
        cUIThing* widget = getObjectByHashName(*pHash);
        if (widget) {
            widget->setOrientation(cUIThing::kORIENTATION_HORIZONTAL);
            widget->removeFromList();
            widget->setParent(pair);
            pair->setWidget(widget);
        }
        return pair;
    }
    case 0x19: {
        cUIProgress* progress = new ("cUIProgress", 0x20000000, 0) cUIProgress(this, 0);
        progress->setUIData(pObject);
        unsigned int* pHash = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pObject) + 0x20);
        cUIThing* background = getObjectByHashName(pHash[0]);
        if (background) {
            background->removeFromList();
            background->setParent(progress);
            progress->setBackgroundObject(background);
        }
        cUIThing* knob = getObjectByHashName(pHash[1]);
        if (knob) {
            knob->removeFromList();
            knob->setParent(progress);
            progress->setKnobObject(knob);
        }
        return progress;
    }
    case 0x21: {
        cUIScrollBar* scrollBar = new ("cUIScroll", 0x20000000, 0) cUIScrollBar(this, 0);
        scrollBar->setUIData(pObject);
        unsigned int* pHash = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pObject) + 0x20);
        cUIThing* background = getObjectByHashName(pHash[0]);
        if (background) {
            background->removeFromList();
            background->setParent(scrollBar);
            scrollBar->setBackgroundObject(background);
        }
        cUIThing* knob = getObjectByHashName(pHash[1]);
        if (knob) {
            knob->removeFromList();
            knob->setParent(scrollBar);
            scrollBar->setKnobObject(knob);
        }
        return scrollBar;
    }
    case 0x16: {
        cUISlider* slider = new ("cUISlider", 0x20000000, 0) cUISlider(this, 0);
        slider->setUIData(pObject);
        unsigned int* pHash = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(pObject) + 0x24);
        cUIThing* background = getObjectByHashName(pHash[0]);
        if (background) {
            background->removeFromList();
            background->setParent(slider);
            slider->setBackgroundObject(background);
        }
        cUIThing* knob = getObjectByHashName(pHash[1]);
        if (knob) {
            knob->removeFromList();
            knob->setParent(slider);
            slider->setKnobObject(knob);
        }
        return slider;
    }
    case 0x17: {
        cUIText* text = new ("UIText", 0x20000000, 0) cUIText(this, 0);
        text->setUIData(pObject);
        return text;
    }
    case 0x20: {
        tUITextScroll* pScrollData = reinterpret_cast<tUITextScroll*>(pObject);
        cUITextScroll* textScroll = new ("cUITextScroll", 0x20000000, 0) cUITextScroll(this, 0);
        unsigned int* pHash = reinterpret_cast<unsigned int*>(pScrollData + 1);
        for (unsigned int i = 0; i < pScrollData->mNumItems; i++) {
            cUIThing* thing = getObjectByHashName(*pHash);
            if (thing) {
                thing->removeFromList();
                thing->setParent(textScroll);
                textScroll->addToEnd(thing);
            }
            pHash++;
        }
        textScroll->setUIData(pObject);
        return textScroll;
    }
    case 0x18: {
        cUIVector* vector = new ("UIVector", 0x20000000, 0) cUIVector(this, 0);
        vector->setUIData(pObject);
        return vector;
    }
    }
    return 0;
}
#endif

INCLUDE_ASM("ui/uiscreen", onInput__9cUIScreenPC8cUIInput);
#ifdef SKIP_ASM
bool cUIScreen::onInput(const cUIInput* pInput)
{
    return mRootGroup.cUIGroup::onInput(pInput);
}
#endif

INCLUDE_ASM("ui/uiscreen", update__9cUIScreen);
#ifdef SKIP_ASM
// Advances the threads whose frame changed, deleting those that finished, then updates the objects at the
// primary thread's frame (or the first thread's, or 0xFFFF when there are none).
void cUIScreen::update()
{
    cUIThread* thread = static_cast<cUIThread*>(mThreads.first());
    if (thread != 0) {
        while (!thread->isSentinel()) {
            cUIThread* next = static_cast<cUIThread*>(thread->next());
            if (thread->getLastFrameNumber() != thread->getCurrentFrameNumber()) {
                playFrameByThread(thread);
                if (!thread->isActive()) {
                    thread->removeFromList();
                    delete thread;
                }
            }
            thread = next;
        }
    }
    unsigned short frame = 0xFFFF;
    cUIThread* primary = getPrimaryThread();
    if (primary != 0) {
        frame = primary->getCurrentFrameNumber();
    } else {
        cUIThread* first = static_cast<cUIThread*>(mThreads.first());
        if (first != 0) {
            frame = first->getCurrentFrameNumber();
        }
    }
    mRootGroup.update(frame);
}
#endif

INCLUDE_ASM("ui/uiscreen", getObjectByHashName__9cUIScreenUi);
#ifdef SKIP_ASM
cUIThing* cUIScreen::getObjectByHashName(unsigned int hashname)
{
    if (mppObjectList != 0) {
        for (unsigned int i = 0; i < mpObjectBlock->mNumObjects; i++) {
            cUIThing* object = mppObjectList[i];
            if (object != 0 && object->getHashName() == hashname) {
                return object;
            }
        }
    }
    return 0;
}
#endif
