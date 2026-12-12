/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UnlockFinalMenuEntries ov002_021e26b0_usa_UnlockFinalMenuEntries
#define gSaveManager target_021a2d24
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
#define gNoCallback target_020bfc00
#define gSaveManagerHigh target_021cad24
#define IsMenuUnlockFlagSet target_021e9774
#define AnimateMenuTileExit target_021e6104
#define ConfigureRecordMenuActions target_021e97e8
#define SetBgLayersVisibility_021ecc44 target_021ecc44
#define RestartControlAnimation target_0200f274
#define ResetMenuPanelLayout target_0204263c
#define IsSaveRecordMatch target_02040094
#define IsValidArchiveHeader target_0202da58
/* NAMES END */
typedef unsigned char u8;
struct Pair {
  int v[2];
};
extern "C" {
extern int target_021a2c60;
extern u8 gSaveManager[];
extern Pair target_021ef7c0[];
void ConfigureRecordMenuActions(u8 *, int, int), SetEntryAnimation(u8 *, int, int),
    SetBgLayersVisibility_021ecc44(u8 *, int), RestartControlAnimation(u8 *, int),
    ResetMenuPanelLayout(u8 *), SetControlVisibility(u8 *, int);
int IsSaveRecordMatch(u8 *, int), IsValidArchiveHeader(u8 *);
}
extern "C" {
extern Pair gNoCallback;
extern u8 gSaveManagerHigh[];
extern int target_021a5850;
int IsMenuUnlockFlagSet(u8 *, int);
void AnimateMenuTileExit(u8 *);
}

extern "C" void UnlockFinalMenuEntries(u8 *scene,
                                                          u8 *widget) {
  gSaveManagerHigh[0xb08] = 1;
  *(Pair *)(widget + 180) = gNoCallback;
  target_021a5850 |= 0x20000;
  for (int i = 18; i <= 20; i++) {
    u8 *saved = gSaveManager + i + 0x2a82;
    if (!*saved)
      *(gSaveManager + i + 0x2a82) = 1;
    scene[i + 0x2dc54] = (*(gSaveManager + i + 0x2a82)) >= 1;
    int blocked = ((*saved) == 2) && !IsMenuUnlockFlagSet(scene, i);
    SetEntryAnimation(scene + 0xb044 + i * 368, blocked ? 1 : (*saved), 0);
    SetControlVisibility(scene + 0xd5a4 + i * 368, (*saved) == 1);
  }
  scene[0x2dc53] |= 8;
  AnimateMenuTileExit(scene);
}