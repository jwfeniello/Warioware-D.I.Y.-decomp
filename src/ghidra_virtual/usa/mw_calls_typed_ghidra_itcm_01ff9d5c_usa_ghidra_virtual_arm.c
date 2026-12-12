/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestartMicrogameRuntime itcm_01ff9d5c_usa_ghidra_virtual
#define DecodeMicrogameRulesAndInitializeObjects target_01ff9e48
#define RenderAllMicrogameObjects target_01ffdb48
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
typedef int code();
extern void DecodeMicrogameRulesAndInitializeObjects();
extern void RenderAllMicrogameObjects();

void RestartMicrogameRuntime(undefined *arg0)

{
  int iVar1;
  int iVar2;
  
  arg0[0x26] = 0;
  arg0[0x27] = 0;
  arg0[0x28] = 0;
  arg0[0x29] = 0;
  *(undefined4 *)(arg0 + 0x2c) = 0;
  *(undefined4 *)(arg0 + 0x30) = 0;
  *(undefined4 *)(arg0 + 0x34) = 0;
  *(undefined4 *)(arg0 + 0x38) = 0;
  arg0[0x40] = 0;
  arg0[0x41] = 0;
  arg0[0x42] = 0;
  arg0[0x43] = 0;
  *(undefined4 *)(arg0 + 0x48) = 0xffffffff;
  *(undefined4 *)(arg0 + 0x4c) = 0xffffffff;
  *(undefined4 *)(arg0 + 0x277c0) = 0;
  iVar1 = 0;
  do {
    *(undefined4 *)(arg0 + iVar1 * 4 + 0x277c4) = 0;
    iVar2 = iVar1 + 1;
    *(undefined4 *)(arg0 + iVar1 * 4 + 0x277e4) = 0;
    iVar1 = iVar2;
  } while (iVar2 < 8);
  *(undefined *)(*(int *)(arg0 + 4) + 8) = arg0[0x44];
  *(undefined *)(*(int *)(arg0 + 4) + 9) = arg0[0x45];
  (**(code **)(**(int **)(arg0 + 4) + 0x10))(*(int **)(arg0 + 4));
  DecodeMicrogameRulesAndInitializeObjects(arg0);
  RenderAllMicrogameObjects(arg0);
  return;
}

