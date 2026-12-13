/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SumAnimFrameDurations main_0204f2b4_usa_ghidra_infer
/* NAMES END */
typedef unsigned int u32;

typedef unsigned int uint;
typedef unsigned short ushort;
typedef int bool;

int SumAnimFrameDurations(ushort *param_1)

{
  uint uVar1;
  int iVar2;
  
  iVar2 = 0;
  for (uVar1 = 0; uVar1 < *param_1; uVar1 = uVar1 + 1) {
    iVar2 = iVar2 + (uint)*(ushort *)(*(int *)(param_1 + 6) + uVar1 * 8 + 4);
  }
  return iVar2;
}

