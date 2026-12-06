#pragma always_inline on
typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

struct Pair { u32 v[2]; };

struct Elem {
    u8 pad00[0x18];
    u8 state;            // 0x18
    u8 pad19[0x21 - 0x19];
    u8 flag0 : 1, flag1 : 1, flag2 : 1, flag3 : 1, flag4 : 1, flag5 : 1, active : 1, flag7 : 1; // 0x21
    u8 pad22[0x5c - 0x22];
    Pair pos;            // 0x5c
    u8 pad64[0xb4 - 0x64];
    Pair anim;           // 0xb4
    u8 slot;             // 0xbc
    u8 padbd[0x174 - 0xbd];
};

struct Scene;
struct Owner {};
typedef void (Owner::*Handler)(Scene *);

struct Scene {
    u8 pad0000[0x58];
    Owner *owner;        // 0x58
    u8 pad005c[0xc0 - 0x5c];
    u8 sound[0xe8 - 0xc0];   // 0xc0
    Elem elems[0x5b];    // 0xe8
    u8 pad8524[0x8694 - 0x8524];
    u8 cursor[0x8804 - 0x8694]; // 0x8694
    u8 parent[0x96a4 - 0x8804]; // 0x8804
    u8 button[0x9984 - 0x96a4]; // 0x96a4
    u32 save;            // 0x9984
    u8 pad9988[0x9990 - 0x9988];
    s32 selected;        // 0x9990
    u8 pad9994[4];
    s32 page;            // 0x9998
    u8 pad999c[2];
    u8 canSave;          // 0x999e
    u8 enabled;          // 0x999f
    u8 pad99a0[0x99a8 - 0x99a0];
    s32 x99a8;
    s32 x99ac;
    u8 pad99b0[0x99b8 - 0x99b0];
    u8 timer[0x99d8 - 0x99b8]; // 0x99b8
    Handler onChange;    // 0x99d8
    u32 card;            // 0x99e0
};

extern "C" {
extern Pair target_020c1bf4[];
extern Pair target_020bfc00;
s32 target_0204037c(Scene *self, Elem *obj);
void target_0200fd44(Elem *p, u8 *parent);
s32 target_020402fc(Scene *self, s32 rem, s32 quot);
s32 target_02040340(Scene *self, s32 rem, s32 quot);
void target_0200f084(Elem *p, s32 a, s32 b, s32 c, s32 d);
void target_02028a3c(u32 a, u32 b, s32 from, s32 to);
void target_0203ff2c(Scene *self, s32 idx);
void target_0200ea20(u8 *p, s32 v);
s32 target_0202a41c(u32 a, u32 b, s32 c);
void target_02005be0(u8 *p, s32 v);
void target_02005ba4(u8 *p, s32 v);
}


static Pair SlotAnim(Scene *self, s32 slot) {
    if (slot == self->page * 0x12) return target_020c1bf4[0xb8 / 8];
    return target_020c1bf4[0xb0 / 8];
}
static Pair CursorAnim(Scene *self) {
    if (self->selected == self->page * 0x12) return target_020c1bf4[0xa8 / 8];
    return target_020c1bf4[0xa0 / 8];
}

extern "C" void main_0203df0c_usa_Function(Scene *self, Elem *obj)
{
    if (self->enabled == 0) {
        return;
    }
    if (obj->active == 0) {
        return;
    }
    if (self->selected != obj->slot) {
        return;
    }
    s32 sel = target_0204037c(self, obj);
    if (sel != -1) {
        for (s32 i = 0; i < 0x5b; i++) {
            if (sel != self->elems[i].slot) {
                continue;
            }
            s32 old = obj->slot;
            obj->slot = sel;
            self->elems[i].slot = old;
            self->elems[i].state = 2;

            if (old == self->page * 0x12) {
                target_0200fd44(&self->elems[i], 0);
            } else {
                target_0200fd44(&self->elems[i], self->parent);
            }
            s32 q = old / 0x12;
            s32 r = old % 0x12;
            s32 a = target_020402fc(self, r, q);
            s32 b = target_02040340(self, r, q);
            target_0200f084(&self->elems[i], a, b
, 0x10, 0xc);
            self->elems[i].pos = target_020bfc00;
            self->elems[i].anim = SlotAnim(self, old);
            if (self->selected != sel) {
                target_02028a3c(self->card, self->save, old, sel);
                self->selected = sel;
            }
            break;
        }
        if (sel == self->page * 0x12) {
            target_0200fd44(obj, 0);
        } else {
            target_0200fd44(obj, self->parent);
        }
    }
    s32 idx = self->selected;
    s32 a = target_020402fc(self, idx % 0x12, idx / 0x12);
    idx = self->selected;
    s32 b = target_02040340(self, idx % 0x12, idx / 0x12);
    target_0200f084(obj, a, b, 0x10, 0xc);
    obj->anim = CursorAnim(self);
    obj->pos = target_020bfc00;
    target_0203ff2c(self, self->selected);
    target_0200ea20(self->cursor, 0);
    self->x99ac = 0;
    s32 on = 0;
    if (self->canSave != 0 && target_0202a41c(self->card, self->save, 0x5a) != 0) {
        on = 1;
    }
    target_0200ea20(self->button, on);
    target_02005be0(self->timer, 0);
    target_02005ba4(self->sound, 0xeb);
    self->x99a8 = 0;
    if (self->onChange && self->owner) {
        (self->owner->*self->onChange)(self);
    }
}
