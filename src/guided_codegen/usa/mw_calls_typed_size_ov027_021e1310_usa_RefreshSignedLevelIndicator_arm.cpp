/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshSignedLevelIndicator ov027_021e1310_usa_RefreshSignedLevelIndicator
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
extern "C" void SetControlVisibility(u8 *, int);

extern "C" void RefreshSignedLevelIndicator(u8 *s) {
  for (int i = 0; i < 25; i++)
    SetControlVisibility(s + 0x27f8 + (i + 9) * 0x170, 0);
  SetControlVisibility(s + 0x4628, 1);
  if (*(int *)(s + 0xd1d0) > 0) {
    for (int i = 0; i < *(int *)(s + 0xd1d0); i++)
      SetControlVisibility(s + 0x27f8 + (i + 22) * 0x170, 1);
  } else if (*(int *)(s + 0xd1d0) < 0) {
    for (int i = 0; i > *(int *)(s + 0xd1d0); i--)
      SetControlVisibility(s + 0x27f8 + (i + 20) * 0x170, 1);
  }
}
