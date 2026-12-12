/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AdjustSelectionAndPlaySound ov004_021e7734_usa_game_expression
#define MoveSpriteToObjectPos target_0200f144
#define SetSceneSettingValue_0B5A_2B7A target_021ea444
#define GetSceneSelectionIndex_021ea4b8 target_021ea4b8
#define GetSceneSelectionIndex_021ea560 target_021ea560
#define PlaySoundEffect target_02005ba4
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


M2C_UNK MoveSpriteToObjectPos();
M2C_UNK SetSceneSettingValue_0B5A_2B7A();
extern u8 target_021a2b5d;
s32 GetSceneSelectionIndex_021ea4b8(void *, u8);
s32 GetSceneSelectionIndex_021ea560();
u32 PlaySoundEffect();

void AdjustSelectionAndPlaySound(void *arg0, void *arg1) {
    s16 temp_r5_2;
    u8 temp_r5;
    u8 temp_r6;

    temp_r6 = target_021a2b5d;
    temp_r5 = M2C_FIELD(arg1, u8 *, 0xBC);
    { s32 result = GetSceneSelectionIndex_021ea4b8(arg0, temp_r6); temp_r5_2 = result + temp_r5; }
    if (temp_r5_2 == GetSceneSelectionIndex_021ea560(arg0, temp_r6)) {
        return;
    }
    PlaySoundEffect(arg0 + 0x120, 0xE);
    SetSceneSettingValue_0B5A_2B7A(arg0, temp_r6, temp_r5_2);
    MoveSpriteToObjectPos(arg0 + 0x198E0, arg1, 8, 4);
}

