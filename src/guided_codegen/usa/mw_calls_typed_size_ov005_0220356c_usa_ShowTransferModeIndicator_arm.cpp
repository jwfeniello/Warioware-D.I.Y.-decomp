/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowTransferModeIndicator ov005_0220356c_usa_ShowTransferModeIndicator
#define SetControlVisibility target_0200ea20
#define ShowTransferModePanelLayout target_021fa784
#define SetModeIndicatorControlsVisibility target_021fa520
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
typedef unsigned char u8;
struct Sprite {
  u8 bytes[368];
};
struct EnabledFlag {
  unsigned char enabled : 1, other : 7;
};
extern "C" {
void ShowTransferModePanelLayout(u8 *, int), SetControlVisibility(u8 *, int),
    SetModeIndicatorControlsVisibility(u8 *, int), SetSpriteAnimationIndex(u8 *, short);
}

extern "C" void ShowTransferModeIndicator(u8 *s, int enabled,
                                                             int mode) {
  if (enabled) {
    ShowTransferModePanelLayout(s, mode ? 23 : 24);
    SetControlVisibility(s + 0x31ec, 1);
    ((EnabledFlag *)(s + 0x3218))->enabled = 1;
    SetModeIndicatorControlsVisibility(s, 0);
    SetControlVisibility(((Sprite *)(s + 0x32c4))[2].bytes, 1);
    SetSpriteAnimationIndex(((Sprite *)(s + 0x32c4))[2].bytes + 200, mode ? 207 : 208);
  } else {
    ((EnabledFlag *)(s + 0x3218))->enabled = 0;
  }
}
