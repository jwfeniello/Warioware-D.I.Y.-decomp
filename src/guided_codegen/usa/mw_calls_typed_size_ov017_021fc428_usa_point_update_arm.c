/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartFrameEditorAnimation ov017_021fc428_usa_point_update
#define SetAnimationCallback target_0200ee5c
#define ShowControlWithParams target_02012198
#define GetFreeObjectTileCount target_0203135c
#define SquarePlusOne16 target_02031868
#define RestartControlAnimation target_0200f274_a3
#define PlaySoundEffect target_02005ba4
#define SetAnimationActive target_0200ee2c
#define DrawNumberAlt target_02037ad4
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
extern M2C_UNK target_021cad24;
extern M2C_UNK target_02205524;
extern s32 target_021a0ad0;
extern s32 target_021a2ba0;
u16 GetFreeObjectTileCount();
u16 SquarePlusOne16();
void  RestartControlAnimation();
void PlaySoundEffect();
void SetAnimationActive();
void SetAnimationCallback();
void ShowControlWithParams();
void DrawNumberAlt();

void StartFrameEditorAnimation(void *arg0) {
    extern const Copy2 target_020bfc00_a902;
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    u8 outgoing_0;
    s32 temp_r1;

    SetAnimationCallback(arg0 + 0xA280, 0, target_020bfc00_a902);
    outgoing_0 = 1;
    ShowControlWithParams(arg0 + 0xF7D8, 2, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = M2C_FIELD(&target_02205524, s32 *, 0x78);
        point.y = M2C_FIELD(&target_02205524, s32 *, 0x7C) - 0x70;
        *(struct Point *)&(M2C_FIELD(arg0, s32 *, 0xF88C)) = point;
    }
}
