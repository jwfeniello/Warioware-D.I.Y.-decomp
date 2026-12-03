typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern u8 target_020c97d8[];
u16 *target_020059b4(u8 *);
u16 target_0208fa18(int, int);
int target_021e1174(u8 *, int);
}

extern "C" void ov027_021e0858_usa_UpdateTouchDialAngle(u8 *s) {
  int angle;
  int x = target_020059b4(target_020c97d8)[0];
  int y = target_020059b4(target_020c97d8)[1];
  angle = target_0208fa18(y - 92, x - 32);
  u16 base = *(u16 *)(s + 0x3004);
  unsigned current =
      base >= 0x4000 ? (u16)(base - 0x4000) : (u16)(base + 0xc000);
  int delta = angle - current;
  if (delta > 32768)
    delta -= 65536;
  if (delta < -32768)
    delta += 65536;
  if (delta < -base)
    delta = -base;
  *(int *)(s + 0xd1a0) = target_021e1174(s, delta);
  *(u16 *)(s + 0xd19e) = angle;
}
