typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;

#define F8(b, o) (*(u8 *)((u8 *)(b) + (o)))
#define F16(b, o) (*(u16 *)((u8 *)(b) + (o)))
#define S16(b, o) (*(s16 *)((u8 *)(b) + (o)))
#define S32(b, o) (*(s32 *)((u8 *)(b) + (o)))
#define G_FLAGS() (target_020c975c[0x78] ? *(u32 *)target_020c975c : 0u)

extern "C" {
extern u8 target_020c975c[];
extern u8 target_020c97d8[];
s32 target_0200e268(void *obj);
s32 target_0200e290(void *obj);
u16 *target_02005950(void *table, s32 index);
s32 target_021f0b50(void *obj, s32 index);
void target_021fd3ac(void *self);
void target_01ffd8f4(void *p, s32 idx, s32 x, s32 y);
void target_01ffdcbc(void *p, s32 idx, s32 v, s32 z);
void target_02039d3c(void *self);

void ov019_021f0858_usa_Function(u8 *self, u8 *obj)
{
    if (!(obj[0x21] & 0x40) || F8(self, 0x2b82c) == 0)
        return;
    if (F8(self, 0x2b83e) == 0) {
        S16(self, 0x2b832) = target_0200e268(obj) + 0x60;
        S16(self, 0x2b834) = target_0200e290(obj) + 0x40;
        if (G_FLAGS() & 0x300)
            target_021fd3ac(self);
    } else {
        s32 idx = obj[0x1e];
        s32 a, b;
        a = S16(obj, 0x54);
        b = S16(obj, 0x10);
        S16(self, 0x2b82e) = S16(self, 0x2b836) + (s16)(*target_02005950(target_020c97d8, idx) - b) - a;
        a = S16(obj, 0x54);
        b = S16(obj, 0x10);
        S16(self, 0x2b832) = S16(self, 0x2b83a) + (s16)(*target_02005950(target_020c97d8, idx) - b) - a;
        a = S16(obj, 0x56);
        S16(self, 0x2b830) = S16(self, 0x2b838) + target_021f0b50(obj, idx) - a;
        a = S16(obj, 0x56);
        S16(self, 0x2b834) = S16(self, 0x2b83c) + target_021f0b50(obj, idx) - a;
        if (G_FLAGS() & 0x300) {
            s32 x = S16(self, 0x2b82e);
            s32 y = S16(self, 0x2b830);
            s32 d = (s16)((x + 4) & ~7) - x;
            S16(self, 0x2b82e) = x + d;
            S16(self, 0x2b832) = S16(self, 0x2b832) + d;
            s32 e = (s16)((y + 4) & ~7) - y;
            S16(self, 0x2b830) = S16(self, 0x2b830) + e;
            S16(self, 0x2b834) = S16(self, 0x2b834) + e;
        }
        s32 m = S32(self, 0x2b730);
        if (m == 9 || m == 0x2d) {
            u16 *p = target_02005950(target_020c97d8, idx);
            u16 *q = target_02005950(target_020c97d8, idx + 1);
            s32 dy = (s32)((u32)(p[1] - q[1]) << 16);
            s32 y = S32(self, S32(self, 0x2b768) * 0x2a14 + 0x2b9f8);
            p = target_02005950(target_020c97d8, idx);
            q = target_02005950(target_020c97d8, idx + 1);
            s32 dx = (s32)((u32)(p[0] - q[0]) << 16);
            s32 n = S32(self, 0x2b768);
            target_01ffd8f4(self + 0x2b99c, n,
                S32(self, n * 0x2a14 + 0x2b9f4) + (dx >> 4), y + (dy >> 4));
            target_01ffdcbc(self + 0x2b99c, S32(self, 0x2b768), S32(self, 0x2b7f4), 0);
        } else if (m == 0x33) {
            S32(self, S32(self, 0x2b768) * 0x2a14 + 0x2ba20) = S16(self, 0x2b82e);
            S32(self, S32(self, 0x2b768) * 0x2a14 + 0x2ba24) = S16(self, 0x2b830);
            S32(self, S32(self, 0x2b768) * 0x2a14 + 0x2ba28) = S16(self, 0x2b832);
            S32(self, S32(self, 0x2b768) * 0x2a14 + 0x2ba2c) = S16(self, 0x2b834);
        }
    }
    target_02039d3c(self);
}
}
