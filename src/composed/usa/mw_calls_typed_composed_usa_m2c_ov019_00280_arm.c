/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetEditorModePanel ov019_022059e8_usa_m2c_composed
#define ReadRuleBits target_0202d690
#define ClampUnsigned_021e389c target_021e389c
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

typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
s32 ReadRuleBits();
s32 ClampUnsigned_021e389c();

void * GetEditorModePanel(void *arg0) {
    u32 temp_r0;
    void *var_r0;

    temp_r0 = M2C_FIELD(arg0, u32 *, 0x2B730);
    switch (temp_r0) {
    case 0x0:
    case 0x3:
        return arg0 + 0x18070;
    case 0x4:
        return arg0 + 0x1B518;
    case 0x5:
        return arg0 + 0x17868;
    case 0x6:
        return arg0 + 0x17868;
    case 0x7:
        return arg0 + 0x17868;
    case 0x8:
        return arg0 + 0x1EDE8;
    case 0x9:
        return arg0 + 0x1F540;
    case 0xA:
        return arg0 + 0xA9F8;
    case 0xB:
        return arg0 + 0x1EDE8;
    case 0xC:
        return arg0 + 0x215A0;
    case 0xD:
        return arg0 + 0x15438;
    case 0xE:
        return arg0 + 0x167C0;
    case 0xF:
        return arg0 + 0x17868;
    case 0x10:
        return arg0 + 0x17868;
    case 0x11:
        if (ClampUnsigned_021e389c(ReadRuleBits(arg0 + 0x2B770 + (M2C_FIELD(arg0, s32 *, 0x2B7E8) * 8), 4, 8), 0, 1) == 0) {
            var_r0 = arg0 + 0x1C450;
        } else {
            var_r0 = arg0 + 0x1D460;
        }
        return var_r0;
    case 0x12:
        return arg0 + 0x17868;
    case 0x13:
        return arg0 + 0x17868;
    case 0x14:
        return arg0 + 0x17868;
    case 0x15:
        return arg0 + 0xA9F8;
    case 0x16:
        return arg0 + 0x1F540;
    case 0x17:
        return arg0 + 0xA9F8;
    case 0x18:
        return arg0 + 0x17868;
    case 0x19:
        return arg0 + 0x17868;
    case 0x1A:
        return arg0 + 0x18070;
    case 0x1B:
        return arg0 + 0x167C0;
    case 0x1C:
        return arg0 + 0x215A0;
    case 0x1E:
        return arg0 + 0x167C0;
    case 0x1F:
        return arg0 + 0x167C0;
    case 0x20:
        return arg0 + 0x17868;
    case 0x21:
        return arg0 + 0x17868;
    case 0x22:
        return arg0 + 0x1EDE8;
    case 0x23:
        return arg0 + 0xA9F8;
    case 0x24:
        return arg0 + 0x1EDE8;
    case 0x25:
        return arg0 + 0x17868;
    case 0x26:
        return arg0 + 0x1EDE8;
    case 0x27:
        return arg0 + 0x1F788;
    case 0x28:
        return arg0 + 0x20948;
    case 0x29:
        return arg0 + 0x17868;
    case 0x2A:
        return arg0 + 0x17868;
    case 0x2B:
        return arg0 + 0x17868;
    case 0x2C:
        return arg0 + 0x1EDE8;
    case 0x2D:
        return arg0 + 0x1F540;
    case 0x2E:
        return arg0 + 0xA9F8;
    case 0x2F:
        return arg0 + 0x1EDE8;
    case 0x30:
        return arg0 + 0xA9F8;
    case 0x31:
        return arg0 + 0x167C0;
    case 0x32:
        return arg0 + 0x17868;
    case 0x33:
        return arg0 + 0x1F540;
    case 0x34:
        return arg0 + 0x20948;
    case 0x35:
        return arg0 + 0xA9F8;
    case 0x36:
        return arg0 + 0x1EDE8;
    case 0x37:
        return arg0 + 0x20948;
    case 0x38:
        return arg0 + 0x17868;
    case 0x39:
        return arg0 + 0x17868;
    case 0x3A:
        return arg0 + 0x18070;
    case 0x3B:
        return arg0 + 0x1B518;
    case 0x3C:
        return arg0 + 0x167C0;
    case 0x3D:
        return arg0 + 0x167C0;
    case 0x3E:
        return arg0 + 0x167C0;
    case 0x3F:
        return arg0 + 0x215A0;
    case 0x41:
        return arg0 + 0x15438;
    case 0x42:
        return arg0 + 0xA9F8;
    case 0x43:
        return arg0 + 0x17868;
    case 0x44:
        return arg0 + 0x215A0;
    default:
    case 0x1:
    case 0x2:
    case 0x1D:
    case 0x40:
        return NULL;
    }
}

