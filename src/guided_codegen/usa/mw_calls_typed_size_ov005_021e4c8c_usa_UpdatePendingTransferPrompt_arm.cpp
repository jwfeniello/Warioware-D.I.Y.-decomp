typedef unsigned char u8;
class Listener;
typedef void (Listener::*Callback)();
extern "C" {
extern Callback target_02205fa0[];
void target_021ff3b8(u8 *), target_021fff34(u8 *, int, int, Callback);
}

extern "C" void ov005_021e4c8c_usa_UpdatePendingTransferPrompt(u8 *s) {
  target_021ff3b8(s);
  if (**(u8 **)(s + 0x28e7c)) {
    target_021fff34(s, 1, 0, target_02205fa0[51]);
    *(Callback *)(s + 0x2588) = target_02205fa0[50];
  }
}
