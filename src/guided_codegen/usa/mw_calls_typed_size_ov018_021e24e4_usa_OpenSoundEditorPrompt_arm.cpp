#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_021a2760[];
extern int target_021a2be4;
extern MemberCallbackRecord target_02207820[], target_020bfc00;
void target_021e2770(u8 *),
    target_020388fc(u8 *, u8 *, int, int, int, int, int, int),
    target_02038514(u8 *, MemberCallbackRecord, MemberCallbackRecord),
    target_021e6f48(u8 *, int), target_0200ea20(u8 *, int),
    target_02005ba4(u8 *, int), target_021e9834(u8 *);
int target_0200c3cc(u8 *, int);
}

extern "C" void ov018_021e24e4_usa_OpenSoundEditorPrompt(u8 *s) {
  target_021e2770(s);
  if (target_021a2be4 >= 0) {
    target_020388fc(s, s + 0x24fc, target_0200c3cc(target_021a2760, 0x120001),
                    0x300, 1, 11, 12, 20);
    MemberCallbackRecord cb = target_02207820[78];
    cb.encodedThisAdjustment -= 112;
    target_02038514(s, cb, target_020bfc00);
    target_021e6f48(s, 1);
    target_0200ea20(s + 0x4924, 0);
    target_02005ba4(s + 0x2347c, 35);
    target_021e9834(s);
  }
}
