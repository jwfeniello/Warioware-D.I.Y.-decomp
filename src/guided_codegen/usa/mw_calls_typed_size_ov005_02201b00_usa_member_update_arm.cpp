typedef unsigned char u8;
struct Receiver {};
struct Pair {
  int x, y;
};
extern "C" void target_02201a5c(void *, int, int, int),
    target_022026c4(void *, int);
typedef void (Receiver::*Callback)();
extern "C" void ov005_02201b00_usa_member_update(u8 *self, int value,
                                                 Callback handler) {
  if (*(int *)(self + 0x255c) == value)
    return;
  Receiver *obj = (Receiver *)self;
  if (handler)
    (obj->*handler)();
  target_02201a5c(self, value, 1, 1);
  target_022026c4(self, value);
  *(int *)(self + 0x255c) = value;
}
