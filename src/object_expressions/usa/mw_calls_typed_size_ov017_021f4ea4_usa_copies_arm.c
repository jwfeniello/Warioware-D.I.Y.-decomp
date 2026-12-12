/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define FinishGraphicsToolStep_021f4ea4 ov017_021f4ea4_usa_copies
#define SetEntryAnimation target_02011960
#define StopSoundHandle_02005be0 target_02005be0
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaySoundEffect target_02005ba4
#define FreeEditorBuffers target_020167d0
#define HideEditorPanelWithMotion target_02039864
#define PlayGraphicsEditorChangeSound target_021f3434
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


extern M2C_UNK target_020bfc00;
extern s32 target_021a2c88;
void PlaySoundEffect(void *, s32);
void StopSoundHandle_02005be0(void *, s32);
void SetSpriteAnimationIndex(void *, s16);
void SetEntryAnimation(void *, s32, s32);
void FreeEditorBuffers(void *);
void HideEditorPanelWithMotion(void *);
void PlayGraphicsEditorChangeSound(void *);

s32 FinishGraphicsToolStep_021f4ea4(void *arg0) {
    struct ObjectFields {
        u8 reserved_0[148];
        s32 field_94;
        s32 field_98;
        u8 reserved_9c[11206];
        s16 field_2c62;
        u8 reserved_2c64[34528];
        u8 field_b344;
        u8 reserved_b345[72284];
        u8 field_1cda1;
        u8 reserved_1cda2[3998];
        s32 field_1dd40;
    };
    struct ObjectFields *object=(struct ObjectFields *)arg0;

    if (object->field_1cda1 != 0) {
        FreeEditorBuffers(arg0 + 0x1CE40 + (target_021a2c88 << 8) + (object->field_1dd40 << 7));
        object->field_1cda1 = 0U;
        {
            *(u64 *)&(object->field_94) = *(const u64 *)&(M2C_FIELD(&target_020bfc00, s32 *, 0));
        }
        PlayGraphicsEditorChangeSound(arg0);
        object->field_b344 = (u8) ((object->field_b344 & ~1) | 1);
        if (object->field_2c62 == 9) {
            HideEditorPanelWithMotion(arg0);
        }
        SetEntryAnimation(arg0 + 0xA068, 0, 0);
        SetEntryAnimation(arg0 + 0xA1D8, 0, 0);
        SetEntryAnimation(arg0 + 0xA348, 0, 0);
        SetEntryAnimation(arg0 + 0xA4B8, 0, 0);
        SetSpriteAnimationIndex(arg0 + 0x1CB78, 0x6A);
        SetSpriteAnimationIndex(arg0 + 0x1CCE8, 0x6A);
        PlaySoundEffect(arg0 + 0x2B64, 6);
        StopSoundHandle_02005be0(arg0 + 0x2B6C, 0);
        StopSoundHandle_02005be0(arg0 + 0x2B74, 0);
        return 1;
    }
    return 0;
}

