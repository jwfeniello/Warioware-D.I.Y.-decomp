/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InvokeTransferSubCallback ov005_021fdbb0_usa_callback
/* NAMES END */
typedef unsigned char u8;
struct CallbackReceiver {};
typedef void (CallbackReceiver::*Callback)();
extern "C" void InvokeTransferSubCallback(u8 *self) {
  CallbackReceiver *receiver = (CallbackReceiver *)self;
  if ((*(Callback *)(self + 0x28e74)))
    (receiver->*(*(Callback *)(self + 0x28e74)))();
}
