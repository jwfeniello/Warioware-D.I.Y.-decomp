/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetRuleFrameEntry ov015_021e1a2c_usa_ghidra
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;
extern u8 target_021e31c4[];

undefined * GetRuleFrameEntry(undefined *arg0,int arg1)

{
  return *(undefined **)(*(int *)(*(int *)(arg0 + 0x21aa0) * 4 + ((u32)target_021e31c4)) + arg1 * 4);
}

