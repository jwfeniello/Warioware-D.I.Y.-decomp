/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateRuleFrameEntry ov015_021e17d4_usa_local_context
#define DrawScaledObjectFramePreview target_0202d090
#define CopyObjectFrameTiles target_0202fd88
#define GetRuleFrameEntry target_021e1a2c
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
#define M2C_FIELD(base, pointer_type, offset)                                  \
  (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
  return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
  return (s32)((u64)((s64)a * b) >> 32);
}
static inline u32 MULTU_HI(u32 a, u32 b) { return (u32)(((u64)a * b) >> 32); }
#define CLZ(value) __clz(value)

typedef unsigned char uint8_t;
typedef signed char int8_t;
typedef unsigned short uint16_t;
typedef signed short int16_t;
typedef unsigned int uint32_t;
typedef int int32_t;
typedef unsigned long long uint64_t;
typedef long long int64_t;
typedef _Bool bool;
#define false 0
#define true 1
typedef struct st_21e17d4_0 {
  int field_0;
  int field_4;
  int field_8;
  short field_c;
  short field_e;
  short field_10;
  short field_12;
} st_21e17d4_0;

extern char target_021c53a4;
extern int DrawScaledObjectFramePreview();
extern int CopyObjectFrameTiles();
extern int GetRuleFrameEntry();
extern void *target_021cb850;

void UpdateRuleFrameEntry(unsigned int a0, int a1, unsigned int a2,
                                      unsigned int a3) {
  st_21e17d4_0 *v2;
  unsigned int v0;

  v0 = a3;
  v2 = GetRuleFrameEntry(a0, a1);
  if (!v2)
    return;
  void **context = &target_021cb850;
  if (!DrawScaledObjectFramePreview((*context), v2->field_0, v2->field_4, v2->field_8,
                       v2->field_c, v2->field_e, v2->field_10, v2->field_12))
    return;
  (&target_021c53a4)[a1] = 1;
  CopyObjectFrameTiles((*context), a0 + 9416, v2->field_0, v2->field_4, v2->field_8);
  return;
}
