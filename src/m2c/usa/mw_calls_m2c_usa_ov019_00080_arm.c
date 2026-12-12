/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetEditorScrollFromControlOffset ov019_021e9f94_usa_m2c
#define SetEditorScrollToControlWithRowOffset ov019_021eb220_usa_m2c
#define ClampInt_021ea514 ov019_021ea514_usa_m2c
#define SetEditorScrollToControlPosition ov019_021eb174_usa_m2c
#define GetAbsoluteX target_0200eed4
#define GetAbsoluteY target_0200eeec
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


extern M2C_UNK target_020c94f4;
s16 GetAbsoluteX();
s16 GetAbsoluteY();

void SetEditorScrollFromControlOffset(void *arg0, void *arg1) {
    M2C_FIELD(&target_020c94f4, s32 *, 0xB4) = (s32) (0 - (M2C_FIELD(arg1, s16 *, 0x14) + M2C_FIELD(arg1, s16 *, 0x38)));
    M2C_FIELD(&target_020c94f4, s32 *, 0xB8) = (s32) (0 - (M2C_FIELD(arg1, s16 *, 0x16) + M2C_FIELD(arg1, s16 *, 0x3A)));
    M2C_FIELD(&target_020c94f4, s32 *, 0xCC) = (s32) (0 - (M2C_FIELD(arg1, s16 *, 0x14) + M2C_FIELD(arg1, s16 *, 0x38)));
    M2C_FIELD(&target_020c94f4, s32 *, 0xD0) = (s32) (0 - (M2C_FIELD(arg1, s16 *, 0x16) + M2C_FIELD(arg1, s16 *, 0x3A)));
    M2C_FIELD(arg0, s16 *, 0x1277C) = (s16) (M2C_FIELD(arg1, s16 *, 0x14) + M2C_FIELD(arg1, s16 *, 0x38));
    M2C_FIELD(arg0, s16 *, 0x11C94) = (s16) (M2C_FIELD(arg1, s16 *, 0x14) + M2C_FIELD(arg1, s16 *, 0x38));
    M2C_FIELD(arg0, s16 *, 0x1277E) = 0;
    M2C_FIELD(arg0, s16 *, 0x11C96) = 0;
}

void SetEditorScrollToControlWithRowOffset(void *arg0, void *arg1) {
    M2C_FIELD(&target_020c94f4, s32 *, 0xB4) = (s32) (0 - GetAbsoluteX(arg1));
    M2C_FIELD(&target_020c94f4, s32 *, 0xB8) = (s32) (0 - (GetAbsoluteY(arg1) + (s16) (M2C_FIELD(arg0, s32 *, 0x2B85C) * 8)));
    M2C_FIELD(&target_020c94f4, s32 *, 0xCC) = (s32) (0 - GetAbsoluteX(arg1));
    M2C_FIELD(&target_020c94f4, s32 *, 0xD0) = (s32) (0 - (GetAbsoluteY(arg1) + (s16) (M2C_FIELD(arg0, s32 *, 0x2B85C) * 8)));
    M2C_FIELD(arg0, s16 *, 0x1277C) = GetAbsoluteX(arg1);
    M2C_FIELD(arg0, s16 *, 0x1277E) = (s16) (GetAbsoluteY(arg1) + (s16) (M2C_FIELD(arg0, s32 *, 0x2B85C) * 8));
    M2C_FIELD(arg0, s16 *, 0x11C94) = GetAbsoluteX(arg1);
    M2C_FIELD(arg0, s16 *, 0x11C96) = (s16) (GetAbsoluteY(arg1) + (s16) (M2C_FIELD(arg0, s32 *, 0x2B85C) * 8));
}

void ClampInt_021ea514(s32 *arg0, s32 arg1, s32 arg2) {
    if ((s32) *arg0 < arg1) {
        *arg0 = arg1;
    }
    if ((s32) *arg0 > arg2) {
        *arg0 = arg2;
    }
}

void SetEditorScrollToControlPosition(void *arg0, void *arg1) {
    M2C_FIELD(&target_020c94f4, s32 *, 0xB4) = (s32) (0 - GetAbsoluteX(arg1));
    M2C_FIELD(&target_020c94f4, s32 *, 0xB8) = (s32) (0 - GetAbsoluteY(arg1));
    M2C_FIELD(&target_020c94f4, s32 *, 0xCC) = (s32) (0 - GetAbsoluteX(arg1));
    M2C_FIELD(&target_020c94f4, s32 *, 0xD0) = (s32) (0 - GetAbsoluteY(arg1));
    M2C_FIELD(arg0, s16 *, 0x1277C) = GetAbsoluteX(arg1);
    M2C_FIELD(arg0, s16 *, 0x1277E) = GetAbsoluteY(arg1);
    M2C_FIELD(arg0, s16 *, 0x11C94) = GetAbsoluteX(arg1);
    M2C_FIELD(arg0, s16 *, 0x11C96) = GetAbsoluteY(arg1);
}

