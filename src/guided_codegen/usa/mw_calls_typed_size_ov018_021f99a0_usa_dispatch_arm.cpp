typedef unsigned char u8;
struct CallbackObject {};
typedef void (CallbackObject::*Callback)(void *);
extern "C" void target_021f8ac0(void *);
extern "C" void ov018_021f99a0_usa_dispatch(u8 *self) {
  CallbackObject *obj = *(CallbackObject **)(self + 0x8);
  if (obj && (*(Callback *)(self + 0x34ec)))
    (obj->*(*(Callback *)(self + 0x34ec)))(self);
  target_021f8ac0(self);
}
