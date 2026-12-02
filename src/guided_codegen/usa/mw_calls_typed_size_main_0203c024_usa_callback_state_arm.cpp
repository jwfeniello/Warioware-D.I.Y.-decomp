typedef unsigned char u8;
struct Receiver {};
struct Pair {
  int x, y;
};
typedef void (Receiver::*Callback)(void *);
extern "C" u8 target_020c0544[], target_020c0588[];
extern "C" u8 *target_020b6384(void *, void *, void *, int);
extern "C" void target_0200aa2c(void *, short), target_02005ba4(void *, int);
extern "C" void main_0203c024_usa_callback_state(u8 *self, u8 *p) {
  if (p)
    p = target_020b6384(p, target_020c0544, target_020c0588, -1);
  target_0200aa2c(p + 0xc8, (short)(*(short *)(self + 0xb62a) + 1));
  self[0xb625] = 1;
  self[0x20] |= 0x80;
  {
    Receiver *obj = *(Receiver **)(self + 0x58);
    if (obj && (*(Callback *)(self + 0xb638)))
      (obj->*(*(Callback *)(self + 0xb638)))(self);
  }
  target_02005ba4(self + 0x6d8, 6);
}
