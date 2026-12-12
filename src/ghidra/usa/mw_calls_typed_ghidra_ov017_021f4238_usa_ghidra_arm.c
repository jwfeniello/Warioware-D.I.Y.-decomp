/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetAnimationTimer ov017_021f4238_usa_ghidra
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;

void ResetAnimationTimer(undefined *arg0)

{
  if (0 < *(int *)(arg0 + 0xef2c)) {
    *(undefined4 *)(arg0 + 0xef2c) = 0;
  }
  return;
}

