typedef unsigned char u8;
struct Receiver {};
struct Pair {
  int x, y;
};
extern "C" u8 target_020c0544[], target_020c165c[];
extern "C" void *target_020b6384(void *, void *, void *, int);
extern "C" void target_020387d4(void *);
typedef void (Receiver::*Callback)(void *);
extern "C" void ov018_021f9494_usa_member_update(u8 *self) {
  Receiver *obj = *(Receiver **)(self + 8);
  if (obj && (*(Callback *)(self + 0x34f4)))
    (obj->*(*(Callback *)(self + 0x34f4)))(self);
  void *p = *(void **)(self + 8);
  if (p)
    p = target_020b6384(p, target_020c0544, target_020c165c, -1);
  if (p)
    target_020387d4(p);
}
