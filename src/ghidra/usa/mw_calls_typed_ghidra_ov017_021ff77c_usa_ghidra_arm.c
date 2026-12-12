/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsGlobalMode2Or4_021ff77c ov017_021ff77c_usa_ghidra
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;
extern u8 target_021a2c24[];

int IsGlobalMode2Or4_021ff77c(void)

{
  if ((*(s32 *)target_021a2c24) == 2) {
    return 1;
  }
  return (uint)((*(s32 *)target_021a2c24) == 4);
}

