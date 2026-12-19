/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearMpPeer main_0201ac98_usa
#define ClearMpRemotePort main_0201aed4_usa
#define GetMpRecordSender main_0201b4fc_usa_body
#define ClearMpRecord main_0201b554_usa
#define SetMpRecordToSend main_0201b79c_usa_call
#define FindMpSenderOfRecord main_0201bf60_usa_call
#define NextMpSequence main_0201c338_usa_body
#define ClearMpSendRequest main_0201c3ac_usa
#define GetMpPacketPort main_0201d380_usa_call
#define ConstructMpMgr main_0201d5a0_usa_call
#define ConstructMpParentParam main_0201d67c_usa
#define DestructMpParentParam main_0201d68c_usa_call
#define DestructMpScanParam main_0201d6b0_usa_call
#define GetOrCreateMpMgr main_0201d754_usa_call
#define InitMpConfig main_0201d7d0_usa_call
#define SetMpMemoryFunctions main_0201d94c_usa_body
#define IsMpSessionBusy main_0201dc54_usa_body
#define GetMpError main_0201dc78_usa_body
#define CountMpChildren main_0201ddec_usa_call
#define OpenMpEntry main_0201de60_usa_body
#define CloseMpEntry main_0201de74_usa_body
#define IsMpConnected main_0201e16c_usa_call
#define GetMpOwnAid main_0201e18c_usa_call
#define GetMpConnectionMask main_0201e1ac_usa_call
#define IsMpAidConnected target_0201f214
#define gMpMgr target_021a2b34
#define OperatorNew target_02002840
#define ByteSwap16 target_02019234
#define GetMpConfig target_0201eb90
#define IsMpSenderListed target_02019c30
#define GetEncodedRecordSize target_0201bebc
#define ConstructMpSRMgr target_02019744
#define ConstructMpScanBuffers target_0201d690
#define SetMpSRMgr target_0201d8cc
#define ResetMpStateMachine target_0201e908
#define ClearMpConnections target_0201e980
#define ResetMpParentParam target_0201e9c0
#define ResetMpChildState target_0201ea30
/* NAMES END */
#include "wwdiy/multiplayer_calls.h"

void *OperatorNew(unsigned size);
unsigned short ByteSwap16(int value);
int IsMpAidConnected(MpMgr *session, unsigned aid);
MpConfig *GetMpConfig(MpMgr *session);
extern void *target_020c09d8[];
#define gMpMgrVtable target_020c09d8

/* ---- The send/receive manager (MpSRMgr) ----
 * Several of these take the manager without using it. */

/* A peer that is not connected; its data buffer stays. */
void ClearMpPeer(MpSRMgr *manager, MpPeer *peer)
{
  peer->connected = 0;
  peer->value = 0;
  peer->updated = 0;
  peer->changed = 0;
}

/* A free entry of the list of receivers the peers have opened. */
void ClearMpRemotePort(MpSRMgr *manager, MpRemotePort *port)
{
  port->tag = 0;
  port->aid = 0;
  port->port = 0;
  port->ready = 0;
  port->removed = 0;
  port->owner = 0;
}

/* The manager's own sender for one of its two record ports, 0 for any
 * other port. */
MpSysSendHandle *GetMpRecordSender(MpSRMgr *manager, int port)
{
  if (port == MP_PORT_RECORDS)
    return &manager->recordSender;
  if (port == MP_PORT_RECORDS_8_TO_10)
    return &manager->recordSender14;
  return 0;
}

/* An empty record: no kind, sent at once and only once. The payload is not
 * cleared. */
void ClearMpRecord(MpSRMgr *manager, MpRecord *record)
{
  record->kind = MP_RECORD_NONE;
  record->aid = 0;
  record->delay = 0;
  record->interval = 0;
}

/* Gives a record sender the record to send next, or none. */
void SetMpRecordToSend(MpSysSendHandle *sender, MpRecord *record)
{
  sender->record = record;
  sender->send.base.size = record != 0 ? GetEncodedRecordSize(sender->manager, record) : 0;
}

/* The record sender that is busy with `record`, 0 for none. */
MpSysSendHandle *FindMpSenderOfRecord(MpSRMgr *manager, MpRecord *record)
{
  if (IsMpSenderListed(manager, &manager->recordSender) != 0
      && manager->recordSender.record == record)
    return &manager->recordSender;
  if (IsMpSenderListed(manager, &manager->recordSender14) != 0
      && manager->recordSender14.record == record)
    return &manager->recordSender14;
  return 0;
}

/* Moves a record sequence number on: 1-255, then 1 again. */
void NextMpSequence(MpSRMgr *manager, int *sequence)
{
  int next;

  if (*sequence == 255)
    next = 1;
  else
    next = *sequence + 1;
  *sequence = next;
}

/* A free entry of the list of packets handed to WM. */
void ClearMpSendRequest(MpSRMgr *manager, MpSendRequest *request)
{
  request->sender = 0;
  request->packet = 0;
  request->id = 0;
  request->done = 0;
  request->failed = 0;
}

/* The port of a packet (bits 4-7 of its header), which says which handle it
 * belongs to. */
int GetMpPacketPort(const unsigned short *header, int reverseBytes)
{
  int value = *header;

  if (reverseBytes != 0)
    value = ByteSwap16(value);
  return (value >> 4) & 0xF;
}

/* ---- The session (MpMgr) ---- */

/* CMpMgr's constructor: no buffers, the default configuration, its own
 * send/receive manager, not started, no error. */
MpMgr *ConstructMpMgr(MpMgr *session)
{
  session->vtable = gMpMgrVtable;
  MP_MEMORY(session)->allocate = 0;
  MP_MEMORY(session)->release = 0;
  ConstructMpSRMgr(&session->sr);
  target_0201d67c(session->parentParamBuffer);      /* ConstructMpParentParam, below */
  ConstructMpScanBuffers(session->scanBufferSpace);
  session->wmBuffer = 0;
  session->mpRecvBuffer = 0;
  session->mpRecvBufferSize = 0;
  session->mpSendBuffer = 0;
  session->mpSendBufferSize = 0;
  target_0201d7d0(session);                         /* InitMpConfig, below */
  SetMpSRMgr(session, &session->sr);
  session->sessionValue = 0;
  ResetMpStateMachine(session);
  session->pendingError = MP_ERROR_NONE;
  session->error = MP_ERROR_NONE;
  session->errorRaised = 0;
  session->resetting = 0;
  session->resetDone = 0;
  session->resetFailed = 0;
  session->field17C8 = MP_AID_UNKNOWN;
  session->field17C9 = MP_AID_UNKNOWN;
  ClearMpConnections(session);
  ResetMpParentParam(session);
  session->field1A60 = 0;
  ResetMpChildState(session);
  return session;
}

/* MpMgr.parentParamBuffer and parentParam. */
typedef struct MpParentParamSpace {
  unsigned char space[0x60];
  void *aligned;
} MpParentParamSpace;

/* The constructor of the room for WM's parent parameters: finds the first
 * 32-byte aligned address in it. */
void ConstructMpParentParam(MpParentParamSpace *buffer)
{
  buffer->aligned = (void *)(((unsigned)buffer + 0x1f) & ~0x1f);
}

/* The empty destructors of that room and of the one for a scan's
 * parameters. */
void DestructMpParentParam(void)
{
}

void DestructMpScanParam(void)
{
}

/* The one wireless session, created on first use. */
MpMgr *GetOrCreateMpMgr(void)
{
  MpMgr *session;

  if (gMpMgr == 0) {
    session = OperatorNew(sizeof(MpMgr));
    if (session != 0)
      session = target_0201d5a0(session);           /* ConstructMpMgr, above */
    gMpMgr = session;
  }
  return gMpMgr;
}

/* The default configuration, for a game without players; the caller sets
 * what it needs before the session starts. */
void InitMpConfig(MpMgr *session)
{
  MpConfig *config = GetMpConfig(session);

  config->ggid = 0x3FFF23;
  config->maxEntry = 15;
  config->foundParentSlots = MP_MAX_FOUND_PARENTS;
  config->parentLifetime = 900;
  config->perPeerSize = 0;
  config->parentDataSize = 4;
  config->childDataSize = 4;
  config->maxPlayers = 1;
  config->dmaChannel = 3;
}

/* Gives the session the functions it allocates and frees buffers with. */
void SetMpMemoryFunctions(MpMgr *session, void *(*allocate)(unsigned size),
                      void (*release)(void *buffer))
{
  MP_MEMORY(session)->allocate = allocate;
  MP_MEMORY(session)->release = release;
}

/* Whether the session is changing state or has an error to report. */
int IsMpSessionBusy(MpMgr *session)
{
  return session->busy;
}

/* The error that stopped the session, enum MpError. */
int GetMpError(MpMgr *session)
{
  return session->error;
}

/* The number of children connected to this parent. */
int CountMpChildren(MpMgr *session)
{
  int count = 0;
  unsigned int aid;

  for (aid = MP_PARENT_AID + 1; aid < MP_MAX_PEERS; ++aid) {
    if (IsMpAidConnected(session, aid) != 0)
      ++count;
  }
  return count;
}

/* Parent: accepts new children, or stops accepting them. The next beacon
 * says so (UpdateChannelGameInfo). */
void OpenMpEntry(MpMgr *session)
{
  session->acceptingChildren = 1;
  session->entryChanged = 1;
}

void CloseMpEntry(MpMgr *session)
{
  session->acceptingChildren = 0;
  session->entryChanged = 1;
}

/* Whether this DS itself is connected, as a parent or a child. */
int IsMpConnected(MpMgr *session)
{
  int aid = session->field17C8;

  if (aid == MP_AID_UNKNOWN)
    return 0;
  else
    return IsMpAidConnected(session, aid);
}

/* This DS's AID, MP_AID_UNKNOWN while it is not connected. */
int GetMpOwnAid(MpMgr *session)
{
  if (target_0201e16c(session) != 0)                /* IsMpConnected, above */
    return session->field17C8;
  else
    return MP_AID_UNKNOWN;
}

/* One bit for each connected AID, this DS's own only with `includeSelf`. */
int GetMpConnectionMask(MpMgr *session, int includeSelf)
{
  int mask = 0;
  unsigned int aid;

  for (aid = 0; aid < MP_MAX_PEERS; ++aid) {
    if ((includeSelf != 0 || aid != target_0201e18c(session)) /* GetMpOwnAid, above */
        && IsMpAidConnected(session, aid) != 0)
      mask |= 1 << aid;
  }
  return mask;
}
