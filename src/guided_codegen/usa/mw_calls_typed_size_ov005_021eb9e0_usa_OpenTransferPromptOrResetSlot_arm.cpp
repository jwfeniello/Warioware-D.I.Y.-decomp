typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback target_020bfc00, target_02205a98;
int target_021fc1d8(u8 *), target_022005a0(u8 *, Callback, Callback),
    target_020263b8();
void target_020267d0(int, int);
}

extern "C" void ov005_021eb9e0_usa_OpenTransferPromptOrResetSlot(u8 *s) {
  if (target_021fc1d8(s) &&
      !target_022005a0(s, target_02205a98, target_020bfc00)) {
    target_020267d0(target_020263b8(), 0);
  }
}
