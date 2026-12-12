/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetPosThenInvokeCallback ov018_021f8ce4_usa_callback
#define LinkCastChildToSelfAndResetPos target_021f8604
/* NAMES END */
typedef unsigned char u8;
struct CallbackReceiver {};
typedef void (CallbackReceiver::*Callback)(void *);
extern "C" void LinkCastChildToSelfAndResetPos(void *);
extern "C" void ResetPosThenInvokeCallback(u8 *self) {
  LinkCastChildToSelfAndResetPos(self);
  CallbackReceiver *receiver = *(CallbackReceiver **)(self + 0x8);
  if (receiver && (*(Callback *)(self + 0x3504)))
    (receiver->*(*(Callback *)(self + 0x3504)))(self);
}
