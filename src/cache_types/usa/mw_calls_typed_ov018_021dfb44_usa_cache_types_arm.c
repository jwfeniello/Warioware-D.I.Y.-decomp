/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AnimateSelectedSoundSlot ov018_021dfb44_usa_cache_types
#define AnimateSoundSlotSelection target_021dff6c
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

struct Data_func_ov018_021dfb44_arg0 {
    u8 padding_0[33397];
    u8 field_8275;
};
struct Data_func_ov018_021dfb44_arg1 {
    u8 padding_0[164];
    u32 field_a4;
    u32 field_a8;
};
struct Data_func_ov018_021dff6c_arg1 {
    u8 padding_0[20];
    s16 field_14;
    u8 padding_16[166];
    u8 field_bc;
};
struct Data_func_ov018_021dff6c_arg0 {
    u8 padding_0[4076];
    u16 field_fec;
    u8 padding_fee[344];
    s16 field_1146;
    u8 padding_1148[20];
    s16 field_115c;
    u8 padding_115e[34];
    s16 field_1180;
    u8 padding_1182[28902];
    u32 field_8268;
    u32 field_826c;
    u32 field_8270;
    u8 field_8274;
};
extern M2C_UNK target_02207820;
void AnimateSoundSlotSelection(struct Data_func_ov018_021dff6c_arg0 *, struct Data_func_ov018_021dff6c_arg1 *);

void AnimateSelectedSoundSlot(struct Data_func_ov018_021dfb44_arg0 *arg0, struct Data_func_ov018_021dfb44_arg1 *arg1)
{
  AnimateSoundSlotSelection((struct Data_func_ov018_021dff6c_arg0 *) arg0, (struct Data_func_ov018_021dff6c_arg1 *) (((6 - (((unsigned int)((u8) arg0->field_8275)) >> 3)) * 0x170) + ((s32) ((&arg0->padding_0[0x58]) + 0x400))));
  {
    struct CopyPair2
    {
      s32 first;
      s32 second;
    };
    *((struct CopyPair2 *) (&arg1->field_a4)) = *((const struct CopyPair2 *) (&(*((u32 *) (((u8 *) (&target_02207820)) + 0x298)))));
  }
}
