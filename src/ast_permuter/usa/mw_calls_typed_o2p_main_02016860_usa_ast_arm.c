/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetupSpriteTileOffset main_02016860_usa_ast
#define FlushCopyGraphicsTiles target_020086d8
#define GetSpriteTileOffset target_02016d7c
#define GetMainSpriteTileOffset target_02016e48
#define GetSubSpriteTileOffset target_02016ef8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef unsigned int uint;
typedef int bool;
typedef unsigned char undefined;

extern s32 GetSpriteTileOffset();
extern s32 GetMainSpriteTileOffset();
extern s32 GetSubSpriteTileOffset();
extern void FlushCopyGraphicsTiles();

void SetupSpriteTileOffset(undefined *arg0, int arg1, int arg2)
{
  int iVar1;
  int iVar2;
  iVar1 = *((int *) arg0);
  iVar2 = 0;
  if (iVar1 != 0)
  {
    iVar2 = *((int *) (iVar1 + 4));
  }
  if ((iVar1 != 0) && ((*((int *) (iVar1 + 4))) != 0))
  {
    if (((*((uint *) (arg0 + 4))) & 0x30) == 0x30)
    {
      iVar2 = GetMainSpriteTileOffset(arg0);
      iVar1 = GetSubSpriteTileOffset(arg0);
      FlushCopyGraphicsTiles(((*((uint *) (arg0 + 4))) & 0xffffffcf) | 0x10, *((int *) ((*((int *) arg0)) + 4)), iVar2, *((int *) ((*((int *) arg0)) + 8)));
      FlushCopyGraphicsTiles(((*((uint *) (arg0 + 4))) & 0xffffffcf) | 0x20, *((int *) ((*((int *) arg0)) + 4)), iVar1, *((int *) ((*((int *) arg0)) + 8)));
      return;
    }
    iVar2 = GetSpriteTileOffset(arg0, (*((uint *) (arg0 + 4))) & 0x30, arg2);
    FlushCopyGraphicsTiles(*((int *) (arg0 + 4)), *((int *) ((*((int *) arg0)) + 4)), iVar2, *((int *) ((*((int *) arg0)) + 8)));
    return;
  }
  return;
}

