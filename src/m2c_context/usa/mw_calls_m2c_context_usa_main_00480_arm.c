/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetDualScrollOffsetsFromNode main_0200fc40_usa_context
#define SetBgScrollFromWidgetB4 main_0200fb70_usa_context
#define SetBgScrollFromWidget1E4 main_0200fbd8_usa_context
#define SetBgScrollFromWidgetC4 main_0200fba4_usa_context
#define SetBgScrollFromWidget1EC main_0200fc0c_usa_context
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

void SetDualScrollOffsetsFromNode(void *arg0, s32 arg1) {
    M2C_FIELD(&target_020c94f4, s32 *, 0xB4) = (s32) (0 - (M2C_FIELD(arg1, s16 *, 0x14) + M2C_FIELD(arg1, s16 *, 0x38)));
    M2C_FIELD(&target_020c94f4, s32 *, 0xB8) = (s32) (0 - (M2C_FIELD(arg1, s16 *, 0x16) + M2C_FIELD(arg1, s16 *, 0x3A)));
    M2C_FIELD(&target_020c94f4, s32 *, 0x1DC) = (s32) (0 - (M2C_FIELD(arg1, s16 *, 0x14) + M2C_FIELD(arg1, s16 *, 0x38)));
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E0) = (s32) (0 - (M2C_FIELD(arg1, s16 *, 0x16) + M2C_FIELD(arg1, s16 *, 0x3A)));
}

void SetBgScrollFromWidgetB4(void *arg0, s32 arg1) {
    M2C_FIELD(&target_020c94f4, s32 *, 0xB4) = (s32) (0 - (M2C_FIELD(arg1, s16 *, 0x14) + M2C_FIELD(arg1, s16 *, 0x38)));
    M2C_FIELD(&target_020c94f4, s32 *, 0xB8) = (s32) (0 - (M2C_FIELD(arg1, s16 *, 0x16) + M2C_FIELD(arg1, s16 *, 0x3A)));
}

void SetBgScrollFromWidget1E4(void *arg0, s32 arg1) {
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E4) = (s32) (0 - (M2C_FIELD(arg1, s16 *, 0x14) + M2C_FIELD(arg1, s16 *, 0x38)));
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E8) = (s32) (0 - (M2C_FIELD(arg1, s16 *, 0x16) + M2C_FIELD(arg1, s16 *, 0x3A)));
}

void SetBgScrollFromWidgetC4(void *arg0, s32 arg1) {
    M2C_FIELD(&target_020c94f4, s32 *, 0xC4) = (s32) (0 - (M2C_FIELD(arg1, s16 *, 0x14) + M2C_FIELD(arg1, s16 *, 0x38)));
    M2C_FIELD(&target_020c94f4, s32 *, 0xC8) = (s32) (0 - (M2C_FIELD(arg1, s16 *, 0x16) + M2C_FIELD(arg1, s16 *, 0x3A)));
}

void SetBgScrollFromWidget1EC(void *arg0, s32 arg1) {
    M2C_FIELD(&target_020c94f4, s32 *, 0x1EC) = (s32) (0 - (M2C_FIELD(arg1, s16 *, 0x14) + M2C_FIELD(arg1, s16 *, 0x38)));
    M2C_FIELD(&target_020c94f4, s32 *, 0x1F0) = (s32) (0 - (M2C_FIELD(arg1, s16 *, 0x16) + M2C_FIELD(arg1, s16 *, 0x3A)));
}

