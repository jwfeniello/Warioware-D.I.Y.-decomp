typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback target_020bfc00, target_02205220;
int target_021fc1d8(u8 *), target_022005a0(u8 *, Callback, Callback),
    target_020263b8();
void target_020267d0(int, int), target_020266e4(int, int);
}

extern "C" void ov005_021f1370_usa_OpenTransferPromptOrClearSelection(u8 *s) {
  if (target_021fc1d8(s) &&
      !target_022005a0(s, target_02205220, target_020bfc00)) {
    target_020267d0(target_020263b8(), 0);
    target_020266e4(target_020263b8(), 0);
  }
}
