/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawSceneControlLabel main_02041068_usa_lines
#define _s32_div_f target_020b3f68_a2
#define SetEntryAnimation target_02011960_a3
#define GetControlTextId target_02042cfc_a2
#define SetControlVisibility target_0200ea20_a2
#define DrawMenuSubPageEntry target_02040e78_a3
#define DrawAlignedSpriteLabel target_02041598_a10
#define SetLetterAndNumberSprites target_02041808_a4
#define DrawDateTimeSprites target_020419f4_a5
#define LayoutKeyboardTextControls target_020422a8_a2
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

typedef long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
typedef s64 M2C_UNK64;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) {
    return (u32)(((u64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

typedef unsigned int uint;
typedef unsigned char byte;
typedef unsigned char uchar;
typedef unsigned short ushort;
typedef unsigned long ulong;
typedef signed char sbyte;
typedef int bool;
typedef unsigned char undefined;
typedef unsigned char undefined1;
typedef unsigned short undefined2;
typedef unsigned int undefined4;
typedef unsigned long long undefined8;
typedef unsigned long long ulonglong;
typedef long long longlong;
typedef int code();
#define true 1
#define false 0
#define CARRY4(a,b) ((u32)(a) > ~(u32)(b))
#define SBORROW4(a,b) (((((u32)(a)^(u32)(b))&((u32)(a)- (u32)(b)^(u32)(a)))>>31)!=0)
#define SCARRY4(a,b) (((((u32)(a)^(u32)(b))^0xffffffffu)&((u32)(a)+(u32)(b)^(u32)(a)))>>31)
#define CONCAT11(a,b) (((u16)(u8)(a)<<8)|(u8)(b))
#define CONCAT22(a,b) (((u32)(u16)(a)<<16)|(u16)(b))
#define CONCAT44(a,b) (((u64)(u32)(a)<<32)|(u32)(b))
#define CONCAT12(a,b) (((u32)(u8)(a)<<16)|(u16)(b))
#define CONCAT13(a,b) (((u32)(u8)(a)<<24)|((u32)(b)&0xffffff))
#define CONCAT14(a,b) (((u64)(u8)(a)<<32)|(u32)(b))
#define SUB42(a,n) ((u16)((u32)(a)>>(8*(n))))
extern u16 GetControlTextId(void *, void *);
extern u64 _s32_div_f(s32, s32);
extern u8 target_020b8038[];
extern void SetControlVisibility(void *, s32);
extern void SetEntryAnimation(void *, s32, s32);
extern void DrawMenuSubPageEntry(void *, void *, s32);
extern void DrawAlignedSpriteLabel(void *, M2C_UNK *, M2C_UNK *, s32, s32, u8, u8, u8, u8, u8);
extern void SetLetterAndNumberSprites(void *, u32, s8, void *);
extern void DrawDateTimeSprites(void *, void *, s32, u8, u8);
extern void LayoutKeyboardTextControls(void *, s32);

void DrawSceneControlLabel(void *arg0,void *arg1,int arg2)

{
  byte bVar1;
  ushort uVar2;
  void *pvVar3;
  ulonglong uVar4;
  int arg0_00;
  ulonglong uVar5;
  
  if (arg1 != (void *)0x0) {
    *(undefined1 *)((int)arg0 + 0x1c5) = 0;
    if (*(int *)((int)arg0 + 0x1c8) != 1) {
      LayoutKeyboardTextControls(arg0,1);
    }
    DrawMenuSubPageEntry(arg0,arg1,arg2);
    if (*(int *)((int)arg0 + 0x224) != 0) {
      *(undefined1 *)((int)arg1 + 0x5a) = 0;
      DrawAlignedSpriteLabel(arg0,*(int **)((int)arg0 + 0x224),(int *)((int)arg1 + 0x48),8,2,'\x0e','\x01',
                    '\x01','\0','\0');
    }
    if (*(void **)((int)arg0 + 0x228) != (void *)0x0) {
      SetControlVisibility(*(void **)((int)arg0 + 0x228),0);
    }
    SetLetterAndNumberSprites(arg0,6,(&(*(u8 *)target_020b8038))[*(int *)((int)arg0 + 0x1c8)],arg1);
    uVar2 = GetControlTextId(arg0,arg1);
    DrawDateTimeSprites(arg0,(void *)((int)arg0 + 0x270),(uint)uVar2,'\x01','\x01');
    bVar1 = *(byte *)((int)arg1 + 0xce);
    uVar4 = _s32_div_f((uint)bVar1,0x3c);
    uVar5 = _s32_div_f((uint)bVar1,0x3c);
    arg0_00 = (int)(uVar5 >> 0x20);
    pvVar3 = *(void **)((int)arg0 + 0x288);
    if (pvVar3 != (void *)0x0) {
      uVar4 = _s32_div_f((int)uVar4,10);
      SetEntryAnimation(pvVar3,0,(int)(uVar4 >> 0x20));
    }
    pvVar3 = *(void **)((int)arg0 + 0x28c);
    if (pvVar3 != (void *)0x0) {
      uVar4 = _s32_div_f(arg0_00,10);
      SetEntryAnimation(pvVar3,0,(int)uVar4);
    }
    pvVar3 = *(void **)((int)arg0 + 0x290);
    if (pvVar3 != (void *)0x0) {
      uVar4 = _s32_div_f(arg0_00,10);
      SetEntryAnimation(pvVar3,0,(int)(uVar4 >> 0x20));
    }
  }
  return;
}

