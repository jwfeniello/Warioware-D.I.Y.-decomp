#include "src/guided_codegen/usa/member_callback.h"
typedef unsigned char u8;
extern "C" {
extern MemberCallbackRecord target_020bfc00;
extern u8 target_01ffe200[], target_021a2d24[], target_021cad24[],
    target_020c0b54[], *target_021cb850;
extern int target_021a2c24, target_021a2c90;
void target_0203566c(u8 *), target_021f2800(u8 *),
    target_020307fc(u8 *, int, int, int), target_02031fb0(u8 *, int, int, int),
    target_02032178(u8 *, int, int, int), target_021e0464(u8 *),
    target_021df020(u8 *), target_021e2f24(u8 *, int),
    target_02012198(u8 *, int, int, int, int), target_021e28bc(u8 *, int);
int target_01ff8024(u8 *), target_0202d3c4();
}

extern "C" void ov016_021ded48_usa_EnterRecordSelectionScene(u8 *s) {
  target_0203566c(s);
  u8 *data = target_021a2d24;
  int time = target_01ff8024(target_01ffe200);
  bool alt = target_021a2c24 == 3 || target_021a2c24 == 2;
  int record = alt ? ((int *)(data + 0x6c8))[target_021a2c90]
                   : ((int *)(data + 0x6bc))[target_021a2c90];
  int level = target_0202d3c4();
  switch (target_021a2c90) {
  case 0: {
    u8 **slot = &target_021cb850;
    if (!(*slot)[165])
      target_021f2800((*slot));
    target_020307fc((*slot), record, time, level);
    break;
  }
  case 1:
    target_02031fb0(*(u8 **)(target_021cad24 + 0xb2c), record, time, level);
    break;
  case 2:
    target_02032178(*(u8 **)(target_021cad24 + 0xb2c), record, time, level);
    break;
  }
  target_021e0464(s);
  if (target_021a2c24 != 2) {
    target_021df020(s);
    target_021e2f24(s, *target_020c0b54);
    target_02012198(s + 0xc2d4, 1, 16, 1, 1);
    *(MemberCallbackRecord *)(s + 0xc388) = target_020bfc00;
  } else
    target_021e28bc(s, 0);
}
