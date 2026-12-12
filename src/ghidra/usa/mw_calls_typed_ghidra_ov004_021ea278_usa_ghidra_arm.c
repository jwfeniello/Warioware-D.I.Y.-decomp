/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DecrementCounter_021ea278 ov004_021ea278_usa_ghidra
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined;

void DecrementCounter_021ea278(undefined *arg0)

{
  if (arg0[0x2b71] != '\0') {
    arg0[0x2b71] = arg0[0x2b71] + -1;
  }
  return;
}

