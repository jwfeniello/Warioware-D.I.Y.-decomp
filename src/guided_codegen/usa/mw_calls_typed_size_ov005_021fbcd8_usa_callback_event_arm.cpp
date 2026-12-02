typedef unsigned char u8;
struct Receiver {};
struct Pair {
  int x, y;
};
extern "C" Pair target_020bfc00;
extern "C" void target_021fbe44(void *);
typedef void (Receiver::*Callback)(int, u8, int);
extern "C" void ov005_021fbcd8_usa_callback_event(u8 *self, Callback function,
                                                  u8 flag) {
  *(Callback *)(self + 0x2544) = function;
  self[0x254c] = flag;
  Receiver *obj = (Receiver *)self;
  if ((*(Callback *)(self + 0x2544))) {
    (obj->*(*(Callback *)(self + 0x2544)))(1, flag, 1);
  }
  target_021fbe44(self);
}
