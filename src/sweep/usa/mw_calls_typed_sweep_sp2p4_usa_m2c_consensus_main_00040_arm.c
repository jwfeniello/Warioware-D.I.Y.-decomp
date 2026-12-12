/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructDualVtableObject main_02001c94_usa_m2c_consensus_sweep_sp2p4_byte
#define DeleteVectorObject main_02001cc8_usa_m2c_consensus_sweep_sp2p4_byte
#define DestroyVectorStorage_02001dd4 target_02001dd4
#define OperatorDelete_02002878 target_02002878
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
extern M2C_UNK target_020bfcf4;
extern M2C_UNK target_020bfd48;
void ** DestroyVectorStorage_02001dd4(void **);
void target_02001a88(void *);
void OperatorDelete_02002878(void *);

void * ConstructDualVtableObject(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_020bfcf4;
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = &target_020bfd48;
    target_02001a88(arg0);
    DestroyVectorStorage_02001dd4(((void *)arg0) + 4);
    return arg0;
}

void * DeleteVectorObject(void *arg0) {
    M2C_FIELD(arg0, M2C_UNK **, 0) = &target_020bfcf4;
    M2C_FIELD(arg0, M2C_UNK **, 0x10) = &target_020bfd48;
    target_02001a88(arg0);
    DestroyVectorStorage_02001dd4(((void *)arg0) + 4);
    OperatorDelete_02002878(arg0);
    return arg0;
}

