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


M2C_UNK target_0200ea20();
M2C_UNK target_02011cc8();
M2C_UNK target_02037bd4();
M2C_UNK target_02039864();
M2C_UNK target_021e01e4();
M2C_UNK target_021e9fbc();
M2C_UNK target_021eb444();
M2C_UNK target_021eb4fc();
extern M2C_UNK target_020c94f4;
extern s32 target_021e48b0();

void ov018_021e50c4_usa_game_expression(void *arg0, void *arg1) {
    struct StatusBit { unsigned char enabled:1; };
    unsigned char temp_r3;
    s32 var_r1;

    target_02011cc8(arg0 + 0x25EC, M2C_FIELD(arg0, s16 *, 0x2B748));
    target_021e48b0(arg0);
    target_021e9fbc(arg0);
    target_02039864(arg0);
    M2C_FIELD(arg0, s32 *, 0x2B744) = 0;
    target_02037bd4(arg0, arg1, 0U, 1, 0);
    M2C_FIELD(arg0, u8 *, 0x2618) = (u8) ((M2C_FIELD(arg0, u8 *, 0x2618) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0x2CD0) = (u8) (M2C_FIELD(arg0, u8 *, 0x2CD0) & ~1);
    if (M2C_FIELD(arg0, u8 *, 0x2B779) == 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    M2C_FIELD(arg0, u8 *, 0x32E8) = (u8) ((M2C_FIELD(arg0, u8 *, 0x32E8) & ~1) | (var_r1 & 1));
    M2C_FIELD(arg0, u8 *, 0x3458) = (u8) (M2C_FIELD(arg0, u8 *, 0x3458) & ~1);
    M2C_FIELD(arg0, u8 *, 0x3A18) = (u8) ((M2C_FIELD(arg0, u8 *, 0x3A18) & ~1) | 1);
    M2C_FIELD(arg0, u8 *, 0x3B88) = (u8) ((M2C_FIELD(arg0, u8 *, 0x3B88) & ~1) | 1);
    target_0200ea20(arg0 + 0x2B30, 1);
    temp_r3 = ((struct StatusBit *)((u8 *)arg0 + 0x4b98))->enabled;
    ((struct StatusBit *)((u8 *)arg0 + 0x35C8))->enabled = temp_r3;
    ((struct StatusBit *)((u8 *)arg0 + 0x3738))->enabled = temp_r3;
    ((struct StatusBit *)((u8 *)arg0 + 0x38A8))->enabled = temp_r3;
    target_021eb4fc(arg0);
    M2C_FIELD(&target_020c94f4, s32 *, 0x1FC) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x200) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x204) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x208) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x20C) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x210) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x214) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x218) = 0;
    M2C_FIELD(arg0, s32 *, 0x2B774) = 0;
    target_021e01e4(arg0);
    target_021eb444(arg0);
}

