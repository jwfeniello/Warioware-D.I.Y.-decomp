/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetIrqDisableBit target_02094b80
#define DisableIrq target_02094b6c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef int bool;
extern s32 target_0208578c();
extern s32 target_02086fd0();
extern s32 DisableIrq();
extern s32 SetIrqDisableBit();

int main_02086d84_usa_ghidra(int arg0)

{
  int arg0_00;
  int iVar1;
  
  arg0_00 = DisableIrq();
  iVar1 = target_0208578c();
  if (iVar1 == 0) {
    SetIrqDisableBit(arg0_00);
    return 0;
  }
  iVar1 = target_02086fd0(arg0);
  if (iVar1 == 0) {
    SetIrqDisableBit(arg0_00);
    return 0;
  }
  SetIrqDisableBit(arg0_00);
  return iVar1 + 0x10;
}

