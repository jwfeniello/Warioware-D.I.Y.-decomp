typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern u8 target_021ee15c[], target_021a0a6c[], target_021eee54[],
    target_021ee248[];
int target_02007eb0(int);
void target_0200136c(void *), target_02005bb0(void *, int),
    target_02005b84(void *, int), target_020118bc(void *, int, int, int),
    target_0200aa2c(void *, int), target_02010eb0(void *, void *),
    target_02007b0c(void *, void *, int), target_02007a58(void *, void *, int);
}

extern "C" void ov021_021eb834_usa_InitializeSceneLayerWidgets(u8 *scene) {
  int i;

  target_0200136c(target_021ee15c);
  target_02005bb0(scene + 0x411c8, 16);
  target_02005b84((scene + 0x411C8), 0x1BD);
  target_020118bc(scene + 0x44C88, (*(int *)(scene + 0x42304)),
                  (*(int *)(scene + 0x42308)), 0);
  (*(short *)(scene + 0x44DF4)) = 0x18;
  target_0200aa2c(scene + 0x44D50, 8);
  (*(short *)(scene + 0x44C9C)) = 0x80;
  (*(short *)(scene + 0x44C9E)) = 0xD9;
  (*(u16 *)(scene + 0x44DEC)) =
      (u16)(((*(u16 *)(scene + 0x44DEC)) & ~0xC00) | 0x400);
  target_020118bc(scene + 0x44DF8, (*(int *)(scene + 0x42314)),
                  (*(int *)(scene + 0x42318)), 0);
  (*(short *)(scene + 0x44F64)) = 0x28;
  target_0200aa2c(scene + 0x44EC0, 0x10);
  (*(short *)(scene + 0x44E0C)) = 0x80;
  (*(short *)(scene + 0x44E0E)) = 0x55;
  i = 0;
  do {
    target_02010eb0(scene + 0x262c, scene + 0x44c88 + i * 368);
    i += 1;
  } while (i < 2);
  (*(int *)(scene + 0x461A4)) = 4;
  (*(int *)(scene + 0x461A8)) = 0;
  target_02007b0c((void *)((0xC * target_02007eb0(0x18)) + target_021a0a6c),
                  target_021eee54, 0);
  target_02007b0c((void *)((0xC * target_02007eb0(0x28)) + target_021a0a6c),
                  target_021eee54, 0);
  target_02007a58((0xC * target_02007eb0(0x14)) + target_021a0a6c,
                  target_021ee248, 0);
  target_02007a58((0xC * target_02007eb0(0x24)) + target_021a0a6c,
                  target_021ee248, 0);
}
