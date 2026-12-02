typedef unsigned char u8;
extern "C" {
extern void *target_021cb850;
extern int target_021a2bcc, target_021a2c8c;
int target_020310a4(void *, int, int);
void target_02031070(void *, int, int, int), target_02005ba4(void *, int),
    target_02005be0(void *, int), target_02005bbc(void *, int),
    target_02037c78(u8 *, u8 *, int),
    target_0200f084(void *, int, int, int, int), target_021f3ae8(u8 *, int),
    target_021f4238(u8 *), target_021f4334(u8 *);
}

extern "C" void ov017_021ed8f8_usa_SelectObjectAnimationMode(u8 *s,
                                                             u8 *choice) {
  void **gameSlot = &target_021cb850;
  unsigned mode = choice[0xbc];
  int current = target_020310a4(*gameSlot, target_021a2bcc, target_021a2c8c);
  if (current == mode)
    return;
  u8 *item = *(u8 **)(choice + 4);
  target_02005ba4(s + 0x2b64, 5);
  target_02005be0(s + 0x2b6c, 0);
  target_02005bbc(s + 0x2b6c, *(short *)(item + 20));
  target_02037c78(s, choice, 0);
  target_02031070(*gameSlot, target_021a2bcc, target_021a2c8c, choice[0xbc]);
  u8 *selected = s + 0x14008 + choice[0xbc] * 0x170;
  target_0200f084(s + 0x14738, *(short *)(selected + 20),
                  *(short *)(selected + 22), 8, 4);
  target_021f3ae8(s, 0);
  target_021f4238(s);
  target_021f4334(s);
}
