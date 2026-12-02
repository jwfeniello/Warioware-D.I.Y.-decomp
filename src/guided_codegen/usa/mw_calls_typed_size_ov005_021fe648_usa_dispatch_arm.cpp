typedef unsigned char u8;
struct CallbackObject {};
typedef void (CallbackObject::*Callback)();
extern "C" int target_021fea1c(void *, int, int, int);
extern "C" void ov005_021fe648_usa_dispatch(u8 *self) {
  if (!target_021fea1c(self, 1, 1, 1))
    return;
  Callback &cb = *(Callback *)(self + 0x28e64);
  (((CallbackObject *)self)->*cb)();
}
