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
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_022056a8;
extern M2C_UNK target_02205fe8;
extern M2C_UNK target_02205ff8;
extern M2C_UNK target_02206048;
extern M2C_UNK target_022060d0;
void target_021fa784(void *, u32);
void target_021fbd50(void *, s32, u8, s32, s32);
void target_021fc004(void *, s32, s32, s32);
void target_021ff514(void *, s32);
void target_021fff00(void *);
void target_0220185c(void *, s32, s32, s32);
void target_02201e48(void *, s32, s32, u32);
void target_0220276c(void *, s32, u8, u8, s32);

void ov005_021e51f0_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open(void *arg0) {
    extern void target_021fbd50_a1051944562();
    s32 outgoing_0;

    target_021fff00(arg0);
    target_021fa784(arg0, 2U);
    target_0220185c(arg0, 0, 0, 0);
    target_0220185c(arg0, 0xC, 0, 0);
    outgoing_0 = 1;
    target_021fbd50_a1051944562(arg0, 0, M2C_FIELD(&target_022060d0, const Copy2 *, 0x0), outgoing_0);
}

void ov005_021e5c08_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open(void *arg0) {
    extern void target_021fc004_a1051944562();
    extern void target_0220276c_a1051944562();
    M2C_UNK outgoing_4;
    s32 outgoing_0;

    target_021ff514(arg0, 0);
    outgoing_0 = 1;
    outgoing_4 = 1;
    target_0220276c_a1051944562(arg0, M2C_FIELD(&target_02206048, const Copy2 *, 0x0), 1U, outgoing_0, outgoing_4);
    target_021fc004_a1051944562(arg0, 0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

void ov005_021e5d38_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open(void *arg0) {
    extern void target_021fc004_a1051944562();
    extern void target_0220276c_a1051944562();
    M2C_UNK outgoing_4;
    s32 outgoing_0;

    outgoing_0 = 0;
    outgoing_4 = 1;
    target_0220276c_a1051944562(arg0, M2C_FIELD(&target_022056a8, const Copy2 *, 0x0), 0U, outgoing_0, outgoing_4);
    target_021fc004_a1051944562(arg0, 0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

void ov005_021e61b4_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open(void *arg0) {
    extern void target_021fc004_a1051944562();
    extern void target_0220276c_a1051944562();
    M2C_UNK outgoing_4;
    s32 outgoing_0;

    M2C_FIELD(arg0, s8 *, 0x25DE) = 1;
    outgoing_0 = 1;
    outgoing_4 = 1;
    target_0220276c_a1051944562(arg0, M2C_FIELD(&target_02205ff8, const Copy2 *, 0x0), 1U, outgoing_0, outgoing_4);
    target_021fc004_a1051944562(arg0, 0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

void ov005_021e62a4_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open(void *arg0) {
    extern void target_021fc004_a1051944562();
    extern void target_0220276c_a1051944562();
    M2C_UNK outgoing_4;
    s32 outgoing_0;

    target_02201e48(arg0, 0, 0, 0U);
    outgoing_0 = 0;
    outgoing_4 = 1;
    target_0220276c_a1051944562(arg0, M2C_FIELD(&target_02205fe8, const Copy2 *, 0x0), 0U, outgoing_0, outgoing_4);
    target_021fc004_a1051944562(arg0, 0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

