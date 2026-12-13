/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsTransferStatus3Or5 ov005_02200328_usa_ghidra
/* NAMES END */
typedef unsigned int u32;

typedef unsigned int uint;
typedef int bool;

int IsTransferStatus3Or5(int arg0)

{
  if (arg0 == 3) {
    return 1;
  }
  return (uint)(arg0 == 5);
}

