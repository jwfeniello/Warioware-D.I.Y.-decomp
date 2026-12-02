class State;
typedef int (State::*Callback)();
class State {
public:
  char pad[3960];
  Callback pending;
};
extern "C" void target_02020b8c(int);

extern "C" void main_020230f0_usa_SetPendingStateCallback(State *s,
                                                          Callback cb) {
  if (s->pending)
    target_02020b8c(3481);
  s->pending = cb;
}
