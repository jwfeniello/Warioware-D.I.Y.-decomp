typedef unsigned char u8;
struct Receiver {};
struct Pair {
  int x, y;
};
extern "C" void target_021fb6cc(void *), target_0220193c(void *),
    target_02202800(void *, Pair);
extern "C" Pair target_020bfc00;
extern "C" int target_021fc1d8(void *);
extern "C" u8 target_020c94f4[];
typedef void (Receiver::*Callback)();
extern "C" void ov005_021fa048_usa_member_update(u8 *self) {
  if (!target_021fc1d8(self) || !self[0x2551])
    return;
  *(int *)(target_020c94f4 + 0xc8) = 0;
  *(int *)(target_020c94f4 + 0xc4) = 0;
  target_0220193c(self);
  target_021fb6cc(self);
  target_02202800(self, target_020bfc00);
  Receiver *obj = (Receiver *)self;
  Callback &cb = (*(Callback *)(self + 0x2560));
  (obj->*cb)();
}
