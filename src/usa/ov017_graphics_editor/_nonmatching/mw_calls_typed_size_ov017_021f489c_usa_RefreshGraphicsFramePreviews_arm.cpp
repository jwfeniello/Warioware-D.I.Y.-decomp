/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshGraphicsFramePreviews ov017_021f489c_usa_RefreshGraphicsFramePreviews
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define gGraphicsEditFrame target_021a2c88
#define SetMotionOffset target_0200e560
#define gSaveWriteRecord target_021cb850
#define gGraphicsEditObject target_021a2bcc
#define gGraphicsEditAnimation target_021a2c8c
#define WritePackedTileRegion target_01ff8bc4
#define CopyToVram target_020086d8
#define MoveGraphicsWidget target_021e30a0
#define GetObjectSize target_02030fec
#define GetObjectArtFrameCount target_02031458
#define GetObjectFrameTiles_02031498 target_02031498
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitObjectFrameCanvas target_02035d60
#define ReadPackedTileRegion target_01ff8ab0
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
#define SetEntryAnimation target_02011960
#define GetSpriteTileNumber target_0200aa84
#define PlaceDisplayObjectAt target_0200ef78
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

struct Preview {
    int type;
    u8 *data;
    u32 size;
    u8 pad[28];
};

extern "C" {
extern u8 *gSaveWriteRecord;
extern s32 gGraphicsEditObject;
extern s32 gGraphicsEditAnimation;
extern s32 gGraphicsEditFrame;
int GetObjectSize(u8 *ctx, int a);
int GetObjectArtFrameCount(u8 *ctx, int a, int b);
u8 *GetObjectFrameTiles_02031498(u8 *ctx, int a, int b, int c);
void ConstructImageBuffer(Preview *p);
void DestructImageBuffer(Preview *p);
void InitObjectFrameCanvas(Preview *p, int type);
void ReadPackedTileRegion(u8 *src, u8 *dst);
void WritePackedTileRegion(Preview *p, u8 *data);
u8 *AllocWithFlags(int a, int b);
void FreeHeapLocked(u8 *p);
void CopyToVram(int a, u8 *data, u32 offset, u32 size);
void SetEntryAnimation(u8 *obj, int a, int b);
void SetSpriteAnimationIndex(u8 *obj, s16 v);
int GetSpriteTileNumber(u8 *obj);
void SetControlVisibility(u8 *obj, int visible);
void SetMotionOffset(u8 *obj, s16 x, s16 y);
void PlaceDisplayObjectAt(u8 *obj, u8 *target);
void MoveGraphicsWidget(u8 *obj, s16 x, s16 y);
}

#define FLD(p, off, T) (*(T *)((u8 *)(p) + (off)))
#define OBJ(base, i) (self + (base) + (i) * 0x170)

#define SEL (((s32 *)(self + 0x1c000))[0xdbc / 4])
#define D90 (((s32 *)(self + 0x1c000))[0xd90 / 4])

/* Fills the second stage of the frame picker: the cels of the picked
 * animation in a 2 x 2 grid with their numbers; the cel being edited is
 * marked. */
extern "C" void RefreshGraphicsFramePreviews(u8 *self, int upload)
{
    int type = GetObjectSize(gSaveWriteRecord, gGraphicsEditObject);
    int n = GetObjectArtFrameCount(gSaveWriteRecord, gGraphicsEditObject, SEL);
    Preview preview;
    int off;

    for (int i = 0; i < 4; i++) {
        u8 *o = OBJ(0x19598, i);
        SetSpriteAnimationIndex(o + 0xc8, (s16)(i + 0x90));
        MoveGraphicsWidget(o, (s16)(-12 - (D90 + 1) * 8), -12);
        o = OBJ(0x1b240, i);
        SetSpriteAnimationIndex(o + 0xc8, (s16)(i + 0x90));
        MoveGraphicsWidget(o, (s16)(-12 - (D90 + 1) * 8), -12);
        SetControlVisibility(OBJ(0x1a100, i), 0);
        SetControlVisibility(OBJ(0x1a6c0, i), 0);
        o = OBJ(0x1ac80, i);
        SetSpriteAnimationIndex(o + 0xc8, (s16)(type + 0x7e));
    }
    for (int i = 0; i < n; i++) {
        u8 *o = OBJ(0x19598, i);
        SetSpriteAnimationIndex(o + 0xc8, (s16)(i + 0x88));
        o = OBJ(0x1b240, i);
        SetSpriteAnimationIndex(o + 0xc8, (s16)(i + 0x88));
        SetControlVisibility(OBJ(0x1a100, i), 1);
        SetControlVisibility(OBJ(0x1a6c0, i), 1);
        o = OBJ(0x1ac80, i);
        SetSpriteAnimationIndex(o + 0xc8, (s16)(type + 0x76));
    }
    off = (type + 1) * 8;
    for (int i = 0; i < 4; i++) {
        u8 *o;
        SetControlVisibility(OBJ(0x18458, i), 0);
        o = OBJ(0x18fd8, i);
        SetSpriteAnimationIndex(o + 0xc8, (s16)(type + 0x7e));
        SetControlVisibility(OBJ(0x18a18, i), 0);
        o = self + i * 0xd8;
        FLD(o, 0x19dba, u16) = (u16)off;
        FLD(o, 0x19dbc, u16) = (u16)off;
    }
    SetControlVisibility(self + 0x19b58, 0);
    SetControlVisibility(self + 0x1b800, 0);

    ConstructImageBuffer(&preview);
    InitObjectFrameCanvas(&preview, type);
    for (int i = 0; i < 4; i++) {
        s16 x = (s16)((i % 2) * 100 - 0x32);
        s16 y = (s16)((i / 2) * 0x46 - 0x23);
        SetMotionOffset(self + 0x180f8 + i * 0xd8, (s16)(x + 0x6a), (s16)(y + 0x64));
        SetMotionOffset(self + 0x19da0 + i * 0xd8, (s16)(x + 0x80), (s16)(y + 0x60));
        if (i < n) {
            u8 *o;
            u32 tile;
            SetControlVisibility(OBJ(0x18458, i), 1);
            o = OBJ(0x18fd8, i);
            SetSpriteAnimationIndex(o + 0xc8, (s16)(type + 0x76));
            o = OBJ(0x18a18, i);
            SetControlVisibility(o, 1);
            if (SEL == gGraphicsEditAnimation && i == gGraphicsEditFrame) {
                SetControlVisibility(self + 0x19b58, 1);
                SetMotionOffset(self + 0x19b58, (s16)(x + 0x5e - (D90 + 1) * 8), (s16)(y + 0x74));
                SetControlVisibility(self + 0x1b800, 1);
                SetMotionOffset(self + 0x1b800, (s16)(x + 0x74 - (D90 + 1) * 8), (s16)(y + 0x70));
            }
            tile = (u16)GetSpriteTileNumber(o + 0xc8);
            if (gGraphicsEditAnimation == SEL && gGraphicsEditFrame == i) {
                u8 *data = AllocWithFlags(
                    FLD(self + gGraphicsEditFrame * 256 + (((s32 *)(self + 0x1d000))[0xd40 / 4]) * 128, 0x1ce48, s32), 0);
                ReadPackedTileRegion(self + 0x1ce40 + gGraphicsEditFrame * 256 + (((s32 *)(self + 0x1d000))[0xd40 / 4]) * 128, data);
                WritePackedTileRegion(&preview, data);
                FreeHeapLocked(data);
            } else {
                WritePackedTileRegion(&preview, GetObjectFrameTiles_02031498(gSaveWriteRecord, gGraphicsEditObject, SEL, i));
            }
            CopyToVram(0x28, preview.data, tile << 7, preview.size);
            if (upload) CopyToVram(0x18, preview.data, tile << 7, preview.size);
        }
    }
    if (upload) {
        FLD(self, 0x1cdc0, s32) = 0;
        u8 *w = self + 0x178f0;
        PlaceDisplayObjectAt(w, self + 0x19da0);
        SetEntryAnimation(w, 1, type);
    }
    DestructImageBuffer(&preview);
}
