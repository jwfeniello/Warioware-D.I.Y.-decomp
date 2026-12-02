typedef unsigned char u8;
struct PeerSlot {
  u8 data[0xc0];
  unsigned short timer, reserved;
};
struct ChannelState {
  char prefix[0x2378];
  int state, queue[16];
  u8 active, advance, cancel, pending, closing, flag, cached, modeA, modeB,
      flagC5, flagC6, pad;
  int request, processing;
  u8 requestChanged, recover, recoverReady, recoverFailed;
};
extern "C" {
unsigned target_02094b6c();
void target_02094b80(unsigned);
void target_0201856c(int);
int target_0201e4a8(u8 *), target_0201e16c(u8 *), target_0201e300(u8 *, int);
void target_020956d8(void *, void *, unsigned);
void target_0201ebe0(u8 *), target_0201eb48(u8 *), target_0201eab0(u8 *, int),
    target_0201f020(u8 *), target_0201f048(u8 *), target_0201ee1c(u8 *),
    target_0201a108(u8 *), target_0201def8(u8 *), target_0201ef74(u8 *, int),
    target_0201e908(u8 *), target_0201dc84(u8 *, int), target_0201dd94(u8 *),
    target_0201efdc(u8 *), target_0201ec24(u8 *);
}
struct InterruptGuard {
  unsigned prior;
  InterruptGuard() : prior(target_02094b6c()) {}
  ~InterruptGuard() { target_02094b80(prior); }
};

extern "C" void main_0201e4dc_usa_UpdateChannelState(u8 *s) {
  if (!*(int *)(s + 12))
    return;
  ChannelState &ch = *(ChannelState *)s;
  if (ch.recover) {
    InterruptGuard irq;
    if (!ch.recoverReady) {
      target_0201ebe0(s);
      return;
    }
    if (ch.recoverFailed) {
      target_0201eb48(s);
      target_0201eab0(s, 1);
    } else {
      ch.state = 3;
      for (int i = 0; i < 16; ++i)
        ch.queue[i] = 11;
      ch.active = 0;
      ch.advance = 0;
      ch.cancel = 0;
      ch.flag = 0;
      if (!s[0x1c90]) {
        target_0201eb48(s);
        target_0201eab0(s, 1);
      }
      if (s[0x1c90]) {
        s[0x1c90] = 0;
        ++s[0x1c92];
        target_0201e300(s, 6);
      }
    }
    ch.recover = 0;
    ch.recoverReady = 0;
    ch.recoverFailed = 0;
  }
  target_0201f020(s);
  target_0201f048(s);
  target_0201ee1c(s);
  if (target_0201e16c(s)) {
    target_0201a108(*(u8 **)(s + 0x1750));
    if ((*(u8 **)(s + 0x1750))[0x151a]) {
      if (ch.modeA)
        target_0201856c(0x18a2);
      else {
        target_0201def8(s);
        target_0201ef74(s, 4);
      }
    }
    if ((*(u8 **)(s + 0x1750))[0x151c])
      target_0201ef74(s, 5);
  }
  target_0201ebe0(s);
  u8 notify = 0;
  {
    InterruptGuard irq;
    if (ch.closing) {
      if (!ch.pending && !ch.state)
        target_0201856c(0x18d8);
      if (!target_0201e4a8(s)) {
        if (ch.processing == 1) {
          target_0201e908(s);
          target_0201ebe0(s);
        } else if (!ch.pending) {
          if (((volatile ChannelState *)s)->processing)
            target_0201dc84(s, 0);
          else {
            if (ch.modeA)
              target_0201dd94(s);
            if (ch.modeB)
              target_0201def8(s);
            target_0201e300(s, 3);
            target_0201e300(s, 0);
          }
        }
      }
    }
    if (target_0201e4a8(s)) {
      if (ch.requestChanged) {
        ch.requestChanged = 0;
        notify = 1;
      } else {
        ch.processing = ch.request;
        ch.request = 0;
      }
    }
  }
  if (notify) {
    target_0201efdc(s);
    return;
  }
  {
    InterruptGuard irq;
    if (ch.processing)
      return;
  }
  {
    InterruptGuard irq;
    for (int i = 0; i < 4; ++i) {
      PeerSlot &peer = ((PeerSlot *)(s + 0x1c94))[i];
      PeerSlot &incoming = ((PeerSlot *)(s + 0x1fa4))[i];
      if (peer.timer && !--peer.timer)
        incoming.timer = 0;
      if (peer.timer && !incoming.timer)
        peer.timer = 0;
      else if (incoming.timer == 1) {
        incoming.timer = 2;
        target_020956d8(&incoming, &peer, 0xc0);
        peer.timer = *(unsigned short *)(s + 0x26) + 60;
      }
    }
  }
  target_0201ec24(s);
  if (ch.state == 3 && ch.queue[0] == 5) {
    u8 reconnect;
    {
      InterruptGuard irq;
      reconnect = s[0x1c91];
      s[0x1c91] = 0;
    }
    if (reconnect) {
      target_0201efdc(s);
      s[0x1c90] = 1;
    }
  }
}
