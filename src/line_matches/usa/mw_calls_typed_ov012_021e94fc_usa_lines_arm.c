/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateObjectCapacityAnimation ov012_021e94fc_usa_lines
#define SetAnimationActive target_0200ee2c
#define SetEntryAnimation target_02011960
#define GetObjectAnimationCapacity target_02031200
#define GetFreeObjectTileCount target_0203135c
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


M2C_UNK SetAnimationActive();
M2C_UNK SetEntryAnimation();
extern M2C_UNK target_021b5d24;
extern M2C_UNK target_021cad24;
extern s32 target_021a2c98;
s32 GetObjectAnimationCapacity();
s32 GetFreeObjectTileCount();

void UpdateObjectCapacityAnimation(s32 arg0) {
    M2C_UNK var_r1;
    s32 temp_r4;
    s32 var_r2;
    s32 var_r5;
    s32 var_r6;

    temp_r4 = GetFreeObjectTileCount(&target_021b5d24);
    var_r5 = 0;
    var_r6 = 0;
    do {
        if (M2C_FIELD((arg0 + var_r6), u8 *, 0x1E828) != 0) {
            var_r5 += GetObjectAnimationCapacity(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), target_021a2c98, var_r6);
        }
        var_r6 += 1;
    } while (var_r6 < 4);
    if (var_r5 > 0) {
        var_r1 = 1;
    } else {
        var_r1 = 0;
    }
    SetAnimationActive(arg0 + 0x8CE4, var_r1);
    if (var_r5 == 0) {
        return;
    }
    if (temp_r4 >= var_r5) {
        var_r2 = 0;
    } else {
        var_r2 = 2;
    }
    SetEntryAnimation(arg0 + 0x8CE4, 0, var_r2);
}

