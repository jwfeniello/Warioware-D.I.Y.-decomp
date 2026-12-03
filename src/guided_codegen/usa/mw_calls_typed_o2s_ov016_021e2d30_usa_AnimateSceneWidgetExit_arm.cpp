typedef unsigned char u8;
extern "C" {
extern u8 target_020c0544[], target_020c0588[];
u8 *target_020b6384(u8 *, u8 *, u8 *, int);
void target_0200d814(u8 *), target_0200d75c(u8 *, int, int, int, int, int),
    target_0200d7bc(u8 *, int, int, int, int, int, int, int);
}

extern "C" void ov016_021e2d30_usa_AnimateSceneWidgetExit(u8 *, u8 *widget) {
  u8 *sprite = widget;
  if (sprite)
    sprite = target_020b6384(sprite, target_020c0544, target_020c0588, -1);
  bool upper = sprite && (*(short *)(sprite + 0x16c) & 16);
  short y = (upper ? -192 : 0) + 120;
  short end = y + 238;
  *(short *)(widget + 20) = 0;
  *(short *)(widget + 22) = 0;
  *(short *)(widget + 56) = 128;
  *(short *)(widget + 58) = y;
  target_0200d814(widget + 36);
  target_0200d75c(widget + 36, 0, -1, 128, y, 1);
  target_0200d75c(widget + 36, 0, -1, 128, y, 1);
  target_0200d75c(widget + 36, 30, -1, 128, end, 0);
  if (upper)
    target_0200d7bc(widget + 36, 31, -1, 128, end, 0, 1, 244);
  else
    target_0200d75c(widget + 36, 31, -1, 128, end, 0);
}
