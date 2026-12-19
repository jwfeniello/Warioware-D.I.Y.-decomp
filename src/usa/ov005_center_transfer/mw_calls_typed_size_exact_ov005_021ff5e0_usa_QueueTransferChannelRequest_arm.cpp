/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SendToPartner ov005_021ff5e0_usa_QueueTransferChannelRequest
#define AssertMpHandleBusy target_02018744
#define gMpMgr target_021a2b34
#define GetMpSRMgr target_0201d91c
#define GetMpConnectionMask target_0201e1ac
#define ResetMpHandle target_020186dc
#define SetMpSendData target_0201896c
#define RegisterChannelItem target_020199fc
/* NAMES END */
#include "wwdiy/center_exchange.h"
/* CenterLink.dataOut. */
struct Handle { unsigned char base[40]; int port; int aid; int unknown30; int destMask; };
struct Link { unsigned char head[12]; Handle dataOut; };
extern "C" {
extern unsigned char *gMpMgr;
void *GetMpSRMgr(unsigned char *);          /* the send/receive manager */
int GetMpConnectionMask(unsigned char *, int);   /* the AIDs connected */
void ResetMpHandle(Handle *), AssertMpHandleBusy(Handle *, int),
    SetMpSendData(Handle *, int data, int size), RegisterChannelItem(void *, Handle *);
}

/* Sends a block of `size` bytes to the partner with the link's data handle;
 * AreHandlesDone tells when it has arrived. */
extern "C" void SendToPartner(CenterScene *scene, int port, int data, int size) {
  unsigned char *session = gMpMgr;
  void *manager = GetMpSRMgr(session);
  Handle *handle = &((Link *)scene->link)->dataOut;
  ResetMpHandle(handle);
  AssertMpHandleBusy(handle, 0);
  handle->port = port;
  AssertMpHandleBusy(handle, 0);
  handle->aid = 1;
  AssertMpHandleBusy(handle, 0);
  handle->unknown30 = 1;
  int destMask = GetMpConnectionMask(session, 0);
  AssertMpHandleBusy(handle, 0);
  handle->destMask = destMask;
  SetMpSendData(handle, data, size);
  RegisterChannelItem(manager, handle);
}
