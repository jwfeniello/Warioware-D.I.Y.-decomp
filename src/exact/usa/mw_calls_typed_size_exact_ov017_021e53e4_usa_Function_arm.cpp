/* ov017 021e53e4: touch input handling per frame (hand written from retail disassembly). */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OnGraphicsCanvasTouchDown ov017_021e53e4_usa_Function
#define GetClampedRowOffsetX target_021f5cd8
#define GetClampedRowOffsetY target_021f5d20
#define GetGraphicsToolPaletteOffset target_021f5de8
#define DrawCanvasBrushLine target_02013418
#define CopyCanvasPixelRegion target_02014d5c
#define PlaySoundEffect target_02005ba4
#define PlayGraphicsEditorChangeSound target_021f3434
#define _s32_div_f target_020b3f68
#define ClampInt_021e4664 target_021e4664
#define CheckGraphicsToolRestriction target_021f5f7c
#define FinishGraphicsToolStep_021f4ea4 target_021f4ea4
#define SaveCanvasUndoSnapshot target_021f1a80
#define GetTouchHistoryEntry target_02005950
#define GetTouchYRelative_021e5dbc target_021e5dbc
#define ClampGraphicsSelectionX target_021f5d68
#define ClampGraphicsSelectionY target_021f5da8
#define GetCanvasPixel target_01ff8a38
#define ApplySpriteOnce target_02005bbc
#define IsCanvasPixelDifferentFromColor target_021f50a8
#define SetControlVisibility target_0200ea20
#define CommitCanvasRectFill target_021f1d0c
#define ApplyGraphicsSelection target_021f1dd4
#define PositionScrollWidget_021f34d0 target_021f34d0
#define ResetEditorIdleTimer target_02039d3c
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

extern "C" {
extern s32 target_021a2c88;
extern u8 target_020c97d8[];
extern u8 target_020c975c[];
extern u8 target_02202600[];

s32 CheckGraphicsToolRestriction(u8 *self);
s32 FinishGraphicsToolStep_021f4ea4(u8 *self);
void SaveCanvasUndoSnapshot(u8 *self);
u16 *GetTouchHistoryEntry(void *p, s32 idx);
s32 GetClampedRowOffsetX(u8 *self, s32 v);
s32 GetClampedRowOffsetY(u8 *self, s32 v);
s32 GetTouchYRelative_021e5dbc(u8 *param, s32 idx);
s32 ClampGraphicsSelectionX(u8 *self, s32 v);
s32 ClampGraphicsSelectionY(u8 *self, s32 v);
void DrawCanvasBrushLine(void *p, s32 a, s32 b, s32 c, s32 d, s32 e);
void CopyCanvasPixelRegion(void *p, s32 a, s32 b, s32 c, s32 d);
s32 GetCanvasPixel(void *p, s32 a, s32 b);
void ApplySpriteOnce(void *p, s32 v);
void PlaySoundEffect(void *p, s32 v);
s32 GetGraphicsToolPaletteOffset(u8 *self);
void PlayGraphicsEditorChangeSound(u8 *self);
s32 IsCanvasPixelDifferentFromColor(u8 *self, s32 x, s32 y);
void SetControlVisibility(void *p, s32 v);
s32 _s32_div_f(s32 a, s32 b);
void ClampInt_021e4664(void *p, s32 lo, s32 hi);
void CommitCanvasRectFill(u8 *self);
void ApplyGraphicsSelection(u8 *self);
void PositionScrollWidget_021f34d0(u8 *self);
void ResetEditorIdleTimer(u8 *self);

void OnGraphicsCanvasTouchDown(u8 *self, u8 *param);
}

struct Vec { s32 v[2]; };
struct Bits { u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 b4 : 1; u8 b5 : 1; u8 b6 : 1; u8 b7 : 1; };
#define AT(T, off) (*(T *)(self + (off)))
#define PARAM_S16(off) (*(s16 *)(param + (off)))
#define G2(off) (*(s32 *)(target_02202600 + (off)))
#define STATE AT(s32, 0x1cd94)
#define MODE AT(s16, 0x2c62)
#define CURSOR_OBJ (self + 0x1ce40 + (target_021a2c88 << 8) + (AT(s32, 0x1dd40) << 7))
#define SOUND(off, id) ApplySpriteOnce(self + (off), (id))

/* Converts the touch point to field coordinates and clamps the selection
   rectangle around the stored centre. */
#define SETUP_RECT()                                                          \
    do {                                                                      \
        s32 px = GetClampedRowOffsetX(self, PARAM_S16(0x54));                      \
        s32 py = GetClampedRowOffsetY(self, PARAM_S16(0x56));                      \
        s32 h, w, sc, c;                                                      \
        AT(s32, 0x1dda0) = px;                                                \
        AT(s32, 0x1dda4) = py;                                                \
        sc = AT(s32, 0x1dd84);                                                \
        w = sc * AT(s32, 0x1dd5c);                                            \
        h = sc * AT(s32, 0x1dd60);                                            \
        if (w > AT(s32, 0x1dddc))                                             \
            w = AT(s32, 0x1dddc);                                             \
        if (h > AT(s32, 0x1dde0))                                             \
            h = AT(s32, 0x1dde0);                                             \
        w = _s32_div_f(w, sc);                                           \
        h = _s32_div_f(h, sc);                                           \
        c = AT(s32, 0x1dd64);                                                 \
        ClampInt_021e4664(self + 0x1dda0, c - w / 2, c + w / 2 - 1);            \
        c = AT(s32, 0x1dd68);                                                 \
        ClampInt_021e4664(self + 0x1dda4, c - h / 2, c + h / 2 - 1);            \
        AT(s32, 0x1dda8) = AT(s32, 0x1dda0);                                  \
        AT(s32, 0x1ddac) = AT(s32, 0x1dda4);                                  \
    } while (0)

void OnGraphicsCanvasTouchDown(u8 *self, u8 *param) {
    s32 x, y, prev, idx, mode;

    if (CheckGraphicsToolRestriction(self) != 0)
        return;
    if (AT(u8, 0x1cda0) == 0)
        return;
    if (FinishGraphicsToolStep_021f4ea4(self) != 0)
        return;

    if (AT(u8, 0x1cda3) == 0)
        AT(u8, 0x1cda3) = 1;

    if (AT(u8, 0x1cdcf) != 0 && AT(u8, 0x1cd9c) == 0) {
        switch (MODE) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 9:
            AT(Bits, 0x90c4).b0 = 1;
            break;
        }
    }

    mode = MODE;
    idx = param[0x1e];
    switch (mode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 9:
        if (!AT(Bits, 0x1b990).b7)
            SaveCanvasUndoSnapshot(self);
        break;
    }

    {
        s32 py = PARAM_S16(0x10);
        x = GetClampedRowOffsetX(self, (s16)(*GetTouchHistoryEntry(target_020c97d8, idx) - py));
    }
    y = GetClampedRowOffsetY(self, GetTouchYRelative_021e5dbc(param, idx));

    switch (MODE) {
    case 9:
        if (AT(s16, 0x5df6) == 4)
            break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 5:
    case 6:
    case 7: {
        u32 keys = target_020c975c[0x78] ? *(u32 *)target_020c975c : 0;
        if (keys & 0x300) {
            x = ClampGraphicsSelectionX(self, (x + 4) & ~7);
            y = ClampGraphicsSelectionY(self, (y + 4) & ~7);
        }
        break;
    }
    }

    mode = MODE;
    prev = STATE;
    switch (mode) {
    case 0:
    case 1:
    case 2:
        if (prev != 1) {
            DrawCanvasBrushLine(CURSOR_OBJ, x, y, x, y, 0);
            SOUND(0x2b74, (s16)(MODE + 0xb0));
            STATE = 1;
        }
        break;
    case 9:
        if (prev != 0x12 && prev != 0x13) {
            switch (AT(s16, 0x5df6)) {
            case 0:
                AT(u32, 0x1de48) = 0x21ffa28;
                break;
            case 1:
                AT(u32, 0x1de48) = 0x21ffb28;
                break;
            case 2:
                AT(u32, 0x1de48) = 0x21ffc28;
                break;
            }
            switch (AT(s16, 0x5df6)) {
            case 4: {
                s32 hit = GetCanvasPixel(CURSOR_OBJ, x, y);
                if (hit != GetGraphicsToolPaletteOffset(self)) {
                    s32 v;
                    Vec p;
                    AT(u8, 0x1cda1) = 1;
                    v = GetGraphicsToolPaletteOffset(self);
                    CopyCanvasPixelRegion(CURSOR_OBJ, x, y, v, 0);
                    p.v[0] = G2(0x2a8);
                    p.v[1] = G2(0x2ac) - 0x70;
                    AT(Vec, 0x94) = p;
                    SOUND(0x2b6c, 0xa1);
                } else {
                    PlayGraphicsEditorChangeSound(self);
                    PlaySoundEffect(self + 0x2b64, 5);
                }
                break;
            }
            case 3:
                AT(s32, 0x1dda8) = x;
                AT(s32, 0x1ddac) = y;
                AT(u32, 0x1de48) = 0x21ffd28;
                STATE = 0x13;
                SOUND(0x2b6c, 0xb6);
                break;
            default: {
                s32 v = GetGraphicsToolPaletteOffset(self);
                DrawCanvasBrushLine(CURSOR_OBJ, x, y, x, y, v);
                SOUND(0x2b74, 0xa0);
                STATE = 0x12;
                break;
            }
            }
        }
        break;
    case 4:
        if (IsCanvasPixelDifferentFromColor(self, x, y) != 0) {
            AT(u8, 0x1cda1) = 1;
            CopyCanvasPixelRegion(CURSOR_OBJ, x, y, 0, 0);
            Vec p;
            p.v[0] = G2(0x2a0);
            p.v[1] = G2(0x2a4) - 0x70;
            AT(Vec, 0x94) = p;
            SOUND(0x2b6c, 0xa1);
        } else {
            PlayGraphicsEditorChangeSound(self);
            PlaySoundEffect(self + 0x2b64, 5);
        }
        break;
    case 6:
        AT(s32, 0x1dda8) = x;
        AT(s32, 0x1ddac) = y;
        STATE = 2;
        SOUND(0x2b6c, 0x9e);
        SetControlVisibility(self + 0xe158, 0);
        break;
    case 7:
        AT(s32, 0x1dda8) = x;
        AT(s32, 0x1ddac) = y;
        STATE = 0x11;
        SOUND(0x2b6c, 0x9e);
        break;
    case 3:
        AT(s32, 0x1dda8) = x;
        AT(s32, 0x1ddac) = y;
        if (STATE != 3) {
            AT(u32, 0x1de48) = 0x21ffd28;
            STATE = 3;
            SOUND(0x2b6c, 0xb6);
        }
        break;
    case 5: {
        switch (AT(s16, 0x3bd2)) {
        case 0: STATE = 8; break;
        case 1: STATE = 9; break;
        case 2: STATE = 10; break;
        case 3: STATE = 11; break;
        case 4: STATE = 12; break;
        case 5: STATE = 13; break;
        case 6: STATE = 14; break;
        case 7: STATE = 15; break;
        case 8: STATE = 16; break;
        }
        break;
    }
    }

    {
        s32 cur = STATE;
        if (cur != prev) {
            switch (cur) {
            case 8: case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
                SETUP_RECT();
                SOUND(0x2b6c, 0x2f);
                break;
            }
        }
    }

    if (MODE == 8) {
        switch (STATE) {
        case 4:
            break;
        case 5: {
            s32 lo = AT(s32, 0x1dda0), ylo = AT(s32, 0x1dda4);
            s32 hi = AT(s32, 0x1dda8), yhi = AT(s32, 0x1ddac);
            if (lo > hi) {
                s32 t = lo;
                lo = hi;
                hi = t;
            }
            if (ylo > yhi) {
                s32 t = ylo;
                ylo = yhi;
                yhi = t;
            }
            if (x >= lo && x <= hi && y >= ylo && y <= yhi) {
                AT(s32, 0x1ddc4) = GetClampedRowOffsetX(self, PARAM_S16(0x54));
                AT(s32, 0x1ddc8) = GetClampedRowOffsetY(self, PARAM_S16(0x56));
                STATE = 6;
                CommitCanvasRectFill(self);
                AT(u8, 0x1cd9e) = 1;
                SOUND(0x2b6c, 0x32);
            } else {
                u8 *obj;
                ApplyGraphicsSelection(self);
                obj = self + 0x8f28 + (AT(u8, 0x1cd9c) ? 3 : 1) * 0x170;
                ((Bits *)(obj + 0x2c))->b0 = 1;
            }
            break;
        }
        case 6:
            break;
        default:
            SETUP_RECT();
            PositionScrollWidget_021f34d0(self);
            STATE = 4;
            AT(u8, 0x1cdab) = 0;
            SOUND(0x2b6c, 0x2f);
            break;
        }
    }

    ResetEditorIdleTimer(self);
}
