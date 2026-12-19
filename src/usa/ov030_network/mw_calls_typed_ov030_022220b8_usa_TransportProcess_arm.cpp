/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TransportProcess ov030_022220b8_usa_TransportProcess
#define OS_GetTick target_02094654
#define UnsignedLongLongDivide target_020b3f00
#define DWC_GetAIDList target_02217810
#define DWCs_FlushSendPool target_02221be0
#define DWCs_Send target_02222348
/* NAMES END */
typedef unsigned char u8;
typedef unsigned long long u64;
extern "C" u64 OS_GetTick(), UnsignedLongLongDivide(u64, u64);
struct Peer {
  u8 *buffer;
  int pad[2], sent, pad2, total, pad3;
  u8 busy;
};
typedef void (*Timeout)(int);
typedef void (*Complete)(int, int);
extern "C" u8 *target_0225319c;
extern "C" int DWC_GetAIDList(u8 **), target_02217860(int), target_022177f4(),
    target_02222310(int), target_0222272c(int);
extern "C" void DWCs_FlushSendPool(), DWCs_Send(int, void *, int, int);
extern "C" Peer *target_022222f8(int);
extern "C" void TransportProcess() {
  if (!target_0225319c)
    return;
  u8 *ids;
  int count = DWC_GetAIDList(&ids);
  for (int i = 0; i < count; i++) {
    int id = ids[i];
    DWCs_FlushSendPool();
    if (target_02217860(id)) {
      u8 *peer = (u8 *)target_022222f8(id);
      if (*(Timeout *)(target_0225319c + 0x608) && *(unsigned *)(peer + 0x2c)) {
        u64 now = OS_GetTick();
        if ((unsigned)UnsignedLongLongDivide((now - *(u64 *)(peer + 0x24)) << 6,
                                      0x82ea) > *(unsigned *)(peer + 0x2c)) {
          (*(Timeout *)(target_0225319c + 0x608))(id);
          *(u64 *)(peer + 0x24) = now;
        }
      }
    }
    if (id != target_022177f4() && target_02222310(id) == 1) {
      Peer *peer = target_022222f8(id);
      int chunk = *(unsigned short *)(target_0225319c + 0x610);
      int remaining = peer->total - peer->sent;
      if (remaining <= chunk)
        chunk = remaining;
      if (target_0222272c(id) >= chunk) {
        DWCs_Send(id, peer->buffer + peer->sent, chunk, 1);
        peer->sent += chunk;
        if (peer->sent == peer->total) {
          int total = peer->total;
          peer->busy = 0;
          peer->buffer = 0;
          peer->sent = 0;
          peer->total = 0;
          if (*(Complete *)(target_0225319c + 0x600))
            (*(Complete *)(target_0225319c + 0x600))(total, id);
        }
      }
    }
  }
}
