/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetButtonAndUpdatePatternToggle ov018_021f4a18_usa_ast
#define SetControlVisibility target_0200ea20
#define UpdateAnimationTimer target_0200d814
#define IsSoundPatternInactive_021ed3c8 target_021ed3c8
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
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
M2C_UNK UpdateAnimationTimer();
M2C_UNK SetControlVisibility();
extern M2C_UNK target_020bfc00;
extern s32 target_021a2bfc;
extern void *target_021a2c1c;
s32 IsSoundPatternInactive_021ed3c8();


void ResetButtonAndUpdatePatternToggle(void *arg0, void *arg1)
{
  void *temp_r0;
  *((Copy2 *) (((u8 *) arg1) + 0xa4)) = *((const Copy2 *) (((u8 *) (&target_020bfc00)) + 0x0));
  UpdateAnimationTimer(arg1 + 0x24);
  *((u8 *) (((u8 *) arg0) + 0x58)) = (u8) ((*((u8 *) (((u8 *) arg0) + 0x58))) & (~0x80));
  if ((*((s32 *) (((u8 *) arg0) + 0x1C5CC))) == 1)
  {
    return;
  }
  temp_r0 = arg0;
  temp_r0 = temp_r0 + 0xB844;
  if (IsSoundPatternInactive_021ed3c8(target_021a2c1c, target_021a2bfc) != 0)
  {
    SetControlVisibility(temp_r0, 1);
    SetControlVisibility(arg0 + 0xBD6C, 0);
    return;
  }
  SetControlVisibility(temp_r0, 0);
  SetControlVisibility(arg0 + 0xBD6C, 1);
}



