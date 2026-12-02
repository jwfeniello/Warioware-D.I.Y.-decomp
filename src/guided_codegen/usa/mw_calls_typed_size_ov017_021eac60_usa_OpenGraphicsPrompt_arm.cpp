
#include "src/guided_codegen/usa/ov017_graphics_tool.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 target_021a2760[], target_021cad24[];
extern int target_021a2bcc, target_021a2c8c;
int target_02031458(u8 *, int, int), target_0200c3cc(u8 *, int);
void target_02037c78(u8 *, u8 *, int), target_02005ba4(u8 *, int),
    target_02038880(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                    int, int, int, int, int, int),
    target_02038290(u8 *, int, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord),
    target_021eca38(u8 *);
}
extern "C" void ov017_021eac60_usa_OpenGraphicsPrompt(u8 *editor, u8 *control) {
  if (target_021f4ea4(editor))
    return;
  if (target_02031458(*(u8 **)(target_021cad24 + 0xb2c), target_021a2bcc,
                      target_021a2c8c) == 1) {
    target_02037cf8(editor, control, 1, 0);
    target_02005ba4(editor + 0x2b64, 3);
    return;
  }
  target_02037bd4(editor, control, 0, 1, 0);
  target_02037c78(editor, control, 0);
  target_02038880(editor, 2, 4, 28, 16, 3, 12, 26, 6, editor + 0x2b14,
                  target_0200c3cc(target_021a2760, 0xe0003), 512, 0, 1, 2, 11,
                  12);
  MemberCallbackRecord p49, p48, p47, p46;
  p46 = target_02202600[46];
  p46.encodedThisAdjustment -= 112;
  p47 = target_02202600[47];
  p47.encodedThisAdjustment -= 112;
  p48 = target_02202600[48];
  p48.encodedThisAdjustment -= 112;
  p49 = target_02202600[49];
  p49.encodedThisAdjustment -= 112;
  target_02038290(editor, 0, p49, p48, p47, p46, target_020bfc00);
  target_021eca38(editor);
}
