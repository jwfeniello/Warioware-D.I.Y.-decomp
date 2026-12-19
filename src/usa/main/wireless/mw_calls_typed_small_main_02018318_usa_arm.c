/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartMicInput main_02018318_usa_call
#define StopMicInput main_02018384_usa_call
#define ConstructNoteTracker main_020184c0_usa_call
#define ConstructByteRing main_020184e8_usa
#define ConstructMicInput main_020184f8_usa_call
#define DestructMicInput main_02018530_usa_call
#define ConstructMpSRHandle main_020185d8_usa_body
#define ResetMpSRHandleNothing main_02018740_usa_call
#define ConstructMpSendHandle main_0201880c_usa_call
#define ResetMpSendHandle main_02018850_usa
#define GetMpHandlePacketNumber main_02018a0c_usa_body
#define ConstructMpRecvHandle main_02018b58_usa_call
#define ResetMpRecvHandle main_02018b8c_usa
#define ByteSwap16 main_02019234_usa_body
#define ConstructMpSysSendHandle main_020196e4_usa_call
#define ConstructMpSysRecvHandle main_02019710_usa_call
#define DestructMpSysSendHandle main_02019864_usa_call
#define DestructMpSysRecvHandle main_02019878_usa_call
#define GetMpPeerValue main_0201a64c_usa_body
#define SetMpPacketDestMask main_0201a73c_usa_call
#define ConstructMpPacketRing main_0201a85c_usa
#define FreeMpBuffer main_0201a9a0_usa_call
#define FreeMpPacketBuffer main_0201a9c4_usa_call
#define GetMpPacketSlot main_0201aa14_usa_body
#define ReturnZero_02093934 target_02093934
#define PM_SetAmp target_0209bc20
#define StopMicInputSampling target_020183dc
#define MIC_Init target_0209b074
#define InitMicSampling target_02017760
#define ConstructMic target_020176e8
#define FreeMicSampling target_02017828
#define InitPitchDetector target_02017ab4
#define ResetNoteTracker target_02017e5c
#define gMpSRHandleVtable target_020c0a28
#define gMpSendHandleVtable target_020c0b0c
#define gMpRecvHandleVtable target_020c0ab0
#define gMpSysSendHandleVtable target_020c0aec
#define gMpSysRecvHandleVtable target_020c0a40
#define DestructMpSRHandleBase target_02018698
#define ReleaseMpBuffer target_0201e2ac
/* NAMES END */
#include "wwdiy/mic_input.h"
#include "wwdiy/multiplayer_calls.h"

/* ---- Microphone (CMic with pitch detection, MicInput) ---- */

void StopMicInputSampling(MicInput *mic);
int ReturnZero_02093934(void);         /* always 0; probably "runs on a DSi" */
void PM_SetAmp(int on);                /* power of the microphone's amplifier */
void MIC_Init(void);
void InitMicSampling(MicInput *mic, int rate, int bufferCount, int arg3, int arg4);
MicInput *ConstructMic(MicInput *mic);
void FreeMicSampling(MicInput *mic);
void InitPitchDetector(void *detector);
void ResetNoteTracker(NoteTracker *tracker);
NoteTracker *target_020184c0(NoteTracker *tracker); /* ConstructNoteTracker, below */
void target_020184e8(ByteRing *ring);               /* ConstructByteRing, below */
extern void *target_020c0904[];
#define gMicVtable target_020c0904

/* Switches the microphone on and prepares sampling (4000 is the rate, the
 * other numbers size the sample buffer). */
void StartMicInput(MicInput *mic)
{
  StopMicInputSampling(mic);
  if (ReturnZero_02093934() == 0)
    PM_SetAmp(0);
  if (ReturnZero_02093934() == 0) {
    MIC_Init();
    PM_SetAmp(1);
  }
  InitMicSampling(mic, 4000, 64, 3, 2);
  mic->frames = 0;
}

/* Switches the microphone off. */
void StopMicInput(MicInput *mic)
{
  StopMicInputSampling(mic);
  if (ReturnZero_02093934() == 0)
    PM_SetAmp(0);
}

/* The constructor of the note tracker: both rings empty, silent. */
NoteTracker *ConstructNoteTracker(NoteTracker *tracker)
{
  target_020184e8(&tracker->notes);
  target_020184e8(&tracker->modes);
  ResetNoteTracker(tracker);
  return tracker;
}

/* The constructor of a ring of bytes: empty. */
void ConstructByteRing(ByteRing *ring)
{
  ring->next = 0;
  ring->count = 0;
}

/* The constructor of the microphone input; sampling is off. */
MicInput *ConstructMicInput(MicInput *mic)
{
  ConstructMic(mic);
  InitPitchDetector(mic->pitchDetector);
  target_020184c0(&mic->tracker);
  mic->enabled = 0;
  return mic;
}

/* The destructor: the microphone goes off, its sample buffer is freed. */
MicInput *DestructMicInput(MicInput *mic)
{
  StopMicInputSampling(mic);
  if (ReturnZero_02093934() == 0)
    PM_SetAmp(0);
  mic->vtable = gMicVtable;
  FreeMicSampling(mic);
  return mic;
}

/* ---- Local wireless: the transfer handles ---- */

extern const MpHandleVtable gMpSRHandleVtable;        /* IMpSRHandle */
extern const MpHandleVtable gMpSendHandleVtable;        /* IMpSendHandle */
extern const MpHandleVtable gMpRecvHandleVtable;        /* IMpRecvHandle */
extern const MpHandleVtable gMpSysSendHandleVtable;        /* CSysSendHandle */
extern const MpHandleVtable gMpSysRecvHandleVtable;        /* CSysRecvHandle */
int target_02019234(int value);                     /* ByteSwap16, below */

/* IMpSRHandle's constructor: idle, nothing to transfer. */
MpSRHandle *ConstructMpSRHandle(MpSRHandle *handle)
{
  handle->vtable = &gMpSRHandleVtable;
  handle->state = MP_HANDLE_IDLE;
  handle->size = 0;
  handle->progress = 0;
  handle->finished = 0;
  handle->succeeded = 0;
  handle->windowSize = 0;
  handle->doneMask = 0;
  return handle;
}

/* IMpSRHandle's reset (vtable): nothing more to clear. */
void ResetMpSRHandleNothing(void)
{
}

/* IMpSendHandle's constructor: port 0, to every AID. */
MpSendHandle *ConstructMpSendHandle(MpSendHandle *sender)
{
  target_020185d8(&sender->base);                   /* ConstructMpSRHandle, above */
  sender->base.vtable = &gMpSendHandleVtable;
  sender->port = 0;
  sender->aid = 0;
  sender->field30 = 1;
  sender->destMask = 0xFFFF;
  target_02018850(sender);                          /* ResetMpSendHandle, below */
  return sender;
}

/* A sender's reset: no window acknowledged, the resend timer at 0. */
void ResetMpSendHandle(MpSendHandle *sender)
{
  *(unsigned *)sender->pad38 = 0;
  sender->windowAckMask = 0;
  sender->retryTimer = 0;
}

/* The number of the next packet, counted from the start of the transfer. */
unsigned GetMpHandlePacketNumber(const MpSRHandle *handle)
{
  return handle->packetIndex + handle->windowSize * handle->window;
}

/* IMpRecvHandle's constructor: port 0, from AID 0. */
MpRecvHandle *ConstructMpRecvHandle(MpRecvHandle *receiver)
{
  target_020185d8(&receiver->base);                 /* ConstructMpSRHandle, above */
  receiver->base.vtable = &gMpRecvHandleVtable;
  receiver->port = 0;
  receiver->aid = 0;
  target_02018b8c(receiver);                        /* ResetMpRecvHandle, below */
  return receiver;
}

/* A receiver's reset: no tag, no sender has claimed it, no gap. */
void ResetMpRecvHandle(MpRecvHandle *receiver)
{
  receiver->tag = 0;
  receiver->claimed = 0;
  receiver->skipped = 0;
}

/* Swaps the two bytes of a 16-bit number. */
unsigned short ByteSwap16(int value)
{
  return ((value >> 8) & 0xff) | ((value << 8) & 0xff00);
}

/* CSysSendHandle's constructor; the manager sets itself afterwards. */
MpSysSendHandle *ConstructMpSysSendHandle(MpSysSendHandle *sender)
{
  target_0201880c(&sender->send);                   /* ConstructMpSendHandle, above */
  sender->send.base.vtable = &gMpSysSendHandleVtable;
  sender->record = 0;
  sender->sequence = 0;
  return sender;
}

/* CSysRecvHandle's constructor: no record received yet. */
MpSysRecvHandle *ConstructMpSysRecvHandle(MpSysRecvHandle *receiver)
{
  target_02018b58(&receiver->recv);                 /* ConstructMpRecvHandle, above */
  receiver->recv.base.vtable = &gMpSysRecvHandleVtable;
  receiver->manager = 0;
  receiver->sequence = 0;
  receiver->lastSequence = -1;
  return receiver;
}

/* CSysSendHandle's destructor, then CSysRecvHandle's. */
MpSRHandle *DestructMpSysSendHandle(MpSRHandle *handle)
{
  DestructMpSRHandleBase(handle);
  return handle;
}

MpSRHandle *DestructMpSysRecvHandle(MpSRHandle *handle)
{
  DestructMpSRHandleBase(handle);
  return handle;
}

/* ---- The send/receive manager ---- */

/* The number a connected peer announced (MpPeer.value), 0 if there is no
 * such peer. */
int GetMpPeerValue(MpSRMgr *manager, unsigned int aid)
{
  if (aid < MP_MAX_PEERS && manager->peers[aid].connected != 0)
    return manager->peers[aid].value;
  else
    return 0;
}

/* Writes the second header word of a parent's packet: the AIDs it is for.
 * With `reverseBytes` it is stored byte-swapped. */
void SetMpPacketDestMask(const unsigned short *destMask, MpPacket *packet, int reverseBytes)
{
  int value = *destMask;

  if (reverseBytes != 0)
    value = target_02019234(value);                 /* ByteSwap16, above */
  *(unsigned short *)packet->payload = value;
}

/* Manager: no buffers for received packets (the constructor). */
void ConstructMpPacketRing(MpSRMgr *manager)
{
  manager->packetData = 0;
  manager->packetAids = 0;
  manager->packetSizes = 0;
}

/* Free a buffer of the session if there is one and clear the pointer. Two
 * copies, probably one for each type of buffer of a template. */
void FreeMpBuffer(MpMgr *session, void **buffer)
{
  if (*buffer != 0) {
    ReleaseMpBuffer(session, *buffer);
    *buffer = 0;
  }
}

void FreeMpPacketBuffer(MpMgr *session, void **buffer)
{
  if (*buffer != 0) {
    ReleaseMpBuffer(session, *buffer);
    *buffer = 0;
  }
}

/* The data of slot `slot` of the ring of received packets, 0 if there is
 * no such slot. */
unsigned char *GetMpPacketSlot(const MpSRMgr *manager, unsigned int slot)
{
  if (manager->packetData != 0 && slot < manager->packetSlots)
    return manager->packetData + manager->packetSlotSize * slot;
  else
    return 0;
}
