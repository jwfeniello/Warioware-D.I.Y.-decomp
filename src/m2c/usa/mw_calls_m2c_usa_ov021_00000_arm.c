/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StopSound_021ebb10 ov021_021ebb10_usa_m2c
#define CallInitializeAffineSceneIntro ov021_021e90cc_usa_m2c
#define SetHelpMessageByMode_021e989c ov021_021e989c_usa_m2c
#define CallUpdatePhaseMeterDisplay ov021_021e90d8_usa_m2c
#define PlaySoundEffect1C2 ov021_021eb814_usa_m2c
#define ApplySpriteIfEnabled target_02005b84
#define PlaySoundEffectAlt target_02005bb0
#define InitializeAffineSceneIntro target_021ebbb4
#define UpdatePhaseMeterDisplay target_021ec054
#define GetSceneVariantSoundFlag target_021e42cc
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


 ApplySpriteIfEnabled();
 PlaySoundEffectAlt();
 InitializeAffineSceneIntro();
 UpdatePhaseMeterDisplay();
s32 GetSceneVariantSoundFlag();

void StopSound_021ebb10(s32 arg0) {
    PlaySoundEffectAlt(arg0 + 0x42890, 0);
}

void CallInitializeAffineSceneIntro(void) {
    InitializeAffineSceneIntro();
}

void SetHelpMessageByMode_021e989c(s32 arg0) {
    s32 var_r1;

    if (GetSceneVariantSoundFlag() != 0) {
        var_r1 = 0x1BF;
    } else {
        var_r1 = 0x1C0;
    }
    ApplySpriteIfEnabled(arg0 + 0x411C8, var_r1);
}

void CallUpdatePhaseMeterDisplay(void) {
    UpdatePhaseMeterDisplay();
}

void PlaySoundEffect1C2(s32 arg0) {
    ApplySpriteIfEnabled(arg0 + 0x411C8, 0x1C2);
}

