/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectTrackInstrument ov018_021defe8_usa_Function
#define StartWidgetMotionDefault target_0200d75c
#define UpdateAnimationTimer target_0200d814
#define StartAnimationSimple target_0200d730
#define SetSpriteAnimationIndex target_0200aa2c
#define PushAnimationKeyframe target_0200d7bc
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetControlPositionAndRefresh target_0200ef44
#define SetControlVisibility target_0200ea20
#define CopySoundTrackIcon target_021dee6c
#define UploadDrumPreviewTiles target_021def24
/* NAMES END */
// NAME: mw_calls_typed_size_ov018_021defe8_usa_Function_arm
typedef unsigned char u8;
typedef int s32;
typedef short s16;
#include "wwdiy/music.h"

extern "C" {
void MoveWidgetToAbsolutePositionAlt(void *p, int x, int y, int c, int d);
void SetControlPositionAndRefresh(void *p, int x, int y);
void SetControlVisibility(void *p, int on);
void SetSpriteAnimationIndex(void *p, s16 v);
void CopySoundTrackIcon(void *self, void *p);
void UpdateAnimationTimer(void *p);
void StartWidgetMotionDefault(void *p, int a, int b, int c, int d, int e);
void PushAnimationKeyframe(void *p, int a, int b, int c, int d, int e, int f, int g);
void StartAnimationSimple(void *p, int a, int b);
void UploadDrumPreviewTiles(void *self);
}

#define FLD(p, off, T) (*(T *)((u8 *)(p) + (off)))
/* Widget of the rhythm panel (a) or of the melodic panel (b). */
#define IS_RHYTHM(self) (S->track == 4)
#define SEL(self, a, b) (S->track != 4 ? (self) + (b) : (self) + (a))
struct VObj { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(int); };
struct Parent { int entry; };
typedef void (Parent::*Cb)(u8 *);
struct Self {
    u8 pad0[0x58];
    Parent *owner;            /* 0x58 receiver of onSelect */
    u8 pad1[0x38c - 0x5c];
    s32 f38c;
    u8 pad2[0x8268 - 0x390];
    MusicSong *song;          /* 0x8268 */
    s32 patternIndex;         /* 0x826C */
    s32 track;                /* 0x8270 0-3 melodic, 4 rhythm */
    u8 instrument;            /* 0x8274 chosen instrument (group * 8 + item) */
    u8 pad3[3];
    s32 f8278;
    Cb onSelect;              /* 0x827C */
};
/* A button in the instrument grid. */
struct Arg { u8 pad[0x14]; s16 x; s16 y; u8 pad2[0xbc-0x18]; u8 item; /* 0xBC index within the group of 8 */ };
struct Flags { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1; };

/* Handles a press on an instrument button: if it names a different
 * instrument than the one the track uses in the current pattern
 * (instrument[track]; for the rhythm track, index 4 reaches drum_kit), stores
 * it in the picker, calls the owner's callback, moves the cursor widget onto
 * the button and replays the swap animations of the panel's icons. */
extern "C" void SelectTrackInstrument(u8 *self, u8 *button)
{
    u8 *d;
    int chosen;
    u8 *c;
    u8 *e;
    s16 sb;
    u8 *cursor;
    u8 *a;
    s16 sa;
    u8 *b;

    Self *S = (Self *)self;
    Arg *A = (Arg *)button;
    chosen = S->instrument / 8;
    /* Read as unsigned (u8), as the retail code does. */
    if ((u8)S->song->patterns[S->patternIndex].instrument[S->track] == (chosen = A->item + chosen * 8))
        return;
    S->instrument = chosen;

    if (S->onSelect != 0 && S->owner != 0) {
        (S->owner->*S->onSelect)(button);
    }

    {
        s16 x = A->x, y = A->y;
        cursor = SEL(self, 0x7b10, 0x36a8);
        if (((Flags *)(cursor + 0x20))->b3) {
            MoveWidgetToAbsolutePositionAlt(cursor, x, y, 8, 4);
        } else {
            SetControlPositionAndRefresh(cursor, x, y);
            SetControlVisibility(cursor, 1);
        }
    }

    a = SEL(self, 0x4ba0, 0x1e38);
    b = SEL(self, 0x4d10, 0x1fa8);
    c = SEL(self, 0x4e80, 0x2118);
    d = SEL(self, 0x4ff0, 0x2288);
    e = SEL(self, 0x5160, 0x23f8);

    sa = FLD(a, 0x140, s16);
    sb = FLD(b, 0x140, s16);
    SetSpriteAnimationIndex(a + 0xc8, sb);
    SetSpriteAnimationIndex(b + 0xc8, sa);
    CopySoundTrackIcon(self, b);

    UpdateAnimationTimer(a + 0x24);
    StartWidgetMotionDefault(a + 0x24, 0, -1, 0, 0, 0);
    StartWidgetMotionDefault(a + 0x24, 0x13, -1, 0, 3, 0);
    StartWidgetMotionDefault(a + 0x24, 0x16, -1, 5, 0, 1);
    StartWidgetMotionDefault(a + 0x24, 0x18, -1, 0xf, 0, 0);
    StartWidgetMotionDefault(a + 0x24, 0x19, -1, 0xe0, 0, 0);
    PushAnimationKeyframe(a + 0x24, 0x1b, -1, 0xad, 0, 1, 1, 0x4e);
    StartWidgetMotionDefault(a + 0x24, 0x23, -1, 0xe0, 0, 0);
    ((VObj *)a)->f3(0x1000);

    UpdateAnimationTimer(b + 0x24);
    StartWidgetMotionDefault(b + 0x24, 0, -1, 0, 0, 4);
    PushAnimationKeyframe(b + 0x24, 1, -1, 0, 0, 4, 1, 0x4c);
    StartWidgetMotionDefault(b + 0x24, 8, -1, -0x17, 0, 0);
    StartWidgetMotionDefault(b + 0x24, 0xc, -1, -0x17, 0, 2);
    PushAnimationKeyframe(b + 0x24, 0x14, -1, -0x17, 0x33, 0, 1, 0x4d);
    StartWidgetMotionDefault(b + 0x24, 0x16, -1, -0x17, 0x30, 0);

    {
        s32 k;
        s16 f = FLD(c, 0x16e, s16);
        if (S->track != 4) k = 0x64; else k = 0x6a;
        SetSpriteAnimationIndex(c + 0xc8, (s16)(k + f));
    }

    UpdateAnimationTimer(d + 0x24);
    StartAnimationSimple(d + 0x24, 0, -1);
    {
        s32 k;
        s16 f = FLD(d, 0x16e, s16);
        if (S->track != 4) k = 0x66; else k = 0x6c;
        StartAnimationSimple(d + 0x24, 0x11, (s16)(k + f));
    }

    UpdateAnimationTimer(e + 0x24);
    StartAnimationSimple(e + 0x24, 0, -1);
    StartAnimationSimple(e + 0x24, 0x19, (s16)(FLD(d, 0x16e, s16) + 0x68));

    if (IS_RHYTHM(self)) UploadDrumPreviewTiles(self);
    S->f8278 = 0;
    S->f38c = -0x1e000;
}
