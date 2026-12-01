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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern s32 target_020c0b70;
extern u32 target_021a2c38;
extern u32 target_021a2c78;
void target_021e4fac(s32 *, s32, s32);
void target_021e50ac(void *);
void target_021e54ac(void *);
void target_021e582c(void *);
void target_021e5bf8(void *);
void target_021e5fc4(void *);
void target_021e6390(void *);
void target_021e667c(void *);
void target_021e6e74(void *);
void target_021e6f9c(void *);
void target_021e70f8(void *);
void target_021e7234(void *);
void target_021e7480(void *);

void ov020_021e4e28_usa_m2c_consensus_abi_sweep_sp2p4_natural_s(void *arg0) {
    void *temp_r2;

    M2C_FIELD(arg0, s8 *, 4) = 0;
    M2C_FIELD(arg0, s8 *, 5) = 0;
    M2C_FIELD(arg0, s8 *, 6) = 0;
    temp_r2 = M2C_FIELD(arg0, void **, 0);
    if (temp_r2 == NULL) {
        return;
    }
    switch ((s32) target_021a2c38) {
    case 10:
    case 2:
        switch (target_021a2c78) {
        default:
            break;
        case 0:
            target_021e50ac(arg0);
            break;
        case 1:
            target_021e54ac(arg0);
            break;
        case 2:
            target_021e582c(arg0);
            break;
        case 3:
            target_021e5bf8(arg0);
            break;
        case 4:
            target_021e5fc4(arg0);
            break;
        case 5:
            target_021e667c(arg0);
            break;
        case 6:
            target_021e6e74(arg0);
            break;
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            target_021e6390(arg0);
            break;
        case 14:
            target_021e6f9c(arg0);
            break;
        case 15:
            target_021e70f8(arg0);
            break;
        case 18:
            target_021e7234(arg0);
            break;
        case 19:
            target_021e7480(arg0);
            break;
        case 20:
            target_021e7234(arg0);
            break;
        }
        break;
    case 3:
        if (M2C_FIELD(temp_r2, s32 *, 0x411F8) != 0) {
            target_020c0b70 += 0x3C;
        }
        break;
    case 0:
        if (M2C_FIELD(temp_r2, s32 *, 0x411F8) != 0) {
            target_020c0b70 += 5;
        }
        break;
    }
    target_021e4fac(&target_020c0b70, 0x78, 0x12C);
}

