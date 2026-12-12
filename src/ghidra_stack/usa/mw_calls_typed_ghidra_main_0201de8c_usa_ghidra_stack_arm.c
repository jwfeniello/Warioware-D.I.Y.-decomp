/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RequestChannelClose_0201de8c main_0201de8c_usa_ghidra_stack
#define GetLastChannelState target_0201e430
#define QueueChannelTransition target_0201e300
#define DisableIrq target_02094b6c
#define SetIrqDisableBit target_02094b80
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef unsigned char uchar;
typedef int bool;
typedef unsigned char undefined;
extern s32 QueueChannelTransition();
extern s32 GetLastChannelState();
extern s32 DisableIrq();
extern s32 SetIrqDisableBit();

uchar RequestChannelClose_0201de8c(undefined *arg0,int arg1)

{
  int iVar1;
  
  if (arg0[0x23c4] == '\0') {
    iVar1 = GetLastChannelState(arg0);
    if (iVar1 == 3) {
      QueueChannelTransition(arg0,4);
    }
    iVar1 = GetLastChannelState(arg0);
    if (iVar1 == 4) {
      iVar1 = DisableIrq();
      arg0[0x23c4] = 1;
      *(int *)(arg0 + 0x1754) = arg1;
      SetIrqDisableBit(iVar1);
    }
  }
  return arg0[0x23c4];
}

