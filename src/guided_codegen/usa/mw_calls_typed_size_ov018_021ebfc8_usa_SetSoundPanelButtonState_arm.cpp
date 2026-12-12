/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSoundPanelButtonState ov018_021ebfc8_usa_SetSoundPanelButtonState
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned char u8;
extern "C" void SetEntryAnimation(void *, int, int);

extern "C" void SetSoundPanelButtonState(u8 *s, int value) {
  s[0x2b778] = value;
  SetEntryAnimation(s + 0x32bc, s[0x2b778], 0);
}
