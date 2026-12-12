/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneAnimCallbackPos_021df08c ov013_021df08c_usa_linear_blocks
#define SceneThunk_CallMember38Virtual08_021e3440 target_021e3440
#define SetAnimationCallback target_0200ee5c_a539956157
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

typedef struct { u32 words[2]; } GameWords2;
extern u8 SceneThunk_CallMember38Virtual08_021e3440[];
extern void SetAnimationCallback(void *, s32, GameWords2);

void SetSceneAnimCallbackPos_021df08c(void * arg0) {
    u32 value0 = *(u32 *)((((u32)SceneThunk_CallMember38Virtual08_021e3440) + 0xd4));
    u32 value1 = *(u32 *)((((u32)SceneThunk_CallMember38Virtual08_021e3440) + 0xd0));
    GameWords2 value2 = (GameWords2){{value1, (value0 - 0x70)}};
    SetAnimationCallback((void *)((((u32)arg0) + 0x6470)), 0, value2);
    *(u8 *)((((u32)arg0) + 0x24c5)) = 0;
}

