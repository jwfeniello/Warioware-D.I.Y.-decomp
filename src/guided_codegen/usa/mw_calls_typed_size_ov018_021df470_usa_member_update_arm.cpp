typedef unsigned char u8;
struct Receiver {};
struct Pair {
  int x, y;
};
extern "C" void target_02005ba4(void *, int), target_021dff6c(void *, void *);
typedef void (Receiver::*Callback)(void *);
extern "C" void ov018_021df470_usa_member_update(u8 *self, u8 *other) {
  if (((unsigned)self[0x8274] >> 3) == other[0xbc])
    return;
  target_02005ba4(self + 0xc0, 7);
  Receiver *obj = (Receiver *)self;
  if ((*(Callback *)(self + 0x8284)) && (*(Receiver **)(self + 0x58)))
    ((*(Receiver **)(self + 0x58))->*(*(Callback *)(self + 0x8284)))(other);
  target_021dff6c(self, other);
}
