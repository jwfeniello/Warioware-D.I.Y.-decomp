typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef int s32;
typedef unsigned int u32;

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))

extern "C" {
extern u8 target_020c1bf4[];
extern u8 target_020bfc00[];
s32 target_0204037c(u8 *self, u8 *obj);
void target_0200fd44(u8 *p, u8 *parent);
s32 target_020402fc(u8 *self, s32 rem, s32 quot);
s32 target_02040340(u8 *self, s32 rem, s32 quot);
void target_0200f084(u8 *p, s32 a, s32 b, s32 c, s32 d);
void target_02028a3c(u32 a, u32 b, s32 from, s32 to);
void target_0203ff2c(u8 *self, s32 idx);
void target_0200ea20(u8 *p, s32 v);
s32 target_0202a41c(u32 a, u32 b, s32 c);
void target_02005be0(u8 *p, s32 v);
void target_02005ba4(u8 *p, s32 v);
}

typedef void (*Callback)(u8 *target, u8 *self);

extern "C" void main_0203df0c_usa_Function(u8 *self, u8 *obj)
{
    if (self[0x999f] == 0) {
        return;
    }
    if ((obj[0x21] & 0x40) == 0) {
        return;
    }
    if (F(self, s32, 0x9990) != obj[0xbc]) {
        return;
    }
    s32 sel = target_0204037c(self, obj);
    if (sel != -1) {
        for (s32 i = 0; i < 0x5b; i++) {
            u8 *e = self + i * 0x174;
            if (sel != e[0x1a4]) {
                continue;
            }
            s32 old = obj[0xbc];
            obj[0xbc] = sel;
            e[0x1a4] = old;
            e[0x100] = 2;
            u8 *el = self + 0xe8 + i * 0x174;
            if (old == F(self, s32, 0x9998) * 0x12) {
                target_0200fd44(el, 0);
            } else {
                target_0200fd44(el, self + 0x8804);
            }
            s32 q = old / 0x12;
            s32 r = old % 0x12;
            s32 a = target_020402fc(self, r, q);
            s32 b = target_02040340(self, r, q);
            target_0200f084(el, a, b, 0x10, 0xc);
            F(e, u32, 0x144) = F(target_020bfc00, u32, 0);
            F(e, u32, 0x148) = F(target_020bfc00, u32, 4);
            if (old != F(self, s32, 0x9998) * 0x12) {
                F(e, u32, 0x19c) = F(target_020c1bf4, u32, 0xb0);
                F(e, u32, 0x1a0) = F(target_020c1bf4, u32, 0xb4);
            } else {
                F(e, u32, 0x19c) = F(target_020c1bf4, u32, 0xb8);
                F(e, u32, 0x1a0) = F(target_020c1bf4, u32, 0xbc);
            }
            if (F(self, s32, 0x9990) != sel) {
                target_02028a3c(F(self, u32, 0x99e0), F(self, u32, 0x9984), old, sel);
                F(self, s32, 0x9990) = sel;
            }
            break;
        }
        if (sel == F(self, s32, 0x9998) * 0x12) {
            target_0200fd44(obj, 0);
        } else {
            target_0200fd44(obj, self + 0x8804);
        }
    }
    s32 idx = F(self, s32, 0x9990);
    s32 a = target_020402fc(self, idx % 0x12, idx / 0x12);
    idx = F(self, s32, 0x9990);
    s32 b = target_02040340(self, idx % 0x12, idx / 0x12);
    target_0200f084(obj, a, b, 0x10, 0xc);
    if (F(self, s32, 0x9990) != F(self, s32, 0x9998) * 0x12) {
        F(obj, u32, 0xb4) = F(target_020c1bf4, u32, 0xa0);
        F(obj, u32, 0xb8) = F(target_020c1bf4, u32, 0xa4);
    } else {
        F(obj, u32, 0xb4) = F(target_020c1bf4, u32, 0xa8);
        F(obj, u32, 0xb8) = F(target_020c1bf4, u32, 0xac);
    }
    F(obj, u32, 0x5c) = F(target_020bfc00, u32, 0);
    F(obj, u32, 0x60) = F(target_020bfc00, u32, 4);
    target_0203ff2c(self, F(self, s32, 0x9990));
    target_0200ea20(self + 0x8694, 0);
    F(self, s32, 0x99ac) = 0;
    s32 on = 0;
    if (self[0x999e] != 0 && target_0202a41c(F(self, u32, 0x99e0), F(self, u32, 0x9984), 0x5a) != 0) {
        on = 1;
    }
    target_0200ea20(self + 0x96a4, on);
    target_02005be0(self + 0x99b8, 0);
    target_02005ba4(self + 0xc0, 0xeb);
    F(self, s32, 0x99a8) = 0;
    s32 func = F(self, s32, 0x99d8);
    u8 *base = F(self, u8 *, 0x58);
    if (func != 0 && base != 0) {
        s32 adj = F(self, s32, 0x99dc);
        u8 *target = base + (adj >> 1);
        Callback fn;
        if (adj & 1) {
            fn = F(F(target, u8 *, 0), Callback, func);
        } else {
            fn = (Callback)func;
        }
        fn(target, self);
    }
}
