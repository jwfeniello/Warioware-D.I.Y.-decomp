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
struct Frame {
    Dir b44;
    u8 pad46[2];
    S48 s48;
    Obj58 obj58;
    char buf[0x10];
    u8 obj80[0x28];
};

extern "C" void target_01ff81c4(void *);
extern "C" void target_01ff82f0(void *, int, int);
extern "C" int target_020011ec(const char *);
extern "C" void target_020ab4f0(char *, const char *, int);
extern "C" u32 target_0208a018(u8 **font, int c);
extern "C" u8 *target_0208a060(u8 **font, u32 c);
extern "C" u8 *target_02002840(u32 size, int unused); /* callee ignores r1; the comparator sees its conditional mov as a read */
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

#define H164(p) (*(u16 *)((p) + 0x164))

extern "C" void main_020123a0_usa_BuildTextGlyphs(u8 *self, u32 p1, u32 p2, int p3, int a4, int a5, int a6,
                                                  int a7, int a8, const char *str, int a10, u8 **font,
                                                  int a12, int halign, int valign) {
    Frame f;
    s16 idx = (s16)p3;
    (*(VFunc *)(*(u8 **)self + 0x48))(self);
    if (p1 == 0 || str == 0)
        return;
    u32 count = 0;
    s16 x = 0;
    s16 yoff = 0;
    if (valign == 0) {
        yoff = (s16)((a8 - (int)(*(u8 **)(font[0] + 8))[1]) / 2);
    } else if (valign == 1) {
        yoff = (s16)(-(a8 - (int)(*(u8 **)(font[0] + 8))[1]) / 2);
    }
    target_01ff81c4(f.obj80);
    target_01ff82f0(f.obj80, a7 / 8, a8 / 8);
    while (*str != 0) {
        int n = target_020011ec(str);
        if (n == 0)
            break;
        target_020ab4f0(f.buf, str, n);
        f.buf[n] = 0;
        str += n;
        if (f.buf[0] == ' ') {
            u32 c = target_0208a018(font, 0x20);
            if (c == 0xffff)
                c = *(u16 *)(font[0] + 2);
            u8 *g = target_0208a060(font, c);
            x = (s16)(x + (a10 + (((s8 *)g)[2] - 2)));
            continue;
        }
        u8 *m = target_02002840(0x170, 0);
        if (m != 0)
            m = target_02011758(m);
        *(u32 *)(m + 0xe0) = p1;
        H164(m) = (H164(m) & 0xfc00) | (p2 & 0x3ff);
        *(s16 *)(m + 0xc8) = idx;
        idx = (s16)(idx + 1);
        H164(m) = (H164(m) & ~0xf000) | ((a4 & 0xf) << 12);
        H164(m) = (H164(m) & ~0xc00) | ((a5 & 3) << 10);
        *(s16 *)(m + 0x16c) = (s16)(a6 | 8);
        *(s16 *)(m + 0x16) = yoff;
        target_0208b0c4(&f.obj58, *(u32 *)(f.obj80 + 4), a7 / 8, a8 / 8, 4);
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
        target_0208b7c8(&f.s48, a7 / 2, a8 / 2, a12, 0x12, f.buf, f.b44);
        target_02010eb0(self, m);
        int w = target_0200aa84(m + 0xc8);
        target_01ff8938(f.obj80, a6 | 8, w << 7);
        int t = target_0208a1cc(f.s48.font, f.s48.a, f.buf) + a10;
        s16 x1 = (s16)(x + t / 2);
        *(s16 *)(m + 0x14) = x1;
        x = (s16)(x1 + t / 2);
        count++;
    }
    if (halign == 2) {
        s16 d = (s16)(-x / 2);
        for (u32 i = 0; i < count; i++) {
            u8 *c = target_0201168c(self, i);
            *(s16 *)(c + 0x14) += d;
        }
    } else if (halign == 1) {
        s16 d = (s16)(-x);
        for (u32 i = 0; i < count; i++) {
            u8 *c = target_0201168c(self, i);
            *(s16 *)(c + 0x14) += d;
        }
    }
    target_01ff81fc(f.obj80);
}
