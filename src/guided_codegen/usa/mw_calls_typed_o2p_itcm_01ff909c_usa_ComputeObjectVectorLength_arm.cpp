typedef unsigned short u16;
typedef unsigned u32;
struct RootRegisters {
  u16 control, pad;
  u32 result, low, high;
};
extern "C" int target_02032284();
static inline void setSquaredLength(int length) {
  volatile RootRegisters *regs = (volatile RootRegisters *)0x40002b0;
  regs->control = 1;
  regs->low = (u32)length;
  regs->high = (int)length >> 31;
}

extern "C" int itcm_01ff909c_usa_ComputeObjectVectorLength(int x, int y) {
  setSquaredLength(x * x + y * y);
  return target_02032284();
}
