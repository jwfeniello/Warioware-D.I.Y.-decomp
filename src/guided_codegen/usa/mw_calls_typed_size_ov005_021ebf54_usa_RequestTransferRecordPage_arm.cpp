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
extern "C" {
extern const int target_02203924;
extern u8 target_022082b0[], target_02208458[], target_021ec540[];
void target_020268cc(int, u8 *, u8 *, int, u8 *, u8 *, u8 *);
}

extern "C" void ov005_021ebf54_usa_RequestTransferRecordPage(u8 *s) {
  int state = target_020263b8();
  int first = *(int *)(target_021a2b90 + 0x15dc8) * 5;
  int remaining = *(int *)(target_021a2b90 + 0x10f4) - first;
  int count = *(remaining < 5 ? &remaining : &target_02203924);
  if (count > 0) {
    *(u8 **)(target_021a2b90 + 2368) = target_022082b0;
    *(u8 **)(target_021a2b90 + 2372) = target_02208458;
    *(int *)(target_021a2b90 + 2376) = 0;
    *(int *)(target_021a2b90 + 2380) = 1;
    *(int *)(target_021a2b90 + 2384) = 0;
    *(int *)(target_021a2b90 + 2388) = 0;
    *(u8 **)(target_021a2b90 + 2392) = target_021a2b90 + 0xf64 + first * 4;
    *(int *)(target_021a2b90 + 2396) = count;
    *(int *)(target_021a2b90 + 2400) = 0;
    target_020268cc(state, target_02203b5c, target_022039f4, 10,
                    target_021a2b90 + 0x940, target_021ec540, s);
    ++*(int *)(target_021a2b90 + 0x15dc8);
  } else
    *(MemberCallbackRecord *)(s + 0x2588) = target_02204fa0[207];
}
