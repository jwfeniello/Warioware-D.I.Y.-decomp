/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRuleFrameDescription ov015_021e1304_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define StartAnimationAndSetFrame_021e136c ov015_021e136c_usa_m2c_stackargs_objects_sweep_sp2p4_args
#define SetAnimationCallback target_0200ee5c
#define GetMessageString target_0200c3cc
#define SetSpriteAnimationIndex target_0200aa2c
#define DrawSpriteText_020375f0 target_020375f0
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
extern s32 target_020c0b68;
extern s32 target_021a2760;
extern s32 target_021a2c30;
s8 * GetMessageString();
void SetSpriteAnimationIndex();
void SetAnimationCallback();
void DrawSpriteText_020375f0();

void DrawRuleFrameDescription(void *arg0) {
    SetAnimationCallback(arg0 + 0x13A6C, 1, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    DrawSpriteText_020375f0(arg0 + 0x13CB4, (s32 *) GetMessageString(&target_021a2760, target_020c0b68 + ((M2C_FIELD(arg0, s32 *, 0x21AA0) * 5) + 0x340006)));
}

void StartAnimationAndSetFrame_021e136c(s32 arg0) {
    SetAnimationCallback(arg0 + 0x133D4, 1, M2C_FIELD(&target_020bfc00, const Copy2 *, 0x0));
    SetSpriteAnimationIndex(arg0 + 0x1349C, (s16) (target_021a2c30 + 0x5E));
}

