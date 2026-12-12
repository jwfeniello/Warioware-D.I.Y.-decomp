/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitTextStringBuffer main_0200c034_usa_ast
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;

void InitTextStringBuffer(undefined *arg0)
{
  int iVar1;
  int iVar2;
  iVar2 = 0;
  *((undefined4 *) arg0) = 0;
  *((undefined4 *) (arg0 + 4)) = 0;
  do
  {
    iVar1 = iVar2 * 4;
    *((undefined4 *) ((arg0 + iVar1) + 8)) = 0;
    iVar2 = iVar2 + 1;
  }
  while (iVar2 < 0x11);
  return;
}

