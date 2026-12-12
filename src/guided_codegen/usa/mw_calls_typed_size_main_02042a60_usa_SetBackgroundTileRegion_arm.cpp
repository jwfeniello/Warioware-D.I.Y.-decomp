/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetBackgroundTileRegion main_02042a60_usa_SetBackgroundTileRegion
#define gBgLayers target_021a0ad0
#define GetBackgroundLayerIndex target_02009c9c
#define FillTilemapSequence target_02009770
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gBgLayers[];
int GetBackgroundLayerIndex(int);
void FillTilemapSequence(u8 *, int, int, unsigned short, int, int);
}

extern "C" void
SetBackgroundTileRegion(u8 *scene, int x, int y, int width,
                                          int height, u8 palette, int tile) {
  int layer = GetBackgroundLayerIndex(*(int *)(scene + 0xd8));
  FillTilemapSequence(gBgLayers + 20 * layer, x / 8, y / 8,
                  tile | (palette << 12), width, height);
}
