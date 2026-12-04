#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_021ecd00[], target_020bfc00;
extern u8 *target_021cb850, target_021cad24[], target_021b5d24[],
    target_021a2760[], target_021a0ad0[];
extern int target_021a2ca8, target_021a2c98;
unsigned short target_02031188(u8 *, int), target_0203135c(u8 *);
int target_02031200(u8 *, int, int), target_0200c3cc(u8 *, int),
    target_02030de4(u8 *);
void target_02005ba4(u8 *, int), target_02038ab8(u8 *, int, u8 *, int),
    target_02038514(u8 *, MemberCallbackRecord, MemberCallbackRecord),
    target_02037bd4(u8 *, int, int, int, int), target_0200f274(u8 *, int),
    target_02038ca0(u8 *, u8 *, int), target_0200ea20(u8 *, int),
    target_0200f084(u8 *, int, int, int, int), target_0200ee2c(u8 *, int),
    target_021e3f2c(u8 *), target_02008e20(u8 *, int),
    target_020388fc(u8 *, u8 *, int, int, int, int, int, int);
}

template <class A0, class A1>
inline unsigned short entrySize(const A0 &data, const A1 &index) {
  return target_02031188(data, index);
}

extern "C" void ov012_021e27f4_usa_CheckSelectedEntryCapacity(u8 *scene,
                                                              int event) {
  u8 **owner = &target_021cb850;
  u8 *data = *owner;
  unsigned short needed = entrySize(data, target_021a2ca8 - 1);
  int fits = needed <= (unsigned)target_0203135c(data);
  if (!fits) {
    target_02005ba4(scene + 0x285c, 3);
    target_02038ab8(scene, 655367, scene + 0x27f8, 0x260);
    MemberCallbackRecord cb = target_021ecd00[74];
    cb.encodedThisAdjustment -= 112;
    target_02038514(scene, target_020bfc00, cb);
    return;
  }
  target_02037bd4(scene, event, 0, 1, 0);
  target_0200f274(scene + 56, 8);
  MemberCallbackRecord cb = target_021ecd00[73];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(scene + 236) = cb;
  scene[88] |= 128;
  target_02038ca0(scene, scene + 0x2578,
                  target_0200c3cc(target_021a2760, 0xa0019));
  target_0200ea20(scene + 0x9a54, 0);
  target_0200ea20(scene + 0xc9c4, 0);
  target_0200f084(scene + 0x997c, -36, 0, 8, 4);
  *(int *)(scene + 0x1e814) = target_02031188(*owner, target_021a2ca8 - 1);
}