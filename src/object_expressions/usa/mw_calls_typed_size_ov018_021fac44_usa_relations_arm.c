/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ComputeOctaveShiftTowardPitch ov018_021fac44_usa_relations
/* NAMES END */
typedef unsigned int u32;

typedef int bool;

int ComputeOctaveShiftTowardPitch(int arg0, int arg1, int arg2, int slot_3)

{
  int iVar1;

  
  if ((((arg1 < 0) || (0x18 < arg1)) || (arg2 < 0)) || (0x18 < arg2)) {
    return 0;
  }
  iVar1 = 0;
  while (arg1 - (arg2 + iVar1) > slot_3) {
    iVar1 = (iVar1 + 0xc) * 0x1000000 >> 0x18;
  }
  while (arg1 - (arg2 + iVar1) < -slot_3) {
    iVar1 = (iVar1 + -0xc) * 0x1000000 >> 0x18;
  }
  while (arg2 + iVar1 < 0) {
    iVar1 = (iVar1 + 0xc) * 0x1000000 >> 0x18;
  }
  while (0x18 < arg2 + iVar1) {
    iVar1 = (iVar1 + -0xc) * 0x1000000 >> 0x18;
  }
  return iVar1;
}

