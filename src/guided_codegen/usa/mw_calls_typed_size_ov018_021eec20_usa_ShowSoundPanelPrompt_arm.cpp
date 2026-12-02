
#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
extern int target_021a2c24;
extern u8 target_021a2760[];
extern MemberCallbackRecord target_020bfc00;
int target_0200c3cc(u8 *, int);
void target_02037bd4(u8 *, u8 *, int, int, int), target_021f33b0(u8 *),
    target_02038a28(u8 *, u8 *, int, int, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord);
}
extern "C" void ov018_021eec20_usa_ShowSoundPanelPrompt(u8 *editor,
                                                        u8 *control) {
  target_02037bd4(editor, control, 0, 1, 0);
  if (target_021a2c24 == 1) {
    target_021f33b0(editor);
  } else {
    MemberCallbackRecord points[2] = {
        {target_0220a244[78].functionAddress,
         target_0220a244[78].encodedThisAdjustment - 112},
        {target_0220a244[79].functionAddress,
         target_0220a244[79].encodedThisAdjustment - 112}};
    target_02038a28(editor, editor + 0x2500,
                    target_0200c3cc(target_021a2760, 0x160004), 544, points[1],
                    points[0], target_020bfc00);
    editor[0xa854] |= 0x80;
  }
}
