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
extern s32 target_020c2ec0;
extern s32 target_020c2f08;
extern s32 target_020c2f18;
extern s32 target_021a1738;
s32 target_01ff863c(void *, M2C_UNK *, s32, s32);
s32 target_0200ab24(void *);
void target_01ff82f0(void *, s32, u32);
void target_01ff8398(void *, s32);
void target_01ff8488(void *, s32, s32, s32, s32);
void target_0200136c(M2C_UNK *);
void target_02010f8c(void *, void *);
void target_02037e78(M2C_UNK *, M2C_UNK *, M2C_UNK *, s32, s32);
void target_0208bce8(M2C_UNK *, s32, void *, s32, s32);

void main_02044f90_eur_m2c_stackargs_sweep_sp2p4_natural_o2p(void *arg0) {
    s32 outgoing_0;
    s32 temp_r1;
    s32 var_r7;
    s32 var_r8;

    target_0200136c(&target_020c2ec0);
    target_02010f8c(arg0 + 0x1A8, arg0 + 0x280);
    target_02010f8c(arg0 + 0x1A8, arg0 + 0x3F0);
    target_02010f8c(arg0 + 0x1A8, arg0 + 0x560);
    target_02010f8c(arg0 + 0x560, arg0 + 0x638);
    target_02010f8c(arg0 + 0x560, arg0 + 0x7A8);
    target_02010f8c(arg0 + 0x560, arg0 + 0x918);
    target_02010f8c(arg0 + 0x560, arg0 + 0xA88);
    var_r8 = 0;
    do {
        target_02010f8c(arg0 + 0xA88, (void *) ((var_r8 * 0x170) + (s32) (arg0 + 0xB60)));
        var_r8 += 1;
    } while (var_r8 < 2);
    var_r7 = 0;
    do {
        target_02010f8c(arg0 + 0xE40, (void *) ((var_r7 * 0x170) + (s32) (arg0 + 0xF18)));
        var_r7 += 1;
    } while (var_r7 < 3);
    target_02010f8c(arg0, arg0 + 0x1A8);
    target_02010f8c(arg0, arg0 + 0xE40);
    temp_r1 = target_0200ab24(arg0 + 0x700) << 7;
    M2C_FIELD(arg0, s32 *, 0x1A0) = (s32) (temp_r1 + 0x06600000);
    M2C_FIELD(arg0, s32 *, 0x1A4) = (s32) (temp_r1 + 0x06400000);
    target_01ff82f0(arg0 + 0xD8, 0x18, 4U);
    target_01ff8398(arg0 + 0xD8, 0);
    outgoing_0 = 0xC00;
    target_01ff8488(arg0 + 0xD8, 0, M2C_FIELD(arg0, s32 *, 0x1A4), 0, outgoing_0);
    target_01ff82f0(arg0 + 0x100, 0x18, 4U);
    target_01ff8398(arg0 + 0x100, 0);
    target_01ff863c(arg0 + 0x128, &target_020c2f08, 0, 0);
    target_01ff863c(arg0 + 0x150, &target_020c2f18, 0, 0);
    outgoing_0 = 4;
    target_0208bce8(arg0 + 0x178, M2C_FIELD(arg0, s32 *, 0x1A0), (void *)0x18, 4, outgoing_0);
    outgoing_0 = 1;
    target_02037e78(arg0 + 0x190, arg0 + 0x178, &target_021a1738, 0, outgoing_0);
}

