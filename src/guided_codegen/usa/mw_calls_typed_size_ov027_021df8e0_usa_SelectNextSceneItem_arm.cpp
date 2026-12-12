/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectNextSceneItem ov027_021df8e0_usa_SelectNextSceneItem
#define gSaveManagerHigh target_021cad24
#define SetEntryAnimation target_02011960
#define InitTempoTiming target_020346e8
#define UpdateSoundItemEntryAnimation target_021e1030
#define RefreshSelectedItemHighlight target_021e1204
/* NAMES END */
typedef unsigned char u8;
extern "C" {
extern u8 gSaveManagerHigh[];
void SetEntryAnimation(u8 *, int, int), InitTempoTiming(u8 *, int),
    UpdateSoundItemEntryAnimation(u8 *, int), RefreshSelectedItemHighlight(u8 *);
}

extern "C" void SelectNextSceneItem(u8 *s, u8 *widget) {
  int index = widget[188];
  if (s[0xd168]) {
    SetEntryAnimation(s + 0x3098, 0, 2);
    s[0xd168] = 0;
  }
  *(int *)(s + 0xd160) = index;
  *(int *)(s + 0xd164) = index + 1;
  if (*(int *)(s + 0xd164) >= (*(u8 **)(gSaveManagerHigh + 0xb2c))[0x102])
    *(int *)(s + 0xd164) = 0;
  InitTempoTiming(s + 0xd1a4, *(int *)(s + 0xd160) * 32);
  UpdateSoundItemEntryAnimation(s, *(int *)(s + 0xd160));
  RefreshSelectedItemHighlight(s);
}
