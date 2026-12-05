typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
struct Chan;
struct ChanVtbl { void *p0, *p4, *p8, *pc; void (*receive)(Chan *, u8 *, int, int); };
struct Chan {
    ChanVtbl *vtbl; u8 pad04[8]; int xc; int x10; u32 x14; int x18; u32 x1c; u8 x20; u8 x21;
    u8 pad22[6]; int x28; int x2c; int x30; u8 x34;
};
struct Global { u8 pad[0x24]; u8 x24; u8 pad25[3]; int x28; };
#define SLOT(s, i) (((Chan **)((s) + 0x16d4))[i])
extern "C" Global *target_021a2b34;
extern "C" int target_0201d3ec(u8 *);
extern "C" int target_0201d454(u8 *);
extern "C" void target_0201856c(int, ...);
extern "C" void target_0201d344(u8 *, int);
extern "C" int target_0201d360(u8 *, int);
extern "C" int target_0201d380(u8 *, int);
extern "C" int target_02018be8(Chan *);
extern "C" void target_0201c1dc(u8 *, u8 *, int);
extern "C" void target_0201bde8(u8 *, Chan *);
extern "C" void target_0201ce00(u8 *, Chan *, int);
extern "C" void target_020186dc(Chan *);
extern "C" void target_02019e10(u8 *, Chan *);

extern "C" void main_0201d00c_usa_ReceiveChannelPacket(u8 *s, int idx, u8 *pkt, int len)
{
    Global *g = target_021a2b34;
    int isZero = idx == 0;
    int total = isZero ? target_0201d3ec(s) : target_0201d454(s);
    int hdr = isZero ? 4 : 2;
    int mult = isZero ? g->x24 + 1 : 1;
    int skip = g->x28 * mult;
    int size = total - (skip + hdr);
    u8 *body = pkt + hdr;
    if (total != len) target_0201856c(0x1162, body, 0, skip + hdr);
    u32 mask;
    int arg, type;
    if (isZero) {
        target_0201d344(pkt, 0);
        arg = target_0201d360(pkt, 0);
        mask = *(u16 *)(pkt + 2);
        type = target_0201d380(pkt, 0);
    } else {
        target_0201d344(pkt, 0);
        arg = target_0201d360(pkt, 0);
        mask = 1;
        type = target_0201d380(pkt, 0);
    }
    if (!(mask & (1 << s[4]))) return;
    if (type == 0xd || type == 0xe) {
        int isE = type == 0xe;
        Chan *ch = (Chan *)((isE ? s + 0xf54 : s + 0x994) + idx * 0x5c);
        ch->x10 = size;
        ch->x1c = 0x100;
        ch->vtbl->receive(ch, body + skip, size, arg);
        if (ch->xc != 0 && !target_02018be8(ch)) {
            target_0201c1dc(s, (u8 *)ch + 0x3c, idx);
            if (!isE) target_0201bde8(s, ch);
            target_0201ce00(s, ch, ch->x18);
            if (ch->x20 == 0) target_0201856c(0x11c2);
            ch->x21 = 1;
            target_020186dc(ch);
            return;
        }
        if (ch->x14 < ch->x1c) return;
        if (isE) target_0201856c(0x11d1);
        target_0201bde8(s, ch);
        return;
    }
    if ((u32)type > 0xc) return;
    if (s[0x1515] == 0) return;
    Chan *it = 0;
    for (u32 i = 0; i < 16; i++) {
        Chan *c = SLOT(s, i);
        if (c != 0 && idx == c->x2c && type == c->x28) { it = c; break; }
    }
    if (it == 0 || it->x34 == 0) return;
    it->x10 = size;
    it->x1c = 0x100;
    it->vtbl->receive(it, body + skip, size, arg);
    if (it->xc != 0 && !target_02018be8(it)) {
        target_0201bde8(s, it);
        target_0201ce00(s, it, it->x18);
        if (it->x20 == 0) target_0201856c(0x1206);
        it->x21 = 1;
        target_02019e10(s, it);
        return;
    }
    if (it->x14 >= it->x1c) target_0201bde8(s, it);
}
