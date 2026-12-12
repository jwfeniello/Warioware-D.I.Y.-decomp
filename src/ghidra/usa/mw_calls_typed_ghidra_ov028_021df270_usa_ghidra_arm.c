/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateProfileSceneControls ov028_021df270_usa_ghidra
#define SetAnimationActive target_0200ee2c
#define EnableButtonAndRefresh target_0200e47c
#define SetControlVisibility target_0200ea20
#define IsSceneEnabled target_02039dbc
#define ApplySpriteIfEnabled target_02005b84
#define PlayEntrySoundEffect_021df510 target_021df510
#define DrawRecordSlotPreview target_021df540
#define SetAllListWidgetsEnabled target_021df840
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
extern s32 IsSceneEnabled();
extern u8 target_021df954[];
extern void ApplySpriteIfEnabled();
extern void EnableButtonAndRefresh();
extern void SetControlVisibility();
extern void SetAnimationActive();
extern void PlayEntrySoundEffect_021df510();
extern void DrawRecordSlotPreview();
extern void SetAllListWidgetsEnabled();

void UpdateProfileSceneControls(undefined *arg0,undefined *arg1)

{
  int iVar1;
  
  PlayEntrySoundEffect_021df510(arg0,arg1,0);
  *(int *)(arg0 + 0x3240) = *(int *)(arg0 + 0x3240) + 1;
  SetControlVisibility(arg0 + 0x2b20,0);
  EnableButtonAndRefresh(arg0 + 0x2b20);
  SetAnimationActive(arg0 + 0x2b20,0);
  SetControlVisibility(arg0 + 0x2520,0);
  EnableButtonAndRefresh(arg0 + 0x2520);
  SetAnimationActive(arg0 + 0x2520,0);
  if (*(int *)(arg0 + 0x3240) < 5) {
    SetAnimationActive(arg0 + 0x2ec8,1);
    DrawRecordSlotPreview(arg0);
    return;
  }
  iVar1 = IsSceneEnabled();
  if (iVar1 != 0) {
    ApplySpriteIfEnabled((int)(arg0 + 0x3264),
                  (uint)*(ushort *)(&(*(u8 *)target_021df954) + *(int *)(arg0 + 0x3260) * 2));
  }
  SetAllListWidgetsEnabled(arg0,1);
  return;
}

