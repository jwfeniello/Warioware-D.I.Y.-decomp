/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ValidateTransferRecordBuffers ov005_021f007c_usa_ghidra
#define FindTransferRecordSlot target_02202ae0
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef int bool;
typedef unsigned char undefined;
extern s32 FindTransferRecordSlot();

void ValidateTransferRecordBuffers(int arg0,undefined *arg1,undefined *arg2,undefined *arg3,int arg4)

{
  int iVar1;
  int iVar2;
  
  for (iVar2 = 0; iVar2 < arg4; iVar2 = iVar2 + 1) {
    arg3[iVar2] = 0;
    if (arg2[iVar2] == '\x01') {
      iVar1 = FindTransferRecordSlot((undefined *)arg0,0,(int)(arg1 + iVar2 * 0x100),(undefined *)0x0);
      arg3[iVar2] = (char)iVar1;
    }
  }
  return;
}

