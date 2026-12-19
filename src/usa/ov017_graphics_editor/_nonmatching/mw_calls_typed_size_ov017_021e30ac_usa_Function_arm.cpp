/* WarioWare D.I.Y., ARM946E-S. ov017 021e30ac: per-frame update of a scrollable canvas view. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateGraphicsEditorFrame ov017_021e30ac_usa_Function
#define SetEntryAnimation target_02011960
#define gGraphicsEditTarget target_021a2c94
#define StopSoundPlayer target_02005be0
#define gScreens target_020c94f4
#define _s32_div_f target_020b3f68
#define DrawDashedCanvasRectangle target_02013820
#define QueueCanvasToVramDmaCopy target_01ff87fc
#define CopyCanvasLayerBuffer target_02012c1c
#define BlitCanvasBrush target_0201308c
#define GetTouchHistoryEntry target_02005950
#define gTouchInput target_020c97d8
#define gGraphicsEditObject target_021a2bcc
#define PlaySoundOnce target_02005bbc
#define gSaveManagerHigh target_021cad24
#define GetSpriteTileNumber target_0200aa84
#define ClampS8_021e4680 target_021e4680
#define UpdateGraphicsMenuObjects target_021f3ae8
#define SprayCanvasBrush target_02012f54
#define ClampInt_021e4664 target_021e4664
#define GetObjectArtFrameCount target_02031458
#define QueueTileLayerUpload target_020168f8
#define gKeyInput target_020c975c
#define gGraphicsEditAnimation target_021a2c8c
#define gSaveWriteRecord target_021cb850
#define DrawEditorGlyphWithSprite target_021f1524
#define RuntimeU32Div target_020b4174
#define OnGraphicsCanvasTouchDrag target_021e675c
#define UpdateCanvasEdgeScroll target_021e69cc
#define ClampCanvasScrollAndUpdateArrows target_021f180c
#define DrawSelectionFrame target_021f2d0c
#define CopyBackgroundUnderObject target_021f2b74
#define SetCanvasScrollButtonsVisible target_021f3a64
#define GetCanvasClearColor target_021f5de8
#define SnapSelectionRect target_021f6358
#define DrawDashedCanvasLine target_0201351c
#define DrawDashedCanvasEllipse target_02013c70
#define DrawNextMessageGlyph target_02039198
#define UpdatePromptPaletteCycle target_020378f8
#define UpdateCanvasZoom target_021f15a0
#define CountDownIdleTimer target_02039d1c
#define IncrementCounter target_02039d4c
#define UpdateGraphicsEditorFrame_data_021ff8d4 target_021ff8d4
#define gGraphicsEditFrame target_021a2c88
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned long long u64;

extern "C" void DrawEditorGlyphWithSprite(...);
extern "C" s32 GetSpriteTileNumber(...);
extern "C" void QueueCanvasToVramDmaCopy(...);
extern "C" u64 RuntimeU32Div(s32, s32);
extern "C" s32 _s32_div_f(s32, s32);
extern "C" void OnGraphicsCanvasTouchDrag(...);
extern "C" void UpdateCanvasEdgeScroll(...);
extern "C" void SetEntryAnimation(...);
extern "C" void PlaySoundOnce(...);
extern "C" void StopSoundPlayer(...);
extern "C" void ClampCanvasScrollAndUpdateArrows(...);
extern "C" void DrawSelectionFrame(...);
extern "C" void ClampS8_021e4680(...);
extern "C" void UpdateGraphicsMenuObjects(...);
extern "C" void CopyBackgroundUnderObject(...);
extern "C" void SetCanvasScrollButtonsVisible(...);
extern "C" void SprayCanvasBrush(...);
extern "C" s32 GetCanvasClearColor(...);
extern "C" void CopyCanvasLayerBuffer(...);
extern "C" void BlitCanvasBrush(...);
extern "C" void ClampInt_021e4664(...);
extern "C" void SnapSelectionRect(...);
extern "C" void DrawDashedCanvasRectangle(...);
extern "C" void DrawDashedCanvasLine(...);
extern "C" void DrawDashedCanvasEllipse(...);
extern "C" s32 GetObjectArtFrameCount(...);
extern "C" void QueueTileLayerUpload(...);
extern "C" u16 *GetTouchHistoryEntry(...);
extern "C" void DrawNextMessageGlyph(...);
extern "C" void UpdatePromptPaletteCycle(...);
extern "C" void UpdateCanvasZoom(...);
extern "C" s32 CountDownIdleTimer(...);
extern "C" void IncrementCounter(...);

extern "C" u8 gKeyInput[];
extern "C" u8 gSaveManagerHigh[];
extern "C" u8 gTouchInput[];
extern "C" u8 gScreens[];
extern "C" u16 UpdateGraphicsEditorFrame_data_021ff8d4[];
extern "C" s32 gGraphicsEditTarget;
extern "C" s32 gGraphicsEditObject;
extern "C" s32 gGraphicsEditFrame;
extern "C" s32 gGraphicsEditAnimation;
extern "C" s32 gSaveWriteRecord;

struct Self {
    u8 pad_0[0x44];
    u32 f_44;
    u8 pad_48[0x10];
    u8 lo_58 : 7; u8 bit7_58 : 1;
    u8 pad_59[0x8e17];
    u8 lo_8e70 : 7; u8 bit7_8e70 : 1;
    u8 pad_8e71[0x2917];
    u8 lo_b788 : 3; u8 bit3_b788 : 1; u8 hi_b788 : 4;
    u8 pad_b789[0x16f];
    u8 lo_b8f8 : 3; u8 bit3_b8f8 : 1; u8 hi_b8f8 : 4;
    u8 pad_b8f9[0x16f];
    u8 lo_ba68 : 3; u8 bit3_ba68 : 1; u8 hi_ba68 : 4;
    u8 pad_ba69[0x16f];
    u8 lo_bbd8 : 3; u8 bit3_bbd8 : 1; u8 hi_bbd8 : 4;
    u8 pad_bbd9[0x8e5f];
    u8 lo_14a38 : 3; u8 bit3_14a38 : 1; u8 hi_14a38 : 4;
    u8 pad_14a39[0x74bb];
    s32 f_1bef4;
    u8 pad_1bef8[0xe9c];
    s32 f_1cd94;
    u8 pad_1cd98[0x4];
    u8 f_1cd9c;
    u8 f_1cd9d;
    u8 f_1cd9e;
    u8 pad_1cd9f[0x6];
    u8 f_1cda5;
    u8 pad_1cda6[0x1];
    u8 f_1cda7;
    u8 pad_1cda8[0x1];
    u8 f_1cda9;
    u8 f_1cdaa;
    u8 pad_1cdab[0x1d];
    s32 f_1cdc8;
    u8 pad_1cdcc[0x4];
    s32 f_1cdd0;
    u8 pad_1cdd4[0xf6c];
    s32 f_1dd40;
    s32 f_1dd44;
    s32 f_1dd48;
    s32 f_1dd4c;
    s32 f_1dd50;
    u8 pad_1dd54[0x8];
    s32 f_1dd5c;
    s32 f_1dd60;
    s32 f_1dd64;
    s32 f_1dd68;
    u8 pad_1dd6c[0x8];
    s32 f_1dd74;
    s32 f_1dd78;
    s32 f_1dd7c;
    s32 f_1dd80;
    s32 f_1dd84;
    u8 pad_1dd88[0x10];
    s32 f_1dd98;
    u8 pad_1dd9c[0x4];
    s32 f_1dda0;
    s32 f_1dda4;
    s32 f_1dda8;
    s32 f_1ddac;
    u8 pad_1ddb0[0x1c];
    s32 f_1ddcc;
    s32 f_1ddd0;
    u8 pad_1ddd4[0x8];
    s32 f_1dddc;
    s32 f_1dde0;
    s32 f_1dde4;
    s32 f_1dde8;
    u8 f_1ddec;
    u8 pad_1dded[0x3];
    s32 f_1ddf0;
    u8 pad_1ddf4[0x44];
    s32 f_1de38;
    u8 pad_1de3c[0x14];
    u16 f_1de50;
    u16 f_1de52;
    u8 pad_1de54[0x6000];
    u8 f_23e54;
    u8 f_23e55;
    u8 f_23e56;
};
#define P ((u8 *)self)
#define VFN(obj, off) (*(s32 (**)(void *))(*(u8 **)(obj) + (off)))
#define VBASE_1C() (*(s32 *)(P + *(s32 *)(*(u8 **)P - 0xc) + 0x1c))
#define GIDX gGraphicsEditFrame
#define LAYER(g) (P + 0x1d240 + ((g) << 7))
#define SRC_LAYER(g) (P + 0x1ce40 + ((g) << 8) + ((S->f_1dd40) << 7))
#define DST_BUF() (*(u8 **)(P + (GIDX << 7) + 0x1d244))
#define DST_LEN() (*(u32 *)(P + (GIDX << 7) + 0x1d248))

#define LOAD_TILES(page, bank)                                            \
    do {                                                                  \
        s32 _a = (page) << 10;                                            \
        s32 _b = (bank) << 7;                                             \
        QueueCanvasToVramDmaCopy(P + 0x25ec, 0x18, _a, _b, 0x400);                 \
        QueueCanvasToVramDmaCopy(P + 0x25ec, 0x18, _a, _b + 0x400, 0x400);         \
        QueueCanvasToVramDmaCopy(P + 0x25ec, 0x28, _a, _b, 0x400);                 \
        QueueCanvasToVramDmaCopy(P + 0x25ec, 0x28, _a, _b + 0x400, 0x400);         \
    } while (0)

#define COPY_HI(srcp)                                                     \
    do {                                                                  \
        u8 *_s = (srcp);                                                  \
        u8 *_d = DST_BUF();                                               \
        if (_s != 0 && _d != 0) {                                         \
            u32 _i;                                                       \
            for (_i = 0; _i < (r3v = DST_LEN()); _i++) {                  \
                *_d = (u8)((*_d & 0xf) | (*_s << 4));                     \
                _s++;                                                     \
                _d++;                                                     \
            }                                                             \
        }                                                                 \
    } while (0)

#define IS_SCROLL_STATE(s) ((u32)((s) - 4) <= 12 && (s) != 5 && (s) != 7)

#define SLIDER(field, slot, lo, hi, btn_lo, btn_hi)                         \
    do {                                                                    \
        u8 *_r = *(u8 **)(gSaveManagerHigh + 0xb2c) + 0xb104 + gGraphicsEditObject * 0x88; \
        r3v = (u32)(s32)*(s8 *)(_r + (slot));                               \
        L.v = (s8)((field) + *(s8 *)(_r + (slot)));                          \
        ClampS8_021e4680(&L.v, (lo), (hi));                                    \
        *(s8 *)(_r + (slot)) = L.v;                                           \
        UpdateGraphicsMenuObjects(self, 0);                                           \
        if (L.v == (lo))                                                      \
            SetEntryAnimation(P + (btn_lo), 0, 2);                            \
        if (L.v == (hi))                                                      \
            SetEntryAnimation(P + (btn_hi), 0, 2);                            \
        if (L.v == (lo) || L.v == (hi))                                         \
            StopSoundPlayer(P + 0x2b84, 0);                                 \
    } while (0)

/* Vtable slot 5, every frame: scrolls the canvas with the D-pad or the A,
 * B, X and Y buttons, the scroll arrows and a drag over the edge, runs the
 * buttons and the canvas control, puts the zoom forward and redraws the
 * shown picture with what lies under it (guide, previous cel or
 * background). */
extern "C" void UpdateGraphicsEditorFrame(void *self, s32 a1, s32 a2, u32 a3)
{
    Self *S = (Self *)self;
    /* r3v is a dead leftover (02039d4c reads only r1); kept to limit edits. */
    u32 r3v = a3;
    s32 dx, dy;
    s32 up, down, right, left;
    s32 state;
    struct { s32 pad0; s8 v2; s8 v; s16 pad; s32 frame; } L;

    if ((S->f_1ddec) != 0) {
        (S->f_1ddec) = 0;
        DrawEditorGlyphWithSprite(self, (S->f_1ddf0));
    }
    {
        u8 *obj = P + 0x38;
        (*(void (**)(void *, s32))(*(u8 **)obj + 0xc))(obj, VBASE_1C());
    }
    (S->f_1cdc8)++;

    if ((S->bit3_14a38)) {
        s32 bank = GetSpriteTileNumber(P + 0xf420);
        s32 page = ((S->f_44) >> 14) & 0xf;
        if (page != (S->f_1cdd0)) {
            (S->f_1cdd0) = page;
            LOAD_TILES(page, bank);
        }
        return;
    }

    dx = 0;
    dy = 0;
    if ((S->f_1bef4) == 0) {
        u32 keys = gKeyInput[0x78] != 0 ? *(u32 *)gKeyInput : 0;
        s32 ystill, xstill;
        s32 a, b, c, d;
        s32 oldx, oldy;

        if (!(S->bit7_58) && !(S->bit7_8e70)) {
            if ((keys & 0x40) || (keys & 0x400))
                dy--;
            if ((keys & 0x80) || (keys & 2))
                dy++;
            if ((keys & 0x10) || (keys & 1))
                dx++;
            if ((keys & 0x20) || (keys & 0x800))
                dx--;
        }
        ystill = dy == 0;
        up = ystill && (S->f_1dd80) == -1;
        down = ystill && (S->f_1dd80) == 1;
        xstill = dx == 0;
        right = xstill && (S->f_1dd7c) == 1;
        left = xstill && (S->f_1dd7c) == -1;

        state = (S->f_1cd94);
        if (IS_SCROLL_STATE(state)) {
            if ((S->f_1dd7c) != 0 || (S->f_1dd80) != 0) {
                if ((s32)(RuntimeU32Div((S->f_1cdc8), (S->f_1dd84) / 2) >> 32) == 0) {
                    if ((S->f_1dd64) != (S->f_1dd4c)) {
                        (S->f_1dd7c) = 0;
                        (S->f_1dd4c) = (S->f_1dd64);
                    }
                    if ((S->f_1dd68) != (S->f_1dd50)) {
                        (S->f_1dd80) = 0;
                        (S->f_1dd50) = (S->f_1dd68);
                    }
                    if (dx == 0)
                        dx += (S->f_1dd7c);
                    if (dy == 0)
                        dy += (S->f_1dd80);
                }
            }
        } else {
            (S->f_1dd7c) = 0;
            (S->f_1dd80) = 0;
        }

        if (!(S->bit7_58) && !(S->bit7_8e70)) {
            if (!(S->bit3_b788) && dy < 0)
                dy = 0;
            if (!(S->bit3_b8f8) && dy > 0)
                dy = 0;
            if (!(S->bit3_bbd8) && dx > 0)
                dx = 0;
            if (!(S->bit3_ba68) && dx < 0)
                dx = 0;
        }
        if (dx != 0 || dy != 0) {
            u8 *obj = P + 0x1b970;
            if (VFN(obj, 0x2c)(obj) != 0)
                OnGraphicsCanvasTouchDrag(self, obj);
            UpdateCanvasEdgeScroll(self, obj);
        }
        SetEntryAnimation(P + 0xb768, 0, 0);
        SetEntryAnimation(P + 0xb8d8, 0, 0);
        SetEntryAnimation(P + 0xbbb8, 0, 0);
        SetEntryAnimation(P + 0xba48, 0, 0);
        dx += (S->f_1dd74);
        dy += (S->f_1dd78);
        if (dy < 0 || up)
            SetEntryAnimation(P + 0xb768, 0, 1);
        if (dy > 0 || down)
            SetEntryAnimation(P + 0xb8d8, 0, 1);
        if (dx > 0 || right)
            SetEntryAnimation(P + 0xbbb8, 0, 1);
        if (dx < 0 || left)
            SetEntryAnimation(P + 0xba48, 0, 1);
        if ((S->f_1dd7c) != 0 || (S->f_1dd80) != 0 || dx != 0 || dy != 0)
            PlaySoundOnce(P + 0x2b7c, 0xa7);

        oldx = (S->f_1dd64);
        oldy = (S->f_1dd68);
        (S->f_1dd4c) += dx;
        (S->f_1dd50) += dy;
        a = (S->bit3_b788) ? 1 : 0;
        b = (S->bit3_b8f8) ? 1 : 0;
        c = (S->bit3_bbd8) ? 1 : 0;
        d = (S->bit3_ba68) ? 1 : 0;
        ClampCanvasScrollAndUpdateArrows(self);
        if (a != ((S->bit3_b788) ? 1 : 0) || b != ((S->bit3_b8f8) ? 1 : 0) ||
            c != ((S->bit3_bbd8) ? 1 : 0) || d != ((S->bit3_ba68) ? 1 : 0))
            DrawSelectionFrame(self);
        if (oldx == (S->f_1dd64) && oldy == (S->f_1dd68))
            StopSoundPlayer(P + 0x2b7c, 0);

        if (gGraphicsEditTarget == 1) {
            if ((S->f_1dde4) != 0) {
                SLIDER(S->f_1dde4, 0x85, -0x60, 0x60, 0xd500, 0xd670);
            }
            r3v = (u32)(P + 0x1d000);
            if ((S->f_1dde8) != 0) {
                u8 *_r = *(u8 **)(gSaveManagerHigh + 0xb2c) + 0xb104 + gGraphicsEditObject * 0x88;
                L.v2 = (s8)((S->f_1dde8) + *(s8 *)(_r + 0x86));
                r3v = (S->f_1dde8) + *(s8 *)(_r + 0x86);
                *(s8 *)(_r + 0x86) = (s8)r3v;
                ClampS8_021e4680(&L.v2, -0x40, 0x40);
                *(s8 *)(_r + 0x86) = L.v2;
                UpdateGraphicsMenuObjects(self, 0);
                if (L.v2 == -0x40)
                    SetEntryAnimation(P + 0xd220, 0, 2);
                if (L.v2 == 0x40)
                    SetEntryAnimation(P + 0xd390, 0, 2);
                if (L.v2 == -0x40 || L.v2 == 0x40)
                    StopSoundPlayer(P + 0x2b84, 0);
            }
            if ((S->f_1dde4) != 0 || (S->f_1dde8) != 0)
                CopyBackgroundUnderObject(self);
            SetCanvasScrollButtonsVisible(self);
        }

        state = (S->f_1cd94);
        if (state == 3) {
            u8 *obj = P + 0x1b970;
            if (VFN(obj, 0x2c)(obj) != 0) {
                PlaySoundOnce(P + 0x2b6c, 0xb6);
                SprayCanvasBrush(SRC_LAYER(GIDX), (S->f_1dda8), (S->f_1ddac), 0);
                r3v = 0;
            } else {
                StopSoundPlayer(P + 0x2b6c, 0);
            }
        } else if (state == 0x13) {
            u8 *obj = P + 0x1b970;
            if (VFN(obj, 0x2c)(obj) != 0) {
                s32 t;
                PlaySoundOnce(P + 0x2b6c, 0xb6);
                t = GetCanvasClearColor(self);
                SprayCanvasBrush(SRC_LAYER(GIDX), (S->f_1dda8), (S->f_1ddac), t);
                r3v = t;
            } else {
                StopSoundPlayer(P + 0x2b6c, 0);
            }
        }
    }

    state = (S->f_1cd94);
    if (state == 5 || state == 6) {
        if ((S->f_1cd9e) != 0 || gGraphicsEditTarget == 1 || (S->f_23e55) != 0) {
            s32 my, mx;
            (S->f_1cd9e) = 0;
            CopyCanvasLayerBuffer(LAYER(GIDX), SRC_LAYER(GIDX));
            my = (S->f_1dda4);
            if (my > (S->f_1ddac))
                my = (S->f_1ddac);
            mx = (S->f_1dda0);
            if (mx > (S->f_1dda8))
                mx = (S->f_1dda8);
            BlitCanvasBrush(LAYER(GIDX), (S->f_1ddcc) + mx + ((S->f_1de50) >> 1),
                            (S->f_1ddd0) + my + ((S->f_1de52) >> 1), (S->f_1ddd0) + my);
            r3v = (S->f_1ddd0) + my;
        }
    } else {
        CopyCanvasLayerBuffer(LAYER(GIDX), SRC_LAYER(GIDX));
        r3v = (u32)(P + 0x1ce40);
    }

    state = (S->f_1cd94);
    if (IS_SCROLL_STATE(state)) {
        s32 zoom = (S->f_1dd84);
        s32 w = zoom * (S->f_1dd5c);
        s32 h = zoom * (S->f_1dd60);
        s32 vw, vh;
        if (w > (S->f_1dddc))
            w = (S->f_1dddc);
        if (h > (S->f_1dde0))
            h = (S->f_1dde0);
        vw = _s32_div_f(w, zoom);
        vh = _s32_div_f(h, zoom);
        if (state == 6) {
            (S->f_1ddcc) += dx;
            (S->f_1ddd0) += dy;
            if (dx != 0 || dy != 0) {
                s32 my, mx;
                CopyCanvasLayerBuffer(LAYER(GIDX), SRC_LAYER(GIDX));
                my = (S->f_1dda4);
                if (my > (S->f_1ddac))
                    my = (S->f_1ddac);
                mx = (S->f_1dda0);
                if (mx > (S->f_1dda8))
                    mx = (S->f_1dda8);
                BlitCanvasBrush(LAYER(GIDX), (S->f_1ddcc) + mx + ((S->f_1de50) >> 1),
                                (S->f_1ddd0) + my + ((S->f_1de52) >> 1), (S->f_1de52));
                r3v = (S->f_1de52);
            }
        } else {
            s32 cx, cy;
            (S->f_1dda8) += dx;
            (S->f_1ddac) += dy;
            cx = (S->f_1dd64);
            ClampInt_021e4664(P + 0x1dda8, cx - vw / 2, cx + vw / 2 - 1);
            cy = (S->f_1dd68);
            ClampInt_021e4664(P + 0x1ddac, cy - vh / 2, cy + vh / 2 - 1);
            r3v = cy + vh / 2;
        }
    }

    SnapSelectionRect(self);
    L.frame = (S->f_1cdc8);
    switch ((S->f_1cd94)) {
    case 2: {
        u32 hh, hw;
        s32 x, y;
        BlitCanvasBrush(LAYER(GIDX), (S->f_1dda8), (S->f_1ddac), GIDX);
        hh = (S->f_1de52) >> 1;
        hw = (S->f_1de50) >> 1;
        y = (S->f_1ddac);
        x = (S->f_1dda8);
        DrawDashedCanvasRectangle(LAYER(GIDX), x - hw - 1, y - hh - 1, x + hw, y + hh, 1, 0xc, &L.frame);
        r3v = x + hw;
        break;
    }
    case 0x11: {
        u32 hs;
        s32 x, y;
        BlitCanvasBrush(LAYER(GIDX), (S->f_1dda8), (S->f_1ddac), GIDX);
        hs = UpdateGraphicsEditorFrame_data_021ff8d4[(S->f_1de38)] >> 1;
        y = (S->f_1ddac);
        x = (S->f_1dda8);
        DrawDashedCanvasRectangle(LAYER(GIDX), x - hs - 1, y - hs - 1, x + hs, y + hs, 1, 0xc, &L.frame);
        r3v = x + hs;
        break;
    }
    case 8:
    case 9:
    case 10:
        DrawDashedCanvasLine(LAYER(GIDX), (S->f_1dda0), (S->f_1dda4), (S->f_1dda8), (S->f_1ddac), 1, 0xc, &L.frame);
        r3v = (S->f_1dda8);
        break;
    case 5:
    case 6: {
        s32 oy = (S->f_1ddd0);
        s32 ox = (S->f_1ddcc);
        DrawDashedCanvasRectangle(LAYER(GIDX), (S->f_1dda0) + ox, (S->f_1dda4) + oy, (S->f_1dda8) + ox,
                        (S->f_1ddac) + oy, 5, 0xe, &L.frame);
        r3v = (S->f_1dda8) + ox;
        break;
    }
    case 4:
    case 11:
    case 12:
    case 13:
        DrawDashedCanvasRectangle(LAYER(GIDX), (S->f_1dda0), (S->f_1dda4), (S->f_1dda8), (S->f_1ddac), 1, 0xc, &L.frame);
        r3v = (S->f_1dda8);
        break;
    case 14:
    case 15:
    case 16:
        DrawDashedCanvasEllipse(LAYER(GIDX), (S->f_1dda0), (S->f_1dda4), (S->f_1dda8), (S->f_1ddac), 1, 0xc, &L.frame);
        r3v = (S->f_1dda8);
        break;
    }

    if ((S->f_23e54) == 0) {
        s32 m, n, lim;
        CopyCanvasLayerBuffer(P + 0x1d440 + (GIDX << 7), LAYER(GIDX));
        m = (S->f_1dde0);
        if (m < (S->f_1dddc))
            m = (S->f_1dddc);
        n = (S->f_1dd60);
        if (n < (S->f_1dd5c))
            n = (S->f_1dd5c);
        r3v = m;
        lim = _s32_div_f(m << 12, n);
        if ((S->f_1dd98) > lim) {
            if ((S->f_1cd9c) == 0 || (S->f_1cd9d) != 0 || (S->f_1cda7) == 0) {
                s32 scale, ry, rx, cy, cx;
                L.frame = (u32)(S->f_1cdc8) >> 1;
                scale = (S->f_1dd98);
                ry = _s32_div_f(((S->f_1dde0) / 2) << 12, scale);
                cy = (S->f_1dd68);
                rx = _s32_div_f(((S->f_1dddc) / 2) << 12, scale);
                cx = (S->f_1dd64);
                DrawDashedCanvasRectangle(P + 0x1d440 + (GIDX << 7), cx - rx, cy - ry, cx + rx - 1, cy + ry - 1, 5,
                                3, &L.frame);
                r3v = cx + rx - 1;
            }
        }
    }

    {
        u8 busy = (S->f_1cd9c);
        if (busy == 0 && (S->f_23e55) != 0) {
            COPY_HI(*(u8 **)(P + 0x1d944));
        } else if (busy != 0 && (S->f_23e56) != 0) {
            COPY_HI(*(u8 **)(P + 0x1d944));
        } else if ((S->f_1cdaa) != 0 && busy == 0 && gGraphicsEditTarget == 1 &&
                   GetObjectArtFrameCount(gSaveWriteRecord, gGraphicsEditObject, gGraphicsEditAnimation) >= 2) {
            s32 prev = GIDX - 1;
            if (prev < 0)
                prev = GetObjectArtFrameCount(gSaveWriteRecord, gGraphicsEditObject, gGraphicsEditAnimation) - 1;
            COPY_HI(*(u8 **)(P + (prev << 8) + ((S->f_1dd40) << 7) + 0x1ce44));
        } else if ((S->f_1cda9) != 0 && (S->f_1cd9c) == 0) {
            u8 *_s = *(u8 **)(P + 0x1d8c4);
            u8 *_d = DST_BUF();
            if (_s != 0 && _d != 0) {
                u32 _i;
                for (_i = 0; _i < (r3v = DST_LEN()); _i++) {
                    *_d = (u8)((*_d & 0xf) | (*_s & 0xf0));
                    _s++;
                    _d++;
                }
            }
        }
    }

    QueueTileLayerUpload(P + 0x1cdd4 + GIDX * 0xc);
    QueueTileLayerUpload(P + 0x1ce04 + GIDX * 0xc);
    {
        u16 a0 = *GetTouchHistoryEntry(gTouchInput, 0xc);
        if (*GetTouchHistoryEntry(gTouchInput, 0) == a0) {
            u16 a1 = GetTouchHistoryEntry(gTouchInput, 0xc)[1];
            if (GetTouchHistoryEntry(gTouchInput, 0)[1] == a1)
                StopSoundPlayer(P + 0x2b74, 0);
        }
    }
    {
        u8 *obj = P + 0x1b970;
        if (VFN(obj, 0x2c)(obj) == 0)
            StopSoundPlayer(P + 0x2b74, 0);
    }
    DrawNextMessageGlyph(self);
    UpdatePromptPaletteCycle(self, 0x20, VBASE_1C());
    UpdateCanvasZoom(self);

    if ((S->f_1cda5) == 0) {
        *(s32 *)(gScreens + 0x68) = 0;
        *(s32 *)(gScreens + 0xbc) = 0;
        *(s32 *)(gScreens + 0xc0) = 0;
    } else {
        *(s32 *)(gScreens + 0x68) = 2;
        *(s32 *)(gScreens + 0xbc) = (S->f_1dd64) * (S->f_1dd84) - (S->f_1dd44);
        *(s32 *)(gScreens + 0xc0) = (S->f_1dd68) * (S->f_1dd84) - (S->f_1dd48);
        r3v = (S->f_1dd68);
    }

    if ((S->f_1cd9c) != 0 || gGraphicsEditTarget == 1 || gGraphicsEditTarget == 4) {
        s32 page = ((S->f_44) >> 14) & 0xf;
        if (page != (S->f_1cdd0)) {
            s32 bank;
            (S->f_1cdd0) = page;
            bank = GetSpriteTileNumber(P + 0xf420);
            LOAD_TILES(page, bank);
            r3v = (bank << 7) + 0x400;
        }
    }

    switch (gGraphicsEditTarget) {
    case 0:
    case 1:
    case 3:
    case 4:
        if (CountDownIdleTimer(self) != 0) {
            u8 *base = *(u8 **)(gSaveManagerHigh + 0xb2c);
            u32 n = *(u32 *)(base + 0xea6c);
            r3v = (u32)base;
            if (n < 0x9e340)
                *(u32 *)(base + 0xea6c) = n + 1;
        }
        break;
    }
    IncrementCounter(self, (gGraphicsEditTarget == 2 || gGraphicsEditTarget == 5) ? 2 : 0, 0);
}
