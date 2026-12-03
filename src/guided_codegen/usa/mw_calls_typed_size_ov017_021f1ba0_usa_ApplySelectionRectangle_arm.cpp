#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
struct Flags {
  u8 active : 1, rest : 7;
};
extern "C" {
extern void *target_0219f040;
extern u8 target_021a2760[];
extern int target_021a2c88;
extern MemberCallbackRecord target_02202600[];
int target_021f4ea4(u8 *), target_021f5f7c(u8 *), target_021f5de8(u8 *);
u8 *target_0200c3cc(u8 *, int);
void target_0208dd2c(void *, int), target_0208dea0(int, void *),
    target_02037bd4(u8 *, u8 *, int, int, int),
    target_02037cf8(u8 *, u8 *, int, int), target_021f1dd4(u8 *),
    target_021f1a80(u8 *), target_01ff8398(u8 *, int), target_021f3434(u8 *),
    target_02012c1c(u8 *, u8 *), target_02013ba0(u8 *, int, int, int, int, int),
    target_02039814(u8 *, u8 *);
}

extern "C" void ov017_021f1ba0_usa_ApplySelectionRectangle(u8 *scene) {
  if (*(int *)(scene + 0x1cd94) == 5) {
    for (int i = 0; i < 4; i++)
      target_02012c1c(scene + 0x1ce40 + i * 256 +
                          *(int *)(scene + 0x1dd40) * 128,
                      scene + 0x1d6c0 + i * 128);
    target_021f1a80(scene);
    scene[0x1cda1] = 1;
    target_02013ba0(scene + 0x1ce40 + target_021a2c88 * 256 +
                        *(int *)(scene + 0x1dd40) * 128,
                    *(int *)(scene + 0x1dda0), *(int *)(scene + 0x1dda4),
                    *(int *)(scene + 0x1dda8), *(int *)(scene + 0x1ddac),
                    target_021f5de8(scene));
    MemberCallbackRecord cb = target_02202600[108];
    cb.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)(scene + 0x94) = cb;
    ((Flags *)(scene + 23140))->active = 1;
    ((Flags *)(scene + 23512))->active = 1;
    ((Flags *)(scene + 38900))->active = 0;
    ((Flags *)(scene + 39268))->active = 0;
    ((Flags *)(scene + 39636))->active = 0;
    ((Flags *)(scene + 40004))->active = 0;
    ((Flags *)(scene + 40372))->active = 0;
    *(int *)(scene + 0x1cd94) = 7;
    target_02039814(scene, target_0200c3cc(target_021a2760, 0xf0068));
  }
}
