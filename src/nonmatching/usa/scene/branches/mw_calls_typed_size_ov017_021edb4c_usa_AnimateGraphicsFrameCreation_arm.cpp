typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[], target_021a0ae4[];
extern int target_021a2bcc, target_021a2c88, target_021a2c8c, target_021a2c94;
unsigned short target_0203135c(u8 *), target_0203127c(u8 *, int);
int target_02031458(u8 *, int, int);
u8 *target_021f5ec8(u8 *, int, int);
void target_02005ba4(u8 *, int), target_02008fe0(u8 *, int, int, u8 *),
    target_02037ad4(u8 *, int, int, int, int, int),
    target_02037970(u8 *, int, int, int, int, int), target_02012c1c(u8 *, u8 *),
    target_02016860(u8 *), target_01ff8ab0(u8 *, u8 *),
    target_0202eed8(u8 *, int, int), target_021e4ff0(u8 *, int, u8 *),
    target_021f3720(u8 *), target_021f37f0(u8 *), target_021f3944(u8 *),
    target_021f39f8(u8 *), target_021f3ae8(u8 *, int), target_021f2aa4(u8 *),
    target_021f34a4(u8 *), target_021f4238(u8 *);
}
extern "C" u8 target_021a0ad0[];

extern "C" int ov017_021edb4c_usa_AnimateGraphicsFrameCreation(u8 *s, u8 *b) {
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  int timer = *(int *)(b + 12);
  int paid = timer >> 12;
  int have = target_0203135c(*owner);
  int cost = target_0203127c(*owner, target_021a2bcc);
  if (cost >= (timer >> 12) && (paid & 1))
    target_02005ba4(s + 0x2b64, 39);
  u8 *layer = target_021a0ae4;
  if (paid > cost)
    paid = cost;
  target_02008fe0(layer, 3, 5, s + 0x2b3c);
  target_02037ad4(layer, 9, 7, have - paid, 3, 15);
  target_02037970(layer, 17, 7, cost - paid, 3, 15);
  target_02037970(layer, 25, 7, have - cost, 3, 15);
  if (*(int *)(b + 12) >= (cost + 30) * 4096) {
    target_02005ba4(s + 0x2b64, 168);
    target_02012c1c(
        s + 0x1d440 + target_021a2c88 * 128,
        (s + 0x1ce40 + target_021a2c88 * 256 + *(int *)(s + 0x1dd40) * 128));
    target_02016860(s + 0x1ce04 + target_021a2c88 * 12);
    target_01ff8ab0(
        (s + 0x1ce40 + target_021a2c88 * 256 + *(int *)(s + 0x1dd40) * 128),
        target_021f5ec8(s, target_021a2c94, target_021a2c88));
    target_0202eed8(*owner, target_021a2bcc, target_021a2c8c);
    target_021a2c88 =
        target_02031458(*owner, target_021a2bcc, target_021a2c8c) - 1;
    target_021e4ff0(s, target_021a2c88,
                    target_021f5ec8(s, target_021a2c94, target_021a2c88));
    target_02012c1c(
        s + 0x1d6c0 + target_021a2c88 * 128,
        (s + 0x1ce40 + target_021a2c88 * 256 + *(int *)(s + 0x1dd40) * 128));
    target_021f3720(s);
    target_021f37f0(s);
    target_021f3944(s);
    target_021f39f8(s);
    target_021f3ae8(s, 0);
    target_021f2aa4(s);
    target_021f34a4(s);
    target_021f4238(s);
    return 1;
  }
  return 0;
}