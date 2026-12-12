/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DisplayMenuStatRows ov002_021ea950_usa_DisplayMenuStatRows
#define ClampInt_021eaaec target_021eaaec
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define GetMenuStatPrimary target_0202a610
#define GetMenuStatSecondary target_0202a64c
#define SetSpritePosition_021e194c target_021e194c
#define DisplayMenuNumber target_021eb0c8
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gSaveManager[], gSaveManagerHigh[];
extern short target_021ed268[];
int GetMenuStatPrimary(u8 *, int, int, int), GetMenuStatSecondary(u8 *, int, int, int);
void ClampInt_021eaaec(int *, int, int), SetSpritePosition_021e194c(u8 *, short, short),
    DisplayMenuNumber(u8 *, u8 *, int, int), SetEntryAnimation(u8 *, int, int);
}

extern "C" void DisplayMenuStatRows(u8 *scene, u8 *save) {
  int values[3];
  if (!save)
    save = gSaveManager;
  int category = *(int *)(scene + 0x2dc48);
  switch (*(int *)(gSaveManagerHigh + 0xb10)) {
  case 0:
    for (int i = 0; i < 3; i++) {
      values[i] = GetMenuStatPrimary(save, 0, category, i);
      ClampInt_021eaaec(&values[i], 0, 999);
    }
    break;
  case 1:
    for (int i = 0; i < 3; i++) {
      values[i] = GetMenuStatSecondary(save, 0, category, i);
      ClampInt_021eaaec(&values[i], 0, 999);
    }
    break;
  default:
    for (int i = 0; i < 3; i++)
      values[i] = 0;
    break;
  }
  int first;
  int i;
  short y;
  for (int row = 0; row < 3; row++) {
    y = target_021ed268[row];
    first = row * 3 + 1;
    for (i = 0; i < 3; i++) {
      SetSpritePosition_021e194c(scene + 0x11154 + (first + i) * 368,
                      (short)(40 - (3 - (i + 1)) * 8), y);
    }
    DisplayMenuNumber(scene, scene + 0x11154 + first * 368, 3, values[row]);
  }
  SetEntryAnimation(scene + 0x11154, 0, 0);
}
