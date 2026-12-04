typedef unsigned char u8;
struct DisplayFlags {
  u8 first : 1, alternate : 1, unused : 6;
};
extern "C" u8 target_020c94f4[];

extern "C" void main_020468f8_usa_SetDisplaySettings(u8 *self, int value) {
  if (((unsigned)((volatile u8 *)self)[0xc8] << 31) >> 31) {
    *(int *)(target_020c94f4 + 0x118) = 2;
    *(int *)(target_020c94f4 + 0x11c) = 61;
    *(int *)(target_020c94f4 + 0x120) = 61;
    *(int *)(target_020c94f4 + 0x12c) = value;
    if (((unsigned)((volatile u8 *)self)[0xc8] << 30) >> 31)
      target_020c94f4[0xf8] = 0;
    else
      target_020c94f4[0x100] = 0;
    target_020c94f4[0x110] = 1;
  } else {
    *(int *)(target_020c94f4 + 0x240) = 2;
    *(int *)(target_020c94f4 + 0x244) = 61;
    *(int *)(target_020c94f4 + 0x248) = 61;
    *(int *)(target_020c94f4 + 0x254) = value;
    if (((unsigned)((volatile u8 *)self)[0xc8] << 30) >> 31)
      target_020c94f4[0x220] = 0;
    else
      target_020c94f4[0x228] = 0;
    target_020c94f4[0x238] = 1;
  }
}