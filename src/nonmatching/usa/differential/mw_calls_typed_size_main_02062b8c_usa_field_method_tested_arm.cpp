/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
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


extern "C" void target_0204f7b8(s32 *);
extern "C" void target_0205122c(void *);
extern "C" void target_02067160(void **, void *);

struct Object_02067160 {
    void method_02067160(s32);
};
extern "C" s32 main_02062b8c_usa_field_method(void **arg0, void *arg1) {
    s32 *temp_r0;
    void *temp_r1;
    void *temp_r1_2;
    void *temp_r4;

    temp_r1 = M2C_FIELD(arg1, void **, 8);
    temp_r4 = *arg0;
    if ((temp_r1 != NULL) && (M2C_FIELD(temp_r4, s32 *, 0x104) == 0)) {
        target_0205122c(M2C_FIELD(temp_r1, void **, 8));
        M2C_FIELD(M2C_FIELD(arg1, void **, 8), void **, 8) = NULL;
        target_0205122c(M2C_FIELD(M2C_FIELD(arg1, void **, 8), void **, 0xC));
        M2C_FIELD(M2C_FIELD(arg1, void **, 8), void **, 0xC) = NULL;
        target_0205122c(M2C_FIELD(arg1, void **, 8));
        M2C_FIELD(arg1, void **, 8) = NULL;
    }
    temp_r1_2 = M2C_FIELD(arg1, void **, 0xC);
    if ((temp_r1_2 != NULL) && (M2C_FIELD(temp_r4, s32 *, 0x104) == 0)) {
        target_0205122c(M2C_FIELD(temp_r1_2, void **, 8));
        M2C_FIELD(M2C_FIELD(arg1, void **, 0xC), void **, 8) = NULL;
        target_0205122c(M2C_FIELD(M2C_FIELD(arg1, void **, 0xC), void **, 0xC));
        M2C_FIELD(M2C_FIELD(arg1, void **, 0xC), void **, 0xC) = NULL;
        target_0205122c(M2C_FIELD(M2C_FIELD(arg1, void **, 0xC), void **, 0x10));
        M2C_FIELD(M2C_FIELD(arg1, void **, 0xC), void **, 0x10) = NULL;
        target_0205122c(M2C_FIELD(M2C_FIELD(arg1, void **, 0xC), void **, 0x14));
        M2C_FIELD(M2C_FIELD(arg1, void **, 0xC), void **, 0x14) = NULL;
        temp_r0 = M2C_FIELD(M2C_FIELD(arg1, void **, 0xC), s32 **, 0x38);
        if (temp_r0 != NULL) {
            target_0204f7b8(temp_r0);
            M2C_FIELD(M2C_FIELD(arg1, void **, 0xC), s32 **, 0x38) = NULL;
        }
        target_0205122c(M2C_FIELD(arg1, void **, 0xC));
        M2C_FIELD(arg1, void **, 0xC) = NULL;
    }
    target_0205122c(M2C_FIELD(arg1, void **, 0x14));
    M2C_FIELD(arg1, void **, 0x14) = NULL;
    target_0205122c(M2C_FIELD(arg1, void **, 0x1C));
    M2C_FIELD(arg1, void **, 0x1C) = NULL;
    M2C_FIELD(arg1, s32 *, 0x18) = 0;
    if (M2C_FIELD(arg1, s32 *, 0x10) != 0) {
        if ((M2C_FIELD(temp_r4, s32 *, 0x104) == 1) && (M2C_FIELD(arg1, void **, 8) == NULL) && (M2C_FIELD(arg1, void **, 0xC) == NULL)) {
            
            ((Object_02067160 *)(arg0))->method_02067160((s32)(arg1));
            return 0;
        }
        return 1;
    }
    ((Object_02067160 *)(arg0))->method_02067160((s32)(arg1));
    return 0;
}

