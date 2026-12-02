typedef unsigned char u8;
struct Receiver {};
struct Pair {
  int x, y;
};
extern "C" void target_021fb6cc(void *), target_0220193c(void *),
    target_02202800(void *, Pair);
extern "C" Pair target_020bfc00;
extern "C" Pair target_02205848;
extern "C" int target_021fc664(void *, Pair);
typedef void (Receiver::*Callback)();
extern "C" void ov005_021fa4a4_usa_member_update(u8 *self) {
  if (!target_021fc664(self, target_02205848) || !self[0x2551])
    return;
  target_021fb6cc(self);
  target_0220193c(self);
  target_02202800(self, target_020bfc00);
  Receiver *obj = (Receiver *)self;
  Callback &cb = (*(Callback *)(self + 0x2578));
  (obj->*cb)();
}
