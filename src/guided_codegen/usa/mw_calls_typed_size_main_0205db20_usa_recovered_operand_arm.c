/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DestructAndReturnSelf_020a8cb0 target_020a8cb0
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


extern s8 target_020c48cc;
extern s8 target_020c48dc;
s32 target_020672cc(void **, s32);
s32 DestructAndReturnSelf_020a8cb0(void *, s32, s32);
void target_02069ec4(s8 *, s8 *, s32);
void target_0206a260(s8 **, s8 *);

s32 main_0205db20_usa_recovered_operand(s32 **arg0, s32 arg1, s32 *arg2) {
    s32 *temp_r3;
    s32 temp_r0;
    s8 *temp_r1;
    s8 *temp_r1_2;
    void *temp_r0_2;

    if (arg0 == NULL || (temp_r3 = *arg0) == NULL) return 2; {
        
        {
            s32 field_value_10 = M2C_FIELD(temp_r3, s32 *, 0x108);
            if (field_value_10 != 0) {
                DestructAndReturnSelf_020a8cb0(arg2, 0, 0x214);
                return 0;
            }
            if (arg2 == NULL) {
                target_0206a260((s8 **) arg0, &target_020c48cc);
                return 2;
            }
            s32 field_value_18 = M2C_FIELD(temp_r3, s32 *, 0x5D0);
            if ((arg1 < 0) || (arg1 >= (s32) field_value_18)) {
                target_0206a260((s8 **) arg0, &target_020c48dc);
                return 2;
            }
            temp_r0 = target_020672cc((void **) arg0, arg1);
            if (temp_r0 == 0) {
                target_0206a260((s8 **) arg0, &target_020c48dc);
                return 2;
            }
            temp_r0_2 = M2C_FIELD(temp_r0, void **, 0xC);
            if ((temp_r0_2 != NULL) && (M2C_FIELD(temp_r0_2, s32 *, 4) == 0)) {
                M2C_FIELD(arg2, s32 *, 0) = M2C_FIELD(temp_r0, s32 *, 0);
                M2C_FIELD(arg2, s32 *, 4) = (s32) M2C_FIELD(M2C_FIELD(temp_r0, void **, 0xC), s32 *, 4);
                M2C_FIELD(arg2, s8 *, 8) = 0;
                M2C_FIELD(arg2, s8 *, 0x108) = 0;
                M2C_FIELD(arg2, s32 *, 0x208) = (s32) M2C_FIELD(M2C_FIELD(temp_r0, void **, 0xC), s32 *, 0x1C);
                M2C_FIELD(arg2, s32 *, 0x20C) = (s32) M2C_FIELD(M2C_FIELD(temp_r0, void **, 0xC), u16 *, 0x20);
                M2C_FIELD(arg2, s32 *, 0x210) = (s32) M2C_FIELD(M2C_FIELD(temp_r0, void **, 0xC), s32 *, 0x30);
            } else {
                M2C_FIELD(arg2, s32 *, 0) = M2C_FIELD(temp_r0, s32 *, 0);
                M2C_FIELD(arg2, s32 *, 4) = (s32) M2C_FIELD(M2C_FIELD(temp_r0, void **, 8), s32 *, 4);
                temp_r1 = M2C_FIELD(M2C_FIELD(temp_r0, void **, 8), s8 **, 8);
                if (temp_r1 == NULL) {
                    M2C_FIELD(arg2, s8 *, 8) = 0;
                } else {
                    target_02069ec4((s8 *) (((u8 *)(arg2) + 8)), temp_r1, 0x100);
                }
                temp_r1_2 = M2C_FIELD(M2C_FIELD(temp_r0, void **, 8), s8 **, 0xC);
                if (temp_r1_2 == NULL) {
                    M2C_FIELD(arg2, s8 *, 0x108) = 0;
                } else {
                    target_02069ec4((s8 *) (((u8 *)(arg2) + 0x108)), temp_r1_2, 0x100);
                }
                M2C_FIELD(arg2, s32 *, 0x208) = (s32) M2C_FIELD(M2C_FIELD(temp_r0, void **, 8), s32 *, 0x10);
                M2C_FIELD(arg2, s32 *, 0x20C) = (s32) M2C_FIELD(M2C_FIELD(temp_r0, void **, 8), u16 *, 0x14);
                M2C_FIELD(arg2, s32 *, 0x210) = (s32) M2C_FIELD(M2C_FIELD(temp_r0, void **, 8), s32 *, 0x18);
            }
            return 0;
        }
    }
    return 2;
}
