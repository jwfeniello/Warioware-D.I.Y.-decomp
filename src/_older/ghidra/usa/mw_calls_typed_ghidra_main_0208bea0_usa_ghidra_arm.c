/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define NNSi_G2dSplitChar1Byte main_0208bea0_usa_ghidra
/* NAMES END */
typedef unsigned int u32;

typedef unsigned char uchar;
typedef int bool;
typedef unsigned char undefined;

uchar NNSi_G2dSplitChar1Byte(undefined *arg0)

{
  uchar uVar1;
  
  uVar1 = **(uchar **)arg0;
  *(uchar **)arg0 = *(uchar **)arg0 + 1;
  return uVar1;
}

