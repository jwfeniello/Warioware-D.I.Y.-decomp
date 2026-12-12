/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemFill32_0209561c target_0209561c
#define LoadNetworkProfile target_0223c9fc_a2702905393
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


extern M2C_UNK target_0225144c;
extern M2C_UNK target_0225574c;
extern void *target_02255754;
s32 target_02229dc8(void);
s8 target_022146d0(s32);
u8 target_022429bc(s32);
void * target_0223c5d8(void);
void target_020918d8(s32, s32, u32);
void MemFill32_0209561c(u32, s32, u32);
void target_02229e60(void *, M2C_UNK *);
void target_0222a254(void);
void target_0222de28(M2C_UNK *);
void target_0222de38(s32, s32);
void target_0222de74(s32, s32);
void target_02233548(void);
void target_02234088(void);
void target_02237868(void);
void target_02238e70(void);
void target_02239bb0(void);
void target_0223a368(void);
void target_0223b870(void);
void target_0223bafc(void);
void target_0223c9fc(s8);
void target_02242078(s32);
void target_0224312c(s32);
void target_02243524(s32, s32);
void target_022438d8(void **);
void target_022443c0(s32 *);
void target_02244c48(s32, s32);

void ov030_02236060_usa_narrow_args(void) {
    extern void LoadNetworkProfile(s32);
    s32 *temp_r0;
    s32 var_r4;
    s32 var_r5;
    s32 var_r5_2;
    u8 temp_r0_2;
    void *temp_r0_3;

    if (target_022429bc(1) != 0) {
        return;
    }
    if (target_022429bc(0) != 0) {
        return;
    }
    target_02244c48(0, M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), s32 *, 0));
    target_02244c48(1, M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), s32 *, 0x3C));
    var_r5 = 0;
    do {
        target_022443c0(M2C_FIELD((M2C_FIELD(&target_0225574c, void **, 8) + (var_r5 * 4)), s32 **, 0x18));
        var_r5 += 1;
    } while (var_r5 < 7);
    temp_r0 = M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), s32 **, 0x34);
    if (temp_r0 != NULL) {
        target_022443c0(temp_r0);
    }
    target_0223bafc();
    target_0224312c(0);
    target_0222a254();
    if (M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), u8 *, 0x40) != 0xC) {
        target_02229dc8();
    }
    target_0223b870();
    target_02242078(M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), s32 *, 8));
    var_r5_2 = 0;
    do {
        target_02242078(M2C_FIELD((M2C_FIELD(&target_0225574c, void **, 8) + (var_r5_2 * 4)), s32 *, 0xC));
        var_r5_2 += 1;
    } while (var_r5_2 < 2);
    target_02229e60(&target_0225144c, (s32 *) target_020918d8);
    target_02243524(1, 1);
    target_02243524(0, 0x1D);
    M2C_FIELD((void *)0x04000010, s32 *, 0) = 0;
    M2C_FIELD((void *)0x04000010, s32 *, 8) = 0;
    *(u16 *)0x0400000C = (*(u16 *)0x0400000C & 0x43) | 0xE10;
    temp_r0_2 = M2C_FIELD(M2C_FIELD(&target_0225574c, void **, 8), u8 *, 0x40);
    switch (temp_r0_2) {
    default:
        break;
    case 0:
    case 1:
        target_0222de74((s32) temp_r0_2, 0);
        target_0222de38(2, 0);
        target_0222de28((s32 *) target_02233548);
        break;
    case 4:
    case 5:
    case 6:
    case 9:
    case 10:
        var_r4 = temp_r0_2 - 4;
        if ((u32) temp_r0_2 >= 9U) {
            var_r4 -= 2;
        }
        target_0222de38(2, 0);
        target_0222de74(var_r4, 0);
        target_0222de28((s32 *) target_02234088);
        break;
    case 11:
        temp_r0_3 = target_0223c5d8();
        M2C_FIELD(temp_r0_3, s8 *, 0xD0) = target_022146d0(temp_r0_3 + 0xF0);
        if (M2C_FIELD(temp_r0_3, u8 *, 0xF5) != 0) {
            MemFill32_0209561c((u32) (temp_r0_3 + 0xC0), 0, 4U);
            MemFill32_0209561c((u32) (temp_r0_3 + 0xC4), 0, 4U);
            MemFill32_0209561c((u32) (temp_r0_3 + 0xF0), 0, 4U);
            M2C_FIELD(temp_r0_3, s8 *, 0xD0) = 0;
        }
        if (M2C_FIELD(temp_r0_3, u8 *, 0xF6) != 0) {
            MemFill32_0209561c((u32) (temp_r0_3 + 0xC8), 0, 8U);
        }
        target_0222de38(2, 0);
        target_0222de74(0, 0);
        target_0222de28((s32 *) target_0223a368);
        break;
    case 12:
        target_0222de38(0, 0);
        target_0222de28((s32 *) target_02237868);
        break;
    case 13:
        if (M2C_FIELD(&target_0225574c, u8 *, 1) == 0) {
            target_0222de38(2, 1);
            target_0222de28((s32 *) target_02238e70);
        } else {
            LoadNetworkProfile(M2C_FIELD(target_0223c5d8(), u8 *, 0xF4));
            target_0222de38(0, 1);
            target_0222de28((s32 *) target_02239bb0);
        }
        break;
    }
    target_022438d8(&target_02255754);
}

