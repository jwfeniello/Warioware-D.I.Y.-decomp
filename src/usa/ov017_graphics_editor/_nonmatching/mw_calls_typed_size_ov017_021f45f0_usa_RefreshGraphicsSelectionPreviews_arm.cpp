/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshGraphicsSelectionPreviews ov017_021f45f0_usa_RefreshGraphicsSelectionPreviews
#define gSaveWriteRecord target_021cb850
#define gGraphicsEditObject target_021a2bcc
#define gGraphicsEditFrame target_021a2c88
#define SetEntryAnimation target_02011960
#define WritePackedTileRegion target_01ff8bc4
#define SetSpriteAnimationIndex target_0200aa2c
#define gGraphicsEditAnimation target_021a2c8c
#define gMessageBank target_021a2760
#define GetObjectSize target_02030fec
#define GetObjectArtFrameCount target_02031458
#define GetObjectFrameTiles_02031498 target_02031498
#define GetObjectArtName target_02031018
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitObjectFrameCanvas target_02035d60
#define ReadPackedTileRegion target_01ff8ab0
#define AllocWithFlags target_02002730
#define FreeHeapLocked target_0200274c
#define CopyToVram target_020086d8
#define GetMessageString target_0200c3cc
#define GetSpriteTileNumber target_0200aa84
#define DrawSpriteText_020376c4 target_020376c4
#define PlaceDisplayObjectAt target_0200ef78
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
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
extern u8 gMessageBank[];
int GetObjectSize(u8 *ctx, int a);
int GetObjectArtFrameCount(u8 *ctx, int a, int b);
u8 *GetObjectFrameTiles_02031498(u8 *ctx, int a, int b, int c);
int GetObjectArtName(u8 *ctx, int a, int b);
void ConstructImageBuffer(Preview *p);
void DestructImageBuffer(Preview *p);
void InitObjectFrameCanvas(Preview *p, int type);
void ReadPackedTileRegion(u8 *src, u8 *dst);
void WritePackedTileRegion(Preview *p, u8 *data);
u8 *AllocWithFlags(int a, int b);
void FreeHeapLocked(u8 *p);
void CopyToVram(int a, u8 *data, u32 offset, u32 size);
int GetMessageString(u8 *p, int a);
void SetEntryAnimation(u8 *obj, int a, int b);
void SetSpriteAnimationIndex(u8 *obj, int v);
int GetSpriteTileNumber(u8 *obj);
void DrawSpriteText_020376c4(u8 *obj, int res, int a);
void PlaceDisplayObjectAt(u8 *obj, u8 *target);
}

#define FLD(p, off, T) (*(T *)((u8 *)(p) + (off)))
#define BTN(i) (self + 0x14af0 + (i) * 0x170)
#define SEL FLD(self, 0x1cdbc, s32)

/* Fills the first stage of the frame picker: for each of the object's four
 * animations its name, its number of cels and its first cel, and puts the
 * cursor on the one picked. */
extern "C" void RefreshGraphicsSelectionPreviews(u8 *self)
{
    int type = GetObjectSize(gSaveWriteRecord, gGraphicsEditObject);
    Preview preview;
    int i, f;

    ConstructImageBuffer(&preview);
    InitObjectFrameCanvas(&preview, type);
    for (i = 0; i < 4; i++) {
        int count = GetObjectArtFrameCount(gSaveWriteRecord, gGraphicsEditObject, i);
        u8 *btns = self + 0x14af0;
        u8 *button = btns + (i + 20) * 0x170;
        u8 *icon = btns + (i + 24) * 0x170;
        u8 *row = btns + (i * 4) * 0x170;
        if (SEL == -1 && count != 0) SEL = i;
        SetEntryAnimation(button, 0, type);
        for (f = 0; f < 4; f++) SetEntryAnimation(row + f * 0x170, 0, f < count ? 0 : 4);
        if (count != 0) {
            u32 tile;
            SetSpriteAnimationIndex(icon + 0xc8, i + 0x99);
            button[0x20] &= ~0x80;
            tile = (u16)GetSpriteTileNumber(icon + 0xc8);
            if (gGraphicsEditAnimation == i && gGraphicsEditFrame == 0) {
                u8 *data = AllocWithFlags(
                    FLD(self, gGraphicsEditFrame * 256 + FLD(self, 0x1dd40, s32) * 128 + 0x1ce48, s32), 0);
                ReadPackedTileRegion(self + 0x1ce40 + gGraphicsEditFrame * 256 + FLD(self, 0x1dd40, s32) * 128, data);
                WritePackedTileRegion(&preview, data);
                FreeHeapLocked(data);
            } else {
                WritePackedTileRegion(&preview, GetObjectFrameTiles_02031498(gSaveWriteRecord, gGraphicsEditObject, i, 0));
            }
            CopyToVram(0x18, preview.data, tile << 7, preview.size);
        } else {
            SetSpriteAnimationIndex(icon + 0xc8, (short)(type + 0x193));
        }
        DrawSpriteText_020376c4(btns + (i + 28) * 0x170,
                        count != 0 ? GetObjectArtName(gSaveWriteRecord, gGraphicsEditObject, i)
                                   : GetMessageString(gMessageBank, 0x24),
                        1);
    }
    PlaceDisplayObjectAt(self + 0x178f0, BTN(SEL + 20));
    SetEntryAnimation(self + 0x178f0, 0, 0);
    DestructImageBuffer(&preview);
}
