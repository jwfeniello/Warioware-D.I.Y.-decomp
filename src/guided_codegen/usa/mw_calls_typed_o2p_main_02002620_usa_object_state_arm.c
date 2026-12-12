/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CreateChildSceneObject main_02002620_usa_object_state
/* NAMES END */
typedef unsigned int u32;

typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;

void CreateChildSceneObject(undefined *arg0,int arg1)

{
  int iVar1;
  int iVar2;
  
  int obj=*(int *)(arg0+0x28);
  iVar1 = ((int (**)())*(int*)obj)[0](obj,arg1);
  *(int *)(arg0 + 0x24) = iVar1;
  *(undefined **)(iVar1 + 0x10) = arg0;
  *(int *)(*(int *)(arg0 + 0x24) + 0x14) = arg1;
  iVar1 = 0;
  do {
    *(undefined4 *)(*(int *)(arg0 + 0x24) + iVar1 * 4 + 0x18) =
         *(undefined4 *)(arg0 + iVar1 * 4 + 0x7c);
    iVar2 = iVar1 + 1;
    *(undefined4 *)(arg0 + iVar1 * 4 + 0x7c) = 0;
    iVar1 = iVar2;
  } while (iVar2 < 8);
  return;
}
