#include "src/guided_codegen/usa/prompt_positions.h"
extern "C" {
extern MemberCallbackRecord target_02204fa0[], target_02205fa0[],
    target_02205e38;
void target_021fff34(u8 *, int, int, MemberCallbackRecord),
    target_021fc26c(u8 *, MemberCallbackRecord),
    target_021fcb2c(u8 *, int, u8 *, u8 *),
    target_020386ec(u8 *, u8 *, MemberCallbackRecord),
    target_02005ba4(u8 *, int), target_021ff748(u8 *, u8),
    target_021ff5e0(u8 *, int, u8 *, int);
u8 *target_021fc8ec(u8 *, int);
}
extern "C" {
extern int target_021a2bd8;
extern u8 *target_021a2b90;
extern u8 target_021ec2e0[], target_02203b5c[], target_022039f4[];
int target_020263b8(), target_020267d0(int, int),
    target_02026624(int, unsigned), target_02026654(int, unsigned);
void target_0209561c(u8 *, int, int),
    target_02026844(int, u8 *, u8 *, int, u8 *, u8 *);
}
static int unavailable() { return target_020267d0(target_020263b8(), 1) == 0; }

extern "C" void ov005_021ebdc4_usa_EnumerateTransferEntries(u8 *s) {
  if (unavailable())
    return;
  int state = target_020263b8();
  if (!target_021a2bd8) {
    target_0209561c(target_021a2b90 + 0x818, 0, 168);
    target_02026844(state, target_02203b5c, target_022039f4, 10,
                    target_021ec2e0, s);
  } else {
    target_0209561c(target_021a2b90 + 0x10f8, 0, 0x20d0);
    *(int *)(target_021a2b90 + 0x15dc8) = 0;
    *(int *)(target_021a2b90 + 0x10f4) = 0;
    for (unsigned i = 0; i < 50; i++) {
      int id = target_02026624(state, i) ? target_02026654(state, i) : 0;
      if (id > 0) {
        *(int *)((target_021a2b90 + 4 * (*(int *)(target_021a2b90 + 0x10f4))) +
                 0xf64) = id;
        *(int *)((target_021a2b90 + 4 * (*(int *)(target_021a2b90 + 0x10f4))) +
                 0x102c) = i;
        ++*(int *)(target_021a2b90 + 0x10f4);
      }
    }
    *(MemberCallbackRecord *)(s + 0x2588) = target_02204fa0[344];
    return;
  }
  *(MemberCallbackRecord *)(s + 0x2588) = target_02204fa0[343];
}
