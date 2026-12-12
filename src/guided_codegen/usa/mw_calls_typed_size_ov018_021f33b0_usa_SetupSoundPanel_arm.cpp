/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupSoundPanel ov018_021f33b0_usa_SetupSoundPanel
#define ShowControlWithParams target_02012198
#define SetBgLayersVisibility_021f4430 target_021f4430
/* NAMES END */
#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
void ShowControlWithParams(u8 *, int, int, int, int), SetBgLayersVisibility_021f4430(u8 *, int);
}
extern "C" void SetupSoundPanel(u8 *editor) {
  ShowControlWithParams(editor + 0x1bc84, 2, 16, 1, 1);
  MemberCallbackRecord p = {target_0220a244[65].functionAddress,
                            target_0220a244[65].encodedThisAdjustment - 112};
  *(MemberCallbackRecord *)(editor + 0x1bd38) = p;
  editor[0xa854] &= ~0x80;
  SetBgLayersVisibility_021f4430(editor, 16);
}
