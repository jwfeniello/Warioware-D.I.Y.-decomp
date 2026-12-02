
#include "src/guided_codegen/usa/ov017_graphics_tool.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 target_021a2760[];
int target_0200c3cc(u8 *, int);
void target_02037c78(u8 *, u8 *, int),
    target_02038880(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                    int, int, int, int, int, int),
    target_0203812c(u8 *, u8 *, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord),
    target_0200d814(u8 *), target_0200aa2c(u8 *, short), target_021eca38(u8 *);
}
extern "C" void ov017_021e8c9c_usa_ShowGraphicsModePrompt(u8 *editor,
                                                          u8 *control) {
  target_021f1dd4(editor);
  target_021f4ea4(editor);
  *(int *)(editor + 0x1cd94) = 0;
  int message;
  switch (*(short *)(editor + 0x2c62)) {
  case 6:
    target_02037bd4(editor, control, 0, 3, 0);
    target_02037c78(editor, control, 1);
    *(int *)(editor + 0x1cdb4) = editor[122392];
    *(int *)(editor + 0x1cdb8) = *(int *)(editor + 122396);
    message = target_0200c3cc(target_021a2760, 917510);
    break;
  case 7:
    target_02037bd4(editor, control, 0, 5, 0);
    target_02037c78(editor, control, 2);
    *(int *)(editor + 0x1cdb4) = editor[122412];
    *(int *)(editor + 0x1cdb8) = *(int *)(editor + 122416);
    message = target_0200c3cc(target_021a2760, 917508);
    break;
  default:
    target_02037bd4(editor, control, 0, 1, 0);
    target_02037c78(editor, control, 0);
    *(int *)(editor + 0x1cdb4) = editor[122364];
    *(int *)(editor + 0x1cdb8) = *(int *)(editor + 122368);
    message = target_0200c3cc(target_021a2760, 917509);
    break;
  }
  target_02038880(editor, 7, 4, 18, 16, 8, 6, 16, 2, editor + 0x2b00, message,
                  512, 0, 1, 2, 11, 12);
  MemberCallbackRecord p22, p139;
  p139 = target_02202600[139];
  p139.encodedThisAdjustment -= 112;
  p22 = target_02202600[22];
  p22.encodedThisAdjustment -= 112;
  target_0203812c(editor, editor + 0x115d8, p22, p139, target_020bfc00,
                  target_020bfc00);
  target_021eca38(editor);
  target_0200d814(editor + 0xdd2c);
  target_0200d814(editor + 0x119b4);
  target_0200aa2c(editor + 0x11a58, *(short *)(editor + 0xde48));
}
