#include "common.h"
#include "ui/uiengine.h"
#include "bx/memman.h"
#include "ui/uithing.h"
#include "ui/uiscreen.h"
#include "ui/uiprogress.h"
#include "ui/uianimation.h"
#include "refpack.h"
#include "realmem.h"

INCLUDE_ASM("ui/uiscreen", _$_11cUIProgress);
#ifdef SKIP_ASM
cUIProgress::~cUIProgress()
{
    delete mpObjBackground;
    delete mpObjKnob;
}
#endif

INCLUDE_ASM("ui/uiscreen", setUIData__11cUIProgressP13tUIBaseObject);
#ifdef SKIP_ASM
void cUIProgress::setUIData(tUIBaseObject* data)
{
    cUIThing::setUIData(data);
    mNumValues = 10;
    mBackWidth = 100;
}
#endif

INCLUDE_ASM("ui/uiscreen", render2D__11cUIProgressff);
#ifdef SKIP_ASM
void cUIProgress::render2D(float x, float y)
{
    if (mpObjBackground != 0 && mpObjKnob != 0) {
        float xPos = x + mPosition.x;
        float yPos = y + mPosition.y;
        mpObjBackground->render2D(xPos, yPos);
        mpObjKnob->render2D(xPos, yPos);
    }
}
#endif

INCLUDE_ASM("ui/uiscreen", update__11cUIProgressUs);
#ifdef SKIP_ASM
void cUIProgress::update(unsigned short frame)
{
    if (mpAnim) {
        mpAnim->updateThing(this, mAnimPlaybackStatus, frame);
        mpAnim->updateFrame(mAnimPlaybackStatus);
    }
    if (mpObjKnob != 0) {
        mpObjKnob->update(frame);
    }
    if (mpObjBackground != 0) {
        mpObjBackground->update(frame);
    }
}
#endif

INCLUDE_ASM("ui/uiscreen", setValue__11cUIProgressi);
#ifdef SKIP_ASM
void cUIProgress::setValue(int value)
{
    mValue = value;
    t3Vector size = t3Vector::Zero;
    if (mpObjBackground != 0) {
        mpObjBackground->getSize(size);
    }
    if (mpObjKnob != 0 && mNumValues != 0) {
        bool horizontal = mAttr.mOrientation == 0; // isHorizontal(), inline here
        if (horizontal) {
            size.x *= static_cast<float>(mValue) / static_cast<float>(mNumValues);
        } else {
            size.y *= static_cast<float>(mValue) / static_cast<float>(mNumValues);
        }
        mpObjKnob->setSize(size);
    }
}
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
void cUIScreen::setData(tUIScreenHeader* pHeader)
{
    char* data;
    int size = unpacksizez(pHeader);
    if (size) {
        mpBuffer = new ("UIScreenData", 0x100, 0) char[size];
        data = mpBuffer;
        unpack(pHeader, data);
        mAttrScreen.mBufferAlloc = true;
    } else {
        data = reinterpret_cast<char*>(pHeader);
        mAttrScreen.mBufferAlloc = false;
    }
    mpScreenHeader = reinterpret_cast<tUIScreenHeader*>(data);
    mpKeyframeBlock = reinterpret_cast<tUIKeyframeBlock*>(data + mpScreenHeader->mFrameBlockOffset);
    mpObjectBlock = reinterpret_cast<tUIObjectBlock*>(data + mpScreenHeader->mObjectBlockOffset);
}
#endif

INCLUDE_ASM("ui/uiscreen", getFrameByIndex__9cUIScreenUs);
#ifdef SKIP_ASM
tUIFrameHeader* cUIScreen::getFrameByIndex(unsigned short frameNumber)
{
    tUIKeyframeBlock* block = mpKeyframeBlock;
    tUIFrameHeader* frame = reinterpret_cast<tUIFrameHeader*>(block + 1);
    for (unsigned int i = 0; i < block->mNumFrames; i++) {
        if (frame->mFrameNumber == frameNumber) {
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
cUIThread* cUIScreen::playFrame(unsigned short frame, cUIThread::tType type)
{
    if (type == cUIThread::kTHREAD_PRIMARY) {
        cUIThread* primary = getPrimaryThread();
        if (primary != 0) {
            primary->deleteThread();
        }
    }
    cUIThread* thread = new ("UIThread", 0x100, 0) cUIThread;
    thread->setFrameIncrement(1);
    thread->setCurrentFrameNumber(frame);
    thread->setLastFrameNumber(0xFFFF);
    thread->setStopFrameNumber(0xFFFF);
    thread->setActive(true);
    thread->setPrimary(type == cUIThread::kTHREAD_PRIMARY);
    mThreads.addToEnd(thread);
    return thread;
}
#endif

INCLUDE_ASM("ui/uiscreen", playFrameByThread__9cUIScreenP9cUIThread);
#ifdef SKIP_ASM
// Steps the thread towards its stop frame (or on, without one) and runs the packets of the frame it was on.
void cUIScreen::playFrameByThread(cUIThread* thread)
{
    unsigned short frameNumber = thread->getCurrentFrameNumber();
    thread->setLastFrameNumber(thread->getCurrentFrameNumber());
    if (thread->getStopFrameNumber() != 0xFFFF) {
        if (thread->getFrameIncrement() > 0) {
            if (thread->getCurrentFrameNumber() < thread->getStopFrameNumber()) {
                thread->setCurrentFrameNumber(thread->getCurrentFrameNumber() + thread->getFrameIncrement());
            }
        } else if (thread->getFrameIncrement() < 0) {
            if (thread->getCurrentFrameNumber() > thread->getStopFrameNumber()) {
                thread->setCurrentFrameNumber(thread->getCurrentFrameNumber() + thread->getFrameIncrement());
            }
        }
    } else {
        thread->setCurrentFrameNumber(thread->getCurrentFrameNumber() + thread->getFrameIncrement());
    }
    tUIFrameHeader* frame = getFrameByIndex(frameNumber);
    if (frame) {
        tUIKCPBase* packet = reinterpret_cast<tUIKCPBase*>(frame + 1);
        for (unsigned int i = 0; i < frame->mNumKCP; i++) {
            // The packet tags have no names in the PSP build; each is named by its parser.
            switch (packet->mTag) {
            case 0x10:
                parseKeyframePause(frame, packet, thread);
                break;
            case 0x11:
                parseKeyframeJump(frame, packet, thread);
                break;
            case 0x12:
                parseKeyframeSpawn(frame, packet, thread);
                break;
            case 0x20:
                parseObjectAnim(frame, packet, thread);
                break;
            case 0x21:
                parseObjectSetPos(frame, packet, thread);
                break;
            case 0x22:
                parseObjectVisible(frame, packet, thread);
                break;
            case 0x30:
                parseEventTrigger(frame, packet, thread);
                break;
            case 0x31:
                parseEventAudio(frame, packet, thread);
                break;
            case 0x40:
                parseScreenStart(frame, packet, thread);
                break;
            case 0x41:
                parseScreenEnd(frame, packet, thread);
                break;
            case 0x42:
                parseScreenFocusGain(frame, packet, thread);
                break;
            case 0x43:
                parseScreenFocusLose(frame, packet, thread);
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
void cUIScreen::parseKeyframePause(tUIFrameHeader* pHeader, tUIKCPBase* pKCP, cUIThread* pThread)
{
    pThread->setActive(false);
}
#endif

INCLUDE_ASM("ui/uiscreen", parseKeyframeJump__9cUIScreenP14tUIFrameHeaderP10tUIKCPBaseP9cUIThread);
#ifdef SKIP_ASM
// A jump keyframe sends the thread to the frame with the packet's label.
void cUIScreen::parseKeyframeJump(tUIFrameHeader* pHeader, tUIKCPBase* pKCP, cUIThread* pThread)
{
    tUIKCPKeyframeJump* jump = static_cast<tUIKCPKeyframeJump*>(pKCP);
    tUIFrameHeader* frame = reinterpret_cast<tUIFrameHeader*>(mpKeyframeBlock + 1);
    for (unsigned int i = 0; i < mpKeyframeBlock->mNumFrames; i++) {
        if (frame->mHashID == jump->mFrameHashName) {
            pThread->setCurrentFrameNumber(frame->mFrameNumber);
            return;
        }
        frame = reinterpret_cast<tUIFrameHeader*>(reinterpret_cast<char*>(frame) + frame->mByteSize);
    }
}
#endif

INCLUDE_ASM("ui/uiscreen", parseKeyframeSpawn__9cUIScreenP14tUIFrameHeaderP10tUIKCPBaseP9cUIThread);
#ifdef SKIP_ASM
// A spawn keyframe starts a new thread at the frame with the packet's label.
void cUIScreen::parseKeyframeSpawn(tUIFrameHeader* pHeader, tUIKCPBase* pKCP, cUIThread* pThread)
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
void cUIScreen::parseObjectAnim(tUIFrameHeader* pHeader, tUIKCPBase* pKCP, cUIThread* pThread)
{
    tUIKCPObjectAnim* objectAnim = static_cast<tUIKCPObjectAnim*>(pKCP);
    cUIThing* thing = getObjectByHashName(objectAnim->mObjectHashID);
    if (thing) {
        cUIAnimation* anim = getEngine()->getAnimBank()->getAnimationByHashName(objectAnim->mAnimHashID);
        if (anim) {
            thing->playAnimation(anim, objectAnim->mPlayback, pHeader->mFrameNumber, false);
        }
    }
}
#endif

INCLUDE_ASM("ui/uiscreen", parseObjectSetPos__9cUIScreenP14tUIFrameHeaderP10tUIKCPBaseP9cUIThread);
#ifdef SKIP_ASM
void cUIScreen::parseObjectSetPos(tUIFrameHeader* pHeader, tUIKCPBase* pKCP, cUIThread* pThread)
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
void cUIScreen::parseObjectVisible(tUIFrameHeader* pHeader, tUIKCPBase* pKCP, cUIThread* pThread)
{
}
#endif

INCLUDE_ASM("ui/uiscreen", parseEventAudio__9cUIScreenP14tUIFrameHeaderP10tUIKCPBaseP9cUIThread);
#ifdef SKIP_ASM
// Not used on the PS2.
void cUIScreen::parseEventAudio(tUIFrameHeader* pHeader, tUIKCPBase* pKCP, cUIThread* pThread)
{
}
#endif

INCLUDE_ASM("ui/uiscreen", parseEventTrigger__9cUIScreenP14tUIFrameHeaderP10tUIKCPBaseP9cUIThread);
#ifdef SKIP_ASM
// Offers the event to the parent state first, then to the game's custom interface.
void cUIScreen::parseEventTrigger(tUIFrameHeader* pHeader, tUIKCPBase* pKCP, cUIThread* pThread)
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
void cUIScreen::parseScreenFocusGain(tUIFrameHeader* pHeader, tUIKCPBase* pKCP, cUIThread* pThread)
{
    if (mpState) {
        mpState->setMode(3);
    }
}
#endif

INCLUDE_ASM("ui/uiscreen", parseScreenFocusLose__9cUIScreenP14tUIFrameHeaderP10tUIKCPBaseP9cUIThread);
#ifdef SKIP_ASM
void cUIScreen::parseScreenFocusLose(tUIFrameHeader* pHeader, tUIKCPBase* pKCP, cUIThread* pThread)
{
    mRootGroup.setFocus(false);
    if (mpState) {
        mpState->setMode(6);
    }
}
#endif

INCLUDE_ASM("ui/uiscreen", parseScreenStart__9cUIScreenP14tUIFrameHeaderP10tUIKCPBaseP9cUIThread);
#ifdef SKIP_ASM
// Not used on the PS2.
void cUIScreen::parseScreenStart(tUIFrameHeader* pHeader, tUIKCPBase* pKCP, cUIThread* pThread)
{
}
#endif

INCLUDE_ASM("ui/uiscreen", parseScreenEnd__9cUIScreenP14tUIFrameHeaderP10tUIKCPBaseP9cUIThread);
#ifdef SKIP_ASM
void cUIScreen::parseScreenEnd(tUIFrameHeader* pHeader, tUIKCPBase* pKCP, cUIThread* pThread)
{
    pThread->setActive(false);
    if (mpState) {
        mpState->setMode(7);
    }
}
#endif

INCLUDE_ASM("ui/uiscreen", createAllObjects__9cUIScreen);
#ifdef SKIP_ASM
// Makes the screen's objects from its object block (records of varying size), then tells the state about each.
void cUIScreen::createAllObjects()
{
    tUIBaseObject* data = reinterpret_cast<tUIBaseObject*>(mpObjectBlock + 1);
    if (mpObjectBlock->mNumObjects) {
        mppObjectList = new ("UIScreenObjs", 0x20000000, 0) cUIThing*[mpObjectBlock->mNumObjects];
        MEM_fill(mppObjectList, 0, mpObjectBlock->mNumObjects * sizeof(cUIThing*));
    }

    cUIThing** list = mppObjectList;
    for (unsigned int i = 0; i < mpObjectBlock->mNumObjects; i++) {
        cUIThing* thing = createObjectByStruct(data);
        if (thing) {
            *list++ = thing;
            thing->setHashName(data->mHashID);
            rootGroupPushBack(thing);
        }
        data = reinterpret_cast<tUIBaseObject*>(reinterpret_cast<char*>(data) + data->mByteSize);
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

INCLUDE_ASM("ui/uiscreen", createObjectByStruct__9cUIScreenP13tUIBaseObject);

INCLUDE_ASM("ui/uiscreen", onInput__9cUIScreenPC8cUIInput);
#ifdef SKIP_ASM
bool cUIScreen::onInput(const cUIInput* input)
{
    return mRootGroup.cUIGroup::onInput(input);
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

INCLUDE_ASM("ui/uiscreen", _$_12cUIScrollBar);
#ifdef SKIP_ASM
cUIScrollBar::~cUIScrollBar()
{
    delete mpObjBackground;
    delete mpObjKnob;
}
#endif

INCLUDE_ASM("ui/uiscreen", setUIData__12cUIScrollBarP13tUIBaseObject);
#ifdef SKIP_ASM
void cUIScrollBar::setUIData(tUIBaseObject* data)
{
    cUIThing::setUIData(data);
}
#endif

INCLUDE_ASM("ui/uiscreen", render2D__12cUIScrollBarff);
#ifdef SKIP_ASM
void cUIScrollBar::render2D(float x, float y)
{
    if (mpObjBackground != 0 && mpObjKnob != 0) {
        float xPos = x + mPosition.x;
        float yPos = y + mPosition.y;
        if (mpObjBackground->isVisible()) {
            mpObjBackground->render2D(xPos, yPos);
        }
        if (mpObjKnob->isVisible()) {
            mpObjKnob->render2D(xPos, yPos);
        }
    }
}
#endif

INCLUDE_ASM("ui/uiscreen", setValues__12cUIScrollBariii);

INCLUDE_ASM("ui/uiscreen", setScrollVisibile__12cUIScrollBarb);
#ifdef SKIP_ASM
// The arrows and the hide-on-empty object are optional; the knob and background aren't.
void cUIScrollBar::setScrollVisibile(bool visible)
{
    if (mpUpArrow != 0) {
        mpUpArrow->setVisible(visible);
    }
    if (mpDownArrow != 0) {
        mpDownArrow->setVisible(visible);
    }
    if (mpHideOnEmpty != 0) {
        mpHideOnEmpty->setVisible(visible);
    }
    mpObjKnob->setVisible(visible);
    mpObjBackground->setVisible(visible);
}
#endif

INCLUDE_ASM("ui/uiscreen", _$_9cUISlider);

