/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateGraphicsMenuObjects ov017_021f3ae8_usa_UpdateGraphicsMenuObjects
#define SetControlVisibility target_0200ea20
#define SetSpriteAnimationIndex target_0200aa2c
#define gGraphicsEditObject target_021a2bcc
#define gSaveWriteRecord target_021cb850
#define gGraphicsEditAnimation target_021a2c8c
#define gGraphicsEditFrame target_021a2c88
#define gPaintScreenCallbacks target_02202600
#define gNoCallback target_020bfc00
#define MoveDisplayObjectTo target_0200f084
#define PlaceDisplayObject target_0200ef44
#define gGraphicsEditTarget target_021a2c94
#define GetObjectArtRate target_020310a4
#define GetObjectArtFrameCount target_02031458
#define SetSpriteAnimationIfChanged target_0200aa6c
#define SetMotionOffset target_0200e560
/* NAMES END */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

extern "C" {
extern s32 gGraphicsEditTarget;
extern s32 gGraphicsEditObject;
extern s32 gGraphicsEditAnimation;
extern s32 gGraphicsEditFrame;
extern u8 *gSaveWriteRecord;
extern u32 gPaintScreenCallbacks[];
extern u32 gNoCallback[];
void SetControlVisibility(void *obj, int visible);
int GetObjectArtRate(u8 *a, s32 b, s32 c);
int GetObjectArtFrameCount(u8 *a, s32 b, s32 c);
void SetSpriteAnimationIndex(void *obj, s16 v);
void SetSpriteAnimationIfChanged(void *obj, s16 v);
void SetMotionOffset(void *obj, s16 x, s16 y);
void MoveDisplayObjectTo(void *obj, s16 x, s16 y, int a, int b);
void PlaceDisplayObject(void *obj, s16 x, s16 y);
}

#define FLD(p, off, T) (*(T *)((u8 *)(p) + (off)))
#define A8 FLD(self, 0x1cda8, u8)
#define A9 FLD(self, 0x1cda9, u8)
#define D90 FLD(self, 0x1cd90, s32)
#define SETMODE(p) (FLD(p, 0x164, u16) = (u16)((FLD(p, 0x164, u16) & ~0xc00) | 0x800))
#define CLRMODE(p) (FLD(p, 0x164, u16) = (u16)(FLD(p, 0x164, u16) & ~0xc00))
#define CURSOBJ() (gSaveWriteRecord + 0xb104 + gGraphicsEditObject * 0x88)

/* Lays out the object's cels on the top screen: the four side by side, one
 * in the middle while the animation plays, or in its place on the
 * background. Hidden unless an object is edited. `immediate` places them
 * without sliding. */
extern "C" void UpdateGraphicsMenuObjects(u8 *self, int immediate)
{
    int i, n;
    s16 x, y;

    if (!(FLD(self, 0x1cd9c, u8) == 0 && gGraphicsEditTarget == 1)) {
        SetControlVisibility(self + 0xef20, 0);
        return;
    }
    SetControlVisibility(self + 0xef20, 1);
    n = GetObjectArtRate(gSaveWriteRecord, gGraphicsEditObject, gGraphicsEditAnimation);
    SetSpriteAnimationIndex(self + 0x110e0, (s16)(n + 0xc5));
    FLD(self, 0x1110c, s32) = 0;
    SetControlVisibility(self + 0x11018, A9 == 0);
    SetControlVisibility(self + 0x11188, A8 != 0 && A9 == 0);

    n = GetObjectArtFrameCount(gSaveWriteRecord, gGraphicsEditObject, gGraphicsEditAnimation);
    for (i = 0; i < 4; i++) {
        u8 *o = self + 0x10a58 + i * 0x170;
        SetControlVisibility(o, A8 != 0 && A9 == 0);
        SetSpriteAnimationIndex(o + 0xc8, (s16)(i < n ? i + 0x3b : i + 0x43));
    }
    for (i = 0; i < 4; i++) {
        u8 *o = self + 0x10498 + i * 0x170;
        int v;
        if (i == gGraphicsEditFrame) v = 0x8c;
        else if (i < n) v = 0x88;
        else v = 0x90;
        SetSpriteAnimationIndex(o + 0xc8, (s16)(i + v));
        SetControlVisibility(o, A8 == 0 && A9 == 0);
    }
    for (i = 0; i < 4; i++) {
        u8 *o = self + 0xfed8 + i * 0x170;
        if (A9 != 0) SetSpriteAnimationIndex(o + 0xc8, (s16)(D90 + 0x72));
        else SetSpriteAnimationIndex(o + 0xc8, (s16)(D90 + 0x76));
        SetSpriteAnimationIfChanged(self + 0x11530, (s16)(D90 + 0x6d));
    }
    for (i = 0; i < 4; i++) {
        u8 *a = self + 0xf358 + i * 0x170;
        u8 *b = self + 0xf918 + i * 0x170;
        u8 *c = self + 0xfed8 + i * 0x170;
        CLRMODE(a);
        CLRMODE(b);
        CLRMODE(c);
        if (A8 == 0 && A9 == 0) {
            x = (s16)((i % 2) * 100 + 0x58);
            y = (s16)((i / 2) * 0x46 + 0x3d);
        } else if (A9 == 0) {
            x = 0x80;
            y = 0x60;
        } else {
            u8 *o = CURSOBJ();
            x = (s16)((s8)o[0x85] + 0x80);
            y = (s16)((s8)o[0x86] + 0x60);
            SETMODE(a);
            SETMODE(b);
            SETMODE(c);
        }
        if (immediate) SetMotionOffset(self + 0xeff8 + i * 0xd8, x, y);
        else MoveDisplayObjectTo(self + 0xeff8 + i * 0xd8, x, y, 8, 4);
        SetControlVisibility(a, A9 == 0);
        SetControlVisibility(b, 1);
    }
    for (i = n; i < 4; i++) {
        SetControlVisibility(self + 0xf358 + i * 0x170, 0);
        SetControlVisibility(self + 0xf918 + i * 0x170, 0);
        SetSpriteAnimationIndex(self + 0xfed8 + i * 0x170 + 0xc8, (s16)(D90 + 0x7e));
    }

    SetControlVisibility(self + 0x11468, !(A8 != 0 && A9 == 0));
    SetControlVisibility(self + 0x112f8, A8 == 0 && A9 == 0);
    if (A9 != 0) {
        u8 *o = CURSOBJ();
        PlaceDisplayObject(self + 0x11468, (s16)((s8)o[0x85] + 0x80), (s16)((s8)o[0x86] + 0x60));
        SETMODE(self + 0x115cc - 0x164);
    } else {
        s32 g = gGraphicsEditFrame;
        x = (s16)((g % 2) * 100 + 0x58);
        y = (s16)((g / 2) * 0x46 + 0x3d);
        if (immediate) PlaceDisplayObject(self + 0x11468, x, y);
        else MoveDisplayObjectTo(self + 0x11468, x, y, 8, 4);
        FLD(self, 0x1130c, s16) = (s16)(x - (D90 + 1) * 8 - 0xc);
        FLD(self, 0x1130e, s16) = (s16)(y + 0x10);
        CLRMODE(self + 0x115cc - 0x164);
    }
    SetControlVisibility(self + 0x11018, A8 != 0 && A9 == 0);
    SetControlVisibility(self + 0x11188, A8 != 0 && A9 == 0);

    if (A8 == 0 && A9 == 0) {
        for (i = 0; i < 4; i++) SetControlVisibility(self + 0xeff8 + i * 0xd8, 1);
        FLD(self, 0xef7c, u32) = gNoCallback[0];
        FLD(self, 0xef80, u32) = gNoCallback[1];
    } else if (FLD(self, 0xef7c, s32) == 0) {
        FLD(self, 0xef2c, s32) = -0x8000;
        FLD(self, 0xef7c, u32) = gPaintScreenCallbacks[0xa8 / 4];
        FLD(self, 0xef80, u32) = gPaintScreenCallbacks[0xac / 4] - 0x70;
    }
}
