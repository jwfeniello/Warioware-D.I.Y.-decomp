/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define BeginSoundSelection ov018_021ef738_usa_BeginSoundSelection
#define ActivateButtonAndPlaySound target_02037bd4
#define ShowControlWithParams target_02012198
#define gMusicSong target_021a2c1c
/* NAMES END */
#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int),
    ShowControlWithParams(u8 *, int, int, int, int);
extern u8 *gMusicSong, *target_021a2bf8, target_021a2b6b, target_021a2b60,
    target_021a2b6a;
extern int target_021a2c20, target_021a2c08;
}
extern "C" void BeginSoundSelection(u8 *editor,
                                                       u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  ShowControlWithParams(editor + 0x1bc84, 2, 16, 1, 1);
  {
    MemberCallbackRecord p = {target_0220a244[68].functionAddress,
                              target_0220a244[68].encodedThisAdjustment - 112};
    *(MemberCallbackRecord *)(editor + 0x1bd38) = p;
  }
  u8 *selection = gMusicSong;
  int index = target_021a2c20;
  target_021a2b6b = 1;
  target_021a2b60 = selection[0];
  target_021a2b6a = selection[1];
  target_021a2c08 = index;
  target_021a2bf8 = selection;
}
