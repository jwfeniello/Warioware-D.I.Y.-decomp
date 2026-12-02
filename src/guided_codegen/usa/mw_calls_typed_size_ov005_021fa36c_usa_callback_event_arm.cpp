typedef unsigned char u8;
struct Receiver {};
struct Pair {
  int x, y;
};
extern "C" Pair target_020bfc00;
extern "C" void *target_021a2b80;
extern "C" u8 target_021a2d24[];
extern "C" int target_0220247c(void *);
extern "C" void target_0202b44c(void *, int);
extern "C" void target_021f9f98(void *, int);
typedef void (Receiver::*Callback)();
extern "C" void ov005_021fa36c_usa_callback_event(u8 *self) {
  target_0202b44c(target_021a2d24, target_0220247c(target_021a2b80));
  Receiver *obj = (Receiver *)self;
  if ((*(Callback *)(self + 0x2568))) {
    (obj->*(*(Callback *)(self + 0x2568)))();
  } else
    target_021f9f98(self, 0);
}
