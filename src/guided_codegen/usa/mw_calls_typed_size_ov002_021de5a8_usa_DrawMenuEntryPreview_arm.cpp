/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMenuEntryPreview ov002_021de5a8_usa_DrawMenuEntryPreview
#define gBgLayers target_021a0ad0
#define gPalettes target_021a0a6c
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define IsValidSlotIndex target_021de4e0
#define GetSpriteShapeSizeIndex target_02007eb0
#define GetBackgroundLayerIndex target_02009c9c
#define LoadPaletteData target_02007a08
#define LoadPaletteFile_02007a6c target_02007a6c
#define FillTilemapRange target_02008e20
#define CopyTilemapRectangle target_0200906c
#define SetTilemapRectPalette target_02009578
#define SetBackgroundTileRegion672 target_020429c0
#define SetBackgroundTileRegion960 target_020429ec
#define DrawAlignedSpriteLabel target_02041598
#define SetEntryAnimation target_02011960
#define DrawOffsetText target_02041740
#define UploadSpriteTilesToVram target_020087c8
#define Return0x5400 target_02042ad0
/* NAMES END */
typedef unsigned char u8;
struct PaletteList {
  int index[22];
};
extern "C" {
extern const PaletteList target_021ed4c4;
extern u8 gPalettes[], target_021f2404[], gBgLayers[],
    gMessageBank[];
int IsValidSlotIndex(int), GetSpriteShapeSizeIndex(int), GetBackgroundLayerIndex(int);
void LoadPaletteData(u8 *, int, u8 *, int, int),
    LoadPaletteFile_02007a6c(u8 *, u8 *, int, int, int), FillTilemapRange(u8 *, int),
    CopyTilemapRectangle(u8 *, int, int, int, int, u8 *, int, int),
    SetTilemapRectPalette(u8 *, int, int, int, int, int),
    SetBackgroundTileRegion672(u8 *, int, int, int, int, int),
    SetBackgroundTileRegion960(u8 *, int, int, int, int, int),
    DrawAlignedSpriteLabel(u8 *, u8 *, u8 *, int, int, int, int, int, int, int),
    SetEntryAnimation(u8 *, int, int),
    DrawOffsetText(u8 *, u8 *, int, int, int, int, int, int, int),
    UploadSpriteTilesToVram(int, u8 *, u8 *, int, int);
u8 *GetMessageString(u8 *, int), *Return0x5400(u8 *);
}

extern "C" void DrawMenuEntryPreview(u8 *s, int entry) {
  PaletteList list = target_021ed4c4;
  int index = list.index[entry];
  int kind;
  int special = (entry >= 9 && entry <= 17);
  if (special)
    kind = 0;
  else if (IsValidSlotIndex(entry))
    kind = 1;
  else
    kind = 2;
  int paletteIndex = GetSpriteShapeSizeIndex(36);
  int pal = paletteIndex * 12;
  LoadPaletteData(gPalettes + pal, 160, *(u8 **)(s + 0x2e8), 0, 32);
  LoadPaletteFile_02007a6c(gPalettes + pal, target_021f2404, 224, index << 5, 32);
  int layerIndex = GetBackgroundLayerIndex(*(int *)(s + 216));
  int layer = layerIndex * 20;
  FillTilemapRange(gBgLayers + layer, 0);
  CopyTilemapRectangle(gBgLayers + layer, 0, 0, 23, 15, s + 392, 0, 0);
  SetTilemapRectPalette(gBgLayers + layer, 0, 0, 23, 15, 7);
  SetBackgroundTileRegion672(s, 32, 16, 19, 9, 7);
  SetBackgroundTileRegion960(s, 12, 89, 21, 3, 5);
  if (*(u8 **)(s + 544))
    DrawAlignedSpriteLabel(s, *(u8 **)(s + 544),
                    GetMessageString(gMessageBank, entry + 0x60016), 20, 2,
                    14, 0, 0, 0, 0);
  if (*(u8 **)(s + 548))
    SetEntryAnimation(*(u8 **)(s + 548), kind, 0);
  DrawOffsetText(s, GetMessageString(gMessageBank, entry + 0x50046), 12, 89,
                  21, 3, 2, 80, 1041);
  u8 *data = *(u8 **)(s + 704);
  int bank = *(int *)(s + 216);
  UploadSpriteTilesToVram(bank, data + entry * 5472, Return0x5400(s), 5472, 0);
}
