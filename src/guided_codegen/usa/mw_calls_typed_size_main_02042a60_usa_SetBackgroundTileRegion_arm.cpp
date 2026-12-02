typedef unsigned char u8;
extern "C" {
extern u8 target_021a0ad0[];
int target_02009c9c(int);
void target_02009770(u8 *, int, int, unsigned short, int, int);
}

extern "C" void
main_02042a60_usa_SetBackgroundTileRegion(u8 *scene, int x, int y, int width,
                                          int height, u8 palette, int tile) {
  int layer = target_02009c9c(*(int *)(scene + 0xd8));
  target_02009770(target_021a0ad0 + 20 * layer, x / 8, y / 8,
                  tile | (palette << 12), width, height);
}
