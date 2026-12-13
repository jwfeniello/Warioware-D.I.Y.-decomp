/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RunTransferChoiceCallbackIfReady ov005_021fe648_usa_dispatch
#define CheckTransferChoiceResult target_021fea1c
/* NAMES END */
typedef unsigned char u8;
struct CallbackObject {};
typedef void (CallbackObject::*Callback)();
extern "C" int CheckTransferChoiceResult(void *, int, int, int);
extern "C" void RunTransferChoiceCallbackIfReady(u8 *self) {
  if (!CheckTransferChoiceResult(self, 1, 1, 1))
    return;
  Callback &cb = *(Callback *)(self + 0x28e64);
  (((CallbackObject *)self)->*cb)();
}
