/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetEditorToolbarOffset ov019_02203634_usa_ghidra
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined;

short GetEditorToolbarOffset(undefined *arg0)

{
  short sVar1;
  int iVar2;
  
  if (arg0[0x2b854] != '\0') {
    return 0;
  }
  iVar2 = *(int *)(arg0 + 0x2b730);
  if (iVar2 == 0) {
    return 0;
  }
  if (iVar2 == 1) {
    return 0;
  }
  if (iVar2 == 0xd) {
    return 0;
  }
  if (iVar2 == 2) {
    sVar1 = 0;
  }
  else {
    sVar1 = 0x26;
  }
  return sVar1;
}

