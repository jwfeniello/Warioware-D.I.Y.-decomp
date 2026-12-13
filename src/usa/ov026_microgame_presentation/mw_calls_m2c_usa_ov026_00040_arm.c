/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetSceneSpriteFromTransferValue ov026_021ec804_usa_m2c
#define SetSpriteAnimationIndex target_0200aa2c
#define GetTransferContext_020263b8 target_020263b8
#define gPlayMode target_021a2c38
#define Transfer_GetWord31A4 target_0202645c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;

 SetSpriteAnimationIndex();
 GetTransferContext_020263b8();
extern s32 gPlayMode;
s32 Transfer_GetWord31A4();

void SetSceneSpriteFromTransferValue(s32 arg0) {
    if (gPlayMode != 7) {
        return;
    }
    GetTransferContext_020263b8();
    SetSpriteAnimationIndex(arg0 + 0x43DAC, (s16) (0x1D - Transfer_GetWord31A4()));
}

