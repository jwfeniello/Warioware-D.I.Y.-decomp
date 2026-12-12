/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshAvailableMenuControls ov002_021e2d5c_usa_RefreshAvailableMenuControls
#define SetAnimationActive target_0200ee2c
#define gSaveManager target_021a2d24
#define IsValidArchiveHeader target_0202da58
#define RefreshEntryActionVisibility target_021ea33c
/* NAMES END */
typedef unsigned char u8;
struct Flags {
  u8 other : 7, hidden : 1;
};
extern "C" {
extern u8 gSaveManager[], target_021a5d24[];
extern int target_021a2be0, target_021a2c60;
int IsValidArchiveHeader(u8 *);
void SetAnimationActive(u8 *, int), RefreshEntryActionVisibility(u8 *);
}

extern "C" void RefreshAvailableMenuControls(u8 *scene) {
  if (((Flags *)(scene + 0x18148))->hidden)
    return;
  scene[0x2dc52] |= 24;
  u8 *data = gSaveManager + 0x3000;
  if (!data || !IsValidArchiveHeader(data)) {
    if (!target_021a2be0) {
      SetAnimationActive(scene + 0x10c2c, 1);
      scene[0x10c4c] &= ~128;
    }
    SetAnimationActive(scene + 0x10d9c, 0);
    SetAnimationActive(scene + 0x10f0c, 0);
    if (target_021a2c60 == 2)
      SetAnimationActive(scene + 0x10874, 0);
  } else
    RefreshEntryActionVisibility(scene);
}
