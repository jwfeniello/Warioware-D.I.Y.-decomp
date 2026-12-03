typedef unsigned char u8;
extern "C" {
extern const int target_021ed3ac[];
extern u8 target_021a0ad0[], target_021a0b34[], target_021a0a6c[];
void target_0200906c(u8 *, int, int, int, int, u8 *, int, int),
    target_02009718(u8 *, int), target_02007a08(u8 *, int, u8 *, int, int);
int target_02007eb0(int);
}

extern "C" void ov002_021e7200_usa_LoadMenuPanelTiles(u8 *scene, int kind,
                                                      int item) {
  int tile = item + target_021ed3ac[kind];
  u8 *layer = target_021a0ad0 + 100;
  target_0200906c(layer, 8, 5, 16, 14, scene + 0x2700, 0, tile * 14);
  target_02009718(layer, 5);
  target_02007a08(target_021a0a6c + target_02007eb0(36) * 12, 160,
                  *(u8 **)(scene + 0x2754), tile << 5, 32);
}
