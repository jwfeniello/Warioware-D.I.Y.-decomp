
typedef unsigned char u8;
extern "C" {
extern short target_0220b5de[];
extern int target_021a2bf4, target_021a2bfc;
int target_021f7928(u8 *);
short target_021f44b0(u8 *, int);
void target_0200d814(u8 *), target_0200e560(u8 *, short, short),
    target_0200f084(u8 *, short, short, int, int);
}
extern "C" void ov018_021f3460_usa_PositionSoundPatternCursor(u8 *editor,
                                                              int immediate) {
  short x, y;
  if (target_021f7928(editor)) {
    int index = target_021a2bf4;
    x = target_0220b5de[(index + 25) * 32];
    y = target_021f44b0(editor, index);
  } else {
    int index = target_021a2bfc;
    x = target_0220b5de[(index + 25) * 32];
    y = target_021f44b0(editor, index);
  }
  if (immediate) {
    target_0200d814(editor + 0x12d00);
    *(short *)(editor + 0x12cf0) = x;
    *(short *)(editor + 0x12cf2) = y;
    target_0200e560(editor + 0x12cdc, 0, 0);
    target_0200d814(editor + 0x12fe0);
    *(short *)(editor + 0x12fd0) = x + 10;
    *(short *)(editor + 0x12fd2) = y;
    target_0200e560(editor + 0x12fbc, 0, 0);
  } else
    target_0200f084(editor + 0x12cdc, x, y, 8, 4);
}
