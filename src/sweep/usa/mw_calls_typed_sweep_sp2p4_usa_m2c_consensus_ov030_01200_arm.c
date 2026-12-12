/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_0225577c;
s32 target_0220c66c(void);
s32 target_02214f1c(void);
void * target_0223cddc(void);
void MemCopyAsm(void *, u32, u32);
void target_02229564(void);
void target_0222de28(M2C_UNK *);
void target_0222de38(s32, s32);
void target_02234d50(void);
void target_0223a7b4(void);
void target_0224312c(s32);
void target_02243524(s32, s32);

void ov030_0223a648_usa_m2c_consensus_sweep_sp2p4_byte(void) {
    void *temp_r4;

    temp_r4 = target_0223cddc();
    if ((M2C_FIELD(&target_0225577c, s32 *, 4) != 0) && (target_0220c66c() == 0)) {
        return;
    }
    MemCopyAsm((void *) target_02214f1c(), (u32) (((void *)temp_r4) + 0xF0), 0xEU);
    MemCopyAsm((void *) target_02214f1c(), (u32) (((void *)temp_r4) + 0x1F0), 0xEU);
    target_02229564();
    target_0224312c(0);
    target_02243524(0, 0x15);
    if (M2C_FIELD(&target_0225577c, u8 *, 0) == 0) {
        target_0222de38(0, 1);
        target_0222de28((s32 *) target_02234d50);
        return;
    }
    target_0222de38(0, 1);
    target_0222de28((s32 *) target_0223a7b4);
}

