typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback target_020bfc00, target_02205380;
int target_022005a0(u8 *, Callback, Callback);
int target_021fc1d8(u8 *);
}

extern "C" void ov005_021ecc04_usa_OpenTransferPromptIfReady(u8 *s) {
  if (target_021fc1d8(s))
    target_022005a0(s, target_02205380, target_020bfc00);
}
