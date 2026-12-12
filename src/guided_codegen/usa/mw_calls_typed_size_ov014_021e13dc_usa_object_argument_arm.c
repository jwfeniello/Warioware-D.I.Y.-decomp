/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenRecordPanelPrompt ov014_021e13dc_usa_object_argument
#define GetScenePromptConfig target_0203a2dc
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define ConfigurePromptWindow_020386ec target_020386ec
#define SizePromptToText target_020388fc
#define GetMessageString target_0200c3cc
#define PickRandomSceneVariant_021e268c target_021e268c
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
M2C_UNK PlaySoundEffect();
M2C_UNK SetSpriteAnimationIndex();
M2C_UNK ConfigurePromptWindow_020386ec();
M2C_UNK SizePromptToText();
M2C_UNK GetScenePromptConfig();
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_0219f010;
extern M2C_UNK target_021a2760;
extern s32 target_021a2c24;
s32 GetMessageString();
s32 PickRandomSceneVariant_021e268c();

void OpenRecordPanelPrompt(s32 arg0) {
    extern const Copy2 target_020bfc00_a902;
    SizePromptToText(arg0, arg0 + 0x2604, GetMessageString(&target_021a2760, PickRandomSceneVariant_021e268c(arg0)), 0x280, 1, 0xB, 0xC, 0x14);
    ConfigurePromptWindow_020386ec(arg0, arg0 + 0x6834, target_020bfc00_a902);
    SetSpriteAnimationIndex(arg0 + 0x68FC, 0x53);
    switch (target_021a2c24) {
    case 0:
    case 4:
        GetScenePromptConfig(arg0 + 0x6834, 0x10);
        break;
    case 2:
        GetScenePromptConfig(arg0 + 0x6834, 0x12);
        break;
    }
    PlaySoundEffect(arg0 + 0x120, 0x58);
    M2C_FIELD(&target_0219f010, s8 *, 0xD3) = 1;
}
