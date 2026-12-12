/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartWidgetMotionDefault target_0200d75c
#define StartWidgetMotion target_0200d78c
#define UpdateAnimationTimer target_0200d814
#define RandomRangeInclusive_01ff8090 target_01ff8090
#define SetControlVisibility target_0200ea20
#define PushAnimationKeyframe target_0200d7bc
#define DynamicCast target_020b6384
#define SetEntryAnimation target_02011960
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
typedef short s16;

extern "C" {
extern u8 target_020c0544[];
extern u8 target_020c0588[];
extern u8 target_01ffe200[];
extern u8 target_02207820[];
void *DynamicCast(void *p, void *from, void *to, int a);
void SetEntryAnimation(void *p, int a, int b);
u32 RandomRangeInclusive_01ff8090(void *rng, int lo, int hi);
void SetControlVisibility(void *p, int on);
void UpdateAnimationTimer(void *p);
void StartWidgetMotionDefault(void *p, int a, int b, int c, int d, int e);
void StartWidgetMotion(void *p, int a, int b, int c, int d, int e, int f);
void PushAnimationKeyframe(void *p, int a, int b, int c, int d, int e, int f, int g);
}

struct Row {
  u8 pad[0x10a];
  u8 cells[10];
};

struct Slot {
  u8 pad[0x14];
  s16 x;
  s16 y;
  u8 pad2[0x170 - 0x18];
};

struct Anim {
  u8 pad[0x24];
  u8 track[0x80];
  u32 a4;
  u32 a8;
  u8 pad2[0x170 - 0xac];
};

struct Scene {
  u8 pad0[0x20];
  u8 flags;
  u8 pad21[0x458 - 0x21];
  Slot slots[0x26];
  u8 pad_after[0x3eb0 - 0x458 - 0x26 * 0x170];
  Slot slots2[0x2c];
  u8 pad8268[0x8268 - 0x3eb0 - 0x2c * 0x170];
  Row *rows;
  s32 row;
  s32 col;
  u8 pad8274;
  u8 pick;
};

#define FLD(p, off, T) (*(T *)((u8 *)(p) + (off)))

extern "C" void ov018_021df614_usa_Function(Scene *self, void *obj)
{
    s16 x, y, base;
    int s5, s6, s8;
    u8 *w;
    Slot *o;

    if (obj != 0)
        obj = DynamicCast(obj, target_020c0544, target_020c0588, -1);
    SetEntryAnimation(obj, 1, 0);

    if (self->col != 4) {
        u32 r, cur;
        self->flags |= 0x80;
        do {
            u32 v = RandomRangeInclusive_01ff8090(target_01ffe200, 0, 0x2f);
            self->pick = v;
            r = v & 0xff;
            cur = self->rows[self->row].cells[self->col + 7];
        } while ((int)r % 8 == (int)cur % 8 || (r >> 3) == (cur >> 3));
        s8 = self->slots[6 - (r >> 3)].x;
        base = FLD(self, 0x5c6, s16);
        s5 = (s16)(base + 0x74);
        s6 = (s16)(base + 0x75);
        w = (u8 *)self + 0xe68;
        UpdateAnimationTimer(w + 0x24);
        StartWidgetMotionDefault(w + 0x24, 0, s5, -0x14, 0, 1);
        StartWidgetMotionDefault(w + 0x24, 0x1e, s6, s8, 0, 1);
        StartWidgetMotionDefault(w + 0x24, 0x23, s6, s8, -2, 1);
        StartWidgetMotionDefault(w + 0x24, 0x25, s6, s8, 4, 1);
        StartWidgetMotionDefault(w + 0x24, 0x29, s6, s8, 4, 1);
        StartWidgetMotionDefault(w + 0x24, 0x2b, s6, s8, -2, 1);
        StartWidgetMotionDefault(w + 0x24, 0x32, s5, s8, 0, 1);
        StartWidgetMotion(w + 0x24, 0x50, -1, 0x114, 0, 1, 0);

        o = &self->slots[self->pick % 8 + 10];
        y = (s16)(o->y + 0x14);
        base = FLD(self, 0x5c6, s16);
        x = o->x;
        w = (u8 *)self + 0x3af8;
        UpdateAnimationTimer(w + 0x24);
        StartWidgetMotionDefault(w + 0x24, 0, (s16)(base + 0x76), (s16)(x - 0x30), 0xd0, 0);
        PushAnimationKeyframe(w + 0x24, 0x1e, (s16)(base + 0x76), (s16)(x - 0x30), 0xd0, 5, 9, 0x4f);
        StartWidgetMotion(w + 0x24, 0x3c, (s16)(base + 0x77), x, y, 0, 9);
        StartWidgetMotionDefault(w + 0x24, 0x50, (s16)(base + 0x78), x, y, 3);
        StartWidgetMotion(w + 0x24, 0x6e, -1, (s16)(x + 0x30), 0xd0, 0, 8);
        FLD(w, 0xa4, u32) = FLD(target_02207820, 0x418, u32);
        FLD(w, 0xa8, u32) = FLD(target_02207820, 0x41c, u32);
        SetControlVisibility((u8 *)self + 0x3988, 0);
    } else {
        s32 r;
        self->flags |= 0x80;
        do {
            self->pick = r = RandomRangeInclusive_01ff8090(target_01ffe200, 0, 7);
            r &= 0xff;
        } while (r == self->rows[self->row].cells[self->col + 7]);
        o = &self->slots2[r % 8 + 1];
        y = (s16)(o->y + 0x14);
        x = o->x;
        base = FLD(self, 0x5c6, s16);
        w = (u8 *)self + 0x7f60;
        UpdateAnimationTimer(w + 0x24);
        StartWidgetMotion(w + 0x24, 0, (s16)(base + 0x76), (s16)(x - 0x30), 0xd0, 5, 1);
        PushAnimationKeyframe(w + 0x24, 0x3c, (s16)(base + 0x77), x, y, 0, 9, 0x4f);
        StartWidgetMotionDefault(w + 0x24, 0x50, (s16)(base + 0x78), x, y, 3);
        StartWidgetMotion(w + 0x24, 0x6e, -1, (s16)(x + 0x30), 0xd0, 0, 8);
        FLD(w, 0xa4, u32) = FLD(target_02207820, 0x2a0, u32);
        FLD(w, 0xa8, u32) = FLD(target_02207820, 0x2a4, u32);
        SetControlVisibility((u8 *)self + 0x7df0, 0);
    }
}
