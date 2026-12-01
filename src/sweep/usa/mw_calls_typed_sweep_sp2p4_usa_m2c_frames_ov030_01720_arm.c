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
static inline u32 ROTATE_RIGHT(u32 value, unsigned shift) {
    return (value >> (shift & 31)) | (value << ((0u - shift) & 31));
}
static inline s32 MULT_HI(s32 a, s32 b) {
    return (s32)((u64)((s64)a * b) >> 32);
}
#define CLZ(value) __clz(value)

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
M2C_UNK target_02051628();
M2C_UNK target_02076540();
M2C_UNK target_02076574();
M2C_UNK target_02215b6c();
M2C_UNK target_02222750();
M2C_UNK target_0224b108();
M2C_UNK target_0224b220();
extern M2C_UNK target_021ccdd4;
extern M2C_UNK target_021cced4;
extern M2C_UNK target_022522d4;
extern M2C_UNK target_022522f4;
extern s32 target_022568b0;
s32 target_020764d8();
s32 target_02218e24();
s32 target_0224b8b4();
s32 target_0224b8cc();

s32 ov030_0224a894_usa_m2c_sweep_sp2p4_frame_1c(M2C_UNK arg0, void *arg1) {
    struct {
        M2C_UNK sp0;
        u8 pad_4[24];
    } frame;

    s32 temp_r0;

    if (M2C_FIELD(&target_022568b0, s32 *, 4) != 0) {
        return 0x12;
    }
    if (target_02218e24(&frame.sp0) == 0) {
        target_0224b108(0xE1, &target_022522d4);
        target_02215b6c(8, target_0224b8b4(1, 4));
        return 4;
    }
    target_02051628();
    temp_r0 = target_020764d8(&target_022568b0);
    if (temp_r0 != 0) {
        target_0224b108(0xED, &target_022522f4, temp_r0);
        target_0224b220();
        return target_0224b8cc(temp_r0);
    }
    target_02076540(M2C_FIELD(&target_022568b0, s32 *, 0), &target_021ccdd4, arg0, &target_021cced4);
    target_02076574(M2C_FIELD(&target_022568b0, s32 *, 0), M2C_FIELD(arg1, s32 *, 0x1C), &frame.sp0);
    target_02222750(0);
    M2C_FIELD(&target_022568b0, s32 *, 4) = 1;
    M2C_FIELD(&target_022568b0, s32 *, 0xC) = 0;
    M2C_FIELD(&target_022568b0, s32 *, 8) = 0;
    return 0;
}

