/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartLocalConnectionStage main_02024800_usa_ghidra_stack
#define MemClearWrapper target_02020b8c
#define StartConnectionStage target_020248b0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
extern s32 target_02244f50();
extern s32 target_02245458();
extern s32 target_02245910();
extern void MemClearWrapper();
extern void StartConnectionStage();

void StartLocalConnectionStage(undefined *arg0)

{
  int iVar1;
  
  if (*arg0 == '\0') {
    MemClearWrapper(0x174c);
  }
  if (*(int *)(arg0 + 0x78) == 0) {
    MemClearWrapper(0x174d);
  }
  if (*(int *)(arg0 + 0x98) == 0) {
    MemClearWrapper(0x174e);
  }
  if (*(int *)(arg0 + 0x7c) == 0) {
    MemClearWrapper(0x174f);
  }
  target_02245458(*(undefined4 *)(arg0 + 0x78),*(undefined4 *)(arg0 + 0x20));
  target_02245910(*(undefined4 *)(arg0 + 0x78));
  for (iVar1 = 0; iVar1 < *(int *)(arg0 + 0x8c); iVar1 = iVar1 + 1) {
    target_02244f50(iVar1 * 0xc + *(int *)(arg0 + 0x7c));
  }
  StartConnectionStage(arg0);
  return;
}

