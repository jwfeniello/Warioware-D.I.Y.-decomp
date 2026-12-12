/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestoreDisplaySettings main_02046a2c_usa_RestoreDisplaySettings
#define gScreens target_020c94f4
/* NAMES END */
typedef unsigned char u8;
struct DisplayFlags {
  u8 first : 1, alternate : 1, unused : 6;
};
extern "C" u8 gScreens[];

extern "C" void RestoreDisplaySettings(u8 *self) {
  u8 *t = gScreens;
  DisplayFlags *flags = (DisplayFlags *)(self + 0xc8);
  if (flags->first) {
    *(int *)(t + 0x118) = *(int *)(self + 0x3d8);
    *(int *)(t + 0x11c) = *(int *)(self + 0x3dc);
    *(int *)(t + 0x120) = *(int *)(self + 0x3e0);
    *(int *)(t + 0x12c) = *(int *)(self + 0x3e4);
    *(int *)(t + 0x114) = *(int *)(self + 0x3e8);
    if (flags->alternate)
      t[0xf8] = self[0x3ec];
    else
      t[0x100] = self[0x3ec];
    t[0x110] = self[0x3ed];
  } else {
    *(int *)(t + 0x240) = *(int *)(self + 0x3d8);
    *(int *)(t + 0x244) = *(int *)(self + 0x3dc);
    *(int *)(t + 0x248) = *(int *)(self + 0x3e0);
    *(int *)(t + 0x254) = *(int *)(self + 0x3e4);
    *(int *)(t + 0x23c) = *(int *)(self + 0x3e8);
    if (flags->alternate)
      t[0x220] = self[0x3ec];
    else
      t[0x228] = self[0x3ec];
    t[0x238] = self[0x3ed];
  }
}
