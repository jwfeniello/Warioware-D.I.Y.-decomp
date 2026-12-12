/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define HandleCalendarButtonAnimation ov003_021df18c_usa_arithmetic
#define SetEntryAnimation target_02011960
#define PlaySoundEffect target_02005ba4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define DrawCalendarMessages target_021df3c0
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


M2C_UNK PlaySoundEffect();
M2C_UNK MoveWidgetToAbsolutePositionAlt();
M2C_UNK SetEntryAnimation();
extern s32 target_021a2cbc;
void DrawCalendarMessages();

void HandleCalendarButtonAnimation(void *arg0, void *arg1) {
    s32 temp_r1;
    s32 temp_r8;
    s32 var_r9;
    u8 temp_r3;

    temp_r3 = M2C_FIELD(arg1, u8 *, 0xBC);
    if (target_021a2cbc == temp_r3) {
        return;
    }
    target_021a2cbc = (s32) temp_r3;
    PlaySoundEffect(arg0 + 0x120, 0xE);
    MoveWidgetToAbsolutePositionAlt(arg0 + 0x2E50, M2C_FIELD(arg1, s16 *, 0x14), M2C_FIELD(arg1, s16 *, 0x16), 8, 4);
    SetEntryAnimation(arg0 + 0x2E50, target_021a2cbc, 0);
    var_r9 = 0;
    do {
        temp_r1 = var_r9 + 3;
        if (var_r9 == target_021a2cbc) {
            SetEntryAnimation((void *) ((temp_r1 * 0x170) + (arg0 + 0x25B0)), 0, 1);
        } else {
            SetEntryAnimation((void *) ((temp_r1 * 0x170) + (arg0 + 0x25B0)), 0, 0);
        }
        var_r9 += 1;
    } while (var_r9 < 3);
    DrawCalendarMessages(arg0);
}

