/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ActivateSelectedMenuEntry ov002_021e49c0_usa_ActivateSelectedMenuEntry
#define gNoCallback target_020bfc00
#define gSaveManager target_021a2d24
#define GetRankedMenuRecord target_021eb42c
#define OpenRecordEntry target_0202bff0
#define RestartControlAnimation target_0200f274
#define SetSelectedEntryPanelCallback target_021e5c04
#define SetAnimationActive target_0200ee2c
#define SetControlVisibility target_0200ea20
/* NAMES END */
enum EntryKind { EntryKindZero, EntryKindNonzero };
typedef unsigned char u8;
struct Point {
  int v[2];
};
struct Flags {
  u8 low : 7, open : 1;
};
extern "C" {
extern Point gNoCallback, target_021ef7c0[];
extern int target_021a2c7c, target_021a2cc0, target_021a2cc4, target_021a2c04;
extern u8 gSaveManager[], target_021a5d24[];
signed char *GetRankedMenuRecord(u8 *, int, int, int);
int OpenRecordEntry(u8 *, u8 *, int, int, int);
void RestartControlAnimation(u8 *, int), SetSelectedEntryPanelCallback(u8 *, int),
    SetAnimationActive(u8 *, int), SetControlVisibility(u8 *, int);
}

static inline int getEntryKind(int v) {
  return (int)(v == 0 ? EntryKindZero : EntryKindNonzero);
}

extern "C" void ActivateSelectedMenuEntry(u8 *scene,
                                                             u8 *widget) {
  if (!widget)
    return;
  *(Point *)(widget + 92) = gNoCallback;
  scene[0x2dc53] &= ~1;
  scene[0x2dc52] |= 16;
  signed char *entry =
      GetRankedMenuRecord(scene, target_021a2c7c, target_021a2cc0, target_021a2cc4);
  if (!entry || entry[1] == -1)
    return;
  if (OpenRecordEntry(gSaveManager, target_021a5d24, target_021a2c04,
                      getEntryKind(entry[0]), entry[1])) {
    {
      Point p = target_021ef7c0[77];
      p.v[1] -= 112;
      *(Point *)(widget + 92) = p;
    }
    RestartControlAnimation(scene + 0x6954, 1);
    {
      Point p = target_021ef7c0[76];
      p.v[1] -= 112;
      *(Point *)(scene + 0x6a08) = p;
    }
  } else {
    if (((Flags *)(scene + 0x2dc52))->open)
      SetSelectedEntryPanelCallback(scene, 0);
    SetAnimationActive(scene + 0x10f0c, 0);
    SetControlVisibility(scene + 0xadfc, 0);
  }
}
