/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define InitControlAnimAndPosition_Ov001 ov001_021e0028_usa_point_update
#define ShowControlWithParams target_02012198
#define ArrangeSoundPreviewBank target_021e037c
#define FreeSceneResources_021e0f54 target_021e0f54
#define ReleaseImageBuffer target_01ff8364
#define CopyTilesWithDefault target_01ff87cc
#define LoadTwoResources target_0200136c
#define FreeHeapLocked target_0200274c
#define ResetMenuSoundState target_02005f8c
#define LoadPaletteFile_02007a6c target_02007a6c
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadCharacterGraphicsFile target_020088e0
#define ReleaseTileBuffer target_02008dec
#define LoadTileResourceAt target_02008fac
#define LoadScreenTilemap target_02009380
#define FreeResourceSlot target_0200c390
#define SetAnimationCallback target_0200ee5c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetEntryAnimation target_02011960
#define ActivateButtonAndPlaySound target_02037bd4
#define MathOp208f764ThenConvert target_0208f6e8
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
extern M2C_UNK target_020c94f4;
extern M2C_UNK target_020ca010;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021a5840;
extern M2C_UNK ArrangeSoundPreviewBank;
extern M2C_UNK target_021e0580;
extern M2C_UNK target_021e0650;
extern M2C_UNK target_021e0664;
extern M2C_UNK target_021e0678;
extern M2C_UNK FreeSceneResources_021e0f54;
extern s32 ReleaseImageBuffer();
extern s32 CopyTilesWithDefault();
extern s32 LoadTwoResources();
extern s32 FreeHeapLocked();
extern s32 ResetMenuSoundState();
extern s32 LoadPaletteFile_02007a6c();
extern s32 GetSpriteShapeSizeIndex();
extern s32 LoadCharacterGraphicsFile();
extern s32 ReleaseTileBuffer();
extern s32 LoadTileResourceAt();
extern s32 LoadScreenTilemap();
extern s32 FreeResourceSlot();
extern s32 SetAnimationCallback();
extern s32 MoveWidgetToAbsolutePositionAlt();
extern s32 SetEntryAnimation();
extern s32 ShowControlWithParams();
extern s32 ActivateButtonAndPlaySound();
extern s32 MathOp208f764ThenConvert();
extern s32 target_021a2760;
extern s32 target_021a2b88;

void InitControlAnimAndPosition_Ov001(void *arg0) {
    s8 outgoing_0;

    outgoing_0 = 1;
    ShowControlWithParams((s32) (arg0 + 0x409C), 2, 0x10, 1, outgoing_0);
    {
        struct Point { s32 x, y; } point;
        point.x = VOL_FIELD(&target_021e0580, s32 *, 0x30);
        point.y = VOL_FIELD(&target_021e0580, s32 *, 0x34) - 0x70;
        *(struct Point *)&(VOL_FIELD(arg0, s32 *, 0x4150)) = point;
    }
}
