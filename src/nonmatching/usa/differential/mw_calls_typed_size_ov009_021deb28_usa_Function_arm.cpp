/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define AttachChildToVector_02010eb0 target_02010eb0
#define FillTilemapRange target_02008e20
#define FillTileRect_02008ec0 target_02008ec0
#define LoadScreenTilemap target_02009380
#define LoadCharacterGraphicsFile target_020088e0
#define LoadSceneCharResource target_0200aff0
#define SetSceneLayerParams target_02008ddc
#define LoadAndRegisterPaletteFile target_0200b288
#define LoadAndRegisterTextureFile target_0200b360
#define LoadBgPaletteSlot target_020085c0
#define SetControlVisibility target_0200ea20
#define DrawTaggedEntryLabel target_021e0dcc
#define CopyTilemapRectangle target_0200906c
#define CommitRecordSlotSave target_021e0f7c
#define DrawRecordListRow target_021e3cb0
#define AdvanceTileAnimationFrame target_021e1d2c
#define ReleaseSceneResourceSlots target_021df5ac
#define InitializeScenePromptControls target_02035678
#define LoadMessageBank target_0200c2e0
#define DestructSceneBase target_02003b50
#define ApplyDisplaySettings target_02003e9c
#define LoadTwoResources target_0200136c
#define GetSpriteShapeSizeIndex target_02007eb0
#define LoadSceneResourceDefault target_02007a58
#define ResetBackgroundLayers target_02009b20
#define AttachSpriteWidgetToVector target_020114b0
#define SizeMenuScrollBar target_021e0098
#define GetBitmapPixel target_0200962c
#define AdvanceSequenceCounter target_02001c50
#define SetWidgetSpritePriority target_0200a90c
#define ShowControlWithParams target_02012198
#define ApplySpriteOnce target_02005bbc
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

#define U8(o) (*(u8 *)(self + (o)))
#define U16(o) (*(u16 *)(self + (o)))
#define S16(o) (*(s16 *)(self + (o)))
#define U32(o) (*(u32 *)(self + (o)))
#define S32(o) (*(s32 *)(self + (o)))
#define G32(o) (*(s32 *)(target_020c94f4 + (o)))
#define OWNER (self != 0 ? self + 0x38 : (u8 *)0)

extern "C" {
extern u8 target_020c94f4[];
extern u8 target_021a2760[];
extern u8 target_021a0a6c[];
extern u8 target_021a0ad0[];
extern u8 target_021a0ae4[];
extern u8 target_021a0af8[];
extern u8 target_021a0b0c[];
extern u8 target_021a0b20[];
extern u8 target_021a0b34[];
extern u8 target_021a0b48[];
extern u8 target_021a2d24[];
extern u8 target_021a5855[];
extern u32 target_020bfc00[];
extern s32 target_021e0f60[];
extern s32 CommitRecordSlotSave[];
extern char target_021e3c6c[];
extern char target_021e3c7c[];
extern char target_021e3c8c[];
extern char target_021e3c9c[];
extern char DrawRecordListRow[];
extern char target_021e3cc4[];
extern char target_021e3cd8[];
extern char target_021e3cec[];
extern char target_021e3cfc[];
extern char target_021e3d10[];
extern char target_021e3d28[];
extern char target_021e3d3c[];
extern char target_021e3d4c[];
extern char target_021e3d5c[];
extern char target_021e3d6c[];
extern char target_021e3d7c[];
extern u8 AdvanceTileAnimationFrame[];
extern u8 target_021e236c[];
extern u8 target_021e1018[];
extern u8 target_021e206c[];
extern u8 target_021e10d8[];
extern u8 target_021e0f98[];

void ReleaseSceneResourceSlots(u8 *);
void InitializeScenePromptControls(u8 *);
void LoadMessageBank(void *, int);
void DestructSceneBase(void *);
void ApplyDisplaySettings(void *);
void LoadTwoResources(const char *);
int GetSpriteShapeSizeIndex(int);
void LoadSceneResourceDefault(void *, const char *, int);
void LoadCharacterGraphicsFile(int, const char *, int, int);
void LoadSceneCharResource(int, const char *, int, int);
void ResetBackgroundLayers(void *);
void SetSceneLayerParams(void *, int, int);
void FillTilemapRange(void *, int);
void LoadScreenTilemap(void *, const char *, int, int);
u32 LoadAndRegisterPaletteFile(void *, const char *, int);
u32 LoadAndRegisterTextureFile(void *, const char *, int);
void LoadBgPaletteSlot(int, int);
void AttachSpriteWidgetToVector(void *, void *, void *, int, void *, u32, u32, int);
void AttachChildToVector_02010eb0(void *, void *);
void SetControlVisibility(void *, int);
void SizeMenuScrollBar(u8 *);
void DrawTaggedEntryLabel(u8 *, int);
int GetBitmapPixel(void *, int);
void FillTileRect_02008ec0(void *, int, int, int, int, int);
void CopyTilemapRectangle(void *, int, int, int, int, void *, int, int);
void AdvanceSequenceCounter(void *, int);
void SetWidgetSpritePriority(void *);
void ShowControlWithParams(void *, int, int, int, int);
void ApplySpriteOnce(void *, int);

#define LOAD_PAL(slot, name) \
    LoadSceneResourceDefault(target_021a0a6c + 12 * GetSpriteShapeSizeIndex(slot), name, 0)

#define MAKE_LIST(a0, a1, tbl, n, lo, hi) \
    AttachSpriteWidgetToVector(self + (a0), self + (a1), tbl, n, OWNER, U32(lo), U32(hi), 0)

#define SET_FLAGS(p) \
    *(u16 *)((p) + 0x164) = (u16)((*(u16 *)((p) + 0x164) & ~0xc00) | 0x800)

#define DRAW_TAIL(r5)                                              \
    FillTileRect_02008ec0(target_021a0ae4, 2, 0, 0x1b, 1, r5);           \
    FillTileRect_02008ec0(target_021a0ae4, 1, 0x2e, 0x1c, 0x12, r5)

void ov009_021deb28_usa_Function(u8 *self)
{
    int i;
    int n;
    int idx;
    int r5;
    s32 v;

    ReleaseSceneResourceSlots(self);
    InitializeScenePromptControls(self);
    LoadMessageBank(target_021a2760, 0x21);
    DestructSceneBase(target_020c94f4);
    G32(0x130) = 0;
    G32(0x24) = 2;
    G32(0x64) = 1;
    G32(0x68) = 2;
    G32(0x6c) = 0;
    G32(0x13c) = 2;
    G32(0x18c) = 2;
    G32(0x190) = 3;
    G32(0x10) = 0x17;
    G32(0x138) = 0x13;
    ApplyDisplaySettings(target_020c94f4);
    LoadTwoResources(target_021e3c6c);

    LOAD_PAL(0x14, target_021e3c7c);
    LOAD_PAL(0x24, target_021e3c7c);
    LOAD_PAL(0x18, target_021e3c8c);
    LOAD_PAL(0x28, target_021e3c8c);

    LoadCharacterGraphicsFile(0x14, target_021e3c9c, 0, 1);
    LoadCharacterGraphicsFile(0x24, DrawRecordListRow, 0, 1);
    LoadSceneCharResource(0x10, target_021e3cc4, 0, 1);
    LoadSceneCharResource(0x20, target_021e3cd8, 0, 1);

    ResetBackgroundLayers(target_021a0ad0);
    SetSceneLayerParams(target_021a0b20, 2, 0);
    SetSceneLayerParams(target_021a0ae4, 2, 0);
    for (i = 0; i < 8; i++)
        target_021a0ad0[0x10 + i * 0x14] = 1;
    FillTilemapRange(target_021a0ae4, 0);
    FillTilemapRange(target_021a0af8, 0);
    FillTilemapRange(target_021a0b0c, 0);
    FillTilemapRange(target_021a0b20, 0);
    FillTilemapRange(target_021a0b34, 0);
    FillTilemapRange(target_021a0b48, 0);

    LoadScreenTilemap(target_021a0ad0, target_021e3cec, 0, 0);
    LoadScreenTilemap(target_021a0ae4, target_021e3cfc, 0, 0);
    LoadScreenTilemap(target_021a0af8, target_021e3d10, 0, 0);
    LoadScreenTilemap(target_021a0b20, target_021e3d28, 0, 0);
    LoadScreenTilemap(target_021a0b34, target_021e3d3c, 0, 0);
    target_021a0ad0[0x10] = 1;
    target_021a0ad0[0x24] = 1;
    target_021a0ad0[0x60] = 1;
    target_021a0ad0[0x74] = 1;

    U32(0x24c8) = LoadAndRegisterPaletteFile(self + 0x24d0, target_021e3d4c, 1);
    U32(0x24cc) = LoadAndRegisterTextureFile(self + 0x24d4, target_021e3d5c, 1);
    U32(0x24d8) = LoadAndRegisterPaletteFile(self + 0x24e0, target_021e3d6c, 0);
    U32(0x24dc) = LoadAndRegisterTextureFile(self + 0x24e4, target_021e3d7c, 0);

    for (i = 0x14; i < 0x18; i++)
        LoadBgPaletteSlot(i, 0);
    for (i = 0x24; i < 0x28; i++)
        LoadBgPaletteSlot(i, 0);

    MAKE_LIST(0x3be8, 0x3cc0, AdvanceTileAnimationFrame, 1, 0x24d0, 0x24d4);
    MAKE_LIST(0x3e30, 0x3f08, target_021e236c, 0x64, 0x24d0, 0x24d4);
    MAKE_LIST(0xcec8, 0xcfa0, target_021e1018, 3, 0x24d0, 0x24d4);
    MAKE_LIST(0xd3f0, 0xd4c8, target_021e206c, 0xc, 0x24d0, 0x24d4);
    MAKE_LIST(0xe608, 0xe6e0, target_021e10d8, 0x1b, 0x24e0, 0x24e4);
    MAKE_LIST(0x10db0, 0x10e88, target_021e0f98, 2, 0x24d0, 0x24d4);

    AttachChildToVector_02010eb0(self + 0x38, self + 0x3e30);
    AttachChildToVector_02010eb0(self + 0x38, self + 0xcec8);
    AttachChildToVector_02010eb0(self + 0x38, self + 0xd3f0);
    AttachChildToVector_02010eb0(self + 0x38, self + 0xe608);
    AttachChildToVector_02010eb0(self + 0x38, self + 0x3be8);
    AttachChildToVector_02010eb0(self + 0x38, self + 0x10db0);
    AttachChildToVector_02010eb0(self + 0x38, self + 0x11168);

    *(u8 **)(self + 0x111c0) = OWNER;
    U8(0x11189) |= 1;

    for (i = 0; i < 0x14; i++) {
        u8 *base = self + 0x3f08;
        u8 *a = base + i * 0x170;
        u8 *b = base + (i + 0x14) * 0x170;
        u8 *c = base + (i + 0x28) * 0x170;
        u8 *d = base + (i + 0x3c) * 0x170;
        SET_FLAGS(a);
        SET_FLAGS(b);
        SET_FLAGS(c);
        SET_FLAGS(d);
        a[0xde] = 2;
        b[0xde] = 2;
        c[0xde] = 2;
        d[0xde] = 0;
    }
    U8(0xd07e) = 1;
    U8(0xd1ee) = 3;
    U8(0xd35e) = 3;

    U32(0x11258) = 0;
    for (i = 0; i < 0x80; i++) {
        if (target_021a2d24[0x2bb1 + i] != 0)
            U32(0x11258)++;
    }
    if (U32(0x11258) == 0)
        SetControlVisibility(self + 0xcfa0, 0);

    SizeMenuScrollBar(self);
    idx = target_021a5855[U32(0x1125c)];
    n = S32(0x11258) - 1;
    U32(0x11260) = idx;
    if (U8(0x24e8 + idx) == 0)
        DrawTaggedEntryLabel(self, idx);

    U16(0xd296) = (u16)(S16(0x3f1e) + n * 0x13 + 0xf);
    r5 = GetBitmapPixel(target_021a0ae4, 0);
    if (U32(0x11258) == 0) {
        FillTileRect_02008ec0(target_021a0ae4, 2, 0, 0x1b, 0x13, r5);
        FillTileRect_02008ec0(target_021a0ae4, 2, 0, 0x1b, 1, r5);
        DRAW_TAIL(r5);
    } else if (n < 7) {
        FillTileRect_02008ec0(target_021a0ae4, 2, target_021e0f60[n], 0x1b, CommitRecordSlotSave[n], r5);
        FillTileRect_02008ec0(target_021a0ae4, 2, 0, 0x1b, 1, r5);
        DRAW_TAIL(r5);
    } else {
        CopyTilemapRectangle(target_021a0ae4, 0, 0x13, 0x1c, 0x13, target_021a0ae4, 0, 0);
        CopyTilemapRectangle(target_021a0ae4, 0, 0x26, 0x1c, 0x13, target_021a0ae4, 0, 0);
        DRAW_TAIL(r5);
    }

    U32(0x11248) = 0;
    AdvanceSequenceCounter(self + 0x11244, 0);

    U32(0x112a4) = 0xa0;
    G32(0x1e0) = -0xa0;
    U16(0xe61e) = (u16)U32(0x112a4);
    U32(0x11264) = (u32)-0x98;
    G32(0xc0) = -0x98;
    v = -S32(0x11264);
    U16(0x3e46) = (u16)(v % 0xab);
    U16(0xcede) = (u16)(-S32(0x11264));

    U8(0x3c08) |= 0x80;
    U8(0x3e50) |= 0x80;
    U8(0xd410) |= 0x80;
    U8(0x110d7) |= 1;
    SetWidgetSpritePriority(self + 0x110c0);

    if (U32(0x11258) == 0)
        SetControlVisibility(self + 0x3e30, 0);

    for (i = 0; i < 0x10; i++) {
        if (U8(0x24e8 + i) == 0)
            DrawTaggedEntryLabel(self, i);
    }

    ShowControlWithParams(self + 0x11168, 1, 0x10, 1, 1);
    U32(0x1121c) = target_020bfc00[0];
    U32(0x11220) = target_020bfc00[1];
    ApplySpriteOnce(self + 0x128, 0x13a);
}
}
