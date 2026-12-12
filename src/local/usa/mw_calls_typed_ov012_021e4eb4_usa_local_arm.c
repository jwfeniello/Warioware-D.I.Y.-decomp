/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMenuSlotCountDisplay ov012_021e4eb4_usa_local
#define PlaySoundEffect target_02005ba4
#define SetAnimationActive target_0200ee2c
#define UpdateObjectCapacityAnimation target_021e94fc
#define UpdateSlotCountDigits target_021e95a0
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

struct Data_SetAnimationActive_arg0 {
    u8 padding_0[44];
    u8 field_2c;
};
struct Data_func_ov012_021e4eb4_arg1 {
    u8 padding_0[188];
    u8 field_bc;
};
struct Data_func_ov012_021e95a0_arg0 {
    u8 padding_0[24264];
    u8 field_5ec8;
};
extern s32 target_021a2c98;
void PlaySoundEffect(void *, s32);
void SetAnimationActive(struct Data_SetAnimationActive_arg0 *, s32);
void target_021e896c(void *, s32, s32);
void UpdateObjectCapacityAnimation(void *);
void UpdateSlotCountDigits(struct Data_func_ov012_021e95a0_arg0 *, s32);

void UpdateMenuSlotCountDisplay(void *arg0, struct Data_func_ov012_021e4eb4_arg1 *arg1) {
    s32 var_r1;
    u32 var_r5;
    u8 temp_r4;

    temp_r4 = arg1->field_bc;
    if (M2C_FIELD((arg0 + temp_r4), u8 *, 0x1E828) == 0) {
        var_r5 = 1;
    } else {
        var_r5 = 0;
    }
    if (var_r5 != 0) {
        var_r1 = 0xF1;
    } else {
        var_r1 = 0xF2;
    }
    PlaySoundEffect(arg0 + 0x285C, var_r1);
    M2C_FIELD((arg0 + arg1->field_bc), s8 *, 0x1E828) = var_r5;
    UpdateSlotCountDigits((struct Data_func_ov012_021e95a0_arg0 *) arg0, (s32) temp_r4);
    UpdateObjectCapacityAnimation(arg0);
    target_021e896c(arg0, target_021a2c98, 1);
    SetAnimationActive(arg0 + 0xD05C, 0);
}

