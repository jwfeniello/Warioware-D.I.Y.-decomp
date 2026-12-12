/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowProfileSettingsEntry ov006_021e0f88_usa_recovered_types
#define SetSoundModeBySetting target_020060b8
#define SetControlVisibility target_0200ea20
#define MoveSpriteToObjectPos target_0200f144
#define SetEntryAnimation target_02011960
#define SetMenuMessageTextExpanded target_02043ae4
#define GetMessageString target_0200c3cc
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


M2C_UNK SetSoundModeBySetting();
M2C_UNK SetControlVisibility();
M2C_UNK MoveSpriteToObjectPos();
M2C_UNK SetEntryAnimation();
M2C_UNK SetMenuMessageTextExpanded();
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a2760;
s32 GetMessageString();

void ShowProfileSettingsEntry(void *arg0, s32 arg1) {
    s32 temp_r0;
    s32 var_r1;
    s32 var_r2;
    s32 var_r8;

    var_r8 = 0;
    do {
        temp_r0 = (var_r8 * 0x170) + (arg0 + 0x3A60);
        if (arg1 == var_r8) {
            var_r1 = 1;
        } else {
            var_r1 = 0;
        }
        M2C_FIELD(temp_r0, u8 *, 0x20) = ((M2C_FIELD(temp_r0, u8 *, 0x20) & ~0x80) | (((u32)var_r1 << 31) >> 24));
        if (arg1 == var_r8) {
            var_r2 = 1;
        } else {
            var_r2 = 0;
        }
        SetEntryAnimation(temp_r0, 0, var_r2);
        var_r8 += 1;
    } while (var_r8 <= 1);
    M2C_FIELD(arg0, s32 *, 0x11BE8) = arg1;
    SetSoundModeBySetting(&target_020ca010, arg1);
    SetMenuMessageTextExpanded(arg0 + 0x23E8, GetMessageString(&target_021a2760, M2C_FIELD(arg0, s32 *, 0x11BE8) + 0x180009));
    SetControlVisibility(arg0 + 0x3D40, 1);
    MoveSpriteToObjectPos(arg0 + 0x3D40, (M2C_FIELD(arg0, s32 *, 0x11BE8) * 0x170) + (s32) (arg0 + 0x3A60), 8, 4);
}
