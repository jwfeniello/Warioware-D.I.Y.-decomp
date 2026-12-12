/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsEditorFeatureUnlocked ov019_022063dc_usa_ghidra_widths
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;
extern u8 target_021a2c24[];
extern u8 target_021cad24[];

int IsEditorFeatureUnlocked(void)

{
  if ((*(s32 *)target_021a2c24) == 0) {
    return 0;
  }
  if ((*(s32 *)target_021a2c24) == 1) {
    return 1;
  }
  if ((*(s32 *)target_021a2c24) == 4) {
    return 1;
  }
  return (uint)(*(u8 *)((*(s32 *)(target_021cad24+0xb2c)) + 0xe615) != '\0');
}

