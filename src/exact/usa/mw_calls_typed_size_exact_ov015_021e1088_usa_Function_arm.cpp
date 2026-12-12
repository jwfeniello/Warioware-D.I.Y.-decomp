/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawRuleBackgroundPreview ov015_021e1088_usa_Function
#define FillTilemapRange target_02008e20
#define GetBoundedSceneEditorEntry target_021e1a48
#define InitCanvasSurface target_01ff82f0
#define FillBufferRange target_01ff8398
#define IsSceneRecordSlotFree target_02030b08
#define GetSpriteTileOffsetForEngine target_020168f8
#define DrawTileGraphicToLayers target_020169b0
#define DrawTiledWindow target_0200910c
#define DrawScaledObjectFrame target_0202ce24
#define SampleRuleBackgroundPreview target_021e16e8
/* NAMES END */
typedef unsigned char u8;
typedef signed short s16;
typedef int s32;
typedef unsigned int u32;

extern "C" {
void FillTilemapRange(u8 *a, int b);
u8 *GetBoundedSceneEditorEntry(u8 *a);
void InitCanvasSurface(u8 *a, int x, int y);
void FillBufferRange(u8 *a, int b);
int IsSceneRecordSlotFree(u32 a, u32 b);
void GetSpriteTileOffsetForEngine(u8 *a);
void DrawTileGraphicToLayers(u8 *a, int x, int y, int c, int d, int e, int f);
void DrawTiledWindow(u8 *a, int x, int y, int w, int h, u8 *p);
void DrawScaledObjectFrame(u32 a, u8 *b, s32 c, s32 d, s32 e, int f, int g, int h, int i, int j);
void SampleRuleBackgroundPreview(u8 *a, u32 b, u8 *c, int d, int e, int f, int g, int h);

extern u8 target_021a0b20[];
extern u32 target_021cb850;
extern u32 target_020c0b68;
}

#define S16(p, off) (*(s16 *)((p) + (off)))
#define S32(p, off) (*(s32 *)((p) + (off)))

#define FINISH()                                                              \
    GetSpriteTileOffsetForEngine(o + 0x12528);                                             \
    DrawTileGraphicToLayers(o + 0x12528, ((0x100 - S16(r, 0x10)) / 2) / 8,           \
                    ((0xc0 - S16(r, 0x12)) / 2) / 8, 0, 1, 0, 0)

extern "C" void DrawRuleBackgroundPreview(u8 *o)
{
    u8 *bg = target_021a0b20;
    u8 *r;
    FillTilemapRange(bg, 0);
    FillTilemapRange(bg, 0x5080);
    r = GetBoundedSceneEditorEntry(o);
    InitCanvasSurface(o + 0x12500, S16(r, 0x10) / 8, S16(r, 0x12) / 8);
    FillBufferRange(o + 0x12500, 0);
    u32 *gp = &target_021cb850;
    int fail = IsSceneRecordSlotFree(*gp, target_020c0b68) == 0;
    if (fail) {
        FINISH();
        return;
    }
    {
        int x = ((0x100 - S16(r, 0x10)) / 2) / 8;
        int y = ((0xc0 - S16(r, 0x12)) / 2) / 8;
        DrawTiledWindow(bg, x - 1, y - 1, S16(r, 0x10) / 8 + 2,
                        S16(r, 0x12) / 8 + 2, o + 0x12598);
    }
    if (S32(r, 0) >= 0)
        DrawScaledObjectFrame(*gp, o + 0x12500, S32(r, 0), S32(r, 4), S32(r, 8),
                        S16(r, 0xc), S16(r, 0xe), S16(r, 0x10), S16(r, 0x12), 1);
    else
        SampleRuleBackgroundPreview(o, *gp, o + 0x12500, S16(r, 0xc), S16(r, 0xe),
                        S16(r, 0x10), S16(r, 0x12), 1);
    FINISH();
}
