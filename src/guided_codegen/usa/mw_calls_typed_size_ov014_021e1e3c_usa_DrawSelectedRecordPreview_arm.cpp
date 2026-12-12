/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawSelectedRecordPreview ov014_021e1e3c_usa_DrawSelectedRecordPreview
#define FillTilemapRange target_02008e20
#define FillCanvas target_01ff8398
#define DrawScaledTileMask target_01ff8f88
#define InitPreviewDescriptor target_02016854
#define GetSpriteTileOffsetForEngine target_020168f8
#define DrawTileGraphicToLayers target_020169b0
#define DrawTiledWindow target_0200910c
#define GetRecordSlotData target_02032274
#define IsRecordSlotUsed target_021e2330
#define gBgLayers target_021a0ad0
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_021a0b20[], target_021a0b5c[], *target_021cb850;
void FillTilemapRange(u8 *, int), FillCanvas(u8 *, int),
    DrawScaledTileMask(u8 *, u8 *, int, int, int),
    InitPreviewDescriptor(u8 *, u8 *, int, int), GetSpriteTileOffsetForEngine(u8 *),
    DrawTileGraphicToLayers(u8 *, int, int, int, int, int, int),
    DrawTiledWindow(u8 *, int, int, int, int, u8 *);
u8 *GetRecordSlotData(u8 *, int);
int IsRecordSlotUsed(u8 *, u8 *, int);
}

extern "C" u8 gBgLayers[];
extern "C" u8 target_021a0af8[];
extern "C" u8 target_021a0b48[];

extern "C" void DrawSelectedRecordPreview(u8 *s) {
  u8 *other = target_021a0b5c;
  u8 *layer = gBgLayers + (80);
  FillTilemapRange(other, 0);
  FillTilemapRange(layer, 0);
  u8 **record = &target_021cb850;
  u8 *data = *(u8 *volatile *)record;
  int index = *(volatile int *)(s + 0x12968);
  if (IsRecordSlotUsed(s, data, index)) {
    FillCanvas(s + 0x2500, 0);
    DrawScaledTileMask(s + 0x2500, GetRecordSlotData(*record, *(int *)(s + 0x12968)),
                    14, 1, 1);
    InitPreviewDescriptor(s + 0x730c, s + 0x2500, 39, 2);
    *(u8 **)(s + 0x730c) = s + 0x2500;
    GetSpriteTileOffsetForEngine(s + 0x730c);
    DrawTileGraphicToLayers(s + 0x730c, 4, 4, 0, 1, 0, 0);
    DrawTiledWindow(layer, 3, 3, 26, 18, s + 0x25c8);
  }
}
