/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ArrangeEditorFramePreviews ov017_021fe9f0_usa_ArrangeEditorFramePreviews
#define gGraphicsSelectorObject target_021a2ba4
#define gSaveWriteRecord target_021cb850
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define gNoCallback target_020bfc00
#define PushMotionKeyframe target_0200d78c
#define GetObjectSize target_02030fec
#define CountObjectArts target_02031408
#define GetObjectArtFrameCount target_02031458
#define GetObjectArtRate target_020310a4
#define _s32_div_f target_020b3f68
#define ClearMotion target_0200d814
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
extern u8 *gSaveWriteRecord;
extern s32 gGraphicsSelectorObject;
extern u32 gNoCallback[];
extern u32 target_02205524[];
extern s32 target_022010b8[];
int GetObjectSize(u8 *ctx, int a);
int CountObjectArts(u8 *ctx, int a);
int GetObjectArtFrameCount(u8 *ctx, int a, int b);
int GetObjectArtRate(u8 *ctx, int a, int b);
int _s32_div_f(int a, int b);
void SetControlVisibility(u8 *obj, int visible);
void SetSpriteAnimationIndex(u8 *obj, s16 v);
void ClearMotion(u8 *obj);
void PushMotionKeyframe(u8 *obj, u16 frame, int a, int b, int c, int d, int e);
}

#define FLD(p, off, T) (*(T *)((u8 *)(p) + (off)))

/* Places a moving preview of each used animation of the object on the top
 * screen, one to four of them centred, each with the marks of its cels and
 * played at its own speed. */
extern "C" void ArrangeEditorFramePreviews(u8 *self)
{
    int size, count, shown, i, j, frames;

    if (gGraphicsSelectorObject == -1) {
        SetControlVisibility(self + 0xc3b8, 0);
        return;
    }
    SetControlVisibility(self + 0xc3b8, 1);
    size = GetObjectSize(gSaveWriteRecord, gGraphicsSelectorObject);
    count = CountObjectArts(gSaveWriteRecord, gGraphicsSelectorObject);
    shown = 0;
    for (i = 0; i < 4; i++) {
        u8 *panel = self + 0xc490 + i * 0xd8;
        u8 *label = self + 0xcdb0 + i * 0x170;
        u8 *widget = self + 0xd370 + i * 0x170;
        u8 *icons = self + 0xd930 + i * 0x5c0;
        int x, y;

        SetControlVisibility(panel, 0);
        FLD(widget, 0xa4, u32) = gNoCallback[0];
        FLD(widget, 0xa8, u32) = gNoCallback[1];
        frames = GetObjectArtFrameCount(gSaveWriteRecord, gGraphicsSelectorObject, i);
        if (frames == 0) continue;

        SetSpriteAnimationIndex(icons + 0xc8, 0x8a);
        for (j = 1; j < 4; j++)
            SetSpriteAnimationIndex(icons + j * 0x170 + 0xc8, (s16)(j + 0x86 + (j < frames ? 0 : 8)));
        SetControlVisibility(panel, 1);
        x = count < 2 ? 0 : (shown % 2) * 0x51 - 0x28;
        y = count < 3 ? 0 : (shown / 2) * 0x45 - 0x22;
        FLD(panel, 0x14, s16) = (s16)(x + 0x64);
        FLD(panel, 0x16, s16) = (s16)(y + 0x5e);
        SetSpriteAnimationIndex(label + 0xc8, (s16)(size + 0x52));
        widget[0xbc] = (u8)i;
        FLD(widget, 0xc, s32) = 0;
        ClearMotion(widget + 0x24);
        widget[0x2c] |= 2;
        FLD(widget, 0x30, s32) = _s32_div_f(
            0x1000000, target_022010b8[GetObjectArtRate(gSaveWriteRecord, gGraphicsSelectorObject, i)]);
        PushMotionKeyframe(widget + 0x24, 0, -1, 0, 0, 0, 1);
        for (j = 0; j < frames; j++) PushMotionKeyframe(widget + 0x24, (u16)(j + 1), -1, 0, 0, 0, 9);
        FLD(widget, 0x58, u8 *) = self != 0 ? self + 0x38 : 0;
        FLD(widget, 0xa4, u32) = target_02205524[0x338 / 4];
        FLD(widget, 0xa8, u32) = target_02205524[0x33c / 4] - 0x70;
        shown++;
    }
}
