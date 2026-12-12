/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdatePreviewTimeDisplay ov019_021e9c3c_usa_backend
#define _s32_div_f target_020b3f68
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef unsigned long long u64;

typedef unsigned int uint;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned long long ulonglong;
extern u64 _s32_div_f();
extern u8 target_021cad24[];

void UpdatePreviewTimeDisplay(undefined *arg0)

{
  int iVar1;
  ulonglong uVar2;
  
  if (*(char *)((*(s32 *)(target_021cad24+0xb2c)) + 0xe605) == '\x01') {
    uVar2 = _s32_div_f(*(int *)(arg0 + 0x2b9c8) * 6,0xf);
    iVar1 = (int)uVar2;
  }
  else {
    uVar2 = _s32_div_f(*(int *)(arg0 + 0x2b9c8) * 0xc,0xf);
    iVar1 = (int)uVar2;
  }
  *(short *)(arg0 + 0x6910) = (short)((int)(iVar1 + ((uint)(iVar1 >> 0xb) >> 0x14)) >> 0xc);
  return;
}

