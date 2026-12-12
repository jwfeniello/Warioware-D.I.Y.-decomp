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
typedef unsigned char u8;
typedef int s32;
typedef short s16;
#include "wwdiy/music_editor.h"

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

/* The widget's virtual function table; slot 3 is called with 0x1000 (1.0
 * in 20.12 fixed point). */
struct WidgetObject { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(int); };
/* The picker's callback: a member function of the owner, called with the
 * pressed button. */
struct Owner { int entry; };
typedef void (Owner::*SelectCallback)(MusicWidget *);
/* MusicWidget.flags as bits: bit 3 is read as a bitfield, since
 * `flags & 8` compiles differently. */
struct WidgetFlags { u8 b0 : 1, b1 : 1, b2 : 1, b3 : 1; };

#define IS_RHYTHM(picker) ((picker)->track == MUSIC_RHYTHM_TRACK)
/* Widget `rhythm` of the rhythm page or `melodic` of the melodic page. */
#define PAGE_WIDGET(picker, rhythm, melodic) \
    ((picker)->track != MUSIC_RHYTHM_TRACK ? &(picker)->widgets458[melodic] : &(picker)->widgets3EB0[rhythm])

/* Handles a press on an instrument button: if it names a different
 * instrument than the one the track uses in the shown pattern
 * (instrument[track]; for the rhythm track, index 4 reaches drum_kit), stores
 * it in the picker, calls the owner's onInstrumentSelect, moves the cursor
 * onto the button and replays the swap animations of the page's icons. */
extern "C" void SelectTrackInstrument(MusicInstrumentPicker *picker, MusicWidget *button)
{
    MusicWidget *d;
    int chosen;
    MusicWidget *c;
    MusicWidget *e;
    s16 animationB;
    MusicWidget *cursor;
    MusicWidget *a;
    s16 animationA;
    MusicWidget *b;

    chosen = picker->instrument / MUSIC_INSTRUMENT_GROUP;
    /* Read as unsigned (u8), as the retail code does. */
    if ((u8)picker->song->patterns[picker->pattern].instrument[picker->track] ==
        (chosen = button->value + chosen * MUSIC_INSTRUMENT_GROUP))
        return;
    picker->instrument = chosen;

    if (*(SelectCallback *)&picker->onInstrumentSelect != 0 && picker->base.owner != 0) {
        (((Owner *)picker->base.owner)->**(SelectCallback *)&picker->onInstrumentSelect)(button);
    }

    {
        s16 x = button->x, y = button->y;
        cursor = PAGE_WIDGET(picker, 42, 35);
        if (((WidgetFlags *)&cursor->flags)->b3) {
            MoveWidgetToAbsolutePositionAlt(cursor, x, y, 8, 4);
        } else {
            SetControlPositionAndRefresh(cursor, x, y);
            SetControlVisibility(cursor, 1);
        }
    }

    a = PAGE_WIDGET(picker, 9, 18);
    b = PAGE_WIDGET(picker, 10, 19);
    c = PAGE_WIDGET(picker, 11, 20);
    d = PAGE_WIDGET(picker, 12, 21);
    e = PAGE_WIDGET(picker, 13, 22);

    /* Swap the images of icons a and b. */
    animationA = a->animation;
    animationB = b->animation;
    SetSpriteAnimationIndex(a->image, animationB);
    SetSpriteAnimationIndex(b->image, animationA);
    CopySoundTrackIcon(picker, b);

    UpdateAnimationTimer(a->motion);
    StartWidgetMotionDefault(a->motion, 0, -1, 0, 0, 0);
    StartWidgetMotionDefault(a->motion, 0x13, -1, 0, 3, 0);
    StartWidgetMotionDefault(a->motion, 0x16, -1, 5, 0, 1);
    StartWidgetMotionDefault(a->motion, 0x18, -1, 0xf, 0, 0);
    StartWidgetMotionDefault(a->motion, 0x19, -1, 0xe0, 0, 0);
    PushAnimationKeyframe(a->motion, 0x1b, -1, 0xad, 0, 1, 1, 0x4e);
    StartWidgetMotionDefault(a->motion, 0x23, -1, 0xe0, 0, 0);
    ((WidgetObject *)a)->f3(0x1000);

    UpdateAnimationTimer(b->motion);
    StartWidgetMotionDefault(b->motion, 0, -1, 0, 0, 4);
    PushAnimationKeyframe(b->motion, 1, -1, 0, 0, 4, 1, 0x4c);
    StartWidgetMotionDefault(b->motion, 8, -1, -0x17, 0, 0);
    StartWidgetMotionDefault(b->motion, 0xc, -1, -0x17, 0, 2);
    PushAnimationKeyframe(b->motion, 0x14, -1, -0x17, 0x33, 0, 1, 0x4d);
    StartWidgetMotionDefault(b->motion, 0x16, -1, -0x17, 0x30, 0);

    {
        s32 base;
        s16 offset = c->animationOffset;
        if (picker->track != MUSIC_RHYTHM_TRACK) base = 0x64; else base = 0x6a;
        SetSpriteAnimationIndex(c->image, (s16)(base + offset));
    }

    UpdateAnimationTimer(d->motion);
    StartAnimationSimple(d->motion, 0, -1);
    {
        s32 base;
        s16 offset = d->animationOffset;
        if (picker->track != MUSIC_RHYTHM_TRACK) base = 0x66; else base = 0x6c;
        StartAnimationSimple(d->motion, 0x11, (s16)(base + offset));
    }

    UpdateAnimationTimer(e->motion);
    StartAnimationSimple(e->motion, 0, -1);
    StartAnimationSimple(e->motion, 0x19, (s16)(d->animationOffset + 0x68));

    if (IS_RHYTHM(picker)) UploadDrumPreviewTiles(picker);
    picker->demoStep = 0;
    picker->list380.time = -0x1e000;
}
