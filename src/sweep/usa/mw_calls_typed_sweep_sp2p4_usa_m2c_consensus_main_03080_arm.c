/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define WakeThreadIfNotDone target_020933e0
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
extern s32 target_021cdcec;
extern s32 target_021cddac;
extern s8 target_021cdb44;
s32 target_0207b2a8(void);
s32 target_0209334c(M2C_UNK *);
s32 WakeThreadIfNotDone(void *);
void target_0207af34(s32);

void main_0207b308_usa_m2c_consensus_sweep_sp2p4_natural(void) {
    target_0207b2a8();
    WakeThreadIfNotDone(&target_021cdcec);
    target_0209334c(&target_021cddac);
    M2C_FIELD(&target_021cdb44, s32 *, 0x54) = 0;
    target_0207af34(0);
    M2C_FIELD(&target_021cdb44, s32 *, 0x58) = 0;
    M2C_FIELD(&target_021cdb44, s32 *, 0x5C) = 0;
}

