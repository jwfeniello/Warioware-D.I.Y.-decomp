typedef unsigned char u8;
extern "C" {
extern u8 *target_021a2c50, *target_021a2c1c, target_0220ad1c[];
extern int target_021a2bac, target_021a2c48;
void target_02037c78(u8 *, u8 *, int),
    target_0200f084(u8 *, short, short, int, int), target_021ebce4(u8 *, int),
    target_02005ba4(u8 *, int), target_021f66a4(u8 *, int),
    target_021f6df4(u8 *, int, int), target_021f6550(u8 *, int),
    target_020346e8(u8 *, int), target_0200aa2c(u8 *, int),
    target_0200ea20(u8 *, int);
int target_021ed3c8(u8 *, int);
}
extern "C" void ov018_021ef800_usa_SelectAvailableSlot(u8 *editor) {
  target_021f66a4(editor, 2);
  for (int i = 0; i < (*(u8 *volatile *)&target_021a2c1c)[6]; i++) {
    if (!target_021ed3c8(target_021a2c1c, i)) {
      target_021f6df4(editor, i, 0);
      target_021f6550(editor, i);
      target_020346e8(editor + 0x1c5e4, i << 5);
      break;
    }
  }
  editor[0x58] &= ~128;
}
