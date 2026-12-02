typedef unsigned char u8;
struct CallbackReceiver {};
typedef void (CallbackReceiver::*Callback)(void *);
extern "C" void main_0200e814_usa_callback(u8 *self) {
  CallbackReceiver *receiver = *(CallbackReceiver **)(self + 0x58);
  if (receiver && (*(Callback *)(self + 0x5c)))
    (receiver->*(*(Callback *)(self + 0x5c)))(self);
}
