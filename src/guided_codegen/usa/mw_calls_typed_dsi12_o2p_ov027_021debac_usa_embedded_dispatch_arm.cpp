/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateProfileSoundPreview ov027_021debac_usa_embedded_dispatch
#define PlaySelectedSoundPreview target_021e04c4
#define gKeyInput target_020c975c
#define GetTransferContext_020263a8 target_020263a8
#define GetTransferContext_020263b8 target_020263b8
#define Transfer_GetWord31A4 target_0202645c
#define SetSpriteAnimationIndex target_0200aa2c
#define UpdatePatternPlaybackPosition target_021e0990
#define SetSceneControlsVisibility_021e1280 target_021e1280
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned char u8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))
#define NULL 0

extern "C" M2C_UNK * GetTransferContext_020263a8(void);
extern "C" M2C_UNK * GetTransferContext_020263b8(void);
extern M2C_UNK gKeyInput;
extern "C" s32 Transfer_GetWord31A4(void);
extern "C" void SetSpriteAnimationIndex(void *, s16);
extern "C" void PlaySelectedSoundPreview(void *, void *);
extern "C" void UpdatePatternPlaybackPosition(void *);
extern "C" void SetSceneControlsVisibility_021e1280(void *);

struct MethodTable3 {
    virtual void reserved_0();
    virtual void reserved_1();
    virtual void reserved_2();
    virtual M2C_UNK invoke(...);
};
extern "C" void UpdateProfileSoundPreview(void *arg0) {
    s32 var_r5;

    if (M2C_FIELD(&gKeyInput, u8 *, 0x78) != 0) {
        var_r5 = M2C_FIELD(&gKeyInput, s32 *, 4);
    } else {
        var_r5 = 0;
    }
    if ((var_r5 & 0x40) || (var_r5 & 0x400)) {
        PlaySelectedSoundPreview(arg0, ((u8 *)arg0) + 0x8D18);
    }
    if ((var_r5 & 0x80) || (var_r5 & 2)) {
        PlaySelectedSoundPreview(arg0, ((u8 *)arg0) + 0x9168);
    }
    if ((var_r5 & 0x10) || (var_r5 & 1)) {
        PlaySelectedSoundPreview(arg0, ((u8 *)arg0) + 0x8FF8);
    }
    if ((var_r5 & 0x20) || (var_r5 & 0x800)) {
        PlaySelectedSoundPreview(arg0, ((u8 *)arg0) + 0x8E88);
    }
    UpdatePatternPlaybackPosition(arg0);
    SetSceneControlsVisibility_021e1280(arg0);
    if (GetTransferContext_020263a8() != NULL) {
        GetTransferContext_020263b8();
        SetSpriteAnimationIndex(((u8 *)arg0) + 0xCFA8, (s16) (0x126 - Transfer_GetWord31A4()));
    }
    ((MethodTable3 *)(((u8 *)(arg0) + 0x38)))->invoke(M2C_FIELD((((u8 *)arg0) + M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, -0xC)), s32 *, 0x1C));
}