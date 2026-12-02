typedef unsigned char u8;
struct CallbackObject {};
typedef void (CallbackObject::*Callback)(void *);
extern "C" u8 target_020ca010[];
extern "C" void target_02005f8c(void *, int);
extern "C" int main_02049904_usa_dispatch(u8 *self) {
  target_02005f8c(target_020ca010, 16);
  CallbackObject *obj = *(CallbackObject **)(self + 0x58);
  if (obj && (*(Callback *)(self + 0x2e0)))
    (obj->*(*(Callback *)(self + 0x2e0)))(self);
  return 0;
}
