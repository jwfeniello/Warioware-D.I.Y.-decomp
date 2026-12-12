/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HighlightAvailableRecordSlot ov014_021e0788_usa_HighlightAvailableRecordSlot
#define IsRecordSlotUsed target_021e2330
#define SetControlVisibility target_0200ea20
#define SelectRecordTabItem target_021e1c78
#define MoveSpriteToObjectPos target_0200f144
/* NAMES END */
typedef unsigned char u8;
struct Attr {
  unsigned short low : 12, palette : 4;
};
extern "C" {
extern u8 target_021b5d24[];
extern int target_021a2c28;
int IsRecordSlotUsed(u8 *, u8 *, int);
void SelectRecordTabItem(u8 *, int), MoveSpriteToObjectPos(u8 *, u8 *, int, int),
    SetControlVisibility(u8 *, int);
}

extern "C" void HighlightAvailableRecordSlot(u8 *s) {
  int i;
  s[88] &= ~128;
  u8 *record = target_021b5d24;
  for (i = 0; i < 4; i++) {
    if (IsRecordSlotUsed(s, record, i)) {
      u8 *widget = s + 0x3e04 + i * 0x170;
      ((Attr *)(widget + 0x164))->palette = 2;
      widget[32] |= 128;
    }
  }
  u8 *selected = s + 0x3e04 + *(int *)(s + 0x12964) * 0x170;
  ((Attr *)(selected + 0x164))->palette = 1;
  for (int i = 0; i < 4; i++) {
    if (!IsRecordSlotUsed(s, record, i)) {
      target_021a2c28 = i;
      SelectRecordTabItem(s, i);
      break;
    }
  }
  MoveSpriteToObjectPos(s + 0x4984, s + 0x3e04 + target_021a2c28 * 0x170, 8, 4);
  s[0x264c] |= 128;
  SetControlVisibility(s + 0x344c, 0);
  SetControlVisibility(s + 0x3974, 1);
}
