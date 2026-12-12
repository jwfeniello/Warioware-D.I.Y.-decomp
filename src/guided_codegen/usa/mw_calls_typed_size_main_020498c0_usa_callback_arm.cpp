/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InvokeScriptCallback main_020498c0_usa_callback
/* NAMES END */
typedef unsigned char u8;
struct CallbackReceiver {};
typedef void (CallbackReceiver::*Callback)(void *);
extern "C" int InvokeScriptCallback(u8 *self) {
  CallbackReceiver *receiver = *(CallbackReceiver **)(self + 0x58);
  if (receiver && (*(Callback *)(self + 0x2f8)))
    (receiver->*(*(Callback *)(self + 0x2f8)))(self);
  return 0;
}
