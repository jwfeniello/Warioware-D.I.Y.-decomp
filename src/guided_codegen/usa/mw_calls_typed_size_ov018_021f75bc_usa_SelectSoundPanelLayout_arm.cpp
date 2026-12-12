/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectSoundPanelLayout ov018_021f75bc_usa_SelectSoundPanelLayout
#define SetSpriteAnimationIndex target_0200aa2c
/* NAMES END */
#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00;
void SetSpriteAnimationIndex(u8 *, int);
}
extern "C" void SelectSoundPanelLayout(u8 *editor,
                                                          int enabled) {
  if (enabled) {
    SetSpriteAnimationIndex(editor + 0xab44, 152);
    {
      MemberCallbackRecord p = {target_0220a244[46].functionAddress,
                                target_0220a244[46].encodedThisAdjustment -
                                    112};
      *(MemberCallbackRecord *)(editor + 0xaae8) = p;
    }
    SetSpriteAnimationIndex(editor + 0xa9d4, 155);
    {
      MemberCallbackRecord p = {target_0220a244[21].functionAddress,
                                target_0220a244[21].encodedThisAdjustment -
                                    112};
      *(MemberCallbackRecord *)(editor + 0xa978) = p;
    }
  } else {
    SetSpriteAnimationIndex(editor + 0xab44, 154);
    *(MemberCallbackRecord *)(editor + 0xaae8) = target_020bfc00;
    SetSpriteAnimationIndex(editor + 0xa9d4, 157);
    *(MemberCallbackRecord *)(editor + 0xa978) = target_020bfc00;
  }
}
