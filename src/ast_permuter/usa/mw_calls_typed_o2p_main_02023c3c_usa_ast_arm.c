/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearWorkerSlots main_02023c3c_usa_ast
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;

void ClearWorkerSlots(undefined *arg0)
{
  unsigned int new_var;
  int iVar1;
  int iVar2;
  iVar1 = 0;
  do
  {
    *((undefined4 *) ((arg0 + (iVar1 * 4)) + 0xf9c)) = 0;
    new_var = iVar1 * 4;
    iVar2 = iVar1 + 1;
    *((undefined4 *) ((arg0 + new_var) + 0xfac)) = 0;
    iVar1 = iVar2;
  }
  while (iVar2 < 4);
  *((undefined4 *) (arg0 + 0xf80)) = 0;
  return;
}

