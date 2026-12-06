typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;


typedef void (*VFunc)(void *, ...);
struct Obj58 { u8 pad[0x14]; VFunc *vt; };
struct S48 { Obj58 *obj; u8 **font; u32 a; u32 b; };
struct Dir { s8 x, y; };

extern "C" void target_01ff81c4(void *);
extern "C" void target_01ff82f0(void *, int, int);
extern "C" int target_020011ec(const char *);
extern "C" void target_020ab4f0(char *, const char *, int);
extern "C" u32 target_0208a018(u8 **font, int c);
extern "C" u8 *target_0208a060(u8 **font, u32 c);
extern "C" u8 *target_02002840(u32 size); /* callee ignores r1; the comparator sees its conditional mov as a read */
extern "C" u8 *target_02011758(u8 *);
extern "C" void target_0208b0c4(void *, u32, int, int, int);
extern "C" void *target_020b68d0(void *, u32);
extern "C" void target_0208b7c8(void *, int, int, int, int, char *, Dir);
extern "C" void target_02010eb0(u8 *self, u8 *item);
extern "C" int target_0200aa84(u8 *);
extern "C" void target_01ff8938(void *, int, int);
extern "C" int target_0208a1cc(u8 **font, u32 a, char *s);
extern "C" u8 *target_0201168c(u8 *self, u32 i);
extern "C" void target_01ff81fc(void *);

struct SelfObj { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void update(); };
struct Obj80 { u32 a; u32 b; u8 rest[0x20]; };
struct Ctx { Dir b44; u8 pad46[2]; S48 s48; Obj58 obj58; };
struct Ctx2 { char buf[0x10]; Obj80 obj80; };
struct Glyph {
    u8 pad00[0x14];
    s16 x;
    s16 y;
    u8 pad18[0xc8 - 0x18];
    s16 idx;
    u8 padca[0xe0 - 0xca];
    u32 owner;
    u8 pade4[0x164 - 0xe4];
    u16 lo : 10;
    u16 mid : 2;
    u16 hi : 4;
    u8 pad166[0x16c - 0x166];
    s16 flags;
};

extern "C" void main_020123a0_usa_BuildTextGlyphs(u8 *self, u32 p1, u16 p2, s16 idx, u16 a4, u16 a5, int a6,
                                                  int a7, int a8, const char *str, int a10, u8 **font,
                                                  int a12, int halign, int valign) {
    Ctx2 g2;
    Ctx f;
    ((SelfObj *)self)->update();
    if (p1 == 0 || str == 0)
        return;
    s16 x;
    int count;
    s16 yoff;
    count = 0;
    x = 0;
    yoff = 0;

    switch (valign) {
    case 0:
        yoff = (s16)((a8 - (int)(*(u8 **)(font[0] + 8))[1]) / 2);
        break;
    case 1:
        yoff = (s16)(-(a8 - (int)(*(u8 **)(font[0] + 8))[1]) / 2);
        break;
    case 2:
        break;
    }
    target_01ff81c4(&g2.obj80);
    target_01ff82f0(&g2.obj80, a7 / 8, a8 / 8);
    while (*str != 0) {
        int n = target_020011ec(str);
        if (n == 0)
            break;
        target_020ab4f0(g2.buf, str, n);
        g2.buf[n] = 0;
        str += n;
        if (g2.buf[0] == ' ') {
            u32 c = target_0208a018(font, 0x20);
            if (c == 0xffff)
                c = *(u16 *)(font[0] + 2);
            u8 *g = target_0208a060(font, c);
            x = (s16)(x + (a10 + (((s8 *)g)[2] - 2)));
            continue;
        }
        Glyph *m = (Glyph *)target_02002840(0x170);
        if (m != 0)
            m = (Glyph *)target_02011758((u8 *)m);
        m->owner = p1;
        m->lo = p2;
        m->idx = idx++;
        m->hi = a4;
        m->mid = a5;
        m->flags = (s16)a6 | 8;
        m->y = yoff;
        target_0208b0c4(&f.obj58, g2.obj80.b, a7 / 8, a8 / 8, 4);
        f.obj58.vt[1](&f.obj58, 0);
        f.s48.obj = &f.obj58;
        f.s48.font = font;
        f.s48.a = 0;
        f.s48.b = 0;
        target_020b68d0(&f.b44, 2);
        switch ((*(u8 **)(font[0] + 8))[7]) {
        case 0:
        case 7:
            f.b44.x = 1;
            break;
        case 1:
        case 2:
            f.b44.y = 1;
            break;
        case 3:
        case 4:
            f.b44.x = -1;
            break;
        case 5:
        case 6:
            f.b44.y = -1;
            break;
        }
        target_0208b7c8(&f.s48, a7 / 2, a8 / 2, a12, 0x12, g2.buf, f.b44);
        target_02010eb0(self, (u8 *)m);
        int w = target_0200aa84((u8 *)&m->idx);
        target_01ff8938(&g2.obj80, a6 | 8, w << 7);
        int t = target_0208a1cc(f.s48.font, f.s48.a, g2.buf) + a10;
        s16 x1 = (s16)(x + t / 2);
        m->x = x1;
        x = (s16)(x1 + t / 2);
        count++;
    }
    switch (halign) {
    case 0:
        break;
    case 2: {
        for (u32 i = 0; i < count; i++) {
            u8 *c = target_0201168c(self, i);
            *(s16 *)(c + 0x14) += (s16)(-x / 2);
        }
        break;
    }
    case 1: {
        for (u32 i = 0; i < count; i++) {
            u8 *c = target_0201168c(self, i);
            *(s16 *)(c + 0x14) += (s16)(-x);
        }
        break;
    }
    }
    target_01ff81fc(&g2.obj80);
}