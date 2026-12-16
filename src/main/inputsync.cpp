#include "common.h"
#include "main/inputsync.h"
#include "input/input.h"
#include "input/inputpad.h"
#include "bx/memman.h"
#include "realmem.h"
#include "network/gamecomm.h"
#include "main/ssxapp.h"

INCLUDE_ASM("main/inputsync", __10cInputSyncii);
#ifdef SKIP_ASM
cInputSync::cInputSync(int bufferTicks, int numSamples)
{
    latency = bufferTicks;
    numsamples = numSamples;
    tick = 0;
    numsyncedpads = 0;
    sendlimit = bufferTicks * numSamples;
    // round the latency to whole samples of a second
    latency = 60 / numSamples * numSamples;
}
#endif

INCLUDE_ASM("main/inputsync", _$_10cInputSync);
#ifdef SKIP_ASM
cInputSync::~cInputSync()
{
    for (int i = 0; i < numsyncedpads; i++) {
        SyncedPad& pad = syncedpads[i];
        delete[] pad.samples;
        delete pad.destinationpad;
        delete pad.input;
    }
}
#endif

INCLUDE_ASM("main/inputsync", createlocalinput__10cInputSyncP6cInput);
#ifdef SKIP_ASM
cInput* cInputSync::createlocalinput(cInput* input)
{
    SyncedPad& pad = syncedpads[numsyncedpads++];
    pad.samples = new ("InputSamples", 0, 0) PadSample[latency];
    MEM_fill(pad.samples, 0, latency * sizeof(PadSample));
    for (int i = 0; i < latency; i++) {
        pad.samples[i].NumButtons = 24;
    }
    pad.readpos = 0;
    pad.writepos = sendlimit;
    pad.sourcepad = input->Pad;
    pad.destinationpad = new ("SyncedPad", 0, 0) cInputPad;
    pad.input = new ("SyncedInput", 0, 0) cInput(pad.destinationpad, input->Map);
    return pad.input;
}
#endif

INCLUDE_ASM("main/inputsync", createremoteinput__10cInputSyncP9cInputMap);
#ifdef SKIP_ASM
cInput* cInputSync::createremoteinput(cInputMap* map)
{
    SyncedPad& pad = syncedpads[numsyncedpads++];
    pad.samples = new ("InputSamples", 0, 0) PadSample[latency];
    MEM_fill(pad.samples, 0, latency * sizeof(PadSample));
    for (int i = 0; i < latency; i++) {
        pad.samples[i].NumButtons = 24;
    }
    pad.readpos = 0;
    pad.writepos = sendlimit;
    pad.sourcepad = 0;
    pad.destinationpad = new ("SyncedPad", 0, 0) cInputPad;
    pad.input = new ("SyncedInput", 0, 0) cInput(pad.destinationpad, map);
    return pad.input;
}
#endif

INCLUDE_RODATA("main/inputsync", D_0047C078);

INCLUDE_RODATA("main/inputsync", D_0047C088);

INCLUDE_RODATA("main/inputsync", D_0047C098);

INCLUDE_ASM("main/inputsync", preupdate__10cInputSync);
#ifdef SKIP_ASM
// The queue tests are written latency + (1 - numsamples) so that GCC keeps retail's latency + 1 then
// - numsamples (the plain form folds to latency - (numsamples - 1)). The session is read through the PSP's
// GameComm() and disconnected() inlines: without them the loop is short enough that the pad stride 24 is
// hoisted into a saved register (see docs/problematic_functions.md).
void cInputSync::preupdate()
{
    if (GameComm()->mState < 14)
        return;
    for (int i = 0; i < numsyncedpads; i++) {
        SyncedPad& pad = syncedpads[i];
        PadSample sample;
        CompressedSample compressed;
        if (!pad.sourcepad) {
            bool connected = false;
            if (GameComm()->m_bInGame) {
                if (!GameComm()->mError)
                    connected = !GameComm()->disconnected();
            }
            if (connected) {
                while (pad.writepos - pad.readpos < latency + (1 - numsamples)) {
                    if (!GameComm()->readPacket(0, &compressed, sizeof(compressed)))
                        break;
                    decompressinput(sample, compressed);
                    for (int j = 0; j < numsamples; j++) {
                        pad.samples[pad.writepos % latency] = sample;
                        pad.writepos++;
                    }
                }
            } else {
                // with nobody connected, queue empty samples
                MEM_fill(&compressed, 0, sizeof(compressed));
                compressed.NumButtons = 24;
                decompressinput(sample, compressed);
                while (pad.writepos - pad.readpos < latency + (1 - numsamples)) {
                    for (int j = 0; j < numsamples; j++) {
                        pad.samples[pad.writepos % latency] = sample;
                        pad.writepos++;
                    }
                }
            }
        } else if (pad.writepos - pad.readpos < sendlimit + (1 - numsamples)) {
            tick++;
            if (tick % numsamples == 0) {
                PadSample local;
                local.NumButtons = pad.sourcepad->getNumButtons();
                for (int button = 0; button < local.NumButtons; button++) {
                    local.Buttons[button] = pad.sourcepad->getButtonValue(button);
                }
                sendClientInput(local);
                for (int j = 0; j < numsamples; j++) {
                    pad.samples[pad.writepos % latency] = local;
                    pad.writepos++;
                }
                // send far enough ahead to cover the connection's latency, in whole samples
                int delay = static_cast<int>(GameComm()->getLatency() / SSXApp->TimerPeriod);
                if (delay < 2)
                    delay = 2;
                sendlimit = delay * numsamples;
                if (latency < sendlimit)
                    sendlimit = latency;
            }
        }
    }
}
#endif

INCLUDE_ASM("main/inputsync", postupdate__10cInputSync);
#ifdef SKIP_ASM
void cInputSync::postupdate() {}
#endif

INCLUDE_ASM("main/inputsync", aiinputready__C10cInputSync);
#ifdef SKIP_ASM
bool cInputSync::aiinputready() const
{
    cGameComm* comm = cGameComm::mGameComm;
    if (comm->mState < 14)
        return false;
    bool unpausing = comm->mUnPauseFlag != 0 || comm->mUnPauseTimer > 0;
    if (unpausing)
        return false;
    // every synced pad needs a sample waiting
    for (int i = 0; i < numsyncedpads; i++) {
        const SyncedPad& pad = syncedpads[i];
        if (pad.readpos == pad.writepos)
            return false;
    }
    return true;
}
#endif

INCLUDE_ASM("main/inputsync", aiupdate__10cInputSync);
#ifdef SKIP_ASM
bool cInputSync::aiupdate()
{
    if (cGameComm::mGameComm->mState < 14)
        return false;
    if (!aiinputready())
        return false;
    for (int i = 0; i < numsyncedpads; i++) {
        SyncedPad& pad = syncedpads[i];
        PadSample& sample = pad.samples[pad.readpos % latency];
        pad.destinationpad->update(sample.NumButtons, sample.Buttons);
        pad.readpos++;
    }
    return true;
}
#endif

INCLUDE_ASM("main/inputsync", sendClientInput__10cInputSyncRQ210cInputSync9PadSample);
#ifdef SKIP_ASM
void cInputSync::sendClientInput(PadSample& sample)
{
    CompressedSample compressed;
    int size = compressinput(sample, compressed);
    // the local copy gets the same rounding as the one the other machine receives
    decompressinput(sample, compressed);
    bool connected = false;
    if (cGameComm::mGameComm->m_bInGame) {
        if (!cGameComm::mGameComm->mError)
            connected = cGameComm::mGameComm->mConnected != 0;
    }
    if (connected)
        cGameComm::mGameComm->writePacket(0, &compressed, size);
}
#endif

INCLUDE_ASM("main/inputsync", compressinput__C10cInputSyncRCQ210cInputSync9PadSampleRQ210cInputSync16CompressedSample);
#ifdef SKIP_ASM
int cInputSync::compressinput(const PadSample& sample, CompressedSample& compressed) const
{
    compressed.NumButtons = sample.NumButtons;
    for (int j = 0; j < 3; j++) {
        compressed.Mask[j] = 0;
    }
    int count = 0;
    for (int i = 0; i < sample.NumButtons; i++) {
        unsigned char value = static_cast<unsigned char>(static_cast<int>(sample.Buttons[i] * 255.0f));
        if (value) {
            compressed.Mask[i >> 3] |= 1 << (i & 7);
            compressed.Values[count++] = value;
        }
    }
    return count + 4;
}
#endif

INCLUDE_ASM("main/inputsync", decompressinput__C10cInputSyncRQ210cInputSync9PadSampleRCQ210cInputSync16CompressedSample);
#ifdef SKIP_ASM
void cInputSync::decompressinput(PadSample& sample, const CompressedSample& compressed) const
{
    sample.NumButtons = compressed.NumButtons;
    MEM_fill(sample.Buttons, 0, sizeof(sample.Buttons));
    int count = 0;
    for (int i = 0; i < sample.NumButtons; i++) {
        if ((compressed.Mask[i >> 3] >> (i & 7)) & 1)
            sample.Buttons[i] = compressed.Values[count++] * (1.0f / 255.0f);
        else
            sample.Buttons[i] = 0.0f;
    }
}
#endif

