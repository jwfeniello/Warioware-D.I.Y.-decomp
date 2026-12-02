typedef unsigned char u8;
extern "C" {
unsigned target_02094b6c();
void target_02094b80(unsigned);
void target_0201856c(int), target_0201ef74(u8 *, int);
int target_0201e300(u8 *, int),
    target_020a8d1c(const void *, const void *, unsigned);
}
struct Peer {
  u8 header[4], address[6], pad[62];
  unsigned short id;
  u8 rest[118];
  unsigned short active, padEnd;
};
struct InterruptGuard {
  unsigned prior;
  InterruptGuard() : prior(target_02094b6c()) {}
  ~InterruptGuard() { target_02094b80(prior); }
};

extern "C" int main_0201e050_usa_SelectMatchingChannelPeer(u8 *s) {
  if (!*(unsigned short *)(s + 0x2374))
    target_0201856c(0x16e1);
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
            !target_020a8d1c(peer->address, selected->address, 6) &&
            peer->id == selected->id) {
          found = 1;
          break;
        }
      }
      if (!found) {
        target_0201ef74(s, 3);
        return 0;
      }
    }
    s[0x1c90] = 0;
    s[0x1c91] = 0;
    s[0x1c92] = 0;
    target_0201e300(s, 3);
    target_0201e300(s, 6);
    return 1;
  }
  return 0;
}
