typedef unsigned char u8; typedef unsigned int u32;
struct Ctx { u8 pad[0xc]; u32 xc; u32 x10; u32 x14; u32 x18; u32 x1c; u8 pad20[4]; u8 x24; };
#define LINK(s) (*(u8 **)((u8 *)(s) + 0x1750))
extern "C" void target_0201856c(int);
extern "C" u32 target_0201e23c(Ctx *, u32, ...);
extern "C" u32 target_0201d3ec(u8 *);
extern "C" u32 target_0201d454(u8 *);
extern "C" void target_02019e60(u8 *);
extern "C" void target_0201ea50(Ctx *);

#define maxu(a, b) ((a) < (b) ? (b) : (a))

extern "C" void main_0201d954_usa_AllocChannelBuffers(Ctx *s, ...)
{
    if (s->xc != 0) return;
    if (s->xc != 0) target_0201856c(0x14be);
    if (s->x10 != 0) target_0201856c(0x14bf);
    if (s->x18 != 0) target_0201856c(0x14c0);
    s->xc = target_0201e23c(s, 0xf00);
    if (s->xc & 0x1f) target_0201856c(0x14c6);
    u32 a = target_0201d3ec(LINK(s));
    u32 b = target_0201d454(LINK(s));
    u32 v1 = (((b + 0xe) * s->x24 + 0x29) & ~0x1fu) * 2;
    u32 v2 = ((a + 0x55) & ~0x1fu) * 2;
    u32 m1 = maxu(v1, v2);
    s->x14 = (m1 + 0x3f) & ~0x3fu;
    u32 p = (a + 0x23) & ~0x1fu;
    u32 q = (b + 0x21) & ~0x1fu;
    u32 m2 = maxu(p, q);
    s->x1c = (m2 + 0x1f) & ~0x1fu;
    s->x10 = target_0201e23c(s, s->x14, m2, m1);
    s->x18 = target_0201e23c(s, s->x1c, m2, m1);
    if (s->x10 & 0x1f) target_0201856c(0x14e8);
    if (s->x18 & 0x1f) target_0201856c(0x14e9);
    if (LINK(s) == 0) target_0201856c(0x14f2);
    target_02019e60(LINK(s));
    target_0201ea50(s);
}
