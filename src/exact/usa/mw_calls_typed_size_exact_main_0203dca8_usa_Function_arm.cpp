typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))

extern "C" {
extern u8 target_020c97d8[];
extern u8 target_020c1bf4[];
extern u8 target_020bfc00[];
extern u8 target_020c0544[];
extern u8 target_020c0588[];
s32 target_020402fc(u8 *self, s32 rem, s32 quot);
s32 target_02040340(u8 *self, s32 rem, s32 quot);
void target_0200d814(u8 *p);
s32 target_0200eeec(u8 *p);
s32 target_0200eed4(u8 *p);
s16 *target_02005950(u8 *table, s32 idx);
void target_0200e560(u8 *obj, s32 x, s32 y);
u8 *target_020b6384(u8 *obj, void *src, void *dst, s32 off);
void target_0200ea20(u8 *p, s32 v);
void target_0200ef44(u8 *p, s32 a, s32 b);
void target_02005bbc(u8 *p, s32 v);
void target_0203ff2c(u8 *self, s32 idx);
void target_0203ed90(u8 *self);
void target_02005ba4(u8 *p, s32 v);
}

struct Inner {
    u8 pad[0x64];
    u16 flags;
    u8 pad2[0x0e];
};
struct Elem {
    u8 pad[0x100];
    Inner inner;
};

#pragma always_inline on
struct Pair { u32 v[2]; };
struct Tail {
    s32 f990;
    s32 f994;
    s32 f998;
    u8 pad[0x9a8 - 0x99c];
    s32 f9a8;
    s32 f9ac;
};
#define TAIL(self) ((Tail *)((self) + 0x9990))

extern "C" void main_0203dca8_usa_Function(u8 *self, u8 *obj)
{
    s32 idx = obj[0xbc];
    s32 quot = idx / 0x12;
    if (F(self, s32, 0x998c) != quot && idx != F(self, s32, 0x9998) * 0x12) {
        obj[0x21] &= ~0x40;
        return;
    }
    s32 rem = idx % 0x12;
    s32 a = target_020402fc(self, rem, idx / 0x12);
    s32 b = target_02040340(self, rem, idx / 0x12);
    for (s32 i = 0; i < 0x5b; i++) {
        self[0x100 + i * 0x174] = i + 3;
        ((Elem *)(self + 0xe8))[i].inner.flags &= ~0xc00;
    }
    if (self[0x999f] != 0) {
        obj[0x18] = 1;
        target_0200d814(obj + 0x24);
        u8 *parent = F(obj, u8 *, 8);
        if (parent != self + 0x8804) {
            F(obj, s16, 0x14) = 0;
            F(obj, s16, 0x16) = 0;
        } else {
            s16 y = -target_0200eeec(parent);
            s32 x = -target_0200eed4(F(obj, u8 *, 8));
            F(obj, s16, 0x14) = x;
            F(obj, s16, 0x16) = y;
        }
        s32 c = obj[0x1e];
        s32 px = target_02005950(target_020c97d8, c)[0];
        s32 py = target_02005950(target_020c97d8, c)[1];
        target_0200e560(obj, px, py);
        F(obj, Pair, 0x5c) = F(target_020c1bf4, Pair, 0xc0);
        F(obj, Pair, 0xb4) = F(target_020bfc00, Pair, 0);
        u8 *p = obj;
        if (p != 0) {
            p = target_020b6384(p, target_020c0544, target_020c0588, -1);
        }
        F(p, u16, 0x164) = (F(p, u16, 0x164) & ~0xc00) | 0xc00;
        target_0200ea20(self + 0x8694, idx != F(self, s32, 0x9998) * 0x12);
        target_0200ef44(self + 0x8694, a, b);
        target_02005bbc(self + 0x99b8, 0xe9);
    }
    target_0203ff2c(self, idx);
    TAIL(self)->f9a8 = 0;
    TAIL(self)->f9ac = 0;
    target_0200ea20(self + 0x96a4, 0);
    if (TAIL(self)->f990 == idx) {
        TAIL(self)->f9a8 = 2;
        return;
    }
    TAIL(self)->f990 = idx;
    TAIL(self)->f994 = idx;
    target_0203ed90(self);
    target_02005ba4(self + 0xc0, 0xe);
}
