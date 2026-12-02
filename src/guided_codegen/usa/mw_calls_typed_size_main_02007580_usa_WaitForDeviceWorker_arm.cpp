typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
extern int target_021d4680[];
unsigned target_020936a8(int);
void target_020936b0(int), target_02092b80(u16);
int target_02092bb8(u16), target_02093410(u8 *);
}

extern "C" void main_02007580_usa_WaitForDeviceWorker(u8 *state) {
  if (!state[0x10d0])
    return;
  if (!state[0x10d1])
    return;
  while (state[0x10d1] ||
         (*(int *)(state + 0x78) && !target_02093410(state + 12)))
    target_020936b0(5);
}
