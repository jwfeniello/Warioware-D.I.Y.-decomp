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
unsigned target_02094b6c();
void target_02094b80(unsigned);
int target_0201e430(u8 *);
void target_0201edc4(u8 *, int), target_0201ebe0(u8 *);
Callback target_0201d52c(int, int);
extern Transition target_020b781c[];
extern Destination target_020b7820[];
}
struct InterruptGuard {
  unsigned prior;
  InterruptGuard() : prior(target_02094b6c()) {}
  ~InterruptGuard() { target_02094b80(prior); }
};

extern "C" int main_0201e300_usa_QueueChannelTransition(u8 *s, int dest) {
  InterruptGuard irq;
  if (*(int *)(s + 0x23cc))
    return 0;
  int cur = target_0201e430(s);
  int found = 0;
  for (unsigned i = 0; i < 6; ++i) {
    Transition *t = &target_020b781c[i];
    if (cur == t->from && dest == t->to) {
      for (int j = 0; j < 15; ++j) {
        if (t->steps[j] == 11)
          break;
        target_0201edc4(s, t->steps[j]);
      }
      target_0201edc4(s, target_020b7820[i].to);
      found = 1;
      break;
    }
  }
  if (!found && target_0201d52c(cur, dest)) {
    target_0201edc4(s, dest);
    found = 1;
  }
  if (!found)
    return 0;
  target_0201ebe0(s);
  return 1;
}
