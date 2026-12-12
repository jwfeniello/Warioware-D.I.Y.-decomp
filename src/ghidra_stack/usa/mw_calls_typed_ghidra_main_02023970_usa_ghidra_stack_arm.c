/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CancelPendingConnectionOp main_02023970_usa_ghidra_stack
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
extern s32 target_02215b30();

void CancelPendingConnectionOp(undefined *arg0)

{
  int iVar1;
  
  iVar1 = *(int *)(arg0 + 0xf84);
  if (iVar1 == 3 || iVar1 == 5) {
    return;
  }
  if (iVar1 == 0) {
    return;
  }
  *(undefined4 *)(arg0 + 0xf84) = 0;
  *(undefined4 *)(arg0 + 0xf88) = 0;
  arg0[0xf8e] = 0;
  arg0[0xf8f] = 0;
  target_02215b30();
  return;
}

