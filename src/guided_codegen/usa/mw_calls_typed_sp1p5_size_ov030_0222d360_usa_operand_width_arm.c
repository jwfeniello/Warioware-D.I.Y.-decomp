/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DisplaySetupRow target_0222d038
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
extern M2C_UNK target_0224e94e;
extern M2C_UNK target_0224e950;
extern M2C_UNK target_0224f004;
extern s32 target_0222b3a8();
extern s32 target_0222c69c();
extern s32 target_0222c720();
extern s32 target_0222c7a4();
extern s32 target_0222c828();
extern s32 target_0222ce50();
extern s32 DisplaySetupRow();
extern s32 target_0222d510();
extern s32 target_0222d580();
extern s32 target_0222d5f0();
extern s32 target_0223d1e0();
extern s32 target_02242408();
extern s32 target_02242540();
extern s32 target_02242630();
extern s32 target_02242718();
extern s32 target_0224349c();
extern s32 target_02243d7c();
extern s32 target_02244c20();
extern u16 target_0224e610;
extern u16 target_0224e614;
extern u16 target_0224e628;
extern u16 target_0224e638;
extern u16 target_0224e648;
extern u16 target_0224e658;
extern u16 target_0224e8d4;
extern u16 target_0224e8dc;
extern u16 target_0224e8e0;
extern u16 target_0224e8fc;
extern u16 target_0224e904;
extern u16 target_0224e926;
extern void *target_022556bc;
extern void *target_022556c0;

void ov030_0222d360_usa_operand_width(void) {
    s32 temp_ip;
    s32 var_r4;

    if ((s32) M2C_FIELD(target_022556c0, s8 *, 0x63) <= 0xB) {
        var_r4 = 0x44;
    } else {
        var_r4 = 0x45;
    }
    target_02242718(0, var_r4, (void *) target_02242408(M2C_FIELD(target_022556c0, u32 *, 0x58), 0U));
    target_02242630((void *) M2C_FIELD(target_022556c0, u32 *, 0x58), -1, 2);
    temp_ip = M2C_FIELD(target_022556c0, s8 *, 0x63) * 4;
    target_02242540((void *) M2C_FIELD(target_022556c0, u32 *, 0x58), -1, (s32) *(u16 *)((u8 *)&target_0224e94e + temp_ip), (s32) *(u16 *)((u8 *)&target_0224e950 + temp_ip));
}
