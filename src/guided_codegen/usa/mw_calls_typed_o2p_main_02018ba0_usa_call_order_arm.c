/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsBlockReadComplete main_02018ba0_usa_call_order
#define GetPendingByteCount target_02018be8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef unsigned int uint;
typedef int bool;
typedef unsigned char undefined;

extern s32 GetPendingByteCount();

int IsBlockReadComplete(undefined *arg0,uint arg1)

{
  int iVar1;
  
  if (((*(int *)(arg0 + 0xc) == 0) || (iVar1 = GetPendingByteCount(arg0), iVar1 != 0)) &&
     (arg1 >= *(uint *)(arg0 + 0x14))) {
    if (arg1 > *(uint *)(arg0 + 0x14)) arg0[0x35] = 1; else return 1;
  }
  return 0;
}
