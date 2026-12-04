typedef unsigned char u8;
struct DisplayFlags {
  u8 first : 1, alternate : 1, unused : 6;
};
extern "C" u8 target_020c94f4[];

extern "C" void main_02046a2c_usa_RestoreDisplaySettings(u8 *self) {
  if (((unsigned)((volatile u8 *)self)[0xc8] << 31) >> 31) {
    *(int *)(target_020c94f4 + 0x118) = *(int *)(self + 0x3d8);
    *(int *)(target_020c94f4 + 0x11c) = *(int *)(self + 0x3dc);
    *(int *)(target_020c94f4 + 0x120) = *(int *)(self + 0x3e0);
    *(int *)(target_020c94f4 + 0x12c) = *(int *)(self + 0x3e4);
    *(int *)(target_020c94f4 + 0x114) = *(int *)(self + 0x3e8);
    if (((unsigned)((volatile u8 *)self)[0xc8] << 30) >> 31)
      target_020c94f4[0xf8] = ((volatile u8 *)self)[0x3ec];
    else
      target_020c94f4[0x100] = ((volatile u8 *)self)[0x3ec];
    target_020c94f4[0x110] = ((volatile u8 *)self)[0x3ed];
  } else {
    *(int *)(target_020c94f4 + 0x240) = *(int *)(self + 0x3d8);
    *(int *)(target_020c94f4 + 0x244) = *(int *)(self + 0x3dc);
    *(int *)(target_020c94f4 + 0x248) = *(int *)(self + 0x3e0);
    *(int *)(target_020c94f4 + 0x254) = *(int *)(self + 0x3e4);
    *(int *)(target_020c94f4 + 0x23c) = *(int *)(self + 0x3e8);
    if (((unsigned)((volatile u8 *)self)[0xc8] << 30) >> 31)
      target_020c94f4[0x220] = ((volatile u8 *)self)[0x3ec];
    else
      target_020c94f4[0x228] = ((volatile u8 *)self)[0x3ec];
    target_020c94f4[0x238] = ((volatile u8 *)self)[0x3ed];
  }
}