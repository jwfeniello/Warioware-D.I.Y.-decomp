/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleTransferChoiceAndPlaySound ov005_021fdb5c_usa_register_args
#define ResetTransferPromptState target_021ff934
#define PlaySoundEffectAlt target_02005bb0
#define RequestChannelClose_0201dd94 target_0201dd94
#define RequestChannelTransition target_0201def8
#define ShowTransferChoiceWidgets_021fd478 target_021fd478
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


extern u32 ResetTransferPromptState(u32);
extern u8 target_021a2b34[];
extern void PlaySoundEffectAlt();
extern void RequestChannelClose_0201dd94(u32);
extern void RequestChannelTransition(u32);
extern void ShowTransferChoiceWidgets_021fd478(u32);

void ToggleTransferChoiceAndPlaySound(void * arg0) {
    u8 value0;
    u32 value1;
    value0 = *(u8 *)((((u32)arg0) + 0x25a1));
    value1 = *(u32 *)(((u32)target_021a2b34));
    if ((value0 != 0)) {
        RequestChannelClose_0201dd94(value1);
    } else {
        RequestChannelTransition(value1);
    }
    ResetTransferPromptState(((u32)arg0));
    PlaySoundEffectAlt(((u8 *)(((u8 *)(arg0) + 0x3b80)) + 0x48000), 15);
    ShowTransferChoiceWidgets_021fd478(((u32)arg0));
    return;
}
