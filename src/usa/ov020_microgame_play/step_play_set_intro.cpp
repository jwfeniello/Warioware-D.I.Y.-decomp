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
extern u8 gSubBg0[];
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

/* The scene's timer, at the end of the object. */
struct PlayIntroScene {
    u8 before[0x411e4];
    s32 time;     /* 20.12 ticks */
    s32 lastTime;
};
/* Two display objects of the scene and the virtual functions used here. */
struct ButtonGroup {
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3(); virtual void slot4();
    virtual void slot5(); virtual void slot6(); virtual void slot7(); virtual void slot8();
    virtual void RemoveChildren(); /* +0x24 */
};
struct DisplayRoot {
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3(); virtual void slot4();
    virtual void slot5(); virtual void slot6(); virtual void slot7(); virtual void slot8(); virtual void slot9();
    virtual void slot10(); virtual void slot11(); virtual void slot12(); virtual void slot13(); virtual void slot14();
    virtual void slot15();
    virtual void AddChild(u8 *); /* +0x40 */
};
struct CallbackPair {
    s32 word[2];
};

#define FREE_FIELD(self, off) \
    if (F32(self, off) != 0) { \
        FreeHeapLocked(F32(self, off)); \
        *(void **)(self + off) = 0; \
    }

/* Step of the picture shown before a set of microgames: scrolls it for 182
 * ticks, or 330 for the longer ones, unless a touch skips it. At the end it
 * frees the picture, turns its sprites into the round buttons where the set
 * has them, and starts the intro, or the session when skipped. */
extern "C" void StepPlaySetIntro(u8 *self) {
    PlayIntroScene *scene;
    scene = (PlayIntroScene *)self;
    s32 i;
    s32 skipped;
    s32 ended;

    scene->lastTime = scene->time;
    long limit = 182;
    scene->time += 0x1000;
    if (gPlayMode == 2 || gPlayMode == 10) {
        switch (gPlayRoundRule) {
        case 0: case 1: case 2: case 3: case 4:
            break;
        default:
            limit = 330;
            break;
        }
    }
    skipped = F32(gScreens, 0xc) == 0 && IsPlayIntroSkipped(self) != 0 ? 1 : 0;
    ended = scene->time >= (limit << 12);
    if (skipped != 0 || ended != 0) {
        FREE_FIELD(self, 0x24e8);
        FREE_FIELD(self, 0x24ec);
        if (ShowsRoundButtons(self) == 0) {
            FREE_FIELD(self, 0x24f8);
            FREE_FIELD(self, 0x24fc);
            ((ButtonGroup *)(self + 0x703c))->RemoveChildren();
            ((DisplayRoot *)(self + 0x38))->AddChild(self + 0x703c);
        } else {
            ((ButtonGroup *)(self + 0x703c))->RemoveChildren();
            u8 *buttons = self + 0xbe04;
            for (i = 0; i < 8; i++) {
                s32 off = i * 0x174;
                AddDisplayChild(self + 0x703c, buttons + off);
                SetSpriteAnimParams(buttons + off, F32(self, 0x2500), 0, 0x300);
                F8(self + off, 0xbf77) = -1;
                FU16(buttons + off, 0x164) &= ~0xc00;
                F16(self + off, 0xbf70) = 0x28;
                F32(self + off, 0xbe0c) = 0;
                *(CallbackPair *)(self + off + 0xbeb8) = *(CallbackPair *)gNoCallback;
                F16(buttons + off, 0x38) = 0;
                F16(buttons + off, 0x3a) = 0;
                F16(self + off, 0xbe18) = 0;
                F16(self + off, 0xbe1a) = -0x20;
                SetControlVisibility(buttons + off, 0);
            }
        }
        F32(gScreens, 0x14) = 0;
        F32(gScreens, 0x13c) = 0;
        F32(gScreens, 0xb4) = 0;
        F32(gScreens, 0xb8) = 0;
        F32(gScreens, 0x1dc) = 0;
        F32(gScreens, 0x1e0) = 0;
        SetTilemapFormatAndSize(gBgLayers, 1, 0);
        SetTilemapFormatAndSize(gSubBg0, 1, 0);
        int row = 0x780;
        CopyTilemapCellRange(gBgLayers, 0, self + 0x2618, row, 0x600);
        CopyTilemapCellRange(gSubBg0, 0, self + 0x2618, 0x180, 0x600);
    }
    if (skipped != 0) {
        StartPlaySession(self);
    } else if (ended != 0) {
        StartPlayIntro(self);
    } else {
        FillTilemapRange(gBgLayers, 0);
        FillTilemapRange(gSubBg0, 0);
        if ((s16)(F16(self, 0x7052) + F16(self, 0x7076)) > 0xc0) {
            CopyTilemapCellRange(gBgLayers, 0x880, self + 0x2618, 0, 0x780);
            CopyTilemapCellRange(gSubBg0, 0xe80, self + 0x2618, 0, 0x180);
        } else {
            CopyTilemapCellRange(gBgLayers, 0, self + 0x2618, 0x780, 0x600);
            CopyTilemapCellRange(gBgLayers, 0x880, self + 0x2618, 0, 0x780);
            CopyTilemapCellRange(gSubBg0, 0, self + 0x2618, 0x180, 0x600);
            CopyTilemapCellRange(gSubBg0, 0xe80, self + 0x2618, 0, 0x180);
        }
    }
}
