/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OnGraphicsCanvasTouchUp ov017_021e5df8_usa_Function
#define PlaySoundOnce target_02005bbc
#define PlaySoundEffect target_02005ba4
#define StopSoundPlayer target_02005be0
#define SetSlideInFromTop target_0200f5a4
#define gGraphicsEditFrame target_021a2c88
#define BlitCanvasBrush target_0201308c
#define SwapCoordinates target_021e5de4
#define Abs_020a7c48 target_020a7c48
#define IsGraphicsEditLocked target_021f5f7c
#define SnapSelectionRect target_021f6358
#define SaveCanvasUndoSnapshot target_021f1a80
#define UpdateUndoButton target_021f3434
#define GetCanvasClearColor target_021f5de8
#define SampleCanvasBrush target_0201318c
#define InitCanvasBrushLine target_02013630
#define InitCanvasBrushRectangle target_020138d0
#define InitCanvasPatternRectangle target_02013ae8
#define FillCanvasRectangle target_02013a84
#define InitCanvasEllipse target_02014218
#define InitCanvasPatternEllipse target_02014a08
#define CopyCanvasLayerBuffer target_02012c1c
#define SetControlVisibility target_0200ea20
#define ClearFieldAndResetCastSprite_021ea254 target_021ea254
#define ClearFieldAndResetCastSprite_021ea334 target_021ea334
#define ClearFieldAndResetCastSprite_021ea418 target_021ea418
#define ClearFieldAndResetCastSprite_021ea4f8 target_021ea4f8
#define gPaintScreenCallbacks target_02202600
#define OnGraphicsCanvasTouchUp_data_021ff8c8 target_021ff8c8
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef int s32;
typedef unsigned int u32;

extern "C" {
int IsGraphicsEditLocked(u8 *o);
void SnapSelectionRect(u8 *o);
void SaveCanvasUndoSnapshot(u8 *o);
void UpdateUndoButton(u8 *o);
int GetCanvasClearColor(u8 *o);
void BlitCanvasBrush(u8 *c, s32 x, s32 y);
void SampleCanvasBrush(u8 *c, s32 x, s32 y, u8 *p);
void InitCanvasBrushLine(u8 *c, s32 a, s32 b, s32 d, s32 e, int f);
void InitCanvasBrushRectangle(u8 *c, s32 a, s32 b, s32 d, s32 e);
void InitCanvasPatternRectangle(u8 *c, s32 a, s32 b, s32 d, s32 e);
void FillCanvasRectangle(u8 *c, s32 a, s32 b, s32 d, s32 e, int f);
void InitCanvasEllipse(u8 *c, s32 a, s32 b, s32 d, s32 e);
void InitCanvasPatternEllipse(u8 *c, s32 a, s32 b, s32 d, s32 e);
void CopyCanvasLayerBuffer(u8 *a, u8 *b);
void PlaySoundEffect(u8 *a, int b);
void StopSoundPlayer(u8 *a, int b);
void PlaySoundOnce(u8 *a, int b);
void SetControlVisibility(u8 *a, int b);
void SetSlideInFromTop(u8 *a, int b);
void SwapCoordinates(s32 *a, s32 *b);
int Abs_020a7c48(int v);
void ClearFieldAndResetCastSprite_021ea254(u8 *o, u8 *p);
void ClearFieldAndResetCastSprite_021ea334(u8 *o, u8 *p);
void ClearFieldAndResetCastSprite_021ea418(u8 *o, u8 *p);
void ClearFieldAndResetCastSprite_021ea4f8(u8 *o, u8 *p);

extern s32 gGraphicsEditFrame;
extern u8 gPaintScreenCallbacks[];
extern u8 OnGraphicsCanvasTouchUp_data_021ff8c8[];
}

#define O8(off) (*(u8 *)(o + (off)))
#define O16(off) (*(u16 *)(o + (off)))
#define O32(off) (*(s32 *)(o + (off)))
#define T32(off) (*(s32 *)(gPaintScreenCallbacks + (off)))
#define STATE O32(0x1cd94)
#define X0 O32(0x1dda0)
#define Y0 O32(0x1dda4)
#define X1 O32(0x1dda8)
#define Y1 O32(0x1ddac)
#define CUR (o + 0x1ce40 + (gGraphicsEditFrame << 8) + (O32(0x1dd40) << 7))
#define POS(off)                                                              \
    O32(0x94) = T32(off);                                                     \
    O32(0x98) = T32((off) + 4) - 0x70;                                        \
    PlaySoundEffect(o + 0x2b64, 0x30);                                        \
    StopSoundPlayer(o + 0x2b6c, 0)

/* The stylus left the canvas: finishes the tool step that the touch began.
 * A stamp or character is put down at the last point; a line, rectangle or
 * ellipse between the two corners starts to be drawn, a part a frame; a
 * dragged selection keeps its pixels; a moved selection stays where it is.
 * Then the undo button is updated and the drawing sounds stop. */
extern "C" void OnGraphicsCanvasTouchUp(u8 *o)
{
    s32 st;
    if (IsGraphicsEditLocked(o) != 0)
        return;
    O8(0x1cda0) = 1;
    SnapSelectionRect(o);
    {
        s32 dy = Y0 - Y1;
        s32 dx = X0 - X1;
        *(volatile u16 *)0x040002b0 = 0;
        *(volatile u32 *)0x040002b8 = dy * dy + dx * dx;
    }
    st = STATE;
    if (st == 2 || (st >= 8 && st <= 17))
        SaveCanvasUndoSnapshot(o);

    switch (STATE) {
    case 2:
        BlitCanvasBrush(CUR, X1, Y1);
        PlaySoundEffect(o + 0x2b64, 0x9f);
        SetControlVisibility(o + 0xe158, *(u32 *)(o + 0x2648) >= 3);
        break;
    case 17:
        BlitCanvasBrush(CUR, X1, Y1);
        PlaySoundEffect(o + 0x2b64, 0x9f);
        break;
    case 8:
    case 9:
    case 10:
        O8(0x1cda1) = 1;
        InitCanvasBrushLine(CUR, X0, Y0, X1, Y1, STATE == 8 ? 0 : 1);
        POS(0x298);
        PlaySoundOnce(o + 0x2b6c, STATE + 0xab);
        break;
    case 11:
    case 12: {
        u32 v;
        s32 a, b, ax, bx, ay;
        O8(0x1cda1) = 1;
        v = OnGraphicsCanvasTouchUp_data_021ff8c8[STATE - 11];
        b = -(s32)(v - 1) / 2;
        a = v >> 1;
        ax = a;
        bx = b;
        if (X0 > X1) {
            ax = b;
            bx = a;
        }
        ay = a;
        if (Y0 > Y1) {
            ay = b;
            b = a;
        }
        InitCanvasBrushRectangle(CUR, X0 + ax, Y0 + ay, X1 + bx, Y1 + b);
        POS(0x290);
        PlaySoundOnce(o + 0x2b6c, STATE + 0xa8);
        break;
    }
    case 13:
        O8(0x1cda1) = 1;
        InitCanvasPatternRectangle(CUR, X0, Y0, X1, Y1);
        POS(0x288);
        PlaySoundOnce(o + 0x2b6c, 0xa6);
        break;
    case 14:
    case 15:
        O8(0x1cda1) = 1;
        InitCanvasEllipse(CUR, X0, Y0, X1, Y1);
        if (STATE == 14) {
            POS(0x280);
        } else {
            POS(0x278);
        }
        PlaySoundOnce(o + 0x2b6c, STATE + 0xa5);
        break;
    case 16:
        O8(0x1cda1) = 1;
        InitCanvasPatternEllipse(CUR, X0, Y0, X1, Y1);
        POS(0x270);
        PlaySoundOnce(o + 0x2b6c, 0xa6);
        break;
    }

    st = STATE;
    if ((st >= 1 && st <= 3) || (st >= 17 && st <= 19))
        UpdateUndoButton(o);

    switch (STATE) {
    case 4: {
        int i;
        if (X0 > X1)
            SwapCoordinates(&X0, &X1);
        if (Y0 > Y1)
            SwapCoordinates(&Y0, &Y1);
        O16(0x1de50) = (u16)(Abs_020a7c48(X1 - X0) + 1);
        O16(0x1de52) = (u16)(Abs_020a7c48(Y1 - Y0) + 1);
        O32(0x1de48) = 0;
        *(u8 **)(o + 0x1de4c) = o + 0x1de54;
        SampleCanvasBrush(CUR, X0 + (O16(0x1de50) >> 1), Y0 + (O16(0x1de52) >> 1), o + 0x1de54);
        O32(0x1ddcc) = 0;
        O32(0x1ddd0) = 0;
        O8(0x1cd9e) = 1;
        STATE = 5;
        PlaySoundEffect(o + 0x2b64, 0x33);
        SetSlideInFromTop(o + 0x9aa8, 0x20);
        SetSlideInFromTop(o + 0x9c18, 0x20);
        SetSlideInFromTop(o + 0x9d88, 0x20);
        O8(0x97f4) |= 1;
        O8(0x9964) |= 1;
        O8(0x9ad4) |= 1;
        O8(0x9db4) |= 1;
        O8(0x9c44) &= ~1;
        O8(0x90c4) &= ~1;
        O8(0x93a4) &= ~1;
        O32(0x1cdac) = gGraphicsEditFrame;
        for (i = 0; i < 4; i++)
            CopyCanvasLayerBuffer(o + 0x1d6c0 + (i << 7), o + 0x1ce40 + (i << 8) + (O32(0x1dd40) << 7));
        O32(0x1ddb0) = gGraphicsEditFrame;
        O32(0x1ddb4) = X0;
        O32(0x1ddb8) = Y0;
        O32(0x1ddbc) = X1;
        O32(0x1ddc0) = Y1;
        if (*(s16 *)(o + 0x5a26) == 1) {
            int r = GetCanvasClearColor(o);
            FillCanvasRectangle(CUR, X0, Y0, X1, Y1, r);
        }
        break;
    }
    case 5:
        break;
    case 6:
        X0 += O32(0x1ddcc);
        Y0 += O32(0x1ddd0);
        X1 += O32(0x1ddcc);
        Y1 += O32(0x1ddd0);
        O32(0x1ddcc) = 0;
        O32(0x1ddd0) = 0;
        STATE = 5;
        break;
    default:
        STATE = 0;
        break;
    }

    if (O8(0x1cda1) == 0)
        StopSoundPlayer(o + 0x2b6c, 0);
    StopSoundPlayer(o + 0x2b74, 0);
    StopSoundPlayer(o + 0x2b7c, 0);
    ClearFieldAndResetCastSprite_021ea254(o, o + 0xb768);
    ClearFieldAndResetCastSprite_021ea334(o, o + 0xb8d8);
    ClearFieldAndResetCastSprite_021ea418(o, o + 0xba48);
    ClearFieldAndResetCastSprite_021ea4f8(o, o + 0xbbb8);
}
