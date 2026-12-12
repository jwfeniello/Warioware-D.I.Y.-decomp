/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitEditorControlAnimAndPosition ov017_021ee18c_usa_point_update
#define ShowControlWithParams target_02012198
#define ReadPackedTileRegion target_01ff8ab0
#define GetUtf8SequenceLength target_020011ec
#define PlaySoundEffect target_02005ba4
#define ApplySpriteOnce target_02005bbc
#define StopSoundHandle_02005be0 target_02005be0
#define CopyTilemap target_02008fe0
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define CopyCanvasLayerBuffer target_02012c1c
#define SetupSpriteTileOffset target_02016860
#define GetSpriteTileOffsetForEngine target_020168f8
#define AppendAnimationFrame target_0202eed8
#define RemoveObjectAnimationFrame target_02030404
#define SetObjectAnimationByte target_02031070
#define GetObjectAnimationByte15 target_020310a4
#define GetObjectFrameTileCount target_0203127c
#define GetFreeObjectTileCount target_0203135c
#define GetObjectAnimationByte16 target_02031458
#define DrawNumber target_02037970
#define DrawNumberAlt target_02037ad4
#define SetWidgetTextFromTable target_02037c78
#define AnimatePromptTextFromTable target_02037cf8
#define NNSi_G2dFontGetTextWidth target_0208a1cc
#define DrawTextDefaultFont target_0208b098
#define NNSi_G2dTextCanvasDrawText target_0208b7c8
#define G2_GetBG1CharPtr target_02091228
#define strcpy target_020ab428
#define MemClear target_020b68d0
#define ResetGraphicsCanvasForAssetType target_021e4ff0
#define RenderPreviousFrameOnionSkin target_021f2aa4
#define ResetGraphicsFrameAnim target_021f34a4
#define UpdateFrameIndicator target_021f3720
#define UpdateGraphicsToolControls target_021f37f0
#define UpdateGraphicsToolFrame target_021f388c
#define UpdateFrameAnimationControls target_021f3944
#define UpdateGraphicsFrameCountButton target_021f39f8
#define UpdateGraphicsMenuObjects target_021f3ae8
#define ResetAnimationTimer target_021f4238
#define SetAnimationSpeedIcon target_021f4334
#define GetGraphicsEditTargetData target_021f5ec8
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

#define VOL_FIELD(base, ptr, offset) (*(volatile ptr)((u8 *)(base) + (offset)))
extern M2C_UNK target_02202600;
extern s32 ReadPackedTileRegion();
extern s32 GetUtf8SequenceLength();
extern s32 PlaySoundEffect();
extern s32 ApplySpriteOnce();
extern s32 StopSoundHandle_02005be0();
extern s32 CopyTilemap();
extern s32 MoveWidgetToAbsolutePositionAlt();
extern s32 ShowControlWithParams();
extern s32 CopyCanvasLayerBuffer();
extern s32 SetupSpriteTileOffset();
extern s32 GetSpriteTileOffsetForEngine();
extern s32 AppendAnimationFrame();
extern s32 RemoveObjectAnimationFrame();
extern s32 SetObjectAnimationByte();
extern s32 GetObjectAnimationByte15();
extern s32 GetObjectFrameTileCount();
extern s32 GetFreeObjectTileCount();
extern s32 GetObjectAnimationByte16();
extern s32 DrawNumber();
extern s32 DrawNumberAlt();
extern s32 SetWidgetTextFromTable();
extern s32 AnimatePromptTextFromTable();
extern s32 NNSi_G2dFontGetTextWidth();
extern s32 DrawTextDefaultFont();
extern s32 NNSi_G2dTextCanvasDrawText();
extern s32 G2_GetBG1CharPtr();
extern s32 strcpy();
extern s32 MemClear();
extern s32 target_021a0ae4;
extern s32 target_021a2bcc;
extern s32 target_021a2c88;
extern s32 target_021a2c8c;
extern s32 target_021cb850;
extern s32 ResetGraphicsCanvasForAssetType();
extern s32 RenderPreviousFrameOnionSkin();
extern s32 ResetGraphicsFrameAnim();
extern s32 UpdateFrameIndicator();
extern s32 UpdateGraphicsToolControls();
extern s32 UpdateGraphicsToolFrame();
extern s32 UpdateFrameAnimationControls();
extern s32 UpdateGraphicsFrameCountButton();
extern s32 UpdateGraphicsMenuObjects();
extern s32 ResetAnimationTimer();
extern s32 SetAnimationSpeedIcon();
extern s32 GetGraphicsEditTargetData();
extern u32 target_021a2c94;

void InitEditorControlAnimAndPosition(void *arg0) {
    s8 outgoing_0;

    outgoing_0 = 1;
    ShowControlWithParams((s32) (arg0 + 0x1BE28), 2, 0x10, 0x10, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_02202600, s32 *, 0x3A8);
        point.y = VOL_FIELD(&target_02202600, s32 *, 0x3AC) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x1BEDC)) = point;
    }
}
