/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gsimalloc main_020511fc_usa_ghidra_stack
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
extern u8 target_021cca7c[];

void gsimalloc(int arg0)

{
  (*(*(s32 (**)())(target_021cca7c+0x8)))(arg0);
  return;
}

