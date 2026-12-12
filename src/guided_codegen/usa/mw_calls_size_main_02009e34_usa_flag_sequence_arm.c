/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetWidgetListFlags main_02009e34_usa_flag_sequence
#define NNS_G2dEntryOamManExOam target_020892c4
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


 NNS_G2dEntryOamManExOam();
extern M2C_UNK target_021a0ba8;
extern M2C_UNK target_021a2708;

void ResetWidgetListFlags(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0) = -1;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0xC) = 0x1000;
    M2C_FIELD(arg0, s32 *, 0x10) = 0x1000;
    M2C_FIELD(arg0, s16 *, 0x14) = 0;
    M2C_FIELD(arg0, s8 *, 0x16) = 0;
    M2C_FIELD(arg0, u8 *, 0x17) &= ~1;
    M2C_FIELD(arg0, u8 *, 0x17) |= 2;
    M2C_FIELD(arg0, u16 *, 0x9C) = (u16) (M2C_FIELD(arg0, u16 *, 0x9C) & ~0x3FF);
    M2C_FIELD(arg0, u16 *, 0x9C) = (u16) (M2C_FIELD(arg0, u16 *, 0x9C) & ~0xC00);
    M2C_FIELD(arg0, u16 *, 0x9C) = (u16) (M2C_FIELD(arg0, u16 *, 0x9C) & ~0xF000);
    M2C_FIELD(arg0, u16 *, 0x9E) = (u16) (M2C_FIELD(arg0, u16 *, 0x9E) & ~3);
    M2C_FIELD(arg0, u16 *, 0x9E) = (u16) (M2C_FIELD(arg0, u16 *, 0x9E) & ~0xC);
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s16 *, 0x78) = -1;
    M2C_FIELD(arg0, s8 *, 0xA0) = 0;
}
