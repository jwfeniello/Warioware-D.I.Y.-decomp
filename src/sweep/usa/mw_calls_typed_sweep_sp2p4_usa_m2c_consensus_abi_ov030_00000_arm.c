/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define MemFill32_0209561c target_0209561c
#define MemCopyAsm target_020956d8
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
void * target_0220c9b8(s32);
void MemFill32_0209561c(u32, s32, u32);
void MemCopyAsm(void *, u32, u32);
void target_0220c70c(s32, void *, u8);

void ov030_0220c6a8_usa_m2c_consensus_abi_sweep_sp2p4_byte(s32 arg0, void *arg1, u8 arg2, void *arg3, s32 arg4) {
    void *temp_r4;

    temp_r4 = target_0220c9b8(1);
    if (arg3 != NULL) {
        MemCopyAsm(arg3, (u32) (((void *)temp_r4) + 0x18), 0xAU);
    } else {
        MemFill32_0209561c((u32) (((void *)temp_r4) + 0x18), 0, 0xAU);
    }
    M2C_FIELD(temp_r4, s8 *, 0x22) = (s8) arg4;
    target_0220c70c(arg0, arg1, arg2);
}

