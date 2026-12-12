/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateChannelState main_0201e4dc_usa_UpdateChannelState
#define QueueChannelTransition target_0201e300
#define UpdateChannelPendingFlag target_0201ebe0
#define MemCopyWrapper target_0201856c
#define HasChannelRequest target_0201e4a8
#define ResetChannelEntry target_0201eb48
#define ClearChannelPendingFlags target_0201eab0
#define RequestChannelTransition target_0201def8
#define RequestChannelState target_0201ef74
#define PollChannelReadyState target_0201efdc
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define GetChannelCurrentState target_0201e16c
#define MemCopyAsm target_020956d8
#define LatchChannelFlag target_0201f020
#define UpdateChannelStates target_0201f048
#define AdvanceChannelEntry target_0201ee1c
#define WirelessUpdate target_0201a108
#define ClearChannelEntries target_0201e908
#define CancelChannelPendingState target_0201dc84
#define RequestChannelClose_0201dd94 target_0201dd94
#define RunChannelHandlers target_0201ec24
/* NAMES END */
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
unsigned DisableIrq();
void SetIrqDisableBit(unsigned);
void MemCopyWrapper(int);
int HasChannelRequest(u8 *), GetChannelCurrentState(u8 *), QueueChannelTransition(u8 *, int);
void MemCopyAsm(void *, void *, unsigned);
void UpdateChannelPendingFlag(u8 *), ResetChannelEntry(u8 *), ClearChannelPendingFlags(u8 *, int),
    LatchChannelFlag(u8 *), UpdateChannelStates(u8 *), AdvanceChannelEntry(u8 *),
    WirelessUpdate(u8 *), RequestChannelTransition(u8 *), RequestChannelState(u8 *, int),
    ClearChannelEntries(u8 *), CancelChannelPendingState(u8 *, int), RequestChannelClose_0201dd94(u8 *),
    PollChannelReadyState(u8 *), RunChannelHandlers(u8 *);
}
struct InterruptGuard {
  unsigned prior;
  InterruptGuard() : prior(DisableIrq()) {}
  ~InterruptGuard() { SetIrqDisableBit(prior); }
};

extern "C" void UpdateChannelState(u8 *s) {
  if (!*(int *)(s + 12))
    return;
  ChannelState &ch = *(ChannelState *)s;
  if (ch.recover) {
    InterruptGuard irq;
    if (!ch.recoverReady) {
      UpdateChannelPendingFlag(s);
      return;
    }
    if (ch.recoverFailed) {
      ResetChannelEntry(s);
      ClearChannelPendingFlags(s, 1);
    } else {
      ch.state = 3;
      for (int i = 0; i < 16; ++i)
        ch.queue[i] = 11;
      ch.active = 0;
      ch.advance = 0;
      ch.cancel = 0;
      ch.flag = 0;
      if (!s[0x1c90]) {
        ResetChannelEntry(s);
        ClearChannelPendingFlags(s, 1);
      }
      if (s[0x1c90]) {
        s[0x1c90] = 0;
        ++s[0x1c92];
        QueueChannelTransition(s, 6);
      }
    }
    ch.recover = 0;
    ch.recoverReady = 0;
    ch.recoverFailed = 0;
  }
  LatchChannelFlag(s);
  UpdateChannelStates(s);
  AdvanceChannelEntry(s);
  if (GetChannelCurrentState(s)) {
    WirelessUpdate(*(u8 **)(s + 0x1750));
    if ((*(u8 **)(s + 0x1750))[0x151a]) {
      if (ch.modeA)
        MemCopyWrapper(0x18a2);
      else {
        RequestChannelTransition(s);
        RequestChannelState(s, 4);
      }
    }
    if ((*(u8 **)(s + 0x1750))[0x151c])
      RequestChannelState(s, 5);
  }
  UpdateChannelPendingFlag(s);
  u8 notify = 0;
  {
    InterruptGuard irq;
    if (ch.closing) {
      if (!ch.pending && !ch.state)
        MemCopyWrapper(0x18d8);
      if (!HasChannelRequest(s)) {
        if (ch.processing == 1) {
          ClearChannelEntries(s);
          UpdateChannelPendingFlag(s);
        } else if (!ch.pending) {
          if (((volatile ChannelState *)s)->processing)
            CancelChannelPendingState(s, 0);
          else {
            if (ch.modeA)
              RequestChannelClose_0201dd94(s);
            if (ch.modeB)
              RequestChannelTransition(s);
            QueueChannelTransition(s, 3);
            QueueChannelTransition(s, 0);
          }
        }
      }
    }
    if (HasChannelRequest(s)) {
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
    PollChannelReadyState(s);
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
        MemCopyAsm(&incoming, &peer, 0xc0);
        peer.timer = *(unsigned short *)(s + 0x26) + 60;
      }
    }
  }
  RunChannelHandlers(s);
  if (ch.state == 3 && ch.queue[0] == 5) {
    u8 reconnect;
    {
      InterruptGuard irq;
      reconnect = s[0x1c91];
      s[0x1c91] = 0;
    }
    if (reconnect) {
      PollChannelReadyState(s);
      s[0x1c90] = 1;
    }
  }
}
