/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClearAndInitTrackData main_02031ebc_usa_ast
#define InitTrackEntries target_0202e688
#define MemFill32 target_02095568
#define ConstructWidget_0200dc94 target_0200dc94
#define AreTrackEntriesEmpty target_0202e728
#define GetObjectAnimationByte15 target_020310a4
#define CountActiveMicrogameObjects target_020313b4
#define GetObjectAnimationByte16 target_02031458
#define _s32_div_f target_020b3f68
#define RuntimeU32Div target_020b4174
#define GetMicrogameObjectSlotOrder target_02031618
#define GetTouchPosition target_020059b4
#define GetInputStateByte810 target_020059d8
#define SetSpriteAnimationIndex target_0200aa2c
#define UpdateObjectAnimationRecord target_02033140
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
M2C_UNK ** ConstructWidget_0200dc94(void);
extern M2C_UNK target_020b7d60;
extern M2C_UNK target_020c0e58;
extern M2C_UNK target_020c97d8;
extern u64 target_020b4174_pair();
s32 AreTrackEntriesEmpty(s32);
s32 GetObjectAnimationByte15(s32, s32, s32);
s32 CountActiveMicrogameObjects(s32);
s32 GetObjectAnimationByte16(s32, s32, s32);
s32 _s32_div_f(s32, s32);
s32 RuntimeU32Div(s32, s32);
s8 GetMicrogameObjectSlotOrder(s32, s32);
u16 * GetTouchPosition(void *);
u8 GetInputStateByte810(void *);
void SetSpriteAnimationIndex(void *, s16);
void InitTrackEntries(void *);
void UpdateObjectAnimationRecord(void *);
void MemFill32(s32, void *, u32);


void ClearAndInitTrackData(void *arg0)
{
  s32 var_r7;
  void *new_var;
  MemFill32(0, arg0, 0x2000U);
  var_r7 = 0;
  new_var = arg0 + 0x100;
  do
  {
    InitTrackEntries((void *) ((var_r7 * 0x114) + ((s32) (new_var + 7))));
    var_r7 += 1;
  }
  while (var_r7 < 0x18);
  *((s8 *) (((u8 *) arg0) + 0x100)) = 0;
  *((s8 *) (((u8 *) arg0) + 0x101)) = 6;
  *((s8 *) (((u8 *) arg0) + 0x102)) = 0x18;
  *((s8 *) (((u8 *) arg0) + 0x106)) = 0x18;
}



