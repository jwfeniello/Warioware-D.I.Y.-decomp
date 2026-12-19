/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DWCi_TransportProcess ov030_022220b8_usa_TransportProcess
#define gTransport target_0225319c
#define DWCs_GetTransConnection target_022222f8
#define OS_GetTick target_02094654
#define UnsignedLongLongDivide target_020b3f00
#define DWC_GetAIDList target_02217810
#define DWC_IsValidAID target_02217860
#define DWC_GetMyAID target_022177f4
#define DWCs_GetSendState target_02222310
#define DWCs_GetOutgoingBufferFreeSize target_0222272c
#define DWCs_FlushSendPool target_02221be0
#define DWCs_Send target_02222348
/* NAMES END */
#include "wwdiy/dwc_core.h"

extern "C" u64 OS_GetTick(), UnsignedLongLongDivide(u64, u64);
extern "C" Transport *gTransport;
extern "C" int DWC_GetAIDList(u8 **), DWC_IsValidAID(int), DWC_GetMyAID(),
    DWCs_GetSendState(int), DWCs_GetOutgoingBufferFreeSize(int);
extern "C" void DWCs_FlushSendPool(), DWCs_Send(int, const void *, int, int);
extern "C" TransportConnection *DWCs_GetTransConnection(int);

/* To be called each frame while connected: tells the game of players that
 * have been silent for too long, and sends the next part of each message. */
extern "C" void DWCi_TransportProcess() {
  if (!gTransport)
    return;
  u8 *aids;
  int count = DWC_GetAIDList(&aids);
  for (int i = 0; i < count; i++) {
    int aid = aids[i];
    DWCs_FlushSendPool();
    if (DWC_IsValidAID(aid)) {
      TransportConnection *connection = DWCs_GetTransConnection(aid);
      if (gTransport->timeoutCallback && connection->recvTimeout) {
        u64 now = OS_GetTick();
        if ((unsigned)UnsignedLongLongDivide((now - connection->lastRecvTick) << 6, DWC_TICKS_PER_MS) >
            connection->recvTimeout) {
          gTransport->timeoutCallback(aid);
          connection->lastRecvTick = now;
        }
      }
    }
    if (aid != DWC_GetMyAID() && DWCs_GetSendState(aid) == 1) {
      TransportConnection *connection = DWCs_GetTransConnection(aid);
      int part = gTransport->sendSplitMax;
      int left = connection->sendSize - connection->sentSize;
      if (left <= part)
        part = left;
      if (DWCs_GetOutgoingBufferFreeSize(aid) >= part) {
        DWCs_Send(aid, connection->sendBuffer + connection->sentSize, part, 1);
        connection->sentSize += part;
        if (connection->sentSize == connection->sendSize) {
          int size = connection->sendSize;
          connection->sendState = 0;
          connection->sendBuffer = 0;
          connection->sentSize = 0;
          connection->sendSize = 0;
          if (gTransport->sendCallback)
            gTransport->sendCallback(size, aid);
        }
      }
    }
  }
}
