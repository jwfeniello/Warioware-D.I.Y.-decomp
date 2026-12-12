/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FocusSelectedRecordSlot ov008_021e3118_usa_FocusSelectedRecordSlot
#define MoveSpriteToObjectPos target_0200f144
#define UpdateAnimationTimer target_0200d814
#define SetWidgetPosition target_0200e560
#define PushControlAnimationKeyframe target_0200d840
#define SetAnimationActive target_0200ee2c
#define IsValidArchiveHeader target_0202da58
#define InitPreviewDescriptor target_02016854
#define DrawTileGraphicToLayers target_020169b0
#define DrawTiledWindow target_0200910c
#define FillTilemapRange target_02008e20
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

extern "C" void FocusSelectedRecordSlot(u8 *s) {
  MoveSpriteToObjectPos(s + 0x24e54, &((Widget *)(s + 0x24b74))[target_021a2bec], 8,
                  4);
  s[0x24e80] &= ~1;
  for (int i = 0; i < 2; i++) {
    Widget *w = &((Widget *)(s + 0x24b74))[i + 3];
    UpdateAnimationTimer(w->data + 36);
    SetWidgetPosition(w, 0, 0);
  }
  PushControlAnimationKeyframe(((Widget *)(s + 0x24b74))[target_021a2bec + 3].data + 36, 3);
  switch (target_021a2c34) {
  case 0:
    target_021a2bf0 = target_021a2bec + 1;
    break;
  case 1:
    target_021a2bf0 = target_021a2bec + 3;
    break;
  case 2:
    target_021a2bf0 = target_021a2bec + 5;
    break;
  }
  SetAnimationActive(s + 0x2464c, 0);
}
