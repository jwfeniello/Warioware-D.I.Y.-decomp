#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
extern SoundPoint target_020bfc00;
void target_0200aa2c(u8 *, int);
}
extern "C" void ov018_021f75bc_usa_SelectSoundPanelLayout(u8 *editor,
                                                          int enabled) {
  if (enabled) {
    target_0200aa2c(editor + 0xab44, 152);
    {
      SoundPoint p = {target_0220a244[46].x, target_0220a244[46].y - 112};
      *(SoundPoint *)(editor + 0xaae8) = p;
    }
    target_0200aa2c(editor + 0xa9d4, 155);
    {
      SoundPoint p = {target_0220a244[21].x, target_0220a244[21].y - 112};
      *(SoundPoint *)(editor + 0xa978) = p;
    }
  } else {
    target_0200aa2c(editor + 0xab44, 154);
    *(SoundPoint *)(editor + 0xaae8) = target_020bfc00;
    target_0200aa2c(editor + 0xa9d4, 157);
    *(SoundPoint *)(editor + 0xa978) = target_020bfc00;
  }
}
