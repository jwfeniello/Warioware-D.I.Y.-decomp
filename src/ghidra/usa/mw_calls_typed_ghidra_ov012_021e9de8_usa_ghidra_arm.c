/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsGlobalMode2Or4_021e9de8 ov012_021e9de8_usa_ghidra
#define gEditLock target_021a2c24
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;
extern u8 gEditLock[];

int IsGlobalMode2Or4_021e9de8(void)

{
  if ((*(s32 *)gEditLock) == 2) {
    return 1;
  }
  return (uint)((*(s32 *)gEditLock) == 4);
}

