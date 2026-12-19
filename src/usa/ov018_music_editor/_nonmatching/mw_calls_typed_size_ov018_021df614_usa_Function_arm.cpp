/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressRandomInstrumentButton ov018_021df614_usa_Function
#define PushShownMotionKeyframe target_0200d75c
#define PushMotionKeyframe target_0200d78c
#define gNoteEditorCallbacks target_02207820
#define ClearMotion target_0200d814
#define gRandom target_01ffe200
#define RandomRangeInclusive_01ff8090 target_01ff8090
#define SetControlVisibility target_0200ea20
#define PushAnimationKeyframe target_0200d7bc
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoCSprite target_020c0588
#define __dynamic_cast target_020b6384
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef short s16;
#include "wwdiy/music.h"

extern "C" {
extern u8 gTypeInfoCDisplayObject[];
extern u8 gTypeInfoCSprite[];
extern u8 gRandom[];
extern u8 gNoteEditorCallbacks[];
void *__dynamic_cast(void *p, void *from, void *to, int a);
void SetEntryAnimation(void *p, int a, int b);
u32 RandomRangeInclusive_01ff8090(void *rng, int lo, int hi);
void SetControlVisibility(void *p, int on);
void ClearMotion(void *p);
void PushShownMotionKeyframe(void *p, int a, int b, int c, int d, int e);
void PushMotionKeyframe(void *p, int a, int b, int c, int d, int e, int f);
void PushAnimationKeyframe(void *p, int a, int b, int c, int d, int e, int f, int g);
}

/* A 0x170-byte widget. */
struct Slot {
  u8 pad[0x14];
  s16 x;
  s16 y;
  u8 pad2[0x170 - 0x18];
};

struct Scene {
  u8 pad0[0x20];
  u8 flags;
  u8 pad21[0x458 - 0x21];
  Slot slots[0x26];
  u8 pad_after[0x3eb0 - 0x458 - 0x26 * 0x170];
  Slot slots2[0x2c];
  u8 pad8268[0x8268 - 0x3eb0 - 0x2c * 0x170];
  MusicSong *song;     /* 0x8268 */
  s32 patternIndex;    /* 0x826c */
  s32 track;           /* 0x8270 0-3 melodic, 4 rhythm */
  u8 pad8274;
  u8 pick;             /* 0x8275 instrument or drum kit picked at random */
};

#define FLD(p, off, T) (*(T *)((u8 *)(p) + (off)))

/* Probably picks a random instrument for the current track: for a melodic
 * track a random instrument 0-47 that differs from the current one both in
 * its group of eight (pick / 8) and in its place in the group (pick % 8),
 * for the rhythm track a random drum kit 0-7 other than the current one.
 * The pick is stored in `pick`, not in the song, and two widgets are
 * animated to point at it. */
extern "C" void PressRandomInstrumentButton(Scene *self, void *obj)
{
    s16 x, y, base;
    int s5, s6, s8;
    u8 *w;
    Slot *o;

    if (obj != 0)
        obj = __dynamic_cast(obj, gTypeInfoCDisplayObject, gTypeInfoCSprite, -1);
    SetEntryAnimation(obj, 1, 0);

    if (self->track != 4) {
        u32 r, cur;
        self->flags |= 0x80;
        do {
            u32 v = RandomRangeInclusive_01ff8090(gRandom, 0, 0x2f);
            self->pick = v;
            r = v & 0xff;
            cur = (u8)self->song->patterns[self->patternIndex].instrument[self->track];
        } while ((int)r % 8 == (int)cur % 8 || (r >> 3) == (cur >> 3));
        s8 = self->slots[6 - (r >> 3)].x;
        base = FLD(self, 0x5c6, s16);
        s5 = (s16)(base + 0x74);
        s6 = (s16)(base + 0x75);
        w = (u8 *)self + 0xe68;
        ClearMotion(w + 0x24);
        PushShownMotionKeyframe(w + 0x24, 0, s5, -0x14, 0, 1);
        PushShownMotionKeyframe(w + 0x24, 0x1e, s6, s8, 0, 1);
        PushShownMotionKeyframe(w + 0x24, 0x23, s6, s8, -2, 1);
        PushShownMotionKeyframe(w + 0x24, 0x25, s6, s8, 4, 1);
        PushShownMotionKeyframe(w + 0x24, 0x29, s6, s8, 4, 1);
        PushShownMotionKeyframe(w + 0x24, 0x2b, s6, s8, -2, 1);
        PushShownMotionKeyframe(w + 0x24, 0x32, s5, s8, 0, 1);
        PushMotionKeyframe(w + 0x24, 0x50, -1, 0x114, 0, 1, 0);

        o = &self->slots[self->pick % 8 + 10];
        y = (s16)(o->y + 0x14);
        base = FLD(self, 0x5c6, s16);
        x = o->x;
        w = (u8 *)self + 0x3af8;
        ClearMotion(w + 0x24);
        PushShownMotionKeyframe(w + 0x24, 0, (s16)(base + 0x76), (s16)(x - 0x30), 0xd0, 0);
        PushAnimationKeyframe(w + 0x24, 0x1e, (s16)(base + 0x76), (s16)(x - 0x30), 0xd0, 5, 9, 0x4f);
        PushMotionKeyframe(w + 0x24, 0x3c, (s16)(base + 0x77), x, y, 0, 9);
        PushShownMotionKeyframe(w + 0x24, 0x50, (s16)(base + 0x78), x, y, 3);
        PushMotionKeyframe(w + 0x24, 0x6e, -1, (s16)(x + 0x30), 0xd0, 0, 8);
        FLD(w, 0xa4, u32) = FLD(gNoteEditorCallbacks, 0x418, u32);
        FLD(w, 0xa8, u32) = FLD(gNoteEditorCallbacks, 0x41c, u32);
        SetControlVisibility((u8 *)self + 0x3988, 0);
    } else {
        s32 r;
        self->flags |= 0x80;
        /* Rhythm track: instrument[track] here is drum_kit, but retail
         * indexes through the track. */
        do {
            self->pick = r = RandomRangeInclusive_01ff8090(gRandom, 0, 7);
            r &= 0xff;
        } while (r == (u8)self->song->patterns[self->patternIndex].instrument[self->track]);
        o = &self->slots2[r % 8 + 1];
        y = (s16)(o->y + 0x14);
        x = o->x;
        base = FLD(self, 0x5c6, s16);
        w = (u8 *)self + 0x7f60;
        ClearMotion(w + 0x24);
        PushMotionKeyframe(w + 0x24, 0, (s16)(base + 0x76), (s16)(x - 0x30), 0xd0, 5, 1);
        PushAnimationKeyframe(w + 0x24, 0x3c, (s16)(base + 0x77), x, y, 0, 9, 0x4f);
        PushShownMotionKeyframe(w + 0x24, 0x50, (s16)(base + 0x78), x, y, 3);
        PushMotionKeyframe(w + 0x24, 0x6e, -1, (s16)(x + 0x30), 0xd0, 0, 8);
        FLD(w, 0xa4, u32) = FLD(gNoteEditorCallbacks, 0x2a0, u32);
        FLD(w, 0xa8, u32) = FLD(gNoteEditorCallbacks, 0x2a4, u32);
        SetControlVisibility((u8 *)self + 0x7df0, 0);
    }
}
