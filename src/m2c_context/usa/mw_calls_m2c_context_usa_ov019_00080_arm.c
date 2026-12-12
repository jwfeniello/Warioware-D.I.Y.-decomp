/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetScrollOffsetsFromNode_021e9f38 ov019_021e9f38_usa_context
#define SetScrollOffsetsFromNode ov019_021e9d0c_usa_context
#define UpdateIfPastThreshold ov019_021eacf4_usa_context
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


 target_021f9724();
extern M2C_UNK target_020c94f4;

void SetScrollOffsetsFromNode_021e9f38(void *arg0, s32 arg1) {
    M2C_FIELD(&target_020c94f4, s32 *, 0x1DC) = (s32) (0 - (M2C_FIELD(arg1, s16 *, 0x14) + M2C_FIELD(arg1, s16 *, 0x38)));
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E0) = (s32) (0 - (M2C_FIELD(arg1, s16 *, 0x16) + M2C_FIELD(arg1, s16 *, 0x3A)));
    M2C_FIELD(&target_020c94f4, s32 *, 0x1F4) = (s32) (0 - (M2C_FIELD(arg1, s16 *, 0x14) + M2C_FIELD(arg1, s16 *, 0x38)));
    M2C_FIELD(&target_020c94f4, s32 *, 0x1F8) = (s32) (0 - (M2C_FIELD(arg1, s16 *, 0x16) + M2C_FIELD(arg1, s16 *, 0x3A)));
}

void SetScrollOffsetsFromNode(void *arg0, s32 arg1) {
    M2C_FIELD(&target_020c94f4, s32 *, 0x1DC) = (s32) (0 - (M2C_FIELD(arg1, s16 *, 0x14) + M2C_FIELD(arg1, s16 *, 0x38)));
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E0) = (s32) (0 - (M2C_FIELD(arg1, s16 *, 0x16) + M2C_FIELD(arg1, s16 *, 0x3A)));
    M2C_FIELD(&target_020c94f4, s32 *, 0x1F4) = (s32) (0 - (M2C_FIELD(arg1, s16 *, 0x14) + M2C_FIELD(arg1, s16 *, 0x38)));
    M2C_FIELD(&target_020c94f4, s32 *, 0x1F8) = (s32) (-0x18 - (M2C_FIELD(arg1, s16 *, 0x16) + M2C_FIELD(arg1, s16 *, 0x3A)));
}

void UpdateIfPastThreshold(void *arg0, s32 arg1) {
    if ((s32) M2C_FIELD(arg1, s32 *, 0xC) < 0x14000) {
        return;
    }
    target_021f9724(arg0);
}

