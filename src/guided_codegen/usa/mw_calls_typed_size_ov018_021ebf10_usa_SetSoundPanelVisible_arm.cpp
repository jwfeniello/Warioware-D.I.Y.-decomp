/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSoundPanelVisible ov018_021ebf10_usa_SetSoundPanelVisible
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
extern "C" void SetControlVisibility(void *, int);

extern "C" void SetSoundPanelVisible(u8 *s, int value) {
  s[0x30544] = value;
  SetControlVisibility(s + 0x174e4, s[0x30544]);
}
