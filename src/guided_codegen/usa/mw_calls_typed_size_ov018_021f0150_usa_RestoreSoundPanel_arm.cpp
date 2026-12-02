
#include "src/guided_codegen/usa/ov018_sound_panel.h"
extern "C" {
extern u8 target_021a2760[];
int target_0200c3cc(u8 *, int);
extern MemberCallbackRecord target_020bfc00;
extern int target_021a2bfc;
void target_021f66a4(u8 *, int), target_021ed9a0(u8 *), target_021f5fec(u8 *),
    target_021f6550(u8 *, int), target_021f6df4(u8 *, int, int),
    target_021f38f0(u8 *), target_021f3698(u8 *),
    target_02012198(u8 *, int, int, int, int),
    target_020388fc(u8 *, u8 *, int, int, int, int, int, int),
    target_02038514(u8 *, MemberCallbackRecord, MemberCallbackRecord),
    target_02005ba4(u8 *, int), target_0200d814(u8 *),
    target_0200aa2c(u8 *, int);
}
extern "C" void ov018_021f0150_usa_RestoreSoundPanel(u8 *editor) {
  target_021f66a4(editor, 0);
  target_021ed9a0(editor);
  target_021f5fec(editor);
  target_021f6550(editor, target_021a2bfc);
  target_021f6df4(editor, target_021a2bfc, 1);
  target_021f38f0(editor);
  target_021f3698(editor);
  *(int *)(editor + 0x1c600) = *(int *)(editor + 0x1c5f8);
  target_02012198(editor + 0x1bc84, 1, 16, 1, 1);
  target_020388fc(editor, editor + 0x2500,
                  target_0200c3cc(target_021a2760, 0x160002), 544, 1, 11, 12,
                  20);
  MemberCallbackRecord p = target_0220a244[56];
  p.encodedThisAdjustment -= 112;
  target_02038514(editor, p, target_020bfc00);
  editor[0xa854] |= 0x80;
  target_02005ba4(editor + 0x25a0, 35);
  target_0200d814(editor + 0xcb00);
  target_0200aa2c(editor + 0xcba4, 402);
}
