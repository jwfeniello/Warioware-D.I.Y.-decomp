/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsCurrentEntryFlagSet ov002_021ec6a8_usa_ghidra_widths
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;
extern u8 target_021a2c04[];
extern u8 target_021a33da[];

int IsCurrentEntryFlagSet(void)

{
  if ((*(s32 *)target_021a2c04) == 2) {
    return 0;
  }
  return (uint)(*(u8 *)((*(s32 *)target_021a2c04) + ((u32)target_021a33da)) != '\0');
}

