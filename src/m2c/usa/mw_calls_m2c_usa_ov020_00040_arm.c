/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallSetupSceneObjectsB ov020_021df2f8_usa_m2c
#define SetAnimation2 ov020_021e41ac_usa_m2c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetupSceneObjects target_021e32fc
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


 SetSpriteAnimationIndex();
 SetupSceneObjects();

void CallSetupSceneObjectsB(void) {
    SetupSceneObjects();
}

void SetAnimation2(s32 arg0) {
    SetSpriteAnimationIndex(arg0 + 0x71DC, 2);
}

