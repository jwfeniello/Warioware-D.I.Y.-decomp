typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern int target_021d4680[];
unsigned target_020936a8(int);
void target_020936b0(int), target_02092b80(u16);
int target_02092bb8(u16), target_02093410(u8 *);
}

extern "C" void main_02007780_usa_AcquireDeviceLock(u8 *state) {
  if (target_020936a8(target_021d4680[1]) <= 19) {
    while (target_02092bb8((u16) * (int *)(state + 0x10cc)))
      target_020936b0(5);
  } else
    target_02092b80((u16) * (int *)(state + 0x10cc));
}
