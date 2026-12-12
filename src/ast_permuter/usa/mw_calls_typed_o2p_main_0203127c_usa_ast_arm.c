/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetObjectFrameTileCount main_0203127c_usa_ast
#define IsObjectSlotUsed target_02030964
#define ReadSignedRuleBits target_0202d6f8
#define IsValidArchiveHeader target_0202da58
#define CountActiveRuleEntries target_0202de40
#define AreTrackEntriesEmpty target_0202e728
#define CreateMicrogameObject target_0202ea98
#define AppendAnimationFrame target_0202eed8
#define HasObjectAnimationFrames target_0203099c
#define IsObjectRuleSlotUsed target_02030a34
#define CountActiveMicrogameObjects target_020313b4
#define GetObjectAnimationByte16 target_02031458
#define IsMicrogameObjectNameTaken target_0203187c
#define IsObjectAnimationNameTaken target_020318e8
#define Strlen_020ab40c target_020ab40c
#define strcmp target_020ab570
#define GetMessageString target_0200c3cc
#define GetObjectTotalCapacity target_02031188
#define FindEndOfObjectTiles target_020312bc
#define GetFreeObjectTileCount target_0203135c
#define ReadRuleBits target_0202d690
#define ClampUnsigned_0202dcec target_0202dcec
#define GetObjectAnimationByte target_02030fec
#define WriteRuleBits target_0202d610
#define SetAnimationSlotByte target_0202e5d4
#define InitTrackEntries target_0202e688
#define CopyRuleEntries target_0202f5a8
#define ClearMicrogameScriptData target_020302c0
#define InitBothTrackEntries target_020304f0
#define CopyNameWithCyclingSuffix target_02031964
#define CopyNameWithAlternateSuffix target_02031a70
#define MemFill32 target_02095568
#define MemCopy32 target_020955c4
#define MemFill32_0209561c target_0209561c
#define MemCopyAsm target_020956d8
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
extern s32 ReadSignedRuleBits();
extern s32 IsValidArchiveHeader();
extern s32 CountActiveRuleEntries();
extern s32 AreTrackEntriesEmpty();
extern s32 CreateMicrogameObject();
extern s32 AppendAnimationFrame();
extern s32 target_0202f5e8();
extern s32 IsObjectSlotUsed();
extern s32 HasObjectAnimationFrames();
extern s32 IsObjectRuleSlotUsed();
extern s32 CountActiveMicrogameObjects();
extern s32 GetObjectAnimationByte16();
extern s32 IsMicrogameObjectNameTaken();
extern s32 IsObjectAnimationNameTaken();
extern s32 Strlen_020ab40c();
extern s32 strcmp();
extern s8 * GetMessageString();
extern u16 GetObjectTotalCapacity();
extern u16 target_0203127c();
extern u16 FindEndOfObjectTiles();
extern u16 GetFreeObjectTileCount();
extern u32 ReadRuleBits();
extern u32 ClampUnsigned_0202dcec();
extern u32 target_020b7d00;
extern u32 target_021a2760;
extern u8 GetObjectAnimationByte();
extern void WriteRuleBits();
extern void SetAnimationSlotByte();
extern void InitTrackEntries();
extern void CopyRuleEntries();
extern void ClearMicrogameScriptData();
extern void InitBothTrackEntries();
extern void target_02031728();
extern void CopyNameWithCyclingSuffix();
extern void CopyNameWithAlternateSuffix();
extern void MemFill32();
extern void MemCopy32();
extern void MemFill32_0209561c();
extern void MemCopyAsm();


ushort GetObjectFrameTileCount(int arg0, int arg1)
{
  short sVar1;
  int iVar2;
  iVar2 = IsObjectSlotUsed(arg0, arg1);
  if (iVar2 == 0)
  {
    return 0;
  }
  sVar1 = *((byte *) (((arg1 * 0x88) + arg0) + 0xb104));
  ;
  return (sVar1 + 1) * ((*((byte *) (((arg1 * 0x88) + arg0) + 0xb104))) + 1);
}



