/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetWidgetListPosition main_0200e4c8_usa_stack_layout
#define SetWidgetPosition target_0200e560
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

struct Data_SetWidgetListPosition_arg0 {
  u8 padding_0[4];
  u32 field_4;
  u8 padding_8[12];
  u16 field_14;
  u16 field_16;
  u8 padding_18[2];
  u16 field_1a;
  u16 field_1c;
  u8 padding_1e[58];
  u32 field_58;
  u8 padding_5c[8];
  u32 field_64;
  u32 field_68;
  u32 field_6c;
  u32 field_70;
  u32 field_74;
  u32 field_78;
  u32 field_7c;
  u32 field_80;
  u32 field_84;
  u32 field_88;
};
struct Data_SetWidgetListPosition_arg1 {
  u8 padding_0[2];
  s16 field_2;
  s16 field_4;
  u8 field_6;
  u8 field_7;
  u8 padding_8[16];
  u32 field_18;
  u32 field_1c;
  u32 field_20;
  u32 field_24;
  u32 field_28;
  u32 field_2c;
  u32 field_30;
  u32 field_34;
  u32 field_38;
  u32 field_3c;
};
struct Data_SetWidgetPosition_arg0 {
  u8 padding_0[56];
  u16 field_38;
  u16 field_3a;
};
void SetWidgetPosition(struct Data_SetWidgetPosition_arg0 *, s16, s16);

void SetWidgetListPosition(struct Data_SetWidgetListPosition_arg0 *arg0,
                                    struct Data_SetWidgetListPosition_arg1 *arg1,
                                    s32 arg2) {
  arg0->field_4 = (u32)arg1;
  SetWidgetPosition((struct Data_SetWidgetPosition_arg0 *)arg0, 0, 0);
  {
    int y = arg1->field_4, x = arg1->field_2;
    arg0->field_14 = x;
    arg0->field_16 = y;
  }
  {
    int y = arg1->field_7, x = arg1->field_6;
    arg0->field_1a = x;
    arg0->field_1c = y;
  }
  arg0->field_58 = (u32)arg2;
  {
    *(u64 *)&(arg0->field_64) = *(const u64 *)&(arg1->field_38);
  }
  {
    *(u64 *)&(arg0->field_6c) = *(const u64 *)&(arg1->field_18);
  }
  {
    *(u64 *)&(arg0->field_74) = *(const u64 *)&(arg1->field_20);
  }
  {
    *(u64 *)&(arg0->field_7c) = *(const u64 *)&(arg1->field_28);
  }
  {
    *(u64 *)&(arg0->field_84) = *(const u64 *)&(arg1->field_30);
  }
}
