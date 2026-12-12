/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RestartAndShowControlAnimation ov016_021e2094_usa_point_update
#define SetControlVisibility target_0200ea20
#define RestartControlAnimation target_0200f274
#define PlaySoundEffect target_02005ba4
#define ResetMenuSoundState target_02005f8c
#define MoveWidgetToAbsolutePosition target_0200efac
#define ShowControlWithParams target_02012198
#define HideTransferPromptControls target_020387d4
#define StartWidgetPulseAnimation target_021e2cb0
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
typedef struct { u32 word[2]; } Copy2;
typedef struct { u32 word[3]; } Copy3;
typedef struct { u32 word[4]; } Copy4;
typedef struct { u32 word[5]; } Copy5;
typedef struct { u32 word[6]; } Copy6;
typedef struct { u32 word[7]; } Copy7;
typedef struct { u32 word[8]; } Copy8;
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021e53f0;
extern s32 target_021a2c24;
void PlaySoundEffect();
void ResetMenuSoundState();
void SetControlVisibility();
void MoveWidgetToAbsolutePosition();
void RestartControlAnimation();
void ShowControlWithParams();
void HideTransferPromptControls();
void StartWidgetPulseAnimation();

void RestartAndShowControlAnimation(void *arg0, void *arg1) {
    M2C_UNK outgoing_4;
    M2C_UNK outgoing_0;
    s32 temp_r1;

    M2C_FIELD(arg1, Copy2 *, 0x5c) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    M2C_FIELD(arg1, Copy2 *, 0xb4) = M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0);
    SetControlVisibility(arg0 + 0x6700, 0);
    SetControlVisibility(arg0 + 0x6870, 0);
    SetControlVisibility(arg0 + 0x7280, 0);
    M2C_FIELD(arg0, s32 *, 0x8E6C) = 1;
    RestartControlAnimation(arg0 + 0x8D78, 0x1EU);
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&target_021e53f0, s32 *, 0x118);
        point.y = M2C_FIELD(&target_021e53f0, s32 *, 0x11C) - 0x70;
        *(struct Point *)&(M2C_FIELD(arg0, s32 *, 0x8E2C)) = point;
    }
}
