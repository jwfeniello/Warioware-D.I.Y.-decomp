/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

typedef int bool;
typedef unsigned int undefined4;

extern u8 target_022566b4[];
extern u8 target_022566bc[];

void ov030_02248d80_usa_implicit_call_values(void)

{
  int iVar1;
  
  iVar1 = 0;
  do {
    if (*(int *)(iVar1 * 4 + ((u32)target_022566bc)) != 0) {
      (*(*(s32 (**)())target_022566b4))(*(int *)(iVar1 * 4 + ((u32)target_022566bc)));
      *(undefined4 *)(iVar1 * 4 + ((u32)target_022566bc)) = 0;
    }
    iVar1 = iVar1 + 1;
  } while (iVar1 < 3);
  return;
}
