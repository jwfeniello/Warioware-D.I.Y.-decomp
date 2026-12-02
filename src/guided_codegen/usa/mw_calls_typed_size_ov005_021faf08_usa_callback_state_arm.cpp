typedef unsigned char u8;
struct Receiver {};
struct Pair {
  int x, y;
};
typedef void (Receiver::*Callback)();
extern "C" Pair target_02206310, target_020bfc00;
extern "C" void target_0220276c(void *, Pair, int, int, int),
    target_021fc004(void *, int, Pair), target_02005bb0(void *, int);
extern "C" void ov005_021faf08_usa_callback_state(u8 *self, Callback handler) {
  target_02005bb0(self + 0x4bb88, 15);
  if (self[0x2620]) {
    *(Callback *)(self + 0x2600) = handler;
    target_0220276c(self, target_02206310, 0, 1, 0);
    target_021fc004(self, 0, target_020bfc00);
  } else {
    (((Receiver *)self)->*handler)();
  }
}
