/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InvokePendingTransferCallback ov005_021ffea4_usa_callback
#define ResetTransferPromptFields target_021fff00
/* NAMES END */
typedef unsigned char u8;
struct CallbackReceiver {};
typedef void (CallbackReceiver::*Callback)();
extern "C" void ResetTransferPromptFields(void *);
extern "C" void InvokePendingTransferCallback(u8 *self) {
  self[0x264c] &= ~0x80;
  CallbackReceiver *receiver = (CallbackReceiver *)self;
  if ((*(Callback *)(self + 0x28e84)))
    (receiver->*(*(Callback *)(self + 0x28e84)))();
  ResetTransferPromptFields(self);
}
