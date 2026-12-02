
typedef unsigned char u8;
extern "C" {
void target_0200f084(u8 *, short, short, int, int),
    target_02011960(u8 *, int, int), target_0200aa2c(u8 *, int),
    target_02005ba4(u8 *, int);
}
extern "C" void ov018_021f292c_usa_SelectSoundPatternChannel(u8 *editor,
                                                             u8 *control) {
  if (*(int *)(editor + 0x209ec) == control[0xbc])
    return;
  *(int *)(editor + 0x209ec) = control[0xbc];
  target_0200f084(editor + 0x19854, *(short *)(control + 0x14),
                  *(short *)(control + 0x16), 8, 4);
  if (*(int *)(editor + 0x209ec) != 4)
    target_02011960(editor + 0x19e14, 0, 0);
  else
    target_02011960(editor + 0x19e14, 0, 3);
  if (editor[0x1c5d2]) {
    target_0200aa2c(editor + 0xddbc, 176);
    *(short *)(editor + 0xdd0a) = *(int *)(editor + 0x209ec) * 20 + 70;
  }
  target_02005ba4(editor + 0x25a0, 14);
}
