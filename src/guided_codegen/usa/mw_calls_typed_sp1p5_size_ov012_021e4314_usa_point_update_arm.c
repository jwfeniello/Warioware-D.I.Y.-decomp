/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CreationTabButtonHandler ov012_021e4314_usa_point_update
#define SetAnimationActive target_0200ee2c
#define RestartControlAnimation target_0200f274
#define SetEntryAnimation target_02011960
#define ActivateButtonAndPlaySound target_02037bd4
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define DrawGlyphWithDefault target_01ff8724
#define LoadTwoResources target_0200136c
#define PlaySoundEffect target_02005ba4
#define ResetMenuSoundState target_02005f8c
#define FillTilemapRange target_02008e20
#define CopyTilemap target_02008fe0
#define LoadScreenTilemap target_02009380
#define GetSpriteTileNumber target_0200aa84
#define GetMessageString target_0200c3cc
#define CloseControlIfOpen target_0200e4a4
#define SetControlVisibility target_0200ea20
#define SetAnimationCallback target_0200ee5c
#define MoveControlToControl target_0200ef78
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define MoveSpriteToObjectPos target_0200f144
#define ShowControlWithParams target_02012198
#define SetModeIfChanged target_020176c4
#define CopyMicrogameScriptData target_0202efe4
#define ClearGameObject target_02030328
#define GetObjectNameString target_02031018
#define GetObjectTotalCapacity target_02031188
#define GetObjectAnimationCapacity target_02031200
#define GetFreeObjectTileCount target_0203135c
#define GetObjectAnimationByte16 target_02031458
#define DrawSpriteText_020376c4 target_020376c4
#define DrawNumber target_02037970
#define DrawNumberAlt target_02037ad4
#define DrawEditorPromptBackground target_02038ca0
#define DrawEditorTextFieldSprites target_021e74ec
#define RenderObjectThumbnail target_021e75e4
#define RefreshObjectSlotButtons target_021e8460
#define SetCreationCapacitySprite target_021e87d4
#define UpdateObjectCapacityAnimation target_021e94fc
#define UpdateSlotCountDigits target_021e95a0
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
extern M2C_UNK target_020bfc00;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a2760;
extern M2C_UNK target_021a5d24;
extern M2C_UNK target_021b5d24;
extern M2C_UNK target_021cad24;
extern M2C_UNK target_021ecd00;
extern M2C_UNK target_021ef1d0;
extern s32 ConstructImageBuffer();
extern s32 DestructImageBuffer();
extern s32 InitCanvasSurface();
extern s32 FillBufferRange();
extern s32 DrawGlyphWithDefault();
extern s32 LoadTwoResources();
extern s32 PlaySoundEffect();
extern s32 ResetMenuSoundState();
extern s32 FillTilemapRange();
extern s32 CopyTilemap();
extern s32 LoadScreenTilemap();
extern s32 GetSpriteTileNumber();
extern s32 GetMessageString();
extern s32 CloseControlIfOpen();
extern s32 SetControlVisibility();
extern s32 SetAnimationActive();
extern s32 SetAnimationCallback();
extern s32 MoveControlToControl();
extern s32 MoveWidgetToAbsolutePositionAlt();
extern s32 MoveSpriteToObjectPos();
extern s32 RestartControlAnimation();
extern s32 SetEntryAnimation();
extern s32 ShowControlWithParams();
extern s32 SetModeIfChanged();
extern s32 CopyMicrogameScriptData();
extern s32 target_0202f1a8();
extern s32 ClearGameObject();
extern s32 GetObjectNameString();
extern s32 GetObjectTotalCapacity();
extern s32 GetObjectAnimationCapacity();
extern s32 GetFreeObjectTileCount();
extern s32 GetObjectAnimationByte16();
extern s32 DrawSpriteText_020376c4();
extern s32 DrawNumber();
extern s32 DrawNumberAlt();
extern s32 ActivateButtonAndPlaySound();
extern s32 DrawEditorPromptBackground();
extern s32 target_021a0ae4;
extern s32 target_021a2c98;
extern s32 target_021a2ca8;
extern s32 target_021cb850;
extern s32 target_021e7318();
extern s32 DrawEditorTextFieldSprites();
extern s32 RenderObjectThumbnail();
extern s32 RefreshObjectSlotButtons();
extern s32 SetCreationCapacitySprite();
extern s32 target_021e896c();
extern s32 UpdateObjectCapacityAnimation();
extern s32 UpdateSlotCountDigits();
extern s32 target_021ef33c;
extern u8 target_021a2b66;

void CreationTabButtonHandler(void *arg0, s32 arg1) {
    M2C_UNK outgoing_8;
    M2C_UNK outgoing_4;
    s32 outgoing_0;
    s32 temp_r0;

    outgoing_0 = 0;
    ActivateButtonAndPlaySound((s32) arg0, (void *) arg1, 0U, 1, outgoing_0);
    SetEntryAnimation(arg0 + 0x1800C, 0, VOL_FIELD(arg0, s32 *, 0x1E824));
    SetAnimationActive(arg0 + 0x18AF4, 0);
    VOL_FIELD(arg0, u8 *, 0xCB0) = (u8) (VOL_FIELD(arg0, u8 *, 0xCB0) & ~1);
    VOL_FIELD(arg0, u8 *, 0x58) = (u8) (VOL_FIELD(arg0, u8 *, 0x58) | 0x80);
    RestartControlAnimation(arg0 + 0x38, 8U);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021ecd00, s32 *, 0x3B8);
        point.y = VOL_FIELD(&target_021ecd00, s32 *, 0x3BC) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0xEC)) = point;
    }
}
