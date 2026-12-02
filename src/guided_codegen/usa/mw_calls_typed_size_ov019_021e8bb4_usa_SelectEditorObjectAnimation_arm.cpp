typedef unsigned char u8;
extern "C" {
extern u8 *target_021cb850;
int target_02206510(u8 *, int, int, int), target_02031458(u8 *, int, int),
    target_020310a4(u8 *, int, int);
void target_0200f144(u8 *, u8 *, int, int), target_022042d4(u8 *, int),
    target_02005ba4(u8 *, int), target_02039d3c(u8 *);
}

extern "C" void ov019_021e8bb4_usa_SelectEditorObjectAnimation(u8 *s, u8 *w) {
  if (target_02206510(s, *(int *)(s + 0x2b768), *(int *)(s + 0x2b76c),
                      *(int *)(s + 0x2b808)))
    return;
  int anim = w[0xbc] - 20;
  u8 **data = &target_021cb850;
  if (target_02031458(*data, *(int *)(s + 0x2b768), anim) <= 0)
    return;
  *(int *)(s + 0x2b818) = anim;
  *(int *)(s + 0x2b7fc) = target_020310a4(*data, *(int *)(s + 0x2b768), anim);
  target_0200f144(s + 0x1b3a8, w, 8, 4);
  s[0x1020c] &= ~1;
  s[0x1037c] &= ~1;
  target_022042d4(s, 0);
  target_02005ba4(s + 0x29d8, 14);
  target_02039d3c(s);
}
