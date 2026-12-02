typedef unsigned char u8;
struct CallbackReceiver {};
typedef void (CallbackReceiver::*Callback)(void *);
extern "C" void main_0200e960_usa_callback(u8 *self) {
  CallbackReceiver *receiver = *(CallbackReceiver **)(self + 0x58);
  if (receiver && (*(Callback *)(self + 0xac)) && *(int *)(self + 0x48) &&
      *(int *)(self + 0x24) <= 0)
    (receiver->*(*(Callback *)(self + 0xac)))(self);
}
