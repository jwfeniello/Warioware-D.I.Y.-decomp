typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

#define F8(b, o) (*(u8 *)((u8 *)(b) + (o)))
#define S16(b, o) (*(s16 *)((u8 *)(b) + (o)))
#define S32(b, o) (*(s32 *)((u8 *)(b) + (o)))
#define G_FLAGS() (target_020c975c[0x78] ? *(u32 *)target_020c975c : 0u)
#define CUR(self) S32(self, 0x2b768)

extern "C" {
extern u8 target_020c975c[];
extern u8 target_021cad24[];
s32 target_02030fec(void *p, s32 idx);
void target_021eb858(s16 *v, s32 lo, s32 hi);
void target_02005bbc(void *p, s32 id);
void target_02005ba4(void *p, s32 id);
void target_02005be0(void *p, s32 v);
void target_0200ef78(void *a, void *b);
void target_01ffd8f4(void *p, s32 idx, s32 x, s32 y);
void target_01ffdcbc(void *p, s32 idx, s32 v, s32 z);

void ov019_021fb9cc_usa_Function(u8 *self, s32 x, s32 y, s32 sound)
{
    s32 h = ((target_02030fec(*(void **)(target_021cad24 + 0xb2c), CUR(self)) + 1) << 4) / 2;
    s32 lo = 0x20 - h;
    s32 hx, hy, px, py;
    if (lo > h)
        lo = h;
    hx = h + 0xe0;
    if (hx < 0x100 - h)
        hx = 0x100 - h;
    hy = h + 0xa0;
    if (hy < 0xc0 - h)
        hy = 0xc0 - h;
    S16(self, 0x2b82e) = x;
    S16(self, 0x2b830) = y;
    target_021eb858((s16 *)(self + 0x2b82e), (s16)(lo - 0x20), (s16)(hx - 0x20));
    target_021eb858((s16 *)(self + 0x2b830), (s16)(lo - 0x20), (s16)(hy - 0x20));
    px = (s16)(S16(self, 0x2b82e) + 0x20);
    py = (s16)(S16(self, 0x2b830) + 0x20);
    if (sound) {
        if (px != S16(self, 0x1f324) || py != S16(self, 0x1f326) || (G_FLAGS() & 0xcf3)) {
            target_02005bbc(self + 0x29e0, 0x2f);
        } else if (!(G_FLAGS() & 0xcf3)) {
            if (F8(self, 0x29e4))
                target_02005ba4(self + 0x29d8, 0x30);
            target_02005be0(self + 0x29e0, 0);
        }
    }
    S16(self, 0x1f324) = px;
    S16(self, 0x1f326) = py;
    target_0200ef78(self + 0x1f1a0, self + 0x1f310);
    switch (S32(self, 0x2b730)) {
    case 0xb:
    case 0x24:
    case 0x2f:
    case 0x36: {
        u8 *src = self + 0x2b9ec + S32(self, 0x1f508) * 0x2a14;
        S32(self, CUR(self) * 0x2a14 + 0x2b9f4) = S32(src, 8) + ((S16(self, 0x2b82e) - 0x60) << 12);
        S32(self, CUR(self) * 0x2a14 + 0x2b9f8) = S32(src, 0xc) + ((S16(self, 0x2b830) - 0x40) << 12);
        break;
    }
    default:
        target_01ffd8f4(self + 0x2b99c, CUR(self), S16(self, 0x2b82e) << 12, S16(self, 0x2b830) << 12);
        break;
    }
    target_01ffdcbc(self + 0x2b99c, CUR(self), S32(self, 0x2b7f4), 0);
}
}
