/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetMessageString main_0200c3cc_usa_ghidra
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined;

undefined * GetMessageString(int arg0,int arg1)

{
  int iVar1;
  
  iVar1 = arg0 + (arg1 >> 0x10 & 0xffffU) * 4;
  if (*(int *)(iVar1 + 0x2dc) == 0) {
    return (undefined *)0x0;
  }
  return (undefined *)
         (*(int *)(iVar1 + 0x1e8) + *(int *)(*(int *)(iVar1 + 0xf4) + (arg1 & 0xffffU) * 4));
}

