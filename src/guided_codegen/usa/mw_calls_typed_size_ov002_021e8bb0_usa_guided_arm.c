/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawMenuEntryNumberSprites ov002_021e8bb0_usa_guided
#define _s32_div_f target_020b3f68_a2
#define SetControlVisibility target_0200ea20_a2
#define SetEntryAnimation target_02011960_a3
#define RuntimeU32Div target_020b4174_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned long long u64;

typedef unsigned int uint;
typedef int bool;
typedef unsigned long long ulonglong;
extern u64 _s32_div_f(s32, s32);
extern u64 RuntimeU32Div(u32, u32);
extern void SetControlVisibility(void *, s32);
extern void SetEntryAnimation(void *, s32, s32);

void DrawMenuEntryNumberSprites(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, int slot_5)
{
  int iVar1;
  int iVar2;
  int iVar3;
  ulonglong uVar4;
  if ((arg4 == ((void *) 0x0)) || (slot_5 == 0))
  {
    return;
  }
  SetControlVisibility(arg4, 1);
  uVar4 = _s32_div_f((int) arg1, 10);
  SetEntryAnimation(arg4, 0, (int) uVar4);
  SetControlVisibility((void *) (((int) arg4) + 0x170), 1);
  uVar4 = _s32_div_f((int) arg1, 10);
  SetEntryAnimation((void *) (((int) arg4) + 0x170), 0, (int) (uVar4 >> 0x20));
  uVar4 = RuntimeU32Div((uint) arg2, 10);
  SetControlVisibility((void *) (((int) arg4) + 0x2e0), (uint) (((int) uVar4) != 0));
  uVar4 = _s32_div_f((int) arg2, 10);
  SetEntryAnimation((void *) (((int) arg4) + 0x2e0), 0, (int) uVar4);
  SetControlVisibility((void *) (((int) arg4) + 0x450), 1);
  uVar4 = _s32_div_f((int) arg2, 10);
  SetEntryAnimation((void *) (((int) arg4) + 0x450), 0, (int) (uVar4 >> 0x20));
  uVar4 = RuntimeU32Div((uint) arg3, 10);
  SetControlVisibility((void *) (((int) arg4) + 0x5c0), (uint) (((int) uVar4) != 0));
  uVar4 = _s32_div_f((int) arg3, 10);
  SetEntryAnimation((void *) (((int) arg4) + 0x5c0), 0, (int) uVar4);
  SetControlVisibility((void *) (((int) arg4) + 0x730), 1);
  uVar4 = _s32_div_f((int) arg3, 10);
  SetEntryAnimation((void *) (((int) arg4) + 0x730), 0, (int) (uVar4 >> 0x20));
  iVar3 = 0;
  do
  {
    iVar2 = iVar3;
    iVar2 = iVar2 * 0x170;
    iVar1 = iVar3 * 2;
    iVar3 = iVar3 + 1;
    *((s16 *) ((((int) arg4) + iVar2) + 0x14)) = *((s16 *) (slot_5 + iVar1));
  }
  while (iVar3 < 6);
  return;
}

