/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DismissTransferPrompt ov005_021fbb44_usa_DismissTransferPrompt
#define gNoCallback target_020bfc00
/* NAMES END */
typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback gNoCallback;
}

extern "C" void DismissTransferPrompt(u8 *s) {
  s[0x264c] &= ~128;
  if ((*(Callback *)(s + 0x28d44))) {
    (((Listener *)s)->*(*(Callback *)(s + 0x28d44)))();
    (*(Callback *)(s + 0x28d44)) = gNoCallback;
  }
}
