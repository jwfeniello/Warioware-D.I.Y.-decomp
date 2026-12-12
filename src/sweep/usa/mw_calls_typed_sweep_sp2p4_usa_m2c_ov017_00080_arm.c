/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectPrevAnimationFrameButton ov017_021eb478_usa_m2c_sweep_sp2p4_byte
#define SelectNextAnimationFrameButton ov017_021eb574_usa_m2c_sweep_sp2p4_byte
#define CopyCanvasLayerBuffer target_02012c1c
#define GetSpriteTileOffsetForEngine target_020168f8
#define GetObjectAnimationByte16 target_02031458
#define ActivateButtonAndPlaySound target_02037bd4
#define AnimatePromptTextFromTable target_02037cf8
#define WrapValueToRange target_021e98b0
#define CommitCanvasRectFill target_021f1d0c
#define RenderPreviousFrameOnionSkin target_021f2aa4
#define UpdateFrameIndicator target_021f3720
#define UpdateGraphicsMenuObjects target_021f3ae8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

 CopyCanvasLayerBuffer();
 GetSpriteTileOffsetForEngine();
 GetObjectAnimationByte16();
 ActivateButtonAndPlaySound();
 AnimatePromptTextFromTable();
 WrapValueToRange();
 CommitCanvasRectFill();
 RenderPreviousFrameOnionSkin();
 UpdateFrameIndicator();
 UpdateGraphicsMenuObjects();
extern M2C_UNK target_021cad24;
extern s32 target_021a2bcc;
extern s32 target_021a2c88;
extern s32 target_021a2c8c;

void SelectPrevAnimationFrameButton(void *arg0, void *arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0, 1, 0);
    AnimatePromptTextFromTable(arg0, arg1, 0U, 0);
    CommitCanvasRectFill(arg0);
    CopyCanvasLayerBuffer(((void *)arg0) + 0x1D440 + (target_021a2c88 << 7), ((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7));
    GetSpriteTileOffsetForEngine((target_021a2c88 * 0xC) + (s32) (((void *)arg0) + 0x1CE04));
    M2C_FIELD(arg0, s8 *, 0x1CD9E) = 1;
    target_021a2c88 -= 1;
    WrapValueToRange(&target_021a2c88, 0, GetObjectAnimationByte16(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), target_021a2bcc, target_021a2c8c) - 1);
    UpdateFrameIndicator(arg0);
    UpdateGraphicsMenuObjects(arg0, 0);
    RenderPreviousFrameOnionSkin(arg0);
}

void SelectNextAnimationFrameButton(void *arg0, void *arg1) {
    ActivateButtonAndPlaySound(arg0, arg1, 0, 1, 0);
    AnimatePromptTextFromTable(arg0, arg1, 0U, 0);
    CommitCanvasRectFill(arg0);
    CopyCanvasLayerBuffer(((void *)arg0) + 0x1D440 + (target_021a2c88 << 7), ((void *)arg0) + 0x1CE40 + (target_021a2c88 << 8) + (M2C_FIELD(arg0, s32 *, 0x1DD40) << 7));
    GetSpriteTileOffsetForEngine((target_021a2c88 * 0xC) + (s32) (((void *)arg0) + 0x1CE04));
    M2C_FIELD(arg0, s8 *, 0x1CD9E) = 1;
    target_021a2c88 += 1;
    WrapValueToRange(&target_021a2c88, 0, GetObjectAnimationByte16(M2C_FIELD(&target_021cad24, s32 *, 0xB2C), target_021a2bcc, target_021a2c8c) - 1);
    UpdateFrameIndicator(arg0);
    UpdateGraphicsMenuObjects(arg0, 0);
    RenderPreviousFrameOnionSkin(arg0);
}

