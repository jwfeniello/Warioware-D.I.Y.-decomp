/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSelectedEntryActions ov002_021e9494_usa_UpdateSelectedEntryActions
#define SetAnimationActive target_0200ee2c
#define SetControlVisibility target_0200ea20
#define gMessageBank target_021a2760
#define MoveSpriteToObjectPos target_0200f144
#define SetEntryAnimation target_02011960
#define InitAndSetField40 target_020176ac
#define ShowMenuEntryDetailPanel target_021e96a8
#define HasNonEmptyShopSlotEntry target_021e97a4
#define IsValidSlotIndex target_021de4e0
#define GetMenuBadgeIndex target_021ec6dc
#define GetMessageString target_0200c3cc
/* NAMES END */
typedef unsigned char u8;
struct Flags {
  u8 low : 3, alternate : 1, other : 3, hidden : 1;
};
extern "C" {
extern int target_021a2cc4;
extern u8 gMessageBank[];
void SetControlVisibility(u8 *, int), MoveSpriteToObjectPos(u8 *, u8 *, int, int),
    SetEntryAnimation(u8 *, int, int), SetAnimationActive(u8 *, int),
    InitAndSetField40(u8 *, int), ShowMenuEntryDetailPanel(u8 *);
int HasNonEmptyShopSlotEntry(u8 *, int), IsValidSlotIndex(int),
    GetMenuBadgeIndex(u8 *, int), GetMessageString(u8 *, int);
}

extern "C" void UpdateSelectedEntryActions(u8 *scene,
                                                              int selection) {
  target_021a2cc4 = selection;
  if (selection >= 0 && selection < 22) {
    SetControlVisibility(scene + 0xcfe4, 1);
    MoveSpriteToObjectPos(scene + 0xcfe4, scene + 0xb044 + target_021a2cc4 * 368, 8,
                    4);
    int id = target_021a2cc4;
    int group = (id >= 0 && id <= 4) || (id >= 9 && id <= 13);
    SetEntryAnimation(scene + 0xcfe4, 0, !group);
    int active = HasNonEmptyShopSlotEntry(scene, target_021a2cc4);
    if (active)
      active = !IsValidSlotIndex(target_021a2cc4);
    int alt = ((Flags *)(scene + 0x2dc53))->alternate;
    if (alt)
      alt = GetMenuBadgeIndex(scene, target_021a2cc4) != -1;
    SetAnimationActive(scene + 0x10c2c, active);
    ((Flags *)(scene + 0x10c4c))->hidden = !active;
    SetAnimationActive(scene + 0x10d9c, alt);
    ((Flags *)(scene + 0x10dbc))->hidden = !alt;
    SetAnimationActive(scene + 0x10f0c, 1);
    ((Flags *)(scene + 0x10f2c))->hidden = 0;
    InitAndSetField40(scene + 0x22e4, GetMessageString(gMessageBank,
                                                    target_021a2cc4 + 0x60000));
  } else {
    SetControlVisibility(scene + 0xcfe4, 0);
    SetAnimationActive(scene + 0x10f0c, 0);
    SetAnimationActive(scene + 0x10c2c, 0);
    SetAnimationActive(scene + 0x10d9c, 0);
  }
  ShowMenuEntryDetailPanel(scene);
}
