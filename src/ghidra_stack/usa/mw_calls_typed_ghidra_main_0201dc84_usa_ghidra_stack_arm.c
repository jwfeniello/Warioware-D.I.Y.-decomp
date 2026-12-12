/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelChannelPendingState main_0201dc84_usa_ghidra_stack
#define QueueChannelTransition target_0201e300
#define MemCopyWrapper target_0201856c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
extern s32 QueueChannelTransition();
extern void MemCopyWrapper();

int CancelChannelPendingState(undefined *arg0,int arg1)

{
  if (*(int *)(arg0 + 0x23cc) == 1) {
    return 0;
  }
  if (*(int *)(arg0 + 0x23cc) != 0) {
    if (*(int *)(arg0 + 0x2378) != 3) {
      MemCopyWrapper(0x15ec);
    }
    *(undefined4 *)(arg0 + 0x23cc) = 0;
    if (arg1 != 0) {
      QueueChannelTransition(arg0,0);
    }
  }
  return 1;
}

