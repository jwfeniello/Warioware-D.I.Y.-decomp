
typedef unsigned char u8;
extern "C" {
extern short target_0220b5de[];
extern int target_020c94f4[], target_021a2c0c;
extern u8 target_021a2b75;
short target_021f44b0(u8 *, int);
void target_020346e8(u8 *, int), target_021f374c(u8 *),
    target_0200ea20(u8 *, int), target_021f5ba0(u8 *, int),
    target_021f39e0(u8 *);
}
extern "C" void ov018_021f6550_usa_SelectSoundPattern(u8 *editor, int index) {
  target_020346e8(editor + 0x1c5e4, index * 32);
  target_021f374c(editor);
  short x = target_0220b5de[(index + 25) * 32];
  target_020c94f4[125] = -32;
  *(short *)(editor + 0x12e60) = x - 8;
  *(short *)(editor + 0x12e62) = target_021f44b0(editor, index);
  *(short *)(editor + 0xda28) = 32;
  *(short *)(editor + 0xda2a) = 51;
  *(short *)(editor + 0xdb98) = 32;
  *(short *)(editor + 0xdb9a) = 51;
  *(short *)(editor + 0xdd08) = 31;
  if (target_021a2b75)
    *(short *)(editor + 0xdd0a) = target_021a2c0c * 20 + 70;
  else if (editor[0x1c5d0] && editor[0x1c5d2])
    *(short *)(editor + 0xdd0a) = *(int *)(editor + 0x209ec) * 20 + 70;
  else
    *(short *)(editor + 0xdd0a) = 110;
  for (int i = 0; i < 5; ++i)
    target_0200ea20(editor + 0xce94 + (i + 11) * 0x170, 0);
  target_021f5ba0(editor, index);
  target_021f39e0(editor);
}
