/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshSelectedRecordPreview ov008_021e2d8c_usa_RefreshSelectedRecordPreview
#define FillTilemapRange target_02008e20
#define IsValidArchiveHeader target_0202da58
#define InitPreviewDescriptor target_02016854
#define DrawTileGraphicToLayers target_020169b0
#define DrawTiledWindow target_0200910c
#define MoveSpriteToObjectPos target_0200f144
#define UpdateAnimationTimer target_0200d814
#define SetWidgetPosition target_0200e560
#define PushControlAnimationKeyframe target_0200d840
#define SetAnimationActive target_0200ee2c
/* NAMES END */
typedef unsigned char u8;
struct Widget {
  u8 data[368];
};
extern "C" {
extern int target_021a2bec, target_021a2c34, target_021a2bf0;
extern u8 target_021a0b20[], target_021a0b5c[];
int IsValidArchiveHeader(u8 *);
void InitPreviewDescriptor(u8 *, u8 *, int, int),
    DrawTileGraphicToLayers(u8 *, int, int, int, int, int, int),
    DrawTiledWindow(u8 *, int, int, int, int, u8 *), FillTilemapRange(u8 *, int),
    MoveSpriteToObjectPos(void *, void *, int, int), UpdateAnimationTimer(u8 *),
    SetWidgetPosition(void *, int, int), PushControlAnimationKeyframe(u8 *, int),
    SetAnimationActive(u8 *, int);
}

extern "C" void RefreshSelectedRecordPreview(u8 *s) {
  if (IsValidArchiveHeader(s + 0x24c8 + target_021a2bec * 65536)) {
    switch (target_021a2c34) {
    case 0:
      InitPreviewDescriptor(s + 0x2fb44, s + 0x224d8 + target_021a2bec * 40, 39, 1);
      DrawTileGraphicToLayers(s + 0x2fb44, 4, 4, 0, 1, 0, 0);
      DrawTiledWindow(target_021a0b20, 3, 3, 26, 18, s + 0x225f0);
      break;
    case 1:
      break;
    case 2:
      break;
    }
  } else {
    switch (target_021a2c34) {
    case 0:
      FillTilemapRange(target_021a0b20, 0);
      FillTilemapRange(target_021a0b5c, 0);
      break;
    case 1:
      break;
    case 2:
      break;
    }
  }
}
