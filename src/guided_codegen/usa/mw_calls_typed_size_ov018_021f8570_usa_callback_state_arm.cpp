typedef unsigned char u8;
struct Receiver {};
struct Pair {
  int x, y;
};
typedef void (Receiver::*Callback)(void *);
extern "C" u8 target_020c0544[], target_020c165c[];
extern "C" u8 *target_020b6384(void *, void *, void *, int);
extern "C" void target_021f8ac0(void *);
extern "C" void ov018_021f8570_usa_callback_state(u8 *self, int v, short index,
                                                  int state) {
  *(int *)(self + 0xe8) = v;
  *(short *)(self + 0xe2) = index;
  *(int *)(self + 0x100) = state;
  {
    Receiver *obj = *(Receiver **)(self + 0x8);
    if (obj && (*(Callback *)(self + 0x34ec)))
      (obj->*(*(Callback *)(self + 0x34ec)))(self);
  }
  u8 *p = *(u8 **)(self + 8);
  if (p)
    p = target_020b6384(p, target_020c0544, target_020c165c, -1);
  if (p) {
    *(void **)(p + 0x154) = self;
    target_021f8ac0(self);
  }
}
