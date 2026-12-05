typedef unsigned char u8;
typedef unsigned short u16;

extern "C" {
extern u8 target_020c97d8[];
void target_0200aa6c(u8 *, int);
void target_0200aa2c(u8 *, int);
int target_0200c4b8(int, int, int, int, int);
void target_021e1a54(u8 *, int);
void target_021e1c88(u8 *, int);
void target_021e1fd0(u8 *, int);
void target_021e13f0(u8 *, int, int, int);
int target_020059d8(void *);
u16 *target_020059b4(void *);
void target_02005ba4(u8 *, int);
void target_0200ea20(u8 *);
void target_021e16f4(u8 *);
void target_021e1f7c(u8 *, int);
void target_021e20c4(u8 *, int, int, int);
void target_021e18b0(u8 *, int, int);
void target_021e17ac(u8 *, int, int, int);
}

struct Entry {
    int state, t, x, y, f10, f14, f18, f1c, f20, f24, f28, f2c, f30, f34,
        f38, f3c, f40, kind, f48, f4c, f50;
};

#define G(o) (*(int *)(s + (o)))
#define OBJ(n) (s + 0x287c + (n) * 0x170)

extern "C" void ov011_021e0b74_usa_Function(u8 *s, int i) {
    Entry *e = (Entry *)(s + 0x1496c + i * 0x54);
    e->f10++;
    if (e->f50) {
        if (e->kind == 6 && e->t < e->f3c - 0x3c) {
            if (e->f10 % 100 < 30)
                target_0200aa6c(OBJ(i) + 0xc8, 0x2e);
            else
                target_0200aa6c(OBJ(i) + 0xc8, 0x2f);
        }
        if (e->state == 2 && e->t < e->f3c - 0x3c) {
            e->f14 += 0x400;
            if (e->f14 > 0xffff)
                e->f14 -= 0xffff;
        }
    } else if (e->state == 3) {
        int v = ++e->f18;
        if (v > 16) {
            u16 a = (u16)((v - 16) / 2 + 8);
            u8 *o = OBJ(i + 12) + 0x100;
            if (a > 15)
                a = 15;
            *(u16 *)(o + 0x64) = (u16)((*(u16 *)(o + 0x64) & ~0xf000) | (a << 12));
        }
    }

    switch (e->state) {
    case 0:
        if (++e->t >= e->f40) {
            e->state = 1;
            e->t = 0;
        }
        break;
    case 1: {
        int v = ++e->t;
        if (v <= e->f34) {
            e->x = target_0200c4b8(v, 0, e->f34, e->f1c, e->f24);
            e->y = target_0200c4b8(e->t, 0, e->f34, e->f20, e->f28);
        } else {
            e->x = e->f24;
            e->y = e->f28;
            e->state = 2;
            e->t = 0;
            if (G(0x14b64) == 1)
                target_021e1a54(s, i);
        }
        break;
    }
    case 2:
        if (e->f50) {
            int v = ++e->t;
            if (v >= e->f3c - 0x3c)
                target_0200aa6c(OBJ(i) + 0xc8, (short)(e->kind + 0x30));
            if (e->t >= e->f3c) {
                e->state = 3;
                e->t = 0;
            }
            if (G(0x14b64) == 1)
                target_021e1c88(s, i);
        } else {
            if (G(0x14b64) == 1)
                target_021e1fd0(s, i);
        }
        break;
    case 3:
        if (e->f50) {
            int v = ++e->t;
            if (v > e->f38)
                e->t = e->f38;
            if (e->t <= e->f38) {
                e->x = target_0200c4b8(e->t, 0, e->f38, e->f24, e->f2c);
                e->y = target_0200c4b8(e->t, 0, e->f38, e->f28, e->f30);
            }
        } else {
            target_0200aa6c(OBJ(i + 6) + 0xc8, (short)(e->kind % 5 + 0x3d));
        }
        break;
    }

    target_021e13f0(s, i, e->x, (short)e->y);
    if (!target_020059d8(target_020c97d8))
        return;
    if (G(0x14958) > 0xd2000)
        return;
    if (e->state != 2)
        return;
    int tx = *target_020059b4(target_020c97d8);
    int ty = target_020059b4(target_020c97d8)[1];
    u8 *o = OBJ(i);
    short hx = (short)(*(short *)(s + 0x2890 + i * 0x170) + *(short *)(o + 0x38));
    short hy = (short)(*(short *)(s + 0x2892 + i * 0x170) + *(short *)(o + 0x3a));
    int dx = tx - hx;
    int dy = ty - hy;
    switch (e->kind) {
    case 0:
        if (dx > 10 || dx < -10 || dy > 10 || dy < -10)
            return;
        break;
    case 1:
        if (dx > 9 || dx < -9 || dy > 12 || dy < -12)
            return;
        break;
    case 2:
        if (dx > 12 || dx < -12 || dy > 8 || dy < -8)
            return;
        break;
    case 3:
        if (dx > 15 || dx < -15 || dy > 10 || dy < -10)
            return;
        break;
    case 4:
        if (dx > 12 || dx < -12 || dy > 12 || dy < -14)
            return;
        break;
    case 5:
        if (dx > 28 || dx < -28 || dy > 24 || dy < -16)
            return;
        break;
    case 6: {
        int miss = 0;
        if (e->t < e->f3c - 0x3c && e->state == 2) {
            int r = e->f10 % 100;
            if (r < 45)
                miss = 1;
            if (r > 85)
                miss = 1;
        }
        if (dx > 16)
            miss = 1;
        if (dx < -16)
            miss = 1;
        if (dy > 0)
            miss = 1;
        if (dy < -24)
            miss = 1;
        if (dx > 56 || dx < -56 || dy > 24 || dy < -32)
            return;
        if (miss) {
            target_02005ba4(s + 0x150c0, 0x142);
            return;
        }
        break;
    }
    }

    if (e->f50 == 0)
        return;
    if (--e->f50 > 0) {
        if (e->kind == 5)
            target_02005ba4(s + 0x150c0, 0x13f);
        else if (e->kind == 6)
            target_02005ba4(s + 0x150c0, 0x141);
        return;
    }
    e->f50 = 0;
    target_0200ea20(o);
    target_0200aa2c(OBJ(i + 6) + 0xc8, (short)(e->kind % 5 + 0x38));
    u8 *q = OBJ(i + 12) + 0x100;
    *(u16 *)(q + 0x64) = (u16)((*(u16 *)(q + 0x64) & ~0xf000) | 0x7000);
    int old = G(0x14b84);
    G(0x14b84) = old + 1;
    G(0x14b88)++;
    if (G(0x14b84) > 999)
        G(0x14b84) = 999;
    target_021e16f4(s);
    if (G(0x14b84) / 10 != old / 10) {
        G(0x15094) = G(0x15090) + 1;
        G(0x15098) = 0;
        if (G(0x15094) >= 3)
            G(0x15094) = 0;
        int v = G(0x150a0) + 1;
        G(0x1509c) = v;
        if (v >= 13)
            G(0x1509c) = 13;
    }
    if (G(0x14b64) == 1)
        target_021e1f7c(s, i);
    target_021e20c4(s, hx, hy, e->kind);
    if ((unsigned)(e->kind - 5) <= 1)
        target_021e18b0(s, *(short *)(s + 0x2890 + i * 0x170),
                        *(short *)(s + 0x2892 + i * 0x170));
    else
        target_021e17ac(s, *(short *)(s + 0x2890 + i * 0x170),
                        *(short *)(s + 0x2892 + i * 0x170), 0);
}
