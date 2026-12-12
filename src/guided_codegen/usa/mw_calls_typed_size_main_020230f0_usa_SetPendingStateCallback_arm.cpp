/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetPendingStateCallback main_020230f0_usa_SetPendingStateCallback
#define MemClearWrapper target_02020b8c
/* NAMES END */
class State;
typedef int (State::*Callback)();
class State {
public:
  char pad[3960];
  Callback pending;
};
extern "C" void MemClearWrapper(int);

extern "C" void SetPendingStateCallback(State *s,
                                                          Callback cb) {
  if (s->pending)
    MemClearWrapper(3481);
  s->pending = cb;
}
