/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define IsTransferModeNot1Or2 ov005_021e8a3c_usa_ghidra
/* NAMES END */
typedef unsigned int u32;

typedef unsigned int uint;
typedef int bool;
typedef unsigned char undefined;

int IsTransferModeNot1Or2(undefined *arg0)

{
  if (*(int *)(arg0 + 0x9c) == 1) {
    return 0;
  }
  return (uint)(*(int *)(arg0 + 0x9c) != 2);
}

