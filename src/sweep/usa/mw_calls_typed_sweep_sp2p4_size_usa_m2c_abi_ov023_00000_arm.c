/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RandomizeSceneLayerSprites ov023_021ea5dc_usa_m2c_abi_sweep_sp2p4_natural_s
#define SetControlVisibility target_0200ea20
#define gScreens target_020c94f4
#define SetSpriteAnimationIndex target_0200aa2c
#define gRandom target_01ffe200
#define gPlayMaxLives target_021a2c44
#define NextMicrogameRandomValue target_01ff8024
#define ApplySceneLayerStep_021ed69c target_021ed69c
#define ApplySceneLayerStep_021ed7c4 target_021ed7c4
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned long long u64;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define SECOND_REG(value) ((u32)((u64)(value) >> 32))

M2C_UNK SetSpriteAnimationIndex();
M2C_UNK SetControlVisibility();
extern M2C_UNK gRandom;
extern M2C_UNK gScreens;
extern M2C_UNK target_021ee0c8;
extern M2C_UNK target_021ee678;
extern s32 gPlayMaxLives;
extern u64 target_020b4174_pair();
s32 NextMicrogameRandomValue();
void ApplySceneLayerStep_021ed69c();
void ApplySceneLayerStep_021ed7c4();

void RandomizeSceneLayerSprites(void *arg0) {
    s32 var_r1;
    s32 var_r4;
    s32 var_r8;

    var_r8 = 0;
    do {
        SetControlVisibility((void *) ((var_r8 * 0x170) + (arg0 + 0x43344)), 1);
        var_r8 += 1;
    } while (var_r8 < 3);
    var_r4 = 0;
    do {
        if (var_r4 < (s32) gPlayMaxLives) {
            var_r1 = 1;
        } else {
            var_r1 = 0;
        }
        SetControlVisibility((void *) ((var_r4 * 0x170) + (arg0 + 0x43794)), var_r1);
        var_r4 += 1;
    } while (var_r4 < 4);
    SetSpriteAnimationIndex((M2C_FIELD(arg0, s32 *, 0x411F4) * 0x170) + (s32) (arg0 + 0x43794) + 0xC8, 0xD);
    M2C_FIELD(arg0, s32 *, 0x45014) = SECOND_REG(target_020b4174_pair(NextMicrogameRandomValue(&gRandom), 3));
    M2C_FIELD(arg0, s16 *, 0x44EA8) = 0xB1;
    M2C_FIELD(arg0, s16 *, 0x44EAA) = 0x89;
    SetSpriteAnimationIndex(arg0 + 0x44F5C, 0xA);
    SetControlVisibility(arg0 + 0x44E94, 1);
    if (M2C_FIELD(arg0, s32 *, 0x45014) != 0) {
        SetSpriteAnimationIndex(arg0 + 0x44DEC, 0);
        M2C_FIELD(arg0, s16 *, 0x44D38) = 0x7A;
        M2C_FIELD(arg0, s16 *, 0x44D3A) = 0x4D;
        SetControlVisibility(arg0 + 0x44D24, 0);
    }
    ApplySceneLayerStep_021ed7c4(arg0, 0, &target_021ee0c8, 5);
    ApplySceneLayerStep_021ed69c(arg0, 0, &target_021ee678, 0xC);
    M2C_FIELD(&gScreens, s32 *, 0x68) = 1;
    M2C_FIELD(&gScreens, s32 *, 0x6C) = 1;
    M2C_FIELD(&gScreens, s32 *, 0x190) = 1;
    M2C_FIELD(&gScreens, s32 *, 0x194) = 1;
    M2C_FIELD(arg0, s8 *, 0x46068) = 0;
}

