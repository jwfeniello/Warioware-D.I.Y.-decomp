/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSoundPanelPrompt ov018_021eec20_usa_ShowSoundPanelPrompt
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ActivateButtonAndPlaySound target_02037bd4
#define SetupSoundPanel target_021f33b0
#define ConfigurePromptPositions_02038a28 target_02038a28
/* NAMES END */

#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
extern int target_021a2c24;
extern u8 gMessageBank[];
extern MemberCallbackRecord target_020bfc00;
int GetMessageString(u8 *, int);
void ActivateButtonAndPlaySound(u8 *, u8 *, int, int, int), SetupSoundPanel(u8 *),
    ConfigurePromptPositions_02038a28(u8 *, u8 *, int, int, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord);
}
extern "C" void ShowSoundPanelPrompt(u8 *editor,
                                                        u8 *control) {
  ActivateButtonAndPlaySound(editor, control, 0, 1, 0);
  if (target_021a2c24 == 1) {
    SetupSoundPanel(editor);
  } else {
    MemberCallbackRecord points[2] = {
        {target_0220a244[78].functionAddress,
         target_0220a244[78].encodedThisAdjustment - 112},
        {target_0220a244[79].functionAddress,
         target_0220a244[79].encodedThisAdjustment - 112}};
    ConfigurePromptPositions_02038a28(editor, editor + 0x2500,
                    GetMessageString(gMessageBank, 0x160004), 544, points[1],
                    points[0], target_020bfc00);
    editor[0xa854] |= 0x80;
  }
}
