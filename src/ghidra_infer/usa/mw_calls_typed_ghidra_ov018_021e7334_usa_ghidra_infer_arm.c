/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CommitMusicSetting107 ov018_021e7334_usa_ghidra_infer
#define SetPromptTextImmediate target_02039814
#define GetMessageString target_0200c3cc
#define SetSoundEditorPanelFlags_021e6f48 target_021e6f48
#define ConfigureScoreTouchRegion target_021ea214
#define SetMusicSettingSpriteFrame107 target_021eae58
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
extern s32 SetPromptTextImmediate();
extern u8 * GetMessageString();
extern u8 target_021a2760[];
extern u8 target_021a2bac[];
extern u8 target_021a2c48[];
extern u8 target_021a2c50[];
extern void SetSoundEditorPanelFlags_021e6f48();
extern void ConfigureScoreTouchRegion();
extern void SetMusicSettingSpriteFrame107();

void CommitMusicSetting107(void *param_1)

{
  int iVar1;
  uchar *arg1;
  int iVar2;
  int iVar3;
  
  iVar1 = (*(s32 *)target_021a2c48);
  iVar3 = (*(s32 *)target_021a2bac) * 0x114 + (*(s32 *)target_021a2c50);
  iVar2 = iVar3 + (*(s32 *)target_021a2c48);
  *(char *)(iVar2 + 0x107) = (char)*(undefined4 *)((int)param_1 + 0x2b76c);
  ConfigureScoreTouchRegion((int)param_1,iVar2,iVar1,iVar3);
  SetMusicSettingSpriteFrame107(param_1,0);
  arg1 = GetMessageString(((u32)target_021a2760),0x130053);
  SetPromptTextImmediate((int)param_1,arg1);
  SetSoundEditorPanelFlags_021e6f48((int)param_1,0);
  return;
}

