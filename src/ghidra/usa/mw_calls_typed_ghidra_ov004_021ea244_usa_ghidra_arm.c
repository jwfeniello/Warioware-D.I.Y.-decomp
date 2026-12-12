/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IncrementPageIndexClamped ov004_021ea244_usa_ghidra
/* NAMES END */
typedef unsigned int u32;
typedef short s16;
typedef unsigned char u8;

typedef unsigned int uint;
typedef unsigned char byte;
typedef int bool;
typedef unsigned char undefined;
extern u8 target_021a2b76[];
extern u8 target_021ea6dc[];

void IncrementPageIndexClamped(undefined *arg0)

{
  if ((int)(uint)(byte)arg0[0x2b71] < (int)((byte)(&(*(u8 *)target_021ea6dc))[(*(s16 *)target_021a2b76)] - 1)) {
    arg0[0x2b71] = arg0[0x2b71] + 1;
  }
  return;
}

