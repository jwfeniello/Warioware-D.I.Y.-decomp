typedef unsigned char u8;
struct Screen;
typedef void (Screen::*Callback)();
extern "C" {
extern Callback target_020bfc00, target_02204fa0[], target_02205468;
extern int target_021a2b84;
void target_021fbcd8(u8 *, Callback, int), target_02202800(u8 *, Callback),
    target_02201b00(u8 *, u8 *, Callback), target_021f8304(u8 *),
    target_021f84b0(u8 *);
}

extern "C" void ov005_021f1684_usa_SelectTransferModeCallback(u8 *s) {
  Callback action = target_020bfc00;
  int mode = *(int *)(s + 0x25f0);
  switch (mode) {
  case 0:
    action = target_02204fa0[252];
    break;
  case 1:
    action = target_02204fa0[251];
    break;
  }
  target_021fbcd8(s, action, 1);
  target_02202800(s, target_020bfc00);
}
