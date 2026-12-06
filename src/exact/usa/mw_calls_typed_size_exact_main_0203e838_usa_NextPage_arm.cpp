typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))

extern "C" {
extern u8 target_020c975c[];
extern u8 target_020c0544[];
extern u8 target_020c0588[];
u8 *target_020b6384(u8 *obj, void *src, void *dst, s32 off);
void target_0200d814(u8 *p);
void target_0200d730(u8 *p, s32 time, s32 v);
s32 target_0200eed4(u8 *p);
void target_0203e654(s32 *v, s32 lo, s32 hi);
void target_02005ba4(u8 *p, s32 v);
void target_0200f084(u8 *p, s32 a, s32 b, s32 c, s32 d);
void target_0200f144(u8 *p, u8 *q, s32 a, s32 b);
}

struct Target;
struct Page;
typedef void (Target::*Handler)(Page *);
struct Page {
    u8 pad0[0x58];
    Target *target;
    u8 pad1[0x8804 - 0x5c];
    u8 scroll[0x9998 - 0xc - 0x8804];
    s32 page;
    u8 pad2[8];
    s32 count;
    u8 pad3[0x99ac - 0x999c];
    s32 field_99ac;
    u8 pad4[0x99c8 - 0x99b0];
    Handler handler;
};

extern "C" void main_0203e838_usa_Function(Page *self, u8 *obj)
{
    if (self->page >= self->count - 1) {
        return;
    }
    u32 flags = target_020c975c[0x78] != 0 ? F(target_020c975c, u32, 0) : 0;
    if (flags & 0x820) {
        return;
    }
    u8 *p = obj;
    if (p != 0) {
        p = target_020b6384(p, target_020c0544, target_020c0588, -1);
    }
    u8 *link = F(p, u8 *, 4);
    target_0200d814(p + 0x24);
    target_0200d730(p + 0x24, 0, 0x92);
    target_0200d730(p + 0x24, 8, 0x91);
    s32 page = -target_0200eed4(self->scroll) / 0xd8 + 1;
    target_0203e654(&page, 0, self->count - 1);
    if (page != self->page && F(link, s16, 0x14) != -1) {
        target_02005ba4((u8 *)self + 0xc0, F(link, s16, 0x14));
    }
    self->page = page;
    target_0200f084(self->scroll, (s16)(-self->page * 0xd8), -2, 8, 4);
    target_0200f144((u8 *)self + 0x90e4, (u8 *)self + 0x89b4 + self->page * 0x170, 8, 4);
    self->field_99ac = 0;
    if (self->handler != 0 && self->target != 0) {
        (self->target->*self->handler)(self);
    }
}
