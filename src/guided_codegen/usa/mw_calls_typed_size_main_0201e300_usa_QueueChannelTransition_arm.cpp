/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define QueueChannelTransition main_0201e300_usa_QueueChannelTransition
#define AppendChannelEntry target_0201edc4
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
#define GetLastChannelState target_0201e430
#define UpdateChannelPendingFlag target_0201ebe0
#define LookupChannelCallback target_0201d52c
/* NAMES END */
typedef unsigned char u8;
class Receiver;
typedef void (Receiver::*Callback)();
struct Transition {
  int from, to, steps[15];
};
struct Destination {
  int to, padding[16];
};
extern "C" {
unsigned DisableIrq();
void SetIrqDisableBit(unsigned);
int GetLastChannelState(u8 *);
void AppendChannelEntry(u8 *, int), UpdateChannelPendingFlag(u8 *);
Callback LookupChannelCallback(int, int);
extern Transition target_020b781c[];
extern Destination target_020b7820[];
}
struct InterruptGuard {
  unsigned prior;
  InterruptGuard() : prior(DisableIrq()) {}
  ~InterruptGuard() { SetIrqDisableBit(prior); }
};

extern "C" int QueueChannelTransition(u8 *s, int dest) {
  InterruptGuard irq;
  if (*(int *)(s + 0x23cc))
    return 0;
  int cur = GetLastChannelState(s);
  int found = 0;
  for (unsigned i = 0; i < 6; ++i) {
    Transition *t = &target_020b781c[i];
    if (cur == t->from && dest == t->to) {
      for (int j = 0; j < 15; ++j) {
        if (t->steps[j] == 11)
          break;
        AppendChannelEntry(s, t->steps[j]);
      }
      AppendChannelEntry(s, target_020b7820[i].to);
      found = 1;
      break;
    }
  }
  if (!found && LookupChannelCallback(cur, dest)) {
    AppendChannelEntry(s, dest);
    found = 1;
  }
  if (!found)
    return 0;
  UpdateChannelPendingFlag(s);
  return 1;
}
