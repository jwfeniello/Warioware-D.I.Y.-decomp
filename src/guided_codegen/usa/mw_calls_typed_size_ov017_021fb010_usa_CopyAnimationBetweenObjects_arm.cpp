#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern u8 target_021cad24[];
extern int target_021a2c64, target_021a2ba0;
extern MemberCallbackRecord target_02205524[], target_020bfc00;
unsigned short target_0203135c(u8 *), target_0203127c(u8 *, int);
int target_02031458(u8 *, int, int), target_02031868(int);
void target_02005ba4(u8 *, int), target_02038ab8(u8 *, int, u8 *, int),
    target_02038514(u8 *, MemberCallbackRecord, MemberCallbackRecord),
    target_0202ed94(u8 *, int, int), target_02037bd4(u8 *, u8 *, int, int, int),
    target_021ff414(u8 *, int), target_0200f274(u8 *, int),
    target_021ff348(u8 *, int), target_0200ee2c(u8 *, int),
    target_0200ee5c(u8 *, int, MemberCallbackRecord),
    target_0200f084(u8 *, int, int, int, int);
}
extern "C" {
extern int target_021a2ba4;
int target_02030fec(u8 *, int), target_02031408(u8 *, int);
void target_0203039c(u8 *, int, int),
    target_0202f5e8(u8 *, int, int, int, int, int, int, int),
    target_02012198(u8 *, int, int, int, int);
}

extern "C" void ov017_021fb010_usa_CopyAnimationBetweenObjects(u8 *scene) {
  u8 **owner = (u8 **)(target_021cad24 + 0xb2c);
  if (!(target_02031408(*owner, target_021a2c64) == 1 &&
        target_021a2c64 == target_021a2ba4 &&
        target_021a2ba0 == *(int *)(scene + 0xfbd0))) {
    if (target_02031408(*owner, target_021a2c64) == 1)
      target_0203039c(*owner, target_021a2c64, target_021a2ba0);
    int dest = target_02030fec(*owner, target_021a2c64);
    int source = target_02030fec(*owner, target_021a2ba4);
    if (dest == source)
      target_0202f5e8(*owner, target_021a2ba4, target_021a2c64,
                      *(int *)(scene + 0xfbd0), target_021a2ba0, 1, 0, 0);
    else if (dest < source) {
      int shift = (source - dest) * 8;
      target_0202f5e8(*owner, target_021a2ba4, target_021a2c64,
                      *(int *)(scene + 0xfbd0), target_021a2ba0, 1,
                      *(short *)(scene + 0x8e18) + shift,
                      *(short *)(scene + 0x8e1a) + shift);
    } else {
      int shift = (source - dest) * 8;
      target_0202f5e8(*owner, target_021a2ba4, target_021a2c64,
                      *(int *)(scene + 0xfbd0), target_021a2ba0, 1,
                      shift - *(short *)(scene + 0x8e18),
                      shift - *(short *)(scene + 0x8e1a));
    }
  }
  target_0200ee5c(scene + 39696, 0, target_020bfc00);
  target_0200ee5c(scene + 40648, 0, target_020bfc00);
  target_0200ee5c(scene + 41600, 0, target_020bfc00);
  target_02012198(scene + 0xf7d8, 2, 16, 1, 1);
  MemberCallbackRecord cb = target_02205524[49];
  cb.encodedThisAdjustment -= 112;
  *(MemberCallbackRecord *)(scene + 0xf88c) = cb;
}
