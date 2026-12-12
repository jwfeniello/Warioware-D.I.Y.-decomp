/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MarkChannelRequestDone main_0201cf28_usa_m2c_flowtables_sweep_sp2p4_loop0_s
#define MarkChannelRequestBit main_0201cf74_usa_m2c_flowtables_sweep_sp2p4_loop0_s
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))


void MarkChannelRequestDone(s32 arg0, s32 arg1, s32 arg2) {
    u32 var_lr;
    void *temp_ip;

    var_lr = 0;
    while (var_lr < 0x10U) {
        temp_ip = M2C_FIELD((arg0 + (var_lr * 4)), void **, 0x16D4);
        if ((temp_ip != NULL) && (arg1 == M2C_FIELD(temp_ip, s32 *, 0x2C)) && (arg2 == M2C_FIELD(temp_ip, s32 *, 0x30))) {
            M2C_FIELD(temp_ip, s8 *, 0x34) = 1;
            return;
        }
        var_lr += 1;
    }
    return;
}

void MarkChannelRequestBit(s32 arg0, s32 arg1, s32 arg2) {
    u32 var_lr;
    void *temp_ip;

    var_lr = 0;
    while (var_lr < 0x10U) {
        temp_ip = M2C_FIELD((arg0 + (var_lr * 4)), void **, 0x16D4);
        if ((temp_ip != NULL) && (arg1 == M2C_FIELD(temp_ip, s32 *, 0x2C)) && (arg2 == M2C_FIELD(temp_ip, s32 *, 0x30))) {
            M2C_FIELD(temp_ip, s32 *, 0x24) = (s32) (M2C_FIELD(temp_ip, s32 *, 0x24) | (1 << arg1));
            return;
        }
        var_lr += 1;
    }
    return;
}

