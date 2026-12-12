/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DeletingDestructResourceObject main_020020c0_usa_control
#define OperatorDelete_02002878 target_02002878
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
typedef int code();
extern u8 target_020bfdd0[];
extern void OperatorDelete_02002878();

undefined *DeletingDestructResourceObject(undefined *arg0)
{
  int *piVar1;
  int iVar2;
  *((undefined4 *) arg0) = (u32) target_020bfdd0;
  piVar1 = *((int **) (arg0 + 0x24));
  if (piVar1 != ((int *) 0x0))
  {
    iVar2 = piVar1[5];
    if (piVar1 != ((int *) 0x0))
    {
      if (piVar1 != ((int *) 0x0))
      {
        (*(*((code **) ((*piVar1) + 4))))(piVar1);
      }
      *((undefined4 *) (arg0 + 0x24)) = 0;
    }
    (*(*((code **) ((*(*((int **) (arg0 + 0x28)))) + 4))))(*((int **) (arg0 + 0x28)), iVar2);
  }
  *((int *) (arg0 + 0x6c)) = (*((int *) (arg0 + 0x6c))) + (-1);
  while (((-1) + 1) <= (*((int *) (arg0 + 0x6c))))
  {
    (*(*((code **) ((*(*((int **) (arg0 + 0x28)))) + 0xc))))(*((int **) (arg0 + 0x28)), *((undefined4 *) ((arg0 + ((*((int *) (arg0 + 0x6c))) * 4)) + 0x4c)));
    if ((*((int **) ((arg0 + ((*((int *) (arg0 + 0x6c))) * 4)) + 0x2c))) != ((int *) 0x0))
    {
      if ((*((int **) ((arg0 + ((*((int *) (arg0 + 0x6c))) * 4)) + 0x2c))) != 0)
      {
        (*(*((code **) ((*(*((int **) ((arg0 + ((*((int *) (arg0 + 0x6c))) * 4)) + 0x2c)))) + 4))))(*((int **) ((arg0 + ((*((int *) (arg0 + 0x6c))) * 4)) + 0x2c)));
      }
      *((undefined4 *) ((arg0 + ((*((int *) (arg0 + 0x6c))) * 4)) + 0x2c)) = 0;
    }
    (*(*((code **) ((*(*((int **) (arg0 + 0x28)))) + 4))))(*((int **) (arg0 + 0x28)), *((undefined4 *) ((arg0 + ((*((int *) (arg0 + 0x6c))) * 4)) + 0x4c)));
    *((int *) (arg0 + 0x6c)) = (*((int *) (arg0 + 0x6c))) + (-1);
  }

  if ((*((undefined **) (arg0 + 0x28))) != ((undefined *) 0x0))
  {
    OperatorDelete_02002878(*((undefined **) (arg0 + 0x28)));
    *((undefined4 *) (arg0 + 0x28)) = 0;
  }
  OperatorDelete_02002878(arg0);
  return arg0;
}

