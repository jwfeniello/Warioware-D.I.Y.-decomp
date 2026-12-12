/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectMatchingChannelPeer main_0201e050_usa_SelectMatchingChannelPeer
#define QueueChannelTransition target_0201e300
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define MemCopyWrapper target_0201856c
#define RequestChannelState target_0201ef74
#define memcmp target_020a8d1c
/* NAMES END */
typedef unsigned char u8;
extern "C" {
unsigned DisableIrq();
void SetIrqDisableBit(unsigned);
void MemCopyWrapper(int), RequestChannelState(u8 *, int);
int QueueChannelTransition(u8 *, int),
    memcmp(const void *, const void *, unsigned);
}
struct Peer {
  u8 header[4], address[6], pad[62];
  unsigned short id;
  u8 rest[118];
  unsigned short active, padEnd;
};
struct InterruptGuard {
  unsigned prior;
  InterruptGuard() : prior(DisableIrq()) {}
  ~InterruptGuard() { SetIrqDisableBit(prior); }
};

extern "C" int SelectMatchingChannelPeer(u8 *s) {
  if (!*(unsigned short *)(s + 0x2374))
    MemCopyWrapper(0x16e1);
  if (*(int *)(s + 0x2378) == 4 && *(unsigned short *)(s + 0x2374)) {
    {
      InterruptGuard irq;
      Peer *selected = (Peer *)(s + 0x22b4);
      int found;
      int i;
      Peer *peer;
      int count;
      found = 0;
      count = s[0x25];
      for (i = 0; i < count; ++i) {
        peer = ((Peer *)(s + 0x1c94)) + i;
        if (peer->active &&
            !memcmp(peer->address, selected->address, 6) &&
            peer->id == selected->id) {
          found = 1;
          break;
        }
      }
      if (!found) {
        RequestChannelState(s, 3);
        return 0;
      }
    }
    s[0x1c90] = 0;
    s[0x1c91] = 0;
    s[0x1c92] = 0;
    QueueChannelTransition(s, 3);
    QueueChannelTransition(s, 6);
    return 1;
  }
  return 0;
}
