/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DecodeClampedDate ov005_021eff84_usa_range_fields
/* NAMES END */
typedef unsigned int u32;

typedef unsigned int uint;
typedef unsigned char byte;
typedef int bool;
typedef unsigned char undefined;

void DecodeClampedDate(undefined *arg0, undefined *arg1, undefined *arg2, undefined *arg3, byte * slot_4)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;

  
  uVar1 = (uint)*slot_4;
  uVar2 = (uint)slot_4[1];
  uVar3 = (uint)slot_4[2];
  if (99 < uVar1) {
    uVar1 = 99;
  }
  if (0xc < uVar2) {
    uVar2 = 0xc;
  }
  if (0x1f < uVar3) {
    uVar3 = 0x1f;
  }
  if (uVar2 < 1U) {
    uVar2 = 1;
  }
  if (uVar3 < 1U) {
    uVar3 = 1;
  }
  if (arg1 != (undefined *)0x0) {
    *(uint *)arg1 = uVar1 + 2000;
  }
  if (arg2 != (undefined *)0x0) {
    *(uint *)arg2 = uVar2;
  }
  if (arg3 != (undefined *)0x0) {
    *(uint *)arg3 = uVar3;
  }
  return;
}
