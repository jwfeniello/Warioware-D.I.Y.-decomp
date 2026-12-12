/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define UpdateMusicArrangementPlayback ov013_021ded40_usa_Function
#define SetSpriteAnimationIndex target_0200aa2c
#define SetEntryAnimation target_02011960
#define ComputeMusicPlaybackPosition target_02034728
#define StartAnimationSimple target_0200d730
#define UpdateSceneLayerScroll target_02038cf0
#define PositionArrangementTimelineMarkers target_021e1d4c
#define SetPreviewPlaybackTimedAnimation target_021e1e60
#define PlayChannelPatternPreview_021e177c target_021e177c
#define PlayPatternPreview target_021e1890
#define UpdateAnimationTimer target_0200d814
#define InitTempoTiming target_020346e8
#define UpdateScrollWithSpeedButton target_02038d04
#define ScrollBackgroundStep target_02038d8c
#define IncrementCounter target_02039d4c
/* NAMES END */
// NAME: mw_calls_typed_size_ov013_021ded40_usa_Function_arm
typedef unsigned int u32;
typedef int s32;
typedef short s16;
typedef unsigned short u16;
typedef signed char s8;
typedef unsigned char u8;

typedef void (*VFn)(void *, s32);

struct Row { s8 cell[8][32]; u8 pad[0x14]; };
struct G { u8 pad0[0x100]; u8 f100; u8 pad101; u8 f102; u8 pad103[4]; Row rows[1]; };

struct Obj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3(s32);
};

struct Self {
    u8 *vptr;
    u8 pad4[0x34];
    u8 obj38[0x30c8 - 0x38];
    u8 ent[0x6d10 - 0x30c8];
    u8 o6d10[0x24];
    u8 o6d34[0xc670 - 0x6d34];
    s32 oc670;
    u8 padc674[0x18628 - 0xc674];
    u8 o18628;
    u8 pad18629[3];
    u8 o1862c[0xc];
    s32 o18638;
    u8 pad1863c[8];
    u8 o18644;
};

#define P(o) ((u8 *)self + (o))
#define VBASE_ARG() (*(s32 *)(P(*(s32 *)(*(u8 **)self - 0xc)) + 0x1c))

extern "C" {
void UpdateSceneLayerScroll(...);
void ComputeMusicPlaybackPosition(...);
void PositionArrangementTimelineMarkers(...);
void SetPreviewPlaybackTimedAnimation(...);
void PlayChannelPatternPreview_021e177c(...);
void PlayPatternPreview(...);
void SetEntryAnimation(...);
void UpdateAnimationTimer(...);
void StartAnimationSimple(...);
void InitTempoTiming(...);
void SetSpriteAnimationIndex(...);
void UpdateScrollWithSpeedButton(...);
void ScrollBackgroundStep(...);
void IncrementCounter(...);

extern G *target_021cb850;

void UpdateMusicArrangementPlayback(Self *self)
{
    UpdateSceneLayerScroll(self);
    if (self->o18628 != 0) {
        ComputeMusicPlaybackPosition(self->o1862c, VBASE_ARG());
        PositionArrangementTimelineMarkers(self);
        SetPreviewPlaybackTimedAnimation(self);
    }
    if (self->o18644 != 0) {

        s32 row;
        Row *rw;
        s32 v;
        s32 flag;
        s32 n;
        s32 i;
        s32 col;
        G *g;
        G **gp;
        v = self->o18638;
        row = v / 32;
        col = v % 32;
        gp = &target_021cb850;
        g = *gp;
        n = g->f102;
        rw = &g->rows[row];
        flag = 0;
        if (n == 0)
            n = 1;
        if (v < n * 32) {
            for (i = 0; i < 4; i++) {
                s32 c = rw->cell[i][col];
                if (c != -1) {
                    PlayChannelPatternPreview_021e177c(self, row, i + 0xb, i, c);
                    flag = 1;
                }
            }
            for (i = 0; i < 4; i++) {
                s32 c = rw->cell[i + 4][col];
                if (c != -1) {
                    PlayPatternPreview(self, row, 0xf, c);
                    flag = 1;
                }
            }
        }
        if (flag) {
            s32 m = 0;
            if ((*gp)->f100 != 0)
                m = 3;
            SetEntryAnimation(self->o6d10, 0, m + 2);
            UpdateAnimationTimer(self->o6d34);
            StartAnimationSimple(self->o6d34, 0, -1);
            StartAnimationSimple(self->o6d34, 9, (s16)(m + 0x4d));
            ComputeMusicPlaybackPosition(self->o1862c, 0);
        }
        if (self->o18638 >= n * 32)
            InitTempoTiming(self->o1862c, 0);
    }
    {
    s32 k;
    s32 r2 = self->o18638 / 32;
    for (k = 0; k < 0x18; k++) {
        int sel;
        u8 *e = P(0x30c8) + k * 0x170;
        sel = 0;
        if ((u16)(s16)(*(s16 *)(e + 0x140) - 0x63) <= 1)
            sel = 1;
        if (k == r2) {
            SetEntryAnimation(P(0x7a40) + k * 0x170, 0, 1);
            if (sel)
                SetSpriteAnimationIndex(e + 0xc8, 0x64);
            else
                SetSpriteAnimationIndex(e + 0xc8, 0x62);
        } else {
            SetEntryAnimation(P(0x7a40) + k * 0x170, 0, 0);
            if (sel)
                SetSpriteAnimationIndex(e + 0xc8, 0x63);
            else
                SetSpriteAnimationIndex(e + 0xc8, 0x61);
        }
    }
    }
    {
        Obj *obj = (Obj *)P(0x38);
        obj->f3(VBASE_ARG());
    }
    UpdateScrollWithSpeedButton(self);
    ScrollBackgroundStep(self);
    if (self->oc670 == 0)
        IncrementCounter(self, 1);
}
}
