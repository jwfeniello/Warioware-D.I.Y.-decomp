/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InvokeTransferStateCallback ov005_021fc198_usa_callback
/* NAMES END */
typedef unsigned char u8;
struct CallbackReceiver {};
typedef void (CallbackReceiver::*Callback)();
extern "C" void InvokeTransferStateCallback(u8 *self) {
  CallbackReceiver *receiver = (CallbackReceiver *)self;
  if ((*(Callback *)(self + 0x2588)))
    (receiver->*(*(Callback *)(self + 0x2588)))();
}
