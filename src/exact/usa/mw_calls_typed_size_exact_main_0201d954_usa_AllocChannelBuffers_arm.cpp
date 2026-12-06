typedef unsigned char u8; typedef unsigned int u32;
struct Ctx { u8 pad[0xc]; u32 xc; u32 x10; u32 x14; u32 x18; u32 x1c; u8 pad20[4]; u8 x24; u8 pad25[0x1750 - 0x25]; u8 *link; };
#define LINK(s) ((s)->link)
extern "C" void target_0201856c(int);
extern "C" u32 target_0201e23c(Ctx *, u32);
extern "C" u32 target_0201d3ec(u8 *);
extern "C" u32 target_0201d454(u8 *);
extern "C" void target_02019e60(u8 *);
extern "C" void target_0201ea50(Ctx *);

template <class T> inline const T &Max(const T &a, const T &b) { return a < b ? b : a; }

extern "C" void main_0201d954_usa_AllocChannelBuffers(Ctx *s)
{
    if (*(volatile u32 *)&s->xc != 0) return;
    if (s->xc != 0) target_0201856c(0x14be);
    if (s->x10 != 0) target_0201856c(0x14bf);
    if (s->x18 != 0) target_0201856c(0x14c0);
    s->xc = target_0201e23c(s, 0xf00);
    if (s->xc & 0x1f) target_0201856c(0x14c6);
    u32 a = target_0201d3ec(LINK(s));
    u32 b = target_0201d454(LINK(s));
    u32 x, y;
    x = (((b + 0xe) * s->x24 + 0x29) & ~0x1fu) * 2;
    y = ((a + 0x55) & ~0x1fu) * 2;
    s->x14 = Max(x, y);
    s->x14 = (s->x14 + 0x3f) & ~0x3fu;
    x = (a + 0x23) & ~0x1fu;
    y = (b + 0x21) & ~0x1fu;
    s->x1c = Max(x, y);
    s->x1c = (s->x1c + 0x1f) & ~0x1fu;
    s->x10 = target_0201e23c(s, s->x14);
    s->x18 = target_0201e23c(s, s->x1c);
    if (s->x10 & 0x1f) target_0201856c(0x14e8);
    if (s->x18 & 0x1f) target_0201856c(0x14e9);
    if (LINK(s) == 0) target_0201856c(0x14f2);
    target_02019e60(LINK(s));
    target_0201ea50(s);
}
