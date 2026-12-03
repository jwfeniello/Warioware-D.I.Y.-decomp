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

extern "C" void ov005_021f7ecc_usa_SelectTransferListWidget(u8 *s,
                                                            u8 *selected) {
  int index = -1;
  for (int i = 0; i < 5; ++i) {
    if (selected == s + 0x9b44 + i * 368) {
      index = i;
      break;
    }
  }
  if (index < 0 || index == target_021a2b84)
    return;
  target_021a2b84 = index;
  target_02201b00(s, selected, target_02205468);
  target_021f8304(s);
  target_021f84b0(s);
}
