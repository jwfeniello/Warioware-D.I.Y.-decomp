/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define memcmp target_020a8d1c
#define strcmp target_020ab570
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
M2C_UNK target_0205d9e0();
M2C_UNK target_0205da30();
M2C_UNK target_02092cfc();
M2C_UNK target_02219854();
M2C_UNK target_02244f24();
M2C_UNK target_02244f70();
M2C_UNK target_02244fa0();
M2C_UNK target_02245758();
M2C_UNK target_0224578c();
extern M2C_UNK target_02250840;
extern M2C_UNK target_02252a08;
extern s32 target_02219cb4();
extern s32 target_02219dd0();
s32 target_0205db20();
s32 target_0205dcb0();
s32 memcmp();
s32 strcmp();
s32 target_02218df8();
s32 target_022196bc();
s32 target_02219f1c();
s32 target_02244e10();
s32 target_02244e40();
s32 target_02244edc();
s32 target_02245634();
void * target_02218530();

s32 ov030_02219dd0_usa_recovered_locals(s32 arg0, s32 arg1, s32 arg2) {
    s32 spC;
    s32 sp8;
    s32 sp4;
    s32 sp0;
    s32 var_r5;
    s32 var_r6;
    s32 var_r7;
    s32 var_r8;
    s32 var_r9;
    s32 var_r11;
    s32 var_r10;
    M2C_UNK *var_r4;

    var_r11 = arg1;
    sp0 = arg0;
    sp4 = arg2;
    spC = -1;
    var_r6 = 0;
    if (var_r11 > 0) {
        var_r9 = 0;
        sp8 = sp0;
        var_r8 = sp0;
        do {
            var_r5 = target_022196bc(var_r6);
            if (var_r5 != 0) {
                var_r7 = var_r6 + 1;
                if (var_r5 == sp4) {
                    spC = var_r6;
                }
                if (var_r7 < var_r11) {
                    var_r10 = (var_r7 * 0xC) + sp0;
                    var_r4 = &target_02252a08;
                    do {
                        if (var_r5 == target_022196bc(var_r7)) {
                            if ((target_02244edc(sp8) == 2) && (target_02244edc(var_r10) == 3)) {
                                target_02245758(var_r8, var_r5);
                            }
                            if (target_02244e40(var_r10) != 0) {
                                target_02244f24(var_r8);
                                if (target_02244e10(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r9) != 0) {
                                    target_02244fa0(M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s32 *, 0x18) + var_r9, 1);
                                }
                            }
                            target_02219cb4(sp0, var_r7, var_r6);
                            M2C_FIELD(M2C_FIELD(&target_02252a08, void **, 0xC), s8 *, 0x1D) = 1;
                        }
                        var_r10 += 0xC;
                        var_r7 += 1;
                    } while (var_r7 < var_r11);
                }
            }
            var_r6 += 1;
            sp8 += 0xC;
            var_r8 += 0xC;
            var_r9 += 0xC;
        } while (var_r6 < var_r11);
    }
    return spC;
}
