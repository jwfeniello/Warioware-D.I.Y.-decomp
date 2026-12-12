/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AttachChildToVector_02010eb0 target_02010eb0
#define SetSpriteAnimParams target_020118bc
#define SetSpriteAnimationIndex target_0200aa2c
#define SetControlVisibility target_0200ea20
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadCharacterGraphicsFile target_020088e0
#define LoadScreenTilemap target_02009380
#define LoadPaletteFromBuffer target_02007b0c
#define LoadSceneResourceDefault target_02007a58
#define SetSceneLayerParams target_02008ddc
#define LoadSceneResourceFile target_0200b0d8
#define gMessageBank target_021a2760
#define LoadTwoResources target_0200136c
#define ApplySpriteIfEnabled target_02005b84
#define FillTilemapRange target_02008e20
#define LoadMessageBank target_0200c2e0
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
extern M2C_UNK target_021a0ad0;
extern M2C_UNK target_021a0ae4;
extern M2C_UNK target_021a0af8;
extern M2C_UNK target_021a0b34;
extern M2C_UNK target_021a0b48;
extern M2C_UNK target_021a0b70;
extern M2C_UNK target_021f185c;
extern M2C_UNK target_021f18a0;
extern s32 gMessageBank;
extern s32 target_021f17a8;
extern s32 target_021f1808;
extern s32 target_021f1818;
extern s32 target_021f1828;
extern s32 target_021f1838;
extern s32 target_021f184c;
extern s32 target_021f186c;
extern s32 target_021f1880;
extern s32 target_021f1890;
s32 GetSpriteShapeSizeIndex(s32);
u32 LoadPaletteFromBuffer(void *, void *, s32);
void LoadTwoResources(M2C_UNK *);
void ApplySpriteIfEnabled(void *, s32);
void LoadSceneResourceDefault(s32, M2C_UNK *, s32);
void LoadCharacterGraphicsFile(s32, M2C_UNK *, s32, s32);
void SetSceneLayerParams(void *, s16, s32);
void FillTilemapRange(void *, u16);
void LoadScreenTilemap(void *, M2C_UNK *, s32, s32);
void SetSpriteAnimationIndex(void *, s16);
void LoadSceneResourceFile(void *, s32, s32, s32, u8);
void LoadMessageBank(M2C_UNK *, s32);
void SetControlVisibility(void *, s32);
void AttachChildToVector_02010eb0(void *, void *);
void SetSpriteAnimParams(void *, s32, s32, s32);

void ov024_021e9340_usa_optimizer_match(void *arg0) {
    s32 temp_r8;
    s32 temp_r9;
    s32 var_r7;
    s32 var_r7_2;
    s32 var_r7_3;
    s32 var_r8;
    void *temp_r11;
    void *temp_r1;
    void *temp_r2;
    void *temp_r9_2;

    LoadTwoResources(&target_021f17a8);
    M2C_FIELD(&target_020c94f4, s32 *, 0x10) = 0x17;
    M2C_FIELD(&target_020c94f4, s32 *, 0x138) = 0x17;
    M2C_FIELD(&target_020c94f4, s32 *, 0x34) = 2;
    SetSceneLayerParams(&target_021a0af8, 2, 0);
    M2C_FIELD(&target_020c94f4, s32 *, 0x15C) = 2;
    SetSceneLayerParams(&target_021a0b48, 2, 0);
    M2C_FIELD(&target_020c94f4, s32 *, 0x30) = 7;
    M2C_FIELD(&target_020c94f4, s32 *, 0x158) = 7;
    M2C_FIELD(&target_020c94f4, s32 *, 0x48) = 6;
    M2C_FIELD(&target_020c94f4, s32 *, 0x170) = 6;
    M2C_FIELD(&target_020c94f4, s32 *, 0x64) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x68) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x6C) = 2;
    M2C_FIELD(&target_020c94f4, s32 *, 0x18C) = 0;
    M2C_FIELD(&target_020c94f4, s32 *, 0x190) = 1;
    M2C_FIELD(&target_020c94f4, s32 *, 0x194) = 2;
    LoadPaletteFromBuffer((void *) ((0xC * GetSpriteShapeSizeIndex(0x14)) + (s32) &target_021a0a6c), &target_021f18a0, 0);
    LoadPaletteFromBuffer((void *) ((0xC * GetSpriteShapeSizeIndex(0x24)) + (s32) &target_021a0a6c), &target_021f18a0, 0);
    LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x18)) + (s32) &target_021a0a6c, &target_021f1808, 0);
    LoadSceneResourceDefault((0xC * GetSpriteShapeSizeIndex(0x28)) + (s32) &target_021a0a6c, &target_021f1808, 0);
    LoadCharacterGraphicsFile(0x15, &target_021f1818, 0, 0);
    LoadCharacterGraphicsFile(0x16, &target_021f1828, 0, 0);
    LoadCharacterGraphicsFile(0x25, &target_021f1838, 0, 0);
    LoadCharacterGraphicsFile(0x26, &target_021f184c, 0, 0);
    LoadSceneResourceFile(&target_021a0b70, 0x10, (s32) &target_021f185c, 0, 0U);
    LoadSceneResourceFile(&target_021a0b70, 0x20, (s32) &target_021f185c, 0, 0U);
    LoadScreenTilemap(&target_021a0ae4, &target_021f186c, 0, 0);
    LoadScreenTilemap(&target_021a0af8, &target_021f1880, 0, 0);
    FillTilemapRange(&target_021a0b34, 0U);
    LoadScreenTilemap(&target_021a0b48, &target_021f1890, 0, 0);
    M2C_FIELD(&target_021a0ad0, s8 *, 0x38) = 1;
    M2C_FIELD(&target_021a0ad0, s8 *, 0x88) = 1;
    M2C_FIELD(&target_021a0ad0, s8 *, 0x9C) = 1;
    SetSpriteAnimParams(arg0 + 0x44998, M2C_FIELD(arg0, s32 *, 0x422F4), M2C_FIELD(arg0, s32 *, 0x422F8), 0);
    M2C_FIELD(arg0, s16 *, 0x44B04) = 0x28;
    SetSpriteAnimationIndex(arg0 + 0x44A60, 1);
    M2C_FIELD(arg0, s16 *, 0x449AC) = 0x2A;
    M2C_FIELD(arg0, s16 *, 0x449AE) = 0x16;
    SetControlVisibility(arg0 + 0x44998, 0);
    SetSpriteAnimParams(arg0 + 0x44B08, M2C_FIELD(arg0, s32 *, 0x422F4), M2C_FIELD(arg0, s32 *, 0x422F8), 0);
    M2C_FIELD(arg0, s16 *, 0x44C74) = 0x28;
    SetSpriteAnimationIndex(arg0 + 0x44BD0, 5);
    M2C_FIELD(arg0, s16 *, 0x44B1C) = 0x9A;
    M2C_FIELD(arg0, s16 *, 0x44B1E) = 0x41;
    SetSpriteAnimParams(arg0 + 0x44C78, M2C_FIELD(arg0, s32 *, 0x422F4), M2C_FIELD(arg0, s32 *, 0x422F8), 0);
    M2C_FIELD(arg0, s16 *, 0x44DE4) = 0x18;
    SetSpriteAnimationIndex(arg0 + 0x44D40, 0xD);
    SetControlVisibility(arg0 + 0x44C78, 0);
    SetSpriteAnimParams(arg0 + 0x44DE8, M2C_FIELD(arg0, s32 *, 0x422F4), M2C_FIELD(arg0, s32 *, 0x422F8), 0);
    M2C_FIELD(arg0, s16 *, 0x44F54) = 0x18;
    SetSpriteAnimationIndex(arg0 + 0x44EB0, 0xC);
    SetControlVisibility(arg0 + 0x44DE8, 0);
    var_r8 = 0;
    do {
        temp_r9 = var_r8 * 0x170;
        temp_r11 = arg0 + 0x44F58 + temp_r9;
        SetSpriteAnimParams(temp_r11, M2C_FIELD(arg0, s32 *, 0x422F4), M2C_FIELD(arg0, s32 *, 0x422F8), 0);
        SetSpriteAnimationIndex(temp_r11 + 0xC8, 0x11);
        var_r8 += 1;
        temp_r1 = arg0 + temp_r9;
        M2C_FIELD(temp_r1, s16 *, 0x44F6C) = 0x4B;
        M2C_FIELD(temp_r1, s16 *, 0x44F6E) = 0x50;
    } while (var_r8 < 2);
    M2C_FIELD(arg0, s16 *, 0x450C4) = 0x18;
    M2C_FIELD(arg0, s16 *, 0x45234) = 0x28;
    SetControlVisibility(arg0 + 0x450C8, 0);
    SetSpriteAnimParams(arg0 + 0x45238, M2C_FIELD(arg0, s32 *, 0x422F4), M2C_FIELD(arg0, s32 *, 0x422F8), 0);
    M2C_FIELD(arg0, s16 *, 0x453A4) = 0x28;
    SetSpriteAnimationIndex(arg0 + 0x45300, 9);
    SetControlVisibility(arg0 + 0x45238, 0);
    SetSpriteAnimParams(arg0 + 0x453A8, M2C_FIELD(arg0, s32 *, 0x422F4), M2C_FIELD(arg0, s32 *, 0x422F8), 0);
    M2C_FIELD(arg0, s16 *, 0x45514) = 0x28;
    SetSpriteAnimationIndex(arg0 + 0x45470, 0);
    SetControlVisibility(arg0 + 0x453A8, 0);
    M2C_FIELD(arg0, s16 *, 0x453BC) = 0x4B;
    M2C_FIELD(arg0, s16 *, 0x453BE) = 0x94;
    var_r7 = 0;
    do {
        temp_r8 = var_r7 * 0x170;
        temp_r9_2 = arg0 + 0x45518 + temp_r8;
        SetSpriteAnimParams(temp_r9_2, M2C_FIELD(arg0, s32 *, 0x422F4), M2C_FIELD(arg0, s32 *, 0x422F8), 0);
        SetSpriteAnimationIndex(temp_r9_2 + 0xC8, 0x15);
        SetControlVisibility(temp_r9_2, 0);
        temp_r2 = arg0 + temp_r8;
        var_r7 += 1;
        M2C_FIELD(temp_r2, s16 *, 0x4552C) = 0x4B;
        M2C_FIELD(temp_r2, s16 *, 0x4552E) = 0x94;
    } while (var_r7 < 2);
    M2C_FIELD(arg0, s16 *, 0x45684) = 0x18;
    M2C_FIELD(arg0, s16 *, 0x457F4) = 0x28;
    SetSpriteAnimParams(arg0 + 0x457F8, M2C_FIELD(arg0, s32 *, 0x422F4), M2C_FIELD(arg0, s32 *, 0x422F8), 0);
    M2C_FIELD(arg0, s16 *, 0x45964) = 0x18;
    SetControlVisibility(arg0 + 0x457F8, 0);
    SetSpriteAnimParams(arg0 + 0x45968, M2C_FIELD(arg0, s32 *, 0x422F4), M2C_FIELD(arg0, s32 *, 0x422F8), 0);
    SetSpriteAnimationIndex(arg0 + 0x45A30, 0);
    M2C_FIELD(arg0, s16 *, 0x45AD4) = 0x18;
    SetControlVisibility(arg0 + 0x45968, 0);
    M2C_FIELD(arg0, s16 *, 0x4597C) = 0x4B;
    M2C_FIELD(arg0, s16 *, 0x4597E) = 0x28;
    AttachChildToVector_02010eb0(arg0 + 0x2704, arg0 + 0x44998);
    AttachChildToVector_02010eb0(arg0 + 0x2704, arg0 + 0x44B08);
    AttachChildToVector_02010eb0(arg0 + 0x2704, arg0 + 0x44C78);
    AttachChildToVector_02010eb0(arg0 + 0x2704, arg0 + 0x44DE8);
    AttachChildToVector_02010eb0(arg0 + 0x2704, arg0 + 0x457F8);
    var_r7_2 = 0;
    do {
        AttachChildToVector_02010eb0(arg0 + 0x2704, (void *) ((var_r7_2 * 0x170) + (s32) (arg0 + 0x44F58)));
        var_r7_2 += 1;
    } while (var_r7_2 < 2);
    AttachChildToVector_02010eb0(arg0 + 0x2704, arg0 + 0x45238);
    AttachChildToVector_02010eb0(arg0 + 0x2704, arg0 + 0x453A8);
    var_r7_3 = 0;
    do {
        AttachChildToVector_02010eb0(arg0 + 0x2704, (void *) ((var_r7_3 * 0x170) + (s32) (arg0 + 0x45518)));
        var_r7_3 += 1;
    } while (var_r7_3 < 2);
    AttachChildToVector_02010eb0(arg0 + 0x2704, arg0 + 0x45968);
    AttachChildToVector_02010eb0(arg0 + 0x2704, arg0 + 0x45AD8);
    LoadMessageBank(&gMessageBank, 0x38);
    M2C_FIELD(arg0, s16 *, 0x45AEC) = 0x80;
    M2C_FIELD(arg0, s16 *, 0x45AEE) = 0x96;
    M2C_FIELD(arg0, s32 *, 0x44748) = 0;
    M2C_FIELD(arg0, s32 *, 0x45BB4) = 0;
    M2C_FIELD(arg0, s32 *, 0x45BB8) = 0;
    M2C_FIELD(arg0, s32 *, 0x45BBC) = 0xC0000;
    ApplySpriteIfEnabled(arg0 + 0x411C8, 0x1F9);
    M2C_FIELD(arg0, s8 *, 0x46304) = 0;
    M2C_FIELD(arg0, s8 *, 0x46305) = 0;
    M2C_FIELD(arg0, s8 *, 0x46306) = 0;
}
