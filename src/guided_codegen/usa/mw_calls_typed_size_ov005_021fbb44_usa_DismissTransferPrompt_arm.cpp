typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback target_020bfc00;
}

extern "C" void ov005_021fbb44_usa_DismissTransferPrompt(u8 *s) {
  s[0x264c] &= ~128;
  if ((*(Callback *)(s + 0x28d44))) {
    (((Listener *)s)->*(*(Callback *)(s + 0x28d44)))();
    (*(Callback *)(s + 0x28d44)) = target_020bfc00;
  }
}
