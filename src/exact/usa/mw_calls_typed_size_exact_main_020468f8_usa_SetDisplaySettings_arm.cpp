/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetDisplaySettings main_020468f8_usa_SetDisplaySettings
#define gScreens target_020c94f4
/* NAMES END */
typedef unsigned char u8;
struct DisplayFlags {
  u8 first : 1, alternate : 1, unused : 6;
};
struct Self { u8 pad[0xc8]; DisplayFlags flags; };
extern "C" u8 gScreens[];

extern "C" void SetDisplaySettings(Self *self, int value) {
  u8 *g = gScreens;
  if (self->flags.first) {
    *(int *)(g + 0x118) = 2;
    *(int *)(g + 0x11c) = 61;
    *(int *)(g + 0x120) = 61;
    *(int *)(g + 0x12c) = value;
    if (self->flags.alternate)
      g[0xf8] = 0;
    else
      g[0x100] = 0;
    g[0x110] = 1;
  } else {
    *(int *)(g + 0x240) = 2;
    *(int *)(g + 0x244) = 61;
    *(int *)(g + 0x248) = 61;
    *(int *)(g + 0x254) = value;
    if (self->flags.alternate)
      g[0x220] = 0;
    else
      g[0x228] = 0;
    g[0x238] = 1;
  }
}
