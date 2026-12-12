/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructSceneTextWidget main_02045d24_usa_ast
#define ConstructWidget_0200dc94 target_0200dc94
#define SetControlVisibility target_0200ea20
#define ClearTextRowBuffer target_0204645c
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

struct Data_SetControlVisibility_arg0 {
    u8 padding_0[32];
    u8 field_20;
    u8 field_21;
};
struct Data_ConstructSceneTextWidget_arg0 {
    u32 field_0;
    u8 padding_4[28];
    u8 field_20;
    u8 padding_21[167];
    u8 field_c8;
    u8 field_c9;
    u8 field_ca;
    u8 field_cb;
    u16 field_cc;
    u16 field_ce;
    u16 field_d0;
    u8 padding_d2[2];
    u32 field_d4;
};
struct Data_ClearTextRowBuffer_arg0 {
    u8 padding_0[203];
    u8 field_cb;
};
M2C_UNK ** ConstructWidget_0200dc94(void);
extern M2C_UNK target_020c2244;
void SetControlVisibility(struct Data_SetControlVisibility_arg0 *, s32);
void ClearTextRowBuffer(struct Data_ClearTextRowBuffer_arg0 *);


void *ConstructSceneTextWidget(struct Data_ConstructSceneTextWidget_arg0 *arg0)
{
  u16 temp_ip;
  ConstructWidget_0200dc94();
  arg0->field_0 = (u32) (&target_020c2244);
  arg0->field_c9 = 0;
  arg0->field_ca = 4;
  arg0->field_cb = 0;
  arg0->field_cc = 1;
  temp_ip = (arg0->field_c8 = arg0->field_c8 | 4);
  arg0->field_c8 = (s8) ((temp_ip & (~1)) | 1);
  arg0->field_c8 = arg0->field_c8 | 2;
  arg0->field_d4 = 0;
  arg0->field_ce = 0;
  arg0->field_d0 = 4;
  SetControlVisibility((struct Data_SetControlVisibility_arg0 *) arg0, 0);
  arg0->field_20 |= 0x80;
  ClearTextRowBuffer((struct Data_ClearTextRowBuffer_arg0 *) arg0);
  return arg0;
}



