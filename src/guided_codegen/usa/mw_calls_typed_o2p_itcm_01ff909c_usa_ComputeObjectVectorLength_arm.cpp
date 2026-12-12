/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComputeObjectVectorLength itcm_01ff909c_usa_ComputeObjectVectorLength
#define WaitDivisionResult target_02032284
/* NAMES END */
// Returns the length of the vector (x, y) using the DS hardware square root
// unit: write x*x + y*y as a 64-bit value, then wait for the result.
typedef unsigned short u16;
typedef unsigned u32;
struct SqrtRegisters {  // 0x040002b0
  u16 control, pad;
  u32 result, low, high;
};
#define WaitSqrtResult WaitDivisionResult
extern "C" int WaitSqrtResult();
static inline void startSquareRoot(int value) {
  volatile SqrtRegisters *regs = (volatile SqrtRegisters *)0x40002b0;
  regs->control = 1;  // 64-bit input
  regs->low = (u32)value;
  regs->high = (int)value >> 31;
}

extern "C" int ComputeObjectVectorLength(int x, int y) {
  startSquareRoot(x * x + y * y);
  return WaitSqrtResult();
}
