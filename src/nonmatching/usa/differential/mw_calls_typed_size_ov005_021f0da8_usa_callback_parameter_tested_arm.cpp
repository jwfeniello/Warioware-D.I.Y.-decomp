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

class CallbackOwner;
typedef void (CallbackOwner::*Callback)();
extern "C" M2C_UNK target_020c94f4;
extern "C" M2C_UNK target_021a2760;
extern "C" M2C_UNK target_02204fa0;
extern "C" M2C_UNK target_02205238;
extern "C" M2C_UNK target_02205fa0;
extern "C" s32 target_01ff87cc(...);
extern "C" s32 target_0200aa2c(...);
extern "C" s32 target_0200c084(...);
extern "C" s32 target_0200c250(...);
extern "C" s32 target_0200c3cc(...);
extern "C" s32 target_0200ea20(...);
extern "C" s32 target_0209561c(...);
extern "C" s32 target_021debec(...);
extern "C" s32 target_021ef884(...);
extern "C" s32 target_021efa54(...);
extern "C" s32 target_021efb34(...);
extern "C" s32 target_021efb78(...);
extern "C" s32 target_021efbbc(...);
extern "C" s32 target_021efc30(...);
extern "C" s32 target_021efc68(...);
extern "C" s32 target_021f0774(...);
extern "C" s32 target_021f08d0(...);
extern "C" s32 target_021f1550(...);
extern "C" s32 target_021f15b0(...);
extern "C" s32 target_021f15f4(...);
extern "C" s32 target_021f46a4(...);
extern "C" s32 target_021fa5b0(...);
extern "C" s32 target_021fa784(...);
extern "C" s32 target_021fc004(...);
extern "C" s32 target_0220185c(...);
extern "C" s32 target_0220193c(...);
extern "C" s32 target_02201974(...);
extern "C" s32 target_02201b00(...);
extern "C" s32 target_02201b00_a1708475321(...);
extern "C" s32 target_02201bec(...);
extern "C" s32 target_022025a8(...);
extern "C" s32 target_02202a90(...);
extern "C" void *target_021a2b90;

extern "C" void ov005_021f0da8_usa_callback_parameter(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 outgoing_4;
    s32 outgoing_0;
    s8 sp58;
    s8 sp18;
    s32 sp14;
    u32 sp10;
    s32 spC;
    s32 sp8;
    s32 temp_r0;
    s32 temp_r2;
    s32 var_r2;
    s32 var_r6;
    s32 var_r7;
    s32 var_r7_2;
    s32 var_r7_3;
    s32 var_r8;
    s32 var_r9;
    u32 temp_r2_2;
    void *temp_r8;

    if (arg3 == 0) {
        var_r6 = 0;
        if ((arg1 != 0) && (arg2 != 0)) {
            var_r6 = 1;
        }
        var_r7 = 0;
        if ((arg1 == 0) && (arg2 == 0)) {
            var_r7 = 1;
        }
        if (arg1 != 0) {
            target_02201bec(arg0, 1, 1);
            spC = M2C_FIELD(&target_02205fa0, s32 *, 0x2B4) - 0x70;
            sp8 = M2C_FIELD(&target_02205fa0, s32 *, 0x2B0);
            target_021fc004(arg0, 1, M2C_FIELD(&sp8, s32 *, 0), M2C_FIELD(&sp8, s32 *, 4));
            target_0220193c((s32) arg0);
            M2C_FIELD(arg0, s32 *, 0x28DCC) = (s32) M2C_FIELD(&target_02204fa0, s32 *, 0x2D8);
            M2C_FIELD(arg0, s32 *, 0x28DD0) = (s32) M2C_FIELD(&target_02204fa0, s32 *, 0x2DC);
            target_0220185c((s32) arg0, 0xF, 1, 0);
            M2C_FIELD(arg0, s32 *, 0x28DE4) = (s32) M2C_FIELD(&target_02204fa0, s32 *, 0x810);
            M2C_FIELD(arg0, s32 *, 0x28DE8) = (s32) M2C_FIELD(&target_02204fa0, s32 *, 0x814);
            target_0220185c((s32) arg0, 0x12, 1, 0);
            target_0220185c((s32) arg0, 0xF, 1, 1);
            if (arg2 != 0) {
                M2C_FIELD(arg0, s32 *, 0x25F0) = 0;
                target_02202a90(arg0, 0, 1);
                temp_r8 = ((u8 *)target_021a2b90) + 0xF64;
                target_0209561c((u32) (((u8 *)temp_r8) + 0x7C54), 0, 0x64U);
                target_0209561c((u32) (((u8 *)temp_r8) + 0xE948), 0, 0x1EU);
                target_0209561c((u32) (((u8 *)temp_r8) + 0x14B64), 0, 0x60U);
                target_0209561c((u32) (((u8 *)temp_r8) + 0x7CB8), 0, 0x64U);
                target_0209561c((u32) (((u8 *)temp_r8) + 0xE966), 0, 0x1EU);
                target_0209561c((u32) (((u8 *)temp_r8) + 0x14BC4), 0, 0x60U);
            }
            target_021f1550(arg0, 1);
            target_021fa5b0(arg0, 1);
            target_021fa784(arg0, 0xEU);
            M2C_FIELD(&target_020c94f4, s32 *, 0xC8) = -0x20;
            M2C_FIELD(&target_020c94f4, s32 *, 0xC4) = 0;
        }
        if (var_r7 != 0) {
            M2C_FIELD(&target_020c94f4, s32 *, 0xC8) = 0;
            M2C_FIELD(&target_020c94f4, s32 *, 0xD0) = 0;
        }
        if ((var_r6 == 0) && (var_r7 == 0)) {

        } else {
            target_021ef884(arg0, arg1, arg2);
        }
        target_0200ea20(((u8 *)arg0) + 0x6BEC, var_r7);
        target_0200ea20(((u8 *)arg0) + 0x6CC4, var_r7);
        target_0200ea20(((u8 *)arg0) + 0x6D9C, var_r7);
        target_021f46a4((s32) arg0);
        if (arg1 != 0) {
            target_022025a8((s32) arg0, 8);
            target_0200ea20(((u8 *)arg0) + 0x11AF4, 1);
            target_0200ea20(((u8 *)arg0) + 0x11BCC, 1);
            target_0200ea20(((u8 *)arg0) + 0x11BCC + 0x170, 1);
            target_0200ea20(((u8 *)arg0) + 0x1810C, target_021f0774(arg0));
            M2C_FIELD(arg0, s16 *, 0x18120) = 0xDD;
            M2C_FIELD(arg0, s16 *, 0x18122) = 0x98;
            target_0200aa2c(((u8 *)arg0) + 0x181D4, 0x61);
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x28C14), M2C_UNK (**)(void *, M2C_UNK), 4)(((u8 *)arg0) + 0x28C00, 0);
            var_r7_2 = -1;
            if (M2C_FIELD(target_021a2b90, u8 *, 0x1041) != 0) {
                var_r7_2 = 0x700AB;
            } else if (target_021efa54() != 0) {
                var_r7_2 = 0x700AB;
            } else if (target_021efb78(arg0) != 0) {
                var_r7_2 = 0x700AA;
            } else if (target_021efbbc(arg0) != 0) {
                var_r7_2 = 0x700AC;
                temp_r2 = target_021efc68((s32) arg0);
                outgoing_0 = 0;
                outgoing_4 = 0;
                target_021debec(&sp18, 0x40, (u32) temp_r2, 2, outgoing_0, outgoing_4);
                target_0200c250((u32) (((u8 *)arg0) + 0x28CC8), 0U, (u32) &sp18);
            } else if (target_021efb34((s32) arg0) != 0) {
                sp14 = 0;
                sp10 = 0;
                var_r7_2 = 0x700AD;
                target_021efc30((s32 *) arg0, &sp14);
                outgoing_0 = 0;
                outgoing_4 = 0;
                target_021debec(&sp18, 0x40, (u32) sp14, 2, outgoing_0, outgoing_4);
                outgoing_0 = 0;
                outgoing_4 = 0;
                target_021debec(&sp58, 0x40, sp10, 2, outgoing_0, outgoing_4);
                target_0200c250((u32) (((u8 *)arg0) + 0x28CC8), 0U, (u32) &sp18);
                target_0200c250((u32) (((u8 *)arg0) + 0x28CC8), 1U, (u32) &sp58);
            }
            if (var_r7_2 >= 0) {
                target_0200c084(((u8 *)arg0) + 0x28CC8, (s8 *) target_0200c3cc((s32) &target_021a2760, var_r7_2));
                outgoing_0 = 0x10;
                outgoing_4 = 1;
                target_02201974(arg0, M2C_FIELD(arg0, s32 **, 0x28CCC), 0x80, 0x3C, outgoing_0, (u8) outgoing_4);
            }
            if ((s32) M2C_FIELD(target_021a2b90, s32 *, 0x1BC4) <= 0) {
                var_r7_3 = 0x700A6;
            } else {
                var_r7_3 = 0x700A5;
                temp_r2_2 = target_021f08d0((s32) arg0);
                outgoing_0 = 0;
                outgoing_4 = 1;
                target_021debec(&sp18, 0x40, temp_r2_2, 2, outgoing_0, outgoing_4);
                target_0200c250((u32) (((u8 *)arg0) + 0x28CC8), 0U, (u32) &sp18);
            }
            if (var_r7_3 >= 0) {
                var_r8 = 0x80;
                var_r9 = 0x10;
                if (target_021f0774(arg0) != 0) {
                    var_r8 = 0xBF;
                    var_r9 = 0x20;
                }
                target_0200c084(((u8 *)arg0) + 0x28CC8, (s8 *) target_0200c3cc((s32) &target_021a2760, var_r7_3));
                outgoing_0 = var_r9;
                outgoing_4 = 1;
                target_02201974(arg0, M2C_FIELD(arg0, s32 **, 0x28CCC), var_r8, 0x72, outgoing_0, (u8) outgoing_4);
            }
            target_01ff87cc(((u8 *)arg0) + 0x28BD8, 0x16, 0x20);
        }
        target_021f15b0(arg0);
        if (arg1 != 0) {
            temp_r0 = M2C_FIELD(arg0, s32 *, 0x25F0);
            var_r2 = 0;
            if ((temp_r0 != 0) && (temp_r0 == 1)) {
                var_r2 = 1;
            }
            target_02201b00_a1708475321(arg0, (void *) ((var_r2 * 0x170) + (s32) (((u8 *)arg0) + 0x11BCC)), M2C_FIELD(&target_02205238, const Callback *, 0x0));
            target_021f15f4(arg0);
        }
    }
}

