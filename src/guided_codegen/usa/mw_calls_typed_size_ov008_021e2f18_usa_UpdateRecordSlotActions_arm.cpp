/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateRecordSlotActions ov008_021e2f18_usa_UpdateRecordSlotActions
#define IsValidArchiveHeader target_0202da58
#define SetAnimationActive target_0200ee2c
#define DrawRecordSlotText target_021e2bc4
#define gMessageBank target_021a2760
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
#define GetMessageString target_0200c3cc
#define InitPreviewDescriptor target_02016854
#define DrawTileGraphicToLayers target_020169b0
#define DrawTiledWindow target_0200910c
#define FillTilemapRange target_02008e20
#define MoveSpriteToObjectPos target_0200f144
#define UpdateAnimationTimer target_0200d814
#define SetWidgetPosition target_0200e560
#define PushControlAnimationKeyframe target_0200d840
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
extern u8 gMessageBank[];
void DrawRecordSlotText(u8 *, void *, u8 *), SetEntryAnimation(void *, int, int),
    SetControlVisibility(u8 *, int);
u8 *GetMessageString(u8 *, int);
}
struct State {
  u8 disabled : 1, other : 7;
};

extern "C" void UpdateRecordSlotActions(u8 *s) {
  int empty;
  u8 *row;
  int i;
  for (i = 0; i < 2; i++) {
    row = s + 0x24c8 + i * 65536;
    if (IsValidArchiveHeader(row)) {
      row[52] = 0;
      DrawRecordSlotText(s, &((Widget *)(s + 0x24b74))[i + 3], row + 28);
    } else
      DrawRecordSlotText(s, &((Widget *)(s + 0x24b74))[i + 3],
                      GetMessageString(gMessageBank, 0x30011));
    empty = !IsValidArchiveHeader(row);
    SetEntryAnimation(&((Widget *)(s + 0x24b74))[i], 0,
                    target_021a2c34 * 6 + empty);
  }
  ((State *)(s + 0x240b8))->disabled = 0;
  u8 *record = s + 0x24c8 + target_021a2bec * 65536;
  u8 *otherRecord = s + 0x24c8 + (!target_021a2bec) * 65536;
  SetControlVisibility(s + 0x2408c, 1);
  SetAnimationActive(s + 0x237ec, 1);
  SetAnimationActive(s + 0x2492c, 0);
  SetAnimationActive(s + 0x247bc, 0);
  if (IsValidArchiveHeader(record)) {
    ((State *)(s + 0x23c68))->disabled = 0;
    ((State *)(s + 0x23dd8))->disabled = 1;
    ((State *)(s + 0x23f48))->disabled = 1;
    ((State *)(s + 0x24228))->disabled = 0;
    if (!IsValidArchiveHeader(otherRecord))
      ((State *)(s + 0x240b8))->disabled = 1;
  } else {
    ((State *)(s + 0x23c68))->disabled = 1;
    ((State *)(s + 0x23dd8))->disabled = 0;
    ((State *)(s + 0x23f48))->disabled = 0;
    ((State *)(s + 0x24228))->disabled = 1;
  }
}
