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
extern M2C_UNK target_020c94a8;
s32  target_02003274_a3(s32, s32, s32);
s32  target_02003314_a1(s32);
s32  target_02003314_a2(s32, s32);
s32  target_020033c8_a1(s32);
s32 target_02002efc(u32, s32 *, s32, s32);
s32 target_02003054_a2344212220(s32);
s32 target_020030a0_a2485757849(s32, s32);
s32 target_020030b4_a2344212220(s32);
s32 target_020030e8_a2344212220(s32);
s32 target_02003274(s32);
s32 target_02003314(void);
s32 target_02003418(u32);
s32 target_02003474(s32, s32, s32, s32);

s32 main_0200355c_usa_recovered_types(s32 *arg0, u32 arg1, u32 arg2, s32 arg3) {
    s32 *var_r9;
    s32 temp_r0;
    s32 temp_r1;
    s32 temp_r1_2;
    s32 temp_r1_3;
    s32 temp_r1_4;
    s32 var_r5;
    s32 var_r6;
    u32 var_r8;

    var_r8 = arg2;
    var_r9 = arg0;
    if (target_02003474((s32) arg1, (s32) var_r8, arg3, 0x800) == 0) {
        return 0;
    }
    var_r5 = M2C_FIELD(&target_020c94a8, s32 *, 4) + arg1;
    if (target_020033c8_a1(var_r5) == 0) {
        M2C_FIELD(&target_020c94a8, s32 *, 0x38) = 0;
        return 0;
    }
    M2C_FIELD(&target_020c94a8, s32 *, 0x38) = 0;
loop_5:
    temp_r1 = M2C_FIELD(&target_020c94a8, s32 *, 0x38) + 0x10;
    M2C_FIELD(&target_020c94a8, s32 *, 0x38) = temp_r1;
    if (target_020030a0_a2485757849(M2C_FIELD(&target_020c94a8, s32 *, 0x44), temp_r1) == 0) {
        target_02003314();
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x87;
        return 0;
    }
    if (target_02003274(-1) == 0) {
        target_02003314();
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x84;
        return 0;
    }
    if (!(M2C_FIELD(&target_020c94a8, s32 *, 0x30) & 0x10)) {
        temp_r0 = M2C_FIELD(&target_020c94a8, s32 *, 0x38) + 1;
        M2C_FIELD(&target_020c94a8, s32 *, 0x38) = temp_r0;
        target_02003314_a1(temp_r0);
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x8B;
        return 0;
    }
var_r6 = 3;
while (var_r6 != 0) {
    if (target_02002efc((u32) var_r5, var_r9, arg3, M2C_FIELD(&target_020c94a8, s32 *, 0x44)) == 0) {
        target_02003314();
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x89;
        return 0;
    }
    if (target_02003274(-1) == 0) {
        temp_r1_2 = M2C_FIELD(&target_020c94a8, s32 *, 0x38) + 1;
        M2C_FIELD(&target_020c94a8, s32 *, 0x38) = temp_r1_2;
        target_02003314_a2((s32) &target_020c94a8, temp_r1_2);
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x84;
        return 0;
    }
    if (target_02003054_a2344212220(M2C_FIELD(&target_020c94a8, s32 *, 0x44)) != 1) {
        target_02003314();
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x8C;
        return 0;
    }
    if (target_02003274(-1) == 0) {
        temp_r1_3 = M2C_FIELD(&target_020c94a8, s32 *, 0x38) + 2;
        M2C_FIELD(&target_020c94a8, s32 *, 0x38) = temp_r1_3;
        target_02003314_a2((s32) &target_020c94a8, temp_r1_3);
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x84;
        return 0;
    }
if (!(M2C_FIELD(&target_020c94a8, s32 *, 0x30) & 1)) break;
var_r6--;
}

    if (var_r6 == 0) {
        temp_r1_4 = M2C_FIELD(&target_020c94a8, s32 *, 0x38) + 1;
        M2C_FIELD(&target_020c94a8, s32 *, 0x38) = temp_r1_4;
        target_02003314_a2((s32) &target_020c94a8, temp_r1_4);
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x8C;
        return 0;
    }
    var_r8 -= 0x800;
    if (var_r8 != 0) {
        var_r5 += 0x800;
        if (!(var_r5 & 0x1FFFF) && (target_02003418((u32) var_r5) == 0)) {
            M2C_FIELD(&target_020c94a8, s32 *, 0x38) = (s32) (M2C_FIELD(&target_020c94a8, s32 *, 0x38) + 1);
            return 0;
        }
        var_r9 = (void *)((u8 *)var_r9 + 0x800);
        goto loop_5;
    }
    if (target_020030e8_a2344212220(M2C_FIELD(&target_020c94a8, s32 *, 0x44)) == 0) {
        M2C_FIELD(&target_020c94a8, s32 *, 0x38) = 0;
        target_02003314_a2((s32) &target_020c94a8, 0);
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x88;
        return 0;
    }
    if (target_02003274(-1) == 0) {
        M2C_FIELD(&target_020c94a8, s32 *, 0x38) = 3;
        target_02003314_a2((s32) &target_020c94a8, 3);
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x84;
        return 0;
    }
    if (M2C_FIELD(&target_020c94a8, s32 *, 0x30) & 0x10) {
        M2C_FIELD(&target_020c94a8, s32 *, 0x38) = 1;
        target_02003314_a2((s32) &target_020c94a8, 1);
        M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x88;
        return 0;
    }
    if (target_02003314() != 0) {
        M2C_FIELD(&target_020c94a8, s32 *, 0x38) = var_r5;
        return 1;
    }
    M2C_FIELD(&target_020c94a8, s32 *, 0x38) = 2;
    target_02003314_a2((s32) &target_020c94a8, 2);
    M2C_FIELD(&target_020c94a8, s32 *, 0x28) = 0x8E;
    return 0;
}
