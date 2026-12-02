typedef unsigned char u8;
struct CallbackReceiver {};
typedef void (CallbackReceiver::*Callback)(void *);
extern "C" void target_021f8604(void *);
extern "C" void ov018_021f8ce4_usa_callback(u8 *self) {
  target_021f8604(self);
  CallbackReceiver *receiver = *(CallbackReceiver **)(self + 0x8);
  if (receiver && (*(Callback *)(self + 0x3504)))
    (receiver->*(*(Callback *)(self + 0x3504)))(self);
}
