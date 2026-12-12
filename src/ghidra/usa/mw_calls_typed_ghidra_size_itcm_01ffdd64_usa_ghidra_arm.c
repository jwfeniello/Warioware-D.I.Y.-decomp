/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsSequenceBeatMinus13 itcm_01ffdd64_usa_ghidra
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef unsigned char byte;
typedef int bool;
typedef unsigned char undefined;
extern u8 target_020b7d0c[];

int IsSequenceBeatMinus13(undefined *arg0)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = *(int *)(arg0 + 0x4c);
  iVar2 = 0;
  if ((iVar3 == *(int *)(&(*(u8 *)target_020b7d0c) + (uint)*(byte *)(*(int *)arg0 + 0xe605) * 4) + -0xd) &&
     (iVar1 = ((s32)(*(int *)(arg0 + 0x2c) << 1) / (s32)(0xf)),
     iVar3 != (int)(iVar1 + ((uint)(iVar1 >> 0xb) >> 0x14)) >> 0xc)) {
    iVar2 = 1;
  }
  return iVar2;
}

