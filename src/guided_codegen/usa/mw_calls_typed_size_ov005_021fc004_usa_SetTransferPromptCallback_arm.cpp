/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetTransferPromptCallback ov005_021fc004_usa_SetTransferPromptCallback
/* NAMES END */
typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback target_020bfc00;
}

extern "C" void SetTransferPromptCallback(u8 *s, int enabled,
                                                             Callback cb) {
  if (!enabled)
    cb = target_020bfc00;
  *(Callback *)(s + 0x94) = cb;
  s[0x254e] = cb != 0;
}
