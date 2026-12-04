typedef unsigned char u8;
extern "C" {
extern u8 target_021a2760[], *target_021cb850;
u8 *target_0200c3cc(u8 *, int), *target_02031018(u8 *, int, int);
int target_0203099c(u8 *, int, int);
void target_020376c4(u8 *, u8 *, int), target_0200ea20(u8 *, int),
    target_02011960(u8 *, int, int);
}
extern "C" {
extern u8 target_020c94f4[], target_021a0b5c[];
void target_0200906c(u8 *, int, int, int, int, u8 *, int, int),
    target_021f7b18(u8 *, int), target_021f9724(u8 *);
}

extern "C" void ov019_021eae04_usa_DrawFlashingEditorPrompt(u8 *s, u8 *t) {
  int time = *(int *)(s + 0x10ff4);
  int phase = (time / 4096 >> 2) & 1;
  *(int *)(target_020c94f4 + 0x188) = 1;
  target_0200906c(target_021a0b5c, 4, 7, 24, 16, s + 0x2924, 0, 0);
  target_0200906c(target_021a0b5c, 4, 7, 24, 13,
                  (phase ? s + 0xe8 : s + 0xfc) + 0x2800, 0, 0);
  if (*(int *)(t + 12) >= 0x14000) {
    target_021f7b18(s, 1);
    target_021f9724(s);
  }
}