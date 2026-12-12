/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectRecordTabItem ov014_021e1c78_usa_SelectRecordTabItem
#define SetEntryAnimation target_02011960
#define MoveSpriteToObjectPos target_0200f144
#define DrawSelectedRecordPreview target_021e1e3c
#define RefreshRecordTabSlots target_021e1b2c
#define UpdateRecordTabSelection target_021e1ad0
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 target_021a2b6e;
extern int target_021a2c28;
void SetEntryAnimation(u8 *, int, int), MoveSpriteToObjectPos(u8 *, u8 *, int, int),
    DrawSelectedRecordPreview(u8 *), RefreshRecordTabSlots(u8 *), UpdateRecordTabSelection(u8 *);
}

extern "C" void SelectRecordTabItem(u8 *s, int selection) {
  *(int *)(s + 0x12968) = selection;
  if (!target_021a2b6e) {
    for (int i = 0; i < 4; i++)
      SetEntryAnimation((s + 0x3e04) + (i + 4) * 0x170, 0, 0);
    target_021a2c28 = selection;
    MoveSpriteToObjectPos(s + 0x4984, (s + 0x3e04) + selection * 0x170, 8, 4);
    SetEntryAnimation((s + 0x3e04) + (selection + 4) * 0x170, 1, 0);
    if (*(int *)(s + 0x12964) == -1) {
      DrawSelectedRecordPreview(s);
      RefreshRecordTabSlots(s);
      UpdateRecordTabSelection(s);
    }
  } else {
    for (int i = 0; i < 4; i++)
      SetEntryAnimation((s + 0x4f84) + (i + 4) * 0x170, 0, 0);
    s[0x5bc0] = selection;
    MoveSpriteToObjectPos(s + 0x5b04, (s + 0x4f84) + selection * 0x170, 8, 4);
    SetEntryAnimation((s + 0x4f84) + (selection + 4) * 0x170, 1, 0);
    DrawSelectedRecordPreview(s);
  }
}
