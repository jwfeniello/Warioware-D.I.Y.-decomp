typedef unsigned char u8;
typedef unsigned short u16;
extern "C" {
void target_02095568(int, void *, unsigned),
    target_020a8c44(void *, const void *, int), target_02094c8c(void *);
u16 target_0202d3c4(), target_0202d37c();
unsigned target_01ff8024(void *);
extern u8 target_020b7c80[], target_01ffe200[];
extern volatile int target_020c0df0[];
}

extern "C" void main_0202862c_usa_InitializeSaveData(u8 *save) {
  unsigned retained = *(unsigned *)(save + 20),
           first = *(unsigned *)(save + 0x6bc),
           second = *(unsigned *)(save + 0x6c0),
           third = *(unsigned *)(save + 0x6c4);
  target_02095568(0, save, 0x3000);
  *(unsigned *)save = 14;
  *(unsigned *)(save + 20) = retained;
  *(unsigned *)(save + 0x6bc) = first;
  *(unsigned *)(save + 0x6c0) = second;
  *(unsigned *)(save + 0x6c4) = third;
  target_020a8c44(save + 8, target_020b7c80, 8);
  for (int i = 0; i < 8; ++i)
    ((signed char *)save + i)[0x18] = -1;
  *(u16 *)(save + 0x54) = target_0202d3c4();
  *(unsigned *)(save + 0x50) = target_01ff8024(target_01ffe200);
  target_02094c8c(save + 0x56);
  u16 value = target_0202d37c();
  *(u16 *)(save + 0x26) = value;
  *(u16 *)(save + 0x2cda) = value;
  save[0x2cd8] = 1;
  if (save[0x2cd8] > 99)
    save[0x2cd8] = 99;
  save[0x2b21] = 1;
  save[0x2b22] = 1;
  for (int i = 0; i < target_020c0df0[2]; ++i)
    (save + i)[0xa6d] = 1;
  for (int i = 0; i < target_020c0df0[1]; ++i)
    (save + i)[0xa94] = 1;
}
