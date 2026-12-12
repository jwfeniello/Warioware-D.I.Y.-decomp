/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PackCardTransferCommand main_0200289c_usa_compiled_candidate
#define EnqueueDmaRequest target_02002b8c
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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
void EnqueueDmaRequest(void *, void *);

void PackCardTransferCommand(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    struct {
        s32 sp0;
        s32 sp4;
        s32 sp8;
        s32 spC;
    } frame;




    s32 var_lr;
    s32 var_r1;

    frame.sp4 = (((frame.sp4 & 0xF0000000) | (arg1 & ~0xF0000000)) & ~0x30000000) | 0x30000000;
    if (arg4 != 0x10) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    frame.sp0 = arg2;
    if (var_r1 != 0) {
        var_lr = 1;
    } else {
        var_lr = 0;
    }
    frame.sp4 = (((frame.sp4 & ~0x40000000) | ((u32) (var_lr << 0x1F) >> 1)) & ~0x80000000) | 0x80000000;
    frame.sp8 = arg3;
    frame.spC = 0;
    EnqueueDmaRequest(arg0, &frame.sp0);
}
