typedef unsigned char u8;
class Receiver;
typedef void (Receiver::*Callback)(u8 *);
struct Key {
  unsigned short frame;
  u8 data[10];
};
extern "C" void target_0200ee2c(u8 *, int);

extern "C" void main_0200ee5c_usa_SetAnimationCallback(u8 *self, int first,
                                                       Callback callback) {
  if (first)
    *(Callback *)(self + 0xac) = callback;
  else
    *(Callback *)(self + 0xb4) = callback;
  target_0200ee2c(self, first);
}
