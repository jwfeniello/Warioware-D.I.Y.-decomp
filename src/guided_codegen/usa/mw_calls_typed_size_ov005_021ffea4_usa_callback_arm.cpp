typedef unsigned char u8;
struct CallbackReceiver {};
typedef void (CallbackReceiver::*Callback)();
extern "C" void target_021fff00(void *);
extern "C" void ov005_021ffea4_usa_callback(u8 *self) {
  self[0x264c] &= ~0x80;
  CallbackReceiver *receiver = (CallbackReceiver *)self;
  if ((*(Callback *)(self + 0x28e84)))
    (receiver->*(*(Callback *)(self + 0x28e84)))();
  target_021fff00(self);
}
