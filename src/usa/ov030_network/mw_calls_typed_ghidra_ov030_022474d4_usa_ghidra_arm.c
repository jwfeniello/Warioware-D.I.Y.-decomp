/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef unsigned int uint;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned int undefined4;
extern u8 target_0225624c[];
extern u8 target_02256254[];
extern u8 target_02256258[];
extern void target_022470a0();
extern void target_02247498();

void ov030_022474d4_usa_ghidra(int arg0,undefined *arg1)

{
  uint uVar1;
  
  uVar1 = (*(u32 *)target_0225624c) + 1 & 7;
  if (uVar1 == (*(u32 *)(target_0225624c+0x4))) {
    target_022470a0(0,*(int *)((*(u32 *)(target_0225624c+0x4)) * 8 + ((u32)target_02256254)));
    target_02247498(*(undefined **)((*(u32 *)(target_0225624c+0x4)) * 8 + ((u32)target_02256258)));
    (*(u32 *)(target_0225624c+0x4)) = (*(u32 *)(target_0225624c+0x4)) + 1 & 7;
  }
  if (*(int *)arg1 == 0) {
    return;
  }
  *(int *)((*(u32 *)target_0225624c) * 8 + ((u32)target_02256254)) = arg0;
  *(undefined4 *)((*(u32 *)target_0225624c) * 8 + ((u32)target_02256258)) = *(undefined4 *)arg1;
  *(undefined4 *)arg1 = 0;
  (*(u32 *)target_0225624c) = uVar1;
  return;
}

