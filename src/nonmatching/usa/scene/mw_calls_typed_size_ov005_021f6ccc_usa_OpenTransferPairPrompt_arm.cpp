#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef MemberCallbackRecord CB;
extern "C" {
extern CB target_02204fa0[], target_020bfc00;
extern int target_021a2b80;
extern u8 target_021a2760[];
int target_0200c3cc(u8 *, int);
void target_02201bec(u8 *, int, int), target_021fc71c(u8 *, int, int),
    target_021f9d50(u8 *, int, int, int, int, CB, CB, CB, CB, CB, CB);
}

extern "C" void ov005_021f6ccc_usa_OpenTransferPairPrompt(u8 *s, int a, int b,
                                                          u8 mode) {
  target_021a2b80 = 0;
  target_02201bec(s, 1, 1);
  target_021f9d50(s, 0, a, b, mode, target_02204fa0[47], target_020bfc00,
                  target_020bfc00, target_020bfc00, target_020bfc00,
                  target_020bfc00);
  target_021fc71c(s, target_0200c3cc(target_021a2760, 0x70021), 0);
}