/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenTransferPromptTransitionAlt_021f142c ov005_021f142c_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define OpenTransferPromptTransitionAlt_021f1768 ov005_021f1768_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define OpenTransferPromptTransition_021f1aac ov005_021f1aac_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define OpenTransferPromptTransition_021f1af8 ov005_021f1af8_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define OpenTransferPromptTransitionAlt_021f1b44 ov005_021f1b44_usa_m2c_stackargs_regobjects_sweep_sp2p4_registers_open
#define SetTransferPromptCallback target_021fc004_a1051944562
#define ConfigureTransferTransition target_0220276c_a1051944562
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
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_02205258;
extern M2C_UNK target_02205548;
extern M2C_UNK target_02205730;
extern M2C_UNK target_02205738;
void target_021fc004(void *, s32, s32, s32);
void target_0220276c(void *, s32, u8, u8, s32);

void OpenTransferPromptTransitionAlt_021f142c(void *arg0) {
    extern void SetTransferPromptCallback();
    extern void ConfigureTransferTransition();
    M2C_UNK outgoing_4;
    s32 outgoing_0;

    outgoing_0 = 1;
    outgoing_4 = 1;
    ConfigureTransferTransition(arg0, M2C_FIELD(&target_02205258, const Copy2 *, 0x0), 1U, outgoing_0, outgoing_4);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

void OpenTransferPromptTransitionAlt_021f1768(void *arg0) {
    extern void SetTransferPromptCallback();
    extern void ConfigureTransferTransition();
    M2C_UNK outgoing_4;
    s32 outgoing_0;

    outgoing_0 = 1;
    outgoing_4 = 1;
    ConfigureTransferTransition(arg0, M2C_FIELD(&target_02205258, const Copy2 *, 0x0), 1U, outgoing_0, outgoing_4);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

void OpenTransferPromptTransition_021f1aac(void *arg0) {
    extern void SetTransferPromptCallback();
    extern void ConfigureTransferTransition();
    M2C_UNK outgoing_4;
    s32 outgoing_0;

    outgoing_0 = 0;
    outgoing_4 = 1;
    ConfigureTransferTransition(arg0, M2C_FIELD(&target_02205738, const Copy2 *, 0x0), 1U, outgoing_0, outgoing_4);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

void OpenTransferPromptTransition_021f1af8(void *arg0) {
    extern void SetTransferPromptCallback();
    extern void ConfigureTransferTransition();
    M2C_UNK outgoing_4;
    s32 outgoing_0;

    outgoing_0 = 0;
    outgoing_4 = 1;
    ConfigureTransferTransition(arg0, M2C_FIELD(&target_02205730, const Copy2 *, 0x0), 1U, outgoing_0, outgoing_4);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

void OpenTransferPromptTransitionAlt_021f1b44(void *arg0) {
    extern void SetTransferPromptCallback();
    extern void ConfigureTransferTransition();
    M2C_UNK outgoing_4;
    s32 outgoing_0;

    outgoing_0 = 1;
    outgoing_4 = 1;
    ConfigureTransferTransition(arg0, M2C_FIELD(&target_02205548, const Copy2 *, 0x0), 1U, outgoing_0, outgoing_4);
    SetTransferPromptCallback(arg0, 0, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
}

