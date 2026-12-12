/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetSoundPanelVisibility ov018_021e272c_usa_ResetSoundPanelVisibility
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
extern "C" void SetControlVisibility(void *, int);

extern "C" void ResetSoundPanelVisibility(u8 *s) {
  s[0x24c4] = 0;
  SetControlVisibility(s + 0x32bc, !(s[0x24c4]));
}
