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
M2C_UNK target_02002338();
M2C_UNK target_0202cc18();
M2C_UNK target_021ed440();
extern M2C_UNK target_021a3a24;
extern M2C_UNK target_021a64bc;
extern M2C_UNK target_021a6797;
extern M2C_UNK target_021a6a24;
extern M2C_UNK target_021cd690;
extern s32 target_021a3904;
extern s32 target_021a3924;
extern s32 target_021a3938;
extern s32 target_021a396c;
extern s32 target_021a3970;
extern u32 target_021a3978;
extern u32 target_021a3980;
extern u32 target_021a39c4;
s32 target_021ed3c4();

void ov002_021e59dc_eur_m2c_tables_sweep_sp2p4_array0(void *arg0) {
    M2C_UNK var_r4;
    s32 var_r0;
    u32 var_r5;
    u8 temp_r0;

    target_0202cc18(&target_021a3a24, &target_021a6a24);
    if ((target_021a3904 == 0) || (target_021a3904 != 1)) {
        var_r5 = target_021a39c4;
        var_r4 = 0x13;
        if (target_021ed3c4(arg0, var_r5) != -1) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        if (var_r0 != 0) {
            temp_r0 = ((u8 *)&target_021a6797)[target_021ed3c4(arg0, target_021a39c4)];
            switch (temp_r0) {
            default:
                break;
            case 1:
                var_r5 = 0;
                break;
            case 2:
                var_r5 = 2;
                break;
            case 3:
                var_r5 = 3;
                break;
            case 4:
                var_r5 = 4;
                break;
            }
        }
        switch (var_r5) {
        default:
            break;
        case 0:
            var_r4 = 0x14;
            break;
        case 1:
            var_r4 = 0x15;
            break;
        case 2:
            var_r4 = 0x16;
            break;
        case 3:
            var_r4 = 0x17;
            break;
        case 4:
            var_r4 = 0x18;
            break;
        }
        target_02002338(M2C_FIELD(arg0, s32 *, 0x10), var_r4);
        target_021ed440(arg0);
        target_021a3938 = 2;
        target_021a396c = (target_021a39c4 * 6) + (s32) &target_021a64bc;
        target_021a3970 = 3;
        target_021a3978 = target_021a39c4;
        target_021a3980 = var_r5;
        if (M2C_FIELD(&target_021cd690, s32 *, 0xD0) == 0x42) {
            target_021a3938 = 0xA;
        }
    } else {
        target_02002338(M2C_FIELD(arg0, s32 *, 0x10), 0x1A);
    }
    target_021a3924 = 1;
}

