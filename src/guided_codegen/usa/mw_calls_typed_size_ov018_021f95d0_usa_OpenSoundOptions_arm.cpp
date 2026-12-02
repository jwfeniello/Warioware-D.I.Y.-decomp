
#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00, target_0220c3dc[], target_0220c434;
extern u8 target_020c0544[], target_020c165c[], target_021a2760[];
u8 *target_020b6384(u8 *, u8 *, u8 *, int);
int target_0200c3cc(u8 *, int);
void target_021f99f8(u8 *),
    target_02038880(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                    int, int, int, int, int, int),
    target_02038290(u8 *, u8 *, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord),
    target_0200ea20(u8 *, int), target_02011960(u8 *, int, int);
}
extern "C" void ov018_021f95d0_usa_OpenSoundOptions(u8 *panel) {
  u8 *editor = *(u8 **)(panel + 8);
  if (editor)
    editor = target_020b6384(editor, target_020c0544, target_020c165c, -1);
  target_021f99f8(panel);
  if (editor) {
    target_02038880(
        editor, 1, 0, 30, 21, 4, 2, 24, 4, *(u8 **)(panel + 0xe8),
        target_0200c3cc(target_021a2760, *(int *)(panel + 0x100) + 4),
        *(unsigned short *)(panel + 0xe2), 6, 1, 6, 11, 12);
    target_02038290(editor, panel + 0x104, target_0220c434, target_0220c3dc[10],
                    target_0220c3dc[26], target_020bfc00, target_020bfc00);
    target_0200ea20(panel + 0x264c, 1);
    target_0200ea20(panel + 0x2b74, 1);
    for (int i = 0; i <= 2; i++) {
      target_0200ea20(panel + 0x2c4c + i * 0x170, 1);
      target_02011960(panel + 0x2c4c + i * 0x170, 0,
                      *(unsigned short *)(panel + 0xe4));
    }
    for (int i = 3; i <= 5; i++)
      target_0200ea20(panel + 0x2c4c + i * 0x170, 1);
    target_02011960(panel + 0x309c, 0,
                    *(unsigned short *)(panel + 0xe4) + (panel[0x650] ? 1 : 0));
    target_02011960(panel + 0x320c, 1,
                    *(unsigned short *)(panel + 0xe4) + panel[0x350c]);
    target_02011960(panel + 0x337c, 2,
                    *(unsigned short *)(panel + 0xe4) + panel[0x350e]);
  }
  target_02011960(panel + 0x2724, 0, *(unsigned short *)(panel + 0xe4));
}
