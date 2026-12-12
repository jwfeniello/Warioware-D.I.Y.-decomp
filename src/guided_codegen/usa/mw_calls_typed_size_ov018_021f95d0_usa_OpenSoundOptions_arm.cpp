/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenSoundOptions ov018_021f95d0_usa_OpenSoundOptions
#define SetEntryAnimation target_02011960
#define SetControlVisibility target_0200ea20
#define gMessageBank target_021a2760
#define DynamicCast target_020b6384
#define GetMessageString target_0200c3cc
#define HideSoundOptionControls target_021f99f8
#define SetSelectionPromptLayout target_02038880
#define ConfigurePromptActions_02038290 target_02038290
/* NAMES END */

#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00, target_0220c3dc[], target_0220c434;
extern u8 target_020c0544[], target_020c165c[], gMessageBank[];
u8 *DynamicCast(u8 *, u8 *, u8 *, int);
int GetMessageString(u8 *, int);
void HideSoundOptionControls(u8 *),
    SetSelectionPromptLayout(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                    int, int, int, int, int, int),
    ConfigurePromptActions_02038290(u8 *, u8 *, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord),
    SetControlVisibility(u8 *, int), SetEntryAnimation(u8 *, int, int);
}
extern "C" void OpenSoundOptions(u8 *panel) {
  u8 *editor = *(u8 **)(panel + 8);
  if (editor)
    editor = DynamicCast(editor, target_020c0544, target_020c165c, -1);
  HideSoundOptionControls(panel);
  if (editor) {
    SetSelectionPromptLayout(
        editor, 1, 0, 30, 21, 4, 2, 24, 4, *(u8 **)(panel + 0xe8),
        GetMessageString(gMessageBank, *(int *)(panel + 0x100) + 4),
        *(unsigned short *)(panel + 0xe2), 6, 1, 6, 11, 12);
    ConfigurePromptActions_02038290(editor, panel + 0x104, target_0220c434, target_0220c3dc[10],
                    target_0220c3dc[26], target_020bfc00, target_020bfc00);
    SetControlVisibility(panel + 0x264c, 1);
    SetControlVisibility(panel + 0x2b74, 1);
    for (int i = 0; i <= 2; i++) {
      SetControlVisibility(panel + 0x2c4c + i * 0x170, 1);
      SetEntryAnimation(panel + 0x2c4c + i * 0x170, 0,
                      *(unsigned short *)(panel + 0xe4));
    }
    for (int i = 3; i <= 5; i++)
      SetControlVisibility(panel + 0x2c4c + i * 0x170, 1);
    SetEntryAnimation(panel + 0x309c, 0,
                    *(unsigned short *)(panel + 0xe4) + (panel[0x650] ? 1 : 0));
    SetEntryAnimation(panel + 0x320c, 1,
                    *(unsigned short *)(panel + 0xe4) + panel[0x350c]);
    SetEntryAnimation(panel + 0x337c, 2,
                    *(unsigned short *)(panel + 0xe4) + panel[0x350e]);
  }
  SetEntryAnimation(panel + 0x2724, 0, *(unsigned short *)(panel + 0xe4));
}
