/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateSceneLayerSprites ov023_021ecafc_usa_m2c_sweep_sp2p4_byte
#define SetAnimationIfChanged target_0200aa6c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define ApplySceneLayerStep_021ed69c target_021ed69c
#define ApplySceneLayerStep_021ed7c4 target_021ed7c4
#define BeginTransferPromptTransitionStep target_021ee2c4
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
 SetSpriteAnimationIndex();
 SetAnimationIfChanged();
 SetControlVisibility();
 ApplySceneLayerStep_021ed69c();
 ApplySceneLayerStep_021ed7c4();
extern M2C_UNK target_021ee21c;
extern M2C_UNK BeginTransferPromptTransitionStep;

void UpdateSceneLayerSprites(void *arg0, s32 arg1) {
    s32 temp_r5;

    temp_r5 = arg1 >> 0xC;
    ApplySceneLayerStep_021ed7c4(arg0, temp_r5, &target_021ee21c, 6);
    ApplySceneLayerStep_021ed69c(arg0, temp_r5, &BeginTransferPromptTransitionStep, 9);
    if (temp_r5 > 0x49) {
        SetSpriteAnimationIndex(((void *)arg0) + 0x44DEC, 0x15);
        SetControlVisibility(((void *)arg0) + 0x44D24, 1);
    }
    if (temp_r5 > 0x5D) {
        M2C_FIELD(arg0, s16 *, 0x44EA8) = 0xB1;
        M2C_FIELD(arg0, s16 *, 0x44EAA) = 0x89;
        SetAnimationIfChanged(((void *)arg0) + 0x44F5C, 0xE);
        return;
    }
    if (temp_r5 <= 0x38) {
        return;
    }
    M2C_FIELD(arg0, s16 *, 0x44EA8) = 0xB1;
    M2C_FIELD(arg0, s16 *, 0x44EAA) = 0x89;
    SetAnimationIfChanged(((void *)arg0) + 0x44F5C, 9);
}

