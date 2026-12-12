/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EvaluateCubicCurve main_0200c6c0_usa_game_expression
#define _s32_div_f target_020b3f68_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

typedef long long s64;
typedef unsigned long long u64;

typedef unsigned int uint;
typedef unsigned short ushort;
typedef int bool;
typedef unsigned long long ulonglong;
typedef long long longlong;
extern u64 _s32_div_f(s32, s32);
s64 target_020b3d50(s64,s64);

int EvaluateCubicCurve(int arg0,ushort arg1,int arg2,int arg3,int arg4)

{
  longlong lVar1;
  int iVar2;
  int arg1_00;
  ulonglong uVar3;
  ulonglong uVar4;
  
  iVar2 = arg0 - arg2;
  arg1_00 = arg2 - (uint)arg1;
  uVar3 = _s32_div_f(iVar2 * 0x3000,arg1_00);
  uVar4 = _s32_div_f(iVar2 * iVar2 * 0x1000,arg1_00);
  uVar4 = _s32_div_f((int)uVar4,arg1_00);
  iVar2 = ((int)uVar3 + 0x2000) * (int)uVar4;
  lVar1 = (longlong)(arg4 - arg3) *
          (longlong)(((int)(iVar2 + ((uint)(iVar2 >> 0xb) >> 0x14)) >> 0xc) + 0x1000);
  s64 value = target_020b3d50(lVar1, 0x1000);
  return (int)((s64)arg3 + value);
}

