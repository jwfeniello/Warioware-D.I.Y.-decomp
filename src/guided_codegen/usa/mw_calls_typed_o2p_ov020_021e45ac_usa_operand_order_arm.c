/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdatePaletteCycleAnimation ov020_021e45ac_usa_operand_order
#define _s32_div_f target_020b3f68_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef unsigned long long u64;

typedef unsigned int uint;
typedef int bool;
typedef unsigned short undefined2;
typedef unsigned long long ulonglong;

extern u64 _s32_div_f(s32, s32);
extern u8 target_021a0a6c[];
extern u8 target_021e761c[];

void UpdatePaletteCycleAnimation(void *arg0,int arg1)

{
  undefined2 uVar1;
  int iVar2;
  int iVar3;
  ulonglong uVar4;
  
  iVar3 = 0;
  iVar2 = *(int *)((int)arg0 + 0x41204) + arg1;
  *(int *)((int)arg0 + 0x41204) = iVar2;
  uVar4 = _s32_div_f(((int)(iVar2 + ((uint)(iVar2 >> 0xb) >> 0x14)) >> 0xc & 0xffffU) >> 2,3);
  do {
    uVar1 = *(undefined2 *)(&(*(u8 *)target_021e761c) + (int)(uVar4 >> 0x20) * 8 + iVar3 * 2);
    iVar2 = (iVar3 + 0xf5) * 2;
    *(undefined2 *)((*(s32 *)(target_021a0a6c+0x10)) + iVar2) = uVar1;
    iVar3 = iVar3 + 1;
    *(undefined2 *)((*(s32 *)(target_021a0a6c+0x28)) + iVar2) = uVar1;
  } while (iVar3 < 4);
  return;
}
