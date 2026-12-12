/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallSetupSceneObjectsB ov020_021df2f8_usa_m2c
#define SetAnimation2 ov020_021e41ac_usa_m2c
#define SetSpriteAnimationIndex target_0200aa2c
#define SetupSceneObjects target_021e32fc
/* NAMES END */
typedef unsigned int u32;
typedef int s32;

 SetSpriteAnimationIndex();
 SetupSceneObjects();

void CallSetupSceneObjectsB(void) {
    SetupSceneObjects();
}

void SetAnimation2(s32 arg0) {
    SetSpriteAnimationIndex(arg0 + 0x71DC, 2);
}

