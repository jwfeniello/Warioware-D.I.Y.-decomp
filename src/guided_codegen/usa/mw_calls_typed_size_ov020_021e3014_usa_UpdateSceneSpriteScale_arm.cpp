typedef unsigned char u8;
extern "C" {
void target_0200ea20(u8 *, int), target_0200a90c(u8 *);
int target_0200c4b8(int, int, int, int, int);
}
extern "C" void ov020_021e3014_usa_UpdateSceneSpriteScale(u8 *self) {
  int pos = *(int *)(self + 0x411e4);
  if (pos < 0x69000 || pos > 0xa5000) {
    target_0200ea20(self + 0x2abc, 0);
    return;
  }
  if (pos < 0x78000) {
    int scale = target_0200c4b8(pos, 0x69000, 0x78000, 0x2000, 0x1000);
    target_0200ea20(self + 0x2abc, 1);
    *(int *)(self + 0x2b90) = self[0xd684] ? -scale : scale;
    *(int *)(self + 0x2b94) = self[0xd685] ? -scale : scale;
    target_0200a90c(self + 0x2b84);
  } else {
    int scale = 0x1000;
    *(int *)(self + 0x2b90) = self[0xd684] ? -scale : scale;
    *(int *)(self + 0x2b94) = self[0xd685] ? -scale : scale;
    target_0200a90c(self + 0x2b84);
  }
}
