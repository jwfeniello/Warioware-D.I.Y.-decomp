/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InvokeCallbackThenUpdate ov018_021f99a0_usa_dispatch
#define ShowSoundSelectionPrompt_021f8ac0 target_021f8ac0
/* NAMES END */
typedef unsigned char u8;
struct CallbackObject {};
typedef void (CallbackObject::*Callback)(void *);
extern "C" void ShowSoundSelectionPrompt_021f8ac0(void *);
extern "C" void InvokeCallbackThenUpdate(u8 *self) {
  CallbackObject *obj = *(CallbackObject **)(self + 0x8);
  if (obj && (*(Callback *)(self + 0x34ec)))
    (obj->*(*(Callback *)(self + 0x34ec)))(self);
  ShowSoundSelectionPrompt_021f8ac0(self);
}
