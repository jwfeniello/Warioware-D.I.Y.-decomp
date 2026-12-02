typedef unsigned char u8;
struct CallbackReceiver {};
typedef void (CallbackReceiver::*Callback)();
extern "C" void ov005_021fdbb0_usa_callback(u8 *self) {
  CallbackReceiver *receiver = (CallbackReceiver *)self;
  if ((*(Callback *)(self + 0x28e74)))
    (receiver->*(*(Callback *)(self + 0x28e74)))();
}
