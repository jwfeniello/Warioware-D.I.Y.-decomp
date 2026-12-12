/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowBackgroundMessageForSelection ov001_021dfce8_usa_cache_types
#define SetSpriteAnimationIndex target_0200aa2c
#define SetAnimationCallback target_0200ee5c
#define DrawBackgroundMessage target_021dfd54
#define MathOp208f764ThenConvert target_0208f6e8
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

typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
M2C_UNK SetSpriteAnimationIndex();
M2C_UNK SetAnimationCallback();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021e035c;
extern s32 target_021a2b88;
s32 MathOp208f764ThenConvert();
void DrawBackgroundMessage();

void ShowBackgroundMessageForSelection(void *arg0)
{
  s32 var_r5;
  if ((*((s32 *) (((u8 *) arg0) + 0x4498))) == (-1))
  {
    var_r5 = target_021a2b88;
  }
  else
  {
    var_r5 = *((s32 *) (((u8 *) arg0) + 0x449C));
  }
  SetAnimationCallback(((void *) arg0) + 0x3F2C, 1, *((const Copy2 *) (((u8 *) (&target_020bfc00)) + 0x0)));
  SetSpriteAnimationIndex(((void *) arg0) + 0x3FF4, *((short *)(((unsigned char *)(&target_021e035c)) + (var_r5 * 2))));
  DrawBackgroundMessage(arg0);
}
