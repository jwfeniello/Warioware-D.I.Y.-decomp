/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PollStateFlags main_0202359c_usa_PollStateFlags
#define CancelPendingConnectionOp target_02023970
/* NAMES END */
typedef unsigned char u8;
struct State {
  char pad[0xf20];
  int slots[16];
  char gap[36];
  int state, extra;
  u8 flagA, flagB;
};
extern "C" void CancelPendingConnectionOp(State *, int);

extern "C" int PollStateFlags(State *s, int clear,
                                                int polling) {
  int result = 0;
  if (polling) {
    if (s->flagB) {
      if (clear)
        s->flagB = 0;
      result = 1;
    } else if (s->flagA) {
      if (s->state) {
        result = 2;
        CancelPendingConnectionOp(s, clear);
      } else {
        if (clear)
          s->flagA = 0;
        result = 3;
      }
    }
  } else {
    if (clear) {
      s->flagB = 0;
      s->flagA = 0;
    }
    if (s->state == 2 || s->state == 4) {
      if (clear)
        for (int i = 0; i < 16; ++i)
          s->slots[i] = 3;
      return 4;
    }
  }
  return result;
}
