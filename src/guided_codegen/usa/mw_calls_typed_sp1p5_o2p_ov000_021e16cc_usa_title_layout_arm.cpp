/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LayoutTitleScreen ov000_021e16cc_usa_title_layout
#define SetControlVisibility target_0200ea20
#define CopyTilesWithDefault target_01ff87cc
#define SetSceneLayerParams target_02008ddc
#define FillTilemapRange target_02008e20
#define LoadScreenGraphicsByIndex target_021e1d7c
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadPaletteFile_02007a6c target_02007a6c
#define CopyTilemapRectangle target_0200906c
#define SetFadeLevelNegative target_021e1208
#define ScrollIntroBackgroundRows target_021e1948
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef s32 M2C_UNK;
#define M2C_FIELD(base, pointer_type, offset) (*(pointer_type)((u8 *)(base) + (offset)))

extern M2C_UNK target_020c94f4;
extern M2C_UNK target_021a0a6c;
extern M2C_UNK target_021a0b20;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021e2f9c;
extern "C" s32 GetSpriteShapeSizeIndex(s32);
extern "C" u32 LoadPaletteFile_02007a6c(void *, M2C_UNK *, s32, s32, u32);
extern "C" void CopyTilesWithDefault(void *, s32, s32);
extern "C" void SetSceneLayerParams(void *, s16, s32);
extern "C" void FillTilemapRange(void *, u16);
extern "C" void CopyTilemapRectangle(void *, s32, s32, u32, u32, void *, s32, s32);
extern "C" void SetControlVisibility(void *, s32);
extern "C" void SetFadeLevelNegative(void *, s32, s32);
extern "C" void ScrollIntroBackgroundRows(void *);
extern "C" void LoadScreenGraphicsByIndex(void *, s32, s32);

struct TitleSprite { virtual void a(); virtual void b(); virtual void c(); virtual void d(); virtual void position(int); };
struct TitleBlock { u8 pad[10176]; u8 item; };

extern "C" void LayoutTitleScreen(void *arg0) {
    s32 var_r8;

    M2C_FIELD(&target_020c94f4, s32 *, 0xB8) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E0) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0xC0) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E8) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0xB4) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1DC) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0xBC) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E4) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x10) = 0x12;
    M2C_FIELD(&target_020c94f4, s32 *, 0x138) = 0x13;
    M2C_FIELD(&target_020c94f4, s32 *, 0x68) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x13C) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x14C) = 1;
    SetSceneLayerParams(&target_021a0b20, 3, 0);
    FillTilemapRange(&target_021a0b20, 0U);
    SetSceneLayerParams(&target_021a0b34, 3, 0);
    FillTilemapRange(&target_021a0b34, 0U);
    LoadScreenGraphicsByIndex(arg0, 0x14, 19);
    CopyTilesWithDefault(&((TitleBlock *)((u8 *)((u8 *)arg0)+232))->item, 0x15, 0);
    LoadScreenGraphicsByIndex(arg0, 0x24, 18);
    LoadPaletteFile_02007a6c((void *) ((0xC * GetSpriteShapeSizeIndex(0x24)) + (s32) &target_021a0a6c), M2C_FIELD(&target_021e2f9c, s32 **, 0x4C), 0, 0, 0x40U);
    CopyTilesWithDefault(((u8 *)arg0) + 0x2880, 0x25, 0);
    CopyTilemapRectangle(&target_021a0b34, 0, 0, 0x20U, 0x18U, ((u8 *)arg0) + 0x2B28, 0, 0x18);
    var_r8 = 0;
    *M2C_FIELD(&target_021a0a6c, s16 **, 4) = 0x7FFF;
    *M2C_FIELD(&target_021a0a6c, s16 **, 0x1C) = 0x7FFF;
    M2C_FIELD(&target_020c94f4, s32 *, 0x1E8) = 6;
    do {
        SetControlVisibility((void *) ((var_r8 * 0x170) + (s32) (((u8 *)arg0) + 0x2CC0)), 0);
        var_r8 += 1;
    } while (var_r8 < 0x24);
    SetControlVisibility(((u8 *)arg0) + 0x5390, 1);
    SetControlVisibility(((u8 *)arg0) + 0x5500, 1);
    SetControlVisibility(((u8 *)arg0) + 0x5670, 1);
    M2C_FIELD(arg0, s16 *, 0x57F6) = 0x64;
    SetControlVisibility(((u8 *)arg0) + 0x57E0, 1);
    M2C_FIELD(arg0, s16 *, 0x5966) = 0x84;
    SetControlVisibility(((u8 *)arg0) + 0x5950, 1);
    SetControlVisibility(((u8 *)arg0) + 0x5AC0, 1);
    ((TitleSprite *)((u8 *)((u8 *)arg0) + 0x5500))->position(0x78000);
    M2C_FIELD(arg0, u16 *, 0x57D4) = (u16) (M2C_FIELD(arg0, u16 *, 0x57D4) & ~0xC00);
    M2C_FIELD(arg0, s32 *, 0x9820) = 0;
    M2C_FIELD(arg0, s32 *, 0x9824) = 0;
    M2C_FIELD(arg0, s32 *, 0x9828) = 0;
    M2C_FIELD(arg0, s8 *, 0x982C) = 0;
    M2C_FIELD(arg0, s8 *, 0x982D) = 0;
    ScrollIntroBackgroundRows(arg0);
    SetFadeLevelNegative(arg0, 0x13, 0);
    M2C_FIELD(arg0, s8 *, 0x983A) = 0;
    M2C_FIELD(arg0, s8 *, 0x983B) = 0;
    M2C_FIELD(arg0, s32 *, 0x9800) = 0xE;
}