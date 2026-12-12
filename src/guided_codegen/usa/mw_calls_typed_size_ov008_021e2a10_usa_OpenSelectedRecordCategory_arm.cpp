/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSelectedRecordCategory ov008_021e2a10_usa_OpenSelectedRecordCategory
#define RequestSceneMode target_02002298
#define IsValidArchiveHeader target_0202da58
#define InitPreviewDescriptor target_02016854
#define DrawTileGraphicToLayers target_020169b0
#define DrawTiledWindow target_0200910c
#define FillTilemapRange target_02008e20
#define MoveSpriteToObjectPos target_0200f144
#define UpdateAnimationTimer target_0200d814
#define SetWidgetPosition target_0200e560
#define PushControlAnimationKeyframe target_0200d840
#define SetAnimationActive target_0200ee2c
#define DrawRecordSlotText target_021e2bc4
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
#define GetMessageString target_0200c3cc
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
extern "C" {
extern u8 target_021a2760[];
void DrawRecordSlotText(u8 *, void *, u8 *), SetEntryAnimation(void *, int, int),
    SetControlVisibility(u8 *, int);
u8 *GetMessageString(u8 *, int);
}
extern "C" {
extern int target_021a2b94, target_021a2c60, target_021a2b98;
extern u8 target_020c0b55, target_021a2b67, target_020c0b56, target_021a2b68;
void RequestSceneMode(u8 *, int);
}

extern "C" void OpenSelectedRecordCategory(u8 *s) {
  RequestSceneMode(*(u8 **)(s + 16), 4);
  target_021a2b94 = target_021a2c34;
  target_021a2c60 = 2;
  target_020c0b55 = 1;
  target_021a2b67 = 0;
  target_020c0b56 = 1;
  switch (target_021a2c34) {
  case 0:
    target_021a2b98 = 0;
    target_021a2b68 = 0;
    break;
  case 1:
    target_021a2b98 = 4;
    target_021a2b68 = 1;
    break;
  case 2:
    target_021a2b98 = 6;
    target_021a2b68 = 0;
    break;
  }
}
