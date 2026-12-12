/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdatePaletteScrollAnimation main_020378f8_usa_ghidra_stack
#define RuntimeU32Div target_020b4174
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef unsigned long long u64;

typedef unsigned int uint;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned short undefined2;
typedef unsigned long long ulonglong;
extern u64 RuntimeU32Div();
extern u8 target_020b7ef0[];
extern u8 target_021a0a6c[];

void UpdatePaletteScrollAnimation(undefined *arg0,int arg1,int arg2)

{
  int iVar1;
  ulonglong uVar2;
  
  iVar1 = *(int *)(arg0 + 0x22e0);
  *(int *)(arg0 + 0x22e0) = iVar1 + arg2;
  uVar2 = RuntimeU32Div((uint)(iVar1 + arg2) >> 0xe,3);
  iVar1 = (int)(uVar2 >> 0x20);
  if ((arg1 & 0x10U) != 0) {
    *(undefined2 *)((*(s32 *)(target_021a0a6c+0x4)) + 0x1b0) = *(undefined2 *)(&(*(u8 *)target_020b7ef0) + iVar1 * 2);
  }
  if ((arg1 & 0x20U) == 0) {
    return;
  }
  *(undefined2 *)((*(s32 *)(target_021a0a6c+0x1c)) + 0x1b0) = *(undefined2 *)(&(*(u8 *)target_020b7ef0) + iVar1 * 2);
  return;
}

