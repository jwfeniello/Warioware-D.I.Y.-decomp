/* WarioWare D.I.Y., ARM946E-S. */
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

struct Pad56_21f0d80 { int words[14]; };
struct SceneBase_21f0d80 { int base; void Handle(); };
struct SceneDerived_21f0d80 : Pad56_21f0d80, SceneBase_21f0d80 { void Handle(); };
typedef void (SceneDerived_21f0d80::*DerivedFn)();
typedef void (SceneBase_21f0d80::*BaseFn)();

struct Entry_21f0d80 {
    u8 pad_0[0xc8];
    u8 sub_c8[0xde - 0xc8];
    u8 order;
    u8 pad_df[0x164 - 0xdf];
    u16 low : 12;
    u16 mode : 4;
    u8 pad_166[0x170 - 0x166];
};

struct Arg_21f0d80 {
    u8 pad_0[0xbc];
    u8 selection;
};

struct Scene_21f0d80 {
    u8 pad_0[0x29d8];
    u8 sound_29d8[0x21828 - 0x29d8];
    Entry_21f0d80 a[15];
    Entry_21f0d80 current;
    u8 widget_22f28[0x40];
    u8 active : 1;
    u8 pad_22f69[0x232e0 - 0x22f69];
    Entry_21f0d80 b[15];
    Entry_21f0d80 c[15];
    Entry_21f0d80 d[15];
    u8 pad_27390[0x2b74d - 0x27390];
    s8 ids[0x2b768 - 0x2b74d];
    s32 selected;
    u8 pad_2b76c[0x2b814 - 0x2b76c];
    s32 selected2;
};

extern "C" void *target_02030f94(s32, s32);
extern "C" s32 target_020313b4(s32);
extern "C" s32 target_021cb850;
extern "C" DerivedFn target_0220b5e0[];
extern "C" u8 target_0220f344[];
extern "C" void target_02005ba4(void *, s32);
extern "C" void target_0200aa2c(void *, s32);
extern "C" void target_0200ea20(void *, s32);
extern "C" void target_0200ee98(void *);
extern "C" void target_0200ef44(void *, s32, s32);
extern "C" void target_0200ef78(void *, void *);
extern "C" void target_021e9ab0(Scene_21f0d80 *);
extern "C" void target_021f168c(Scene_21f0d80 *, s32);
extern "C" void target_021f17e0(Scene_21f0d80 *, s32, Entry_21f0d80 *, void *, s32);
extern "C" void target_02203568(Scene_21f0d80 *);
extern "C" void target_02204278(Scene_21f0d80 *, BaseFn);

struct Object_0220f170 {
    void method_0200136c();
};
extern "C" Object_0220f170 target_0220f170;
struct Object_021a0ad0 {
    void method_02009380(void *, s32, s32);
};
extern "C" Object_021a0ad0 target_021a0ad0;
struct Object_021a0b0c {
    void method_02009770(s32, s32, s32, s32, s32);
};
extern "C" Object_021a0b0c target_021a0b0c;

extern "C" void ov019_021f0d80_usa_global_method_raw(Scene_21f0d80 *self, Arg_21f0d80 *arg)
{
    Entry_21f0d80 *e;
    s16 x;
    Entry_21f0d80 *c;
    s16 y;
    Entry_21f0d80 *b;
    s32 priority;
    Entry_21f0d80 *d;
    s32 sel;
    s32 found;
    s32 i;
    s32 id;
    s32 count;

    self->active = 1;
    target_0200ea20(self->widget_22f28, 1);
    target_0220f170.method_0200136c();
    target_021a0ad0.method_02009380(target_0220f344, 0, 0);
    target_021a0b0c.method_02009770(3, 4, 0x1e1, 0x20, 5);
    target_0200ef78(&self->current, &self->a[self->selected]);
    sel = arg->selection;
    if (self->selected != sel) {
        self->selected = sel;
        self->selected2 = sel;
        target_02203568(self);
        target_02204278(self, static_cast<BaseFn>(target_0220b5e0[173]));
    }
    target_0200ee98(&self->a[self->selected]);
    count = target_020313b4(target_021cb850);
    for (found = 0; found < count; found++) {
        if (self->selected == self->ids[found]) {
            break;
        }
    }
    for (i = 0; i < count; i++) {
        id = self->ids[i];
        if (i == found) {
            e = &self->a[id];
            e->order = 0;
            e->mode = 0;
            c = &self->c[id];
            target_0200aa2c(c->sub_c8, 0xdb);
            c->order = 0;
            b = &self->b[id];
            d = &self->d[id];
            b->order = 0;
            d->mode = 0;
            d->order = 0;
            target_0200ef78(&self->current, e);
            self->current.order = 0;
        } else {
            e = &self->a[id];
            e->mode = 2;
            e->order = i + 1;
            c = &self->c[id];
            c->order = i + 1;
            b = &self->b[id];
            b->order = i + 1;
            d = &self->d[id];
            d->mode = 2;
            d->order = i + 1;
            target_0200aa2c(c->sub_c8, 0xda);
        }
        x = i - found + 0x5d;
        y = 0x4a - (x - 0x5d + 1) * 14;
        target_0200ef44(c, x, y);
        target_0200ef44(b, x, y);
        target_0200ef44(d, (s16)(x - 0x2e), y);
        if (i <= found) {
            priority = 0xe;
        } else {
            priority = 0xc;
        }
        target_021f17e0(self, id, d, target_02030f94(target_021cb850, id), priority);
    }
    target_021e9ab0(self);
    target_021f168c(self, 0);
    target_02005ba4(self->sound_29d8, 0xd4);
}
