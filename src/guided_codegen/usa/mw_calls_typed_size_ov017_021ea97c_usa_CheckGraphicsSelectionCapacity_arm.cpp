
#include "src/guided_codegen/usa/ov017_graphics_tool.h"
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 target_021a2760[], *target_021cb850;
extern int target_021a2bcc, target_021a2c8c;
unsigned target_0203127c(u8 *, int), target_0203135c(u8 *);
void target_021f1d0c(u8 *),
    target_02038514(u8 *, MemberCallbackRecord, MemberCallbackRecord);
int target_02031458(u8 *, int, int), target_0200c3cc(u8 *, int);
void target_02037c78(u8 *, u8 *, int), target_02005ba4(u8 *, int),
    target_02038880(u8 *, int, int, int, int, int, int, int, int, u8 *, int,
                    int, int, int, int, int, int),
    target_02038290(u8 *, int, MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord, MemberCallbackRecord,
                    MemberCallbackRecord),
    target_021eca38(u8 *);
}
extern "C" void ov017_021ea97c_usa_CheckGraphicsSelectionCapacity(u8 *editor,
                                                                  u8 *control) {
  if (target_021f4ea4(editor))
    return;
  u8 **context = &target_021cb850;
  if (target_02031458(*context, target_021a2bcc, target_021a2c8c) == 4) {
    target_02037cf8(editor, control, 1, 0);
    target_02005ba4(editor + 0x2b64, 3);
    return;
  }
  u8 *data = *context;
  unsigned used = target_0203127c(data, target_021a2bcc);
  unsigned limit = target_0203135c(data);
  int fits = used <= limit;
  if (!fits) {
    target_02005ba4(editor + 0x2b64, 3);
    target_02038880(editor, 2, 4, 28, 16, 3, 12, 26, 6, editor + 0x2b00,
                    target_0200c3cc(target_021a2760, 917505), 512, 0, 1, 2, 11,
                    12);
    MemberCallbackRecord p64, p113;
    p113 = target_02202600[113];
    p113.encodedThisAdjustment -= 112;
    p64 = target_02202600[64];
    p64.encodedThisAdjustment -= 112;
    target_02038514(editor, p64, p113);
    target_021eca38(editor);
    return;
  }
  target_02037bd4(editor, control, 0, 1, 0);
  target_02037c78(editor, control, 0);
  target_021f1d0c(editor);
  target_02038880(editor, 2, 4, 28, 16, 3, 12, 26, 6, editor + 0x2b00,
                  target_0200c3cc(target_021a2760, 917504), 512, 0, 1, 2, 11,
                  12);
  MemberCallbackRecord p132, p30, p111, p50;
  p50 = target_02202600[50];
  p50.encodedThisAdjustment -= 112;
  p111 = target_02202600[111];
  p111.encodedThisAdjustment -= 112;
  p30 = target_02202600[30];
  p30.encodedThisAdjustment -= 112;
  p132 = target_02202600[132];
  p132.encodedThisAdjustment -= 112;
  target_02038290(editor, 0, p132, p30, p111, p50, target_020bfc00);
  target_021eca38(editor);
}
