/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ScriptInvokeCallback main_02049904_usa_dispatch
#define gSound target_020ca010
#define ResetMenuSoundState target_02005f8c
/* NAMES END */
typedef unsigned char u8;
struct CallbackObject {};
typedef void (CallbackObject::*Callback)(void *);
extern "C" u8 gSound[];
extern "C" void ResetMenuSoundState(void *, int);
extern "C" int ScriptInvokeCallback(u8 *self) {
  ResetMenuSoundState(gSound, 16);
  CallbackObject *obj = *(CallbackObject **)(self + 0x58);
  if (obj && (*(Callback *)(self + 0x2e0)))
    (obj->*(*(Callback *)(self + 0x2e0)))(self);
  return 0;
}
