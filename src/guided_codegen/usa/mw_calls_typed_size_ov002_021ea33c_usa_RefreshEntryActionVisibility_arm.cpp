/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshEntryActionVisibility ov002_021ea33c_usa_RefreshEntryActionVisibility
#define SetAnimationActive target_0200ee2c
#define IsValidArchiveHeader target_0202da58
#define CanUseSelectedMenuEntry target_021ec65c
#define gSaveManager target_021a2d24
#define IsCurrentEntryFlagSet target_021ec6a8
#define IsSaveRecordMatchDefault target_02040060
/* NAMES END */
typedef unsigned char u8;
struct Flags {
  u8 rest : 7, hidden : 1;
};
extern "C" {
extern u8 gSaveManager[];
extern int target_021a2be0, target_021a2c60;
int IsValidArchiveHeader(u8 *), CanUseSelectedMenuEntry(u8 *), IsCurrentEntryFlagSet(u8 *),
    IsSaveRecordMatchDefault(u8 *);
void SetAnimationActive(u8 *, int);
}

extern "C" void RefreshEntryActionVisibility(u8 *scene) {
  u8 *data = gSaveManager + 0x3000;
  int available = data != 0;
  if (available)
    available = IsValidArchiveHeader(data);
  if (available)
    available = CanUseSelectedMenuEntry(scene);
  if (available)
    available = IsCurrentEntryFlagSet(scene);
  int loaded = 0;
  if (data && IsValidArchiveHeader(data))
    loaded = 1;
  int valid = 0;
  if (data && IsValidArchiveHeader(data) && CanUseSelectedMenuEntry(scene))
    valid = 1;
  int empty = !IsSaveRecordMatchDefault(scene + 0x18128);
  if (target_021a2be0 == 0) {
    SetAnimationActive(scene + 68652, 1);
    ((Flags *)(scene + 68684))->hidden = !(1);
  }
  SetAnimationActive(scene + 69020, available);
  ((Flags *)(scene + 69052))->hidden = !(available);
  SetAnimationActive(scene + 69388, loaded);
  ((Flags *)(scene + 69420))->hidden = !(loaded);
  if (target_021a2c60 == 2) {
    SetAnimationActive(scene + 67700, valid);
    ((Flags *)(scene + 67732))->hidden = !(valid);
  }
  if (target_021a2c60 == 1) {
    SetAnimationActive(scene + 67700, empty);
    ((Flags *)(scene + 67732))->hidden = !(empty);
  }
}
