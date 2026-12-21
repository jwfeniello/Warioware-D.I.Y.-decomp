#include "wwdiy/center_exchange.h"
extern "C" {
extern unsigned char *gMpMgr;
void *GetMpSRMgr(unsigned char *);
void ResetMpHandle(unsigned char *), AssertMpHandleBusy(unsigned char *, int),
    SetMpRecvBuffer(unsigned char *, int buffer, int size), RegisterPendingChannelItem(void *, unsigned char *);
}
#define PARENT_MODE 0x23c3             /* MpMgr.parentMode */
/* In CenterLink: dataIn, and its port and partner's AID. */
#define DATA_IN 88
#define DATA_IN_PORT 128
#define DATA_IN_AID 132

/* Waits for a block of `size` bytes from the partner: from AID 1 as the host,
 * from 0, the host, otherwise. */
extern "C" void ReceiveFromPartner(unsigned char *scene, int port, int buffer, int size) {
  unsigned char *item;
  void *manager;
  unsigned char *session = gMpMgr;
  manager = GetMpSRMgr(session);
  unsigned char *link = scene = *(unsigned char **)(scene + 0x28e7c);
  ResetMpHandle(link + DATA_IN);
  AssertMpHandleBusy(link + DATA_IN, 0);
  *(int *)(link + DATA_IN_PORT) = port;
  int partner = session[PARENT_MODE];
  AssertMpHandleBusy(link + DATA_IN, 0);
  *(int *)(link + DATA_IN_AID) = partner;
  SetMpRecvBuffer(link + DATA_IN, buffer, size);
  RegisterPendingChannelItem(manager, link + DATA_IN);
}
