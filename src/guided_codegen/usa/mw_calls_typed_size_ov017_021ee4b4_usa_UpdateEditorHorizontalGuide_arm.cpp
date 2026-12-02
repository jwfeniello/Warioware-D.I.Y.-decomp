typedef unsigned char u8;
class Receiver;
typedef void (Receiver::*Callback)();
extern "C" {
extern int target_021a2c88;
extern Callback target_020bfc00;
int target_021f5de8(u8 *);
void target_0201321c(u8 *, int, int, int, int, int), target_021f1dd4(u8 *),
    target_021f4ea4(u8 *), target_0200ea20(u8 *, int);
}

extern "C" void ov017_021ee4b4_usa_UpdateEditorHorizontalGuide(u8 *s) {
  short y = *(short *)(s + 0x1cc36) - (96 - *(int *)(s + 0x1dd58) / 2);
  int mode = target_021f5de8(s);
  target_0201321c(s + 0x1ce40 + target_021a2c88 * 256 +
                      *(int *)(s + 0x1dd40) * 128,
                  0, y, 192, y, mode);
  if (y <= -96) {
    target_021f1dd4(s);
    target_021f4ea4(s);
    *(int *)(s + 0x1cd94) = 0;
    *(Callback *)(s + 0x1cc7c) = target_020bfc00;
    target_0200ea20(s + 0x1cab0, 0);
    target_0200ea20(s + 0x1cc20, 0);
  }
}
