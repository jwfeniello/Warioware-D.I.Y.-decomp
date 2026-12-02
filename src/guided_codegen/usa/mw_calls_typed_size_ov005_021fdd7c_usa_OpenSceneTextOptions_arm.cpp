#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
typedef MemberCallbackRecord CB;
extern "C" {
extern CB target_02204fa0[], target_02205640, target_020bfc00;
extern u8 target_021a2760[];
int target_0200c3cc(u8 *, int);
void target_021fc26c(u8 *, CB), target_021fff34(u8 *, int, int, CB),
    target_021fc71c(u8 *, int, int), target_0200c250(u8 *, int, int),
    target_0200c084(u8 *, int), target_021fcb2c(u8 *, int, u8 *, u8 *),
    target_02038290(u8 *, u8 *, CB, CB, CB, CB, CB), target_021e9e20(int);
}

extern "C" void ov005_021fdd7c_usa_OpenSceneTextOptions(u8 *s) {
  CB first, second;
  target_021fc26c(s, target_02205640);
  target_021fff34(s, 1, 1, target_02204fa0[289]);
  target_021fc71c(s, target_0200c3cc(target_021a2760, 0x7000f), 0);
  target_0200c250(s + 0x28cc8, 0, *(int *)(s + 0x39fb0));
  target_0200c084(s + 0x28cc8,
                  target_0200c3cc(target_021a2760, *(int *)(s + 0x28e50)));
  target_021fcb2c(s, *(int *)(s + 0x28ccc), s + 0x28610, s + 0x28b4c);
  second = target_02204fa0[400];
  second.encodedThisAdjustment -= 112;
  first = target_02204fa0[370];
  first.encodedThisAdjustment -= 112;
  target_02038290(s, s + 0x28610, first, second, target_020bfc00,
                  target_020bfc00, target_020bfc00);
  target_021e9e20(*(int *)(s + 0x28e7c));
}
