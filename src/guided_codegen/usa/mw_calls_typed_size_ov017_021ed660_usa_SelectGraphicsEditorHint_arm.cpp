#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Panel {
  void (*fill[4])(Panel *, int);
};
struct Surface {
  int info[5];
  Panel *ops;
};
extern "C" {
extern u8 target_021a0ad0[], target_021a2760[], target_01ffe200[];
extern MemberCallbackRecord target_02202600[], target_020bfc00;
void target_02005ba4(u8 *, int), target_02037c78(u8 *, u8 *, int),
    target_021e48c8(u8 *), target_021f0d50(u8 *, int),
    target_0200f084(u8 *, int, int, int, int),
    target_0208b14c(u8 *, int, int, int, int, int, int, int),
    target_0208b098(Surface *, u8 *, int, int, int), target_0200d4b4(u8 *),
    target_0200ea20(u8 *, int);
u8 *target_02091228(), *target_0200c3cc(u8 *, int);
int target_01ff80b4(u8 *, int, int);
}
struct Control {
  virtual void a();
  virtual void b();
  virtual void c();
  virtual void reset(int);
};
struct Widget {
  Panel *ops;
  u8 pad[184];
  u8 selected;
};

extern "C" void ov017_021ed660_usa_SelectGraphicsEditorHint(u8 *s, u8 *b) {
  int old = *(int *)(s + 0x1de34);
  if (old == b[188])
    return;
  if (old != -1)
    target_02005ba4(s + 0x2b64, *(short *)(*(u8 **)(b + 4) + 20));
  target_02005ba4(s + 0x2b64, 101);
  *(int *)(s + 0x1de34) = b[188];
  target_02037c78(s, b, 0);
  target_021e48c8(s);
  target_021f0d50(s, 56);
  target_0200f084(s + 0x13ae0, *(short *)(b + 20), *(short *)(b + 22), 8, 4);
  target_0208b14c(*(u8 **)(target_021a0ad0 + 24), 22, 2, 5, 9, 32, 768, 0);
  Surface surf;
  target_0208b098(&surf, target_02091228() + 0x6000, 22, 2, 4);
  surf.ops->fill[1]((Panel *)&surf, 14);
  *(u8 **)(s + 0x1de40) = target_0200c3cc(
      target_021a2760, target_01ff80b4(target_01ffe200, 0, 9) + 0xe0008);
  *(int *)(s + 0x1de44) = 0;
  target_0200d4b4(s + 0x13de4);
  MemberCallbackRecord cb = target_02202600[127];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(s + 0x13e64) = cb;
  s[0x13e00] &= ~1;
  target_0200ea20(s + 0x13dc0, 1);
  Widget *w = (Widget *)(s + 0x13dc0);
  s[0x13e7c] = 0;
  ((Control *)w)->reset(0);
  target_0200ea20(s + 0x13c50, 0);
  *(MemberCallbackRecord *)(s + 0x13cac) = target_020bfc00;
}
