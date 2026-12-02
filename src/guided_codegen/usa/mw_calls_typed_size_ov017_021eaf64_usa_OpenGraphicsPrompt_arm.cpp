
#include "src/guided_codegen/usa/ov017_graphics_tool.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 target_021a2760[], target_021cad24[];
extern int target_021a2bcc, target_021a2c8c;
int target_020310a4(u8 *, int, int), target_0200c3cc(u8 *, int);
void target_02037c78(u8 *, u8 *, int), target_02005ba4(u8 *, int),
    target_02038880(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                    int, int, int, int, int, int),
    target_0203812c(u8 *, u8 *, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord),
    target_0200ef44(u8 *, short, short), target_021f4334(u8 *),
    target_02005be0(u8 *, int), target_02005bbc(u8 *, short),
    target_021eca38(u8 *);
}
extern "C" void ov017_021eaf64_usa_OpenGraphicsPrompt(u8 *editor, u8 *control) {
  if (target_021f5f7c(editor))
    return;
  if (!editor[0x1cda8]) {
    target_02037cf8(editor, control, 0, 0);
    target_02005ba4(editor + 0x2b64, 3);
    return;
  }
  int selection = target_020310a4(*(u8 **)(target_021cad24 + 0xb2c),
                                  target_021a2bcc, target_021a2c8c);
  target_02037bd4(editor, control, 0, selection * 3 + 1, 0);
  target_02037c78(editor, editor + 0x14008 + selection * 0x170, 0);
  *(int *)(editor + 0x1cdb4) = selection;
  target_02038880(editor, 6, 4, 20, 16, 7, 6, 18, 2, editor + 0x2b00,
                  target_0200c3cc(target_021a2760, 0xe0013), 512, 0, 1, 2, 11,
                  12);
  MemberCallbackRecord p43, p42, p41;
  p41 = target_02202600[41];
  p41.encodedThisAdjustment -= 112;
  p42 = target_02202600[42];
  p42.encodedThisAdjustment -= 112;
  p43 = target_02202600[43];
  p43.encodedThisAdjustment -= 112;
  target_0203812c(editor, editor + 0x13f30, p43, p42, target_020bfc00, p41);
  target_021eca38(editor);
  target_0200ef44(editor + 0x14738,
                  *(short *)(editor + selection * 0x170 + 0x1401c),
                  *(short *)(editor + selection * 0x170 + 0x1401e));
  target_021f4334(editor);
  u8 *item = *(u8 **)(editor + 0x1400c + selection * 0x170);
  target_02005be0(editor + 0x2b6c, 0);
  target_02005bbc(editor + 0x2b6c, *(short *)(item + 20));
}
