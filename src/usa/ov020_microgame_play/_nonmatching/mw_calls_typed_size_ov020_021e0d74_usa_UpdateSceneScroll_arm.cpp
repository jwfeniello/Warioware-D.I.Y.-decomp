/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StepPlaySetIntro ov020_021e0d74_usa_UpdateSceneScroll
#define CopyTilemapCellRange target_02008fc8
#define gScreens target_020c94f4
#define gBgLayers target_021a0ad0
#define gPlayMode target_021a2c38
#define gNoCallback target_020bfc00
#define SetTilemapFormatAndSize target_02008ddc
#define FillTilemapRange target_02008e20
#define gPlayRoundRule target_021a2c80
#define IsPlayIntroSkipped target_021e4870
#define ShowsRoundButtons target_021e4c80
#define FreeHeapLocked target_0200274c
#define AddDisplayChild target_02010eb0
#define SetSpriteAnimParams target_020118bc
#define SetControlVisibility target_0200ea20
#define StartPlaySession target_021e32fc
#define StartPlayIntro target_021e32a8
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

#define F32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define F16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define FU16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define F8(p, o) (*(signed char *)((u8 *)(p) + (o)))

extern "C" {
extern u32 gPlayMode;
extern u32 gPlayRoundRule;
extern u8 gScreens[];
extern u8 gNoCallback[];
extern u8 gBgLayers[];
extern u8 target_021a0b20[];
s32 IsPlayIntroSkipped(u8 *);
s32 ShowsRoundButtons(u8 *);
void FreeHeapLocked(s32);
void AddDisplayChild(u8 *, u8 *);
void SetSpriteAnimParams(u8 *, s32, s32, s32);
void SetControlVisibility(u8 *, s32);
void SetTilemapFormatAndSize(u8 *, s32, s32);
void FillTilemapRange(u8 *, s32);
void CopyTilemapCellRange(u8 *, s32, u8 *, s32, s32);
void StartPlaySession(u8 *);
void StartPlayIntro(u8 *);
}

typedef void (*VFn1)(u8 *);
typedef void (*VFn2)(u8 *, u8 *);
#define VSLOT(obj, off) (*(void **)(*(u8 **)(obj) + (off)))

#define FREE_FIELD(self, off) \
    if (F32(self, off) != 0) { \
        FreeHeapLocked(F32(self, off)); \
        F32(self, off) = 0; \
    }

/* Step of the picture shown before a set of microgames: scrolls it for 182
 * ticks, or 330 for the longer ones, unless a touch skips it. At the end it
 * frees the picture, turns its sprites into the round buttons where the set
 * has them, and starts the intro, or the session when skipped. */
extern "C" void StepPlaySetIntro(u8 *self) {
    s32 limit;
    s32 a;
    s32 b;
    s32 i;

    F32(self, 0x411e8) = F32(self, 0x411e4);
    limit = 0xb6;
    F32(self, 0x411e4) = F32(self, 0x411e4) + 0x1000;
    if (gPlayMode == 2 || gPlayMode == 10) {
        if (gPlayRoundRule > 4)
            limit = 0x14a;
    }
    if (F32(gScreens, 0xc) == 0 && IsPlayIntroSkipped(self) != 0)
        a = 1;
    else
        a = 0;
    b = F32(self, 0x411e4) >= (limit << 12);
    if (a != 0 || b != 0) {
        FREE_FIELD(self, 0x24e8);
        FREE_FIELD(self, 0x24ec);
        if (ShowsRoundButtons(self) == 0) {
            FREE_FIELD(self, 0x24f8);
            FREE_FIELD(self, 0x24fc);
            ((VFn1)VSLOT(self + 0x703c, 0x24))(self + 0x703c);
            ((VFn2)VSLOT(self + 0x38, 0x40))(self + 0x38, self + 0x703c);
        } else {
            ((VFn1)VSLOT(self + 0x703c, 0x24))(self + 0x703c);
            for (i = 0; i < 8; i++) {
                u8 *rec = self + i * 0x174;
                u8 *obj = rec + 0xbe04;
                AddDisplayChild(self + 0x703c, obj);
                SetSpriteAnimParams(obj, F32(self, 0x2500), 0, 0x300);
                F8(rec, 0xbf77) = -1;
                FU16(obj, 0x164) &= ~0xc00;
                F16(rec, 0xbf70) = 0x28;
                F32(rec, 0xbe0c) = 0;
                F32(rec, 0xbeb8) = F32(gNoCallback, 0);
                F32(rec, 0xbebc) = F32(gNoCallback, 4);
                F16(obj, 0x38) = 0;
                F16(obj, 0x3a) = 0;
                F16(rec, 0xbe18) = 0;
                F16(rec, 0xbe1a) = -0x20;
                SetControlVisibility(obj, 0);
            }
        }
        F32(gScreens, 0x14) = 0;
        F32(gScreens, 0x13c) = 0;
        F32(gScreens, 0xb4) = 0;
        F32(gScreens, 0xb8) = 0;
        F32(gScreens, 0x1dc) = 0;
        F32(gScreens, 0x1e0) = 0;
        SetTilemapFormatAndSize(gBgLayers, 1, 0);
        SetTilemapFormatAndSize(target_021a0b20, 1, 0);
        CopyTilemapCellRange(gBgLayers, 0, self + 0x2618, 0x780, 0x600);
        CopyTilemapCellRange(target_021a0b20, 0, self + 0x2618, 0x180, 0x600);
    }
    if (a != 0) {
        StartPlaySession(self);
        return;
    }
    if (b != 0) {
        StartPlayIntro(self);
        return;
    }
    FillTilemapRange(gBgLayers, 0);
    FillTilemapRange(target_021a0b20, 0);
    if ((s16)(F16(self, 0x7052) + F16(self, 0x7076)) > 0xc0) {
        CopyTilemapCellRange(gBgLayers, 0x880, self + 0x2618, 0, 0x780);
        CopyTilemapCellRange(target_021a0b20, 0xe80, self + 0x2618, 0, 0x180);
        return;
    }
    CopyTilemapCellRange(gBgLayers, 0, self + 0x2618, 0x780, 0x600);
    CopyTilemapCellRange(gBgLayers, 0x880, self + 0x2618, 0, 0x780);
    CopyTilemapCellRange(target_021a0b20, 0, self + 0x2618, 0x180, 0x600);
    CopyTilemapCellRange(target_021a0b20, 0xe80, self + 0x2618, 0, 0x180);
}
