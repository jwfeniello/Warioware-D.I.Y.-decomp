typedef unsigned char u8;
struct Receiver {};
struct Pair {
  int x, y;
};
typedef void (Receiver::*Callback)(void *);
extern "C" void target_02201a5c(void *, void *, int, int);
extern "C" void ov005_02201898_usa_callback_state(u8 *self, u8 *item) {
  for (int i = 0; i < 23; i++) {
    if (self + 0x4adc + i * 0x170 == item) {
      if (*(int *)(item + 0x24) <= 0) {
        target_02201a5c(self, item, 1, 1);
        if (((Callback *)(self + 0x28d54))[i])
          (((Receiver *)self)->*(((Callback *)(self + 0x28d54))[i]))(item);
      }
      return;
    }
  }
}
