typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef unsigned char u8;

#define AT(type, base, off) (*(type *)((u8 *)(base) + (off)))

extern "C" {
extern u8 target_020c0e00[];
extern u8 target_0219f920[];
void target_0200136c(void *a);
u32 target_0202d188(u32 a, u32 b);
u32 target_0202d1dc(u32 a, u32 b);
u32 target_0202d230(u32 a, u32 b);
u32 target_0202d284(u32 a, u32 b);
u32 target_0202d2b0(u32 a, u32 b);
void target_0202b578(void *self, u8 *buf, u32 a, u32 b, u32 c, u32 d, u32 e);
void target_020955c4(void *dst, void *src, u32 size, u32 x);
u32 target_020285b4(u32 a, u32 b);
void target_02006ec8(void *obj, u32 a, void *b, u32 c);
void target_02006d1c(void *obj, u32 a, void *b, u32 c);
s32 target_0202d95c(void *buf, u32 a, u32 b);
s32 target_0202da58(void *buf);
void target_02028b90(u8 *a, u32 b, u32 c, void *d);
void target_0202d760(void *buf);
}

#define COPY_RANGE(dst, src, from, to)                    \
    for (i = (from); i < (to); i++) {                     \
        ((u8 *)(dst))[i] = ((u8 *)(src))[i];              \
    }

extern "C" void main_0202b670_usa_Function(u8 *self, u8 *buf, u32 a, u32 kind, u32 b, u16 flags,
                                           u32 small, u32 size, u32 direct, u8 *data) {
    u32 x;
    s32 idx;
    s32 i;
    u32 lastSize;
    u8 *src;

    target_0200136c(target_020c0e00);
    AT(u32, self, 0x28b0c) = a;
    AT(u32, self, 0x28b10) = kind;
    AT(u32, self, 0x28b14) = b;
    if (AT(u32, self, 0x28b18) != 0) {
        return;
    }
    switch (kind) {
    case 1:
        if (data[a * 0x5f + b + 0x950] == 0) {
            return;
        }
        x = target_0202d188(a, b);
        target_0202b578(self, buf, a, x, small, size, direct);
        return;
    case 4:
        x = target_0202d1dc(a, b);
        target_0202b578(self, buf, a, x, small, size, direct);
        return;
    case 5:
        x = target_0202d230(a, b);
        target_0202b578(self, buf, a, x, small, size, direct);
        return;
    case 7:
        x = target_0202d284(a, b);
        target_0202b578(self, buf, a, x, small, size, direct);
        return;
    case 8:
        x = target_0202d2b0(a, b);
        target_0202b578(self, buf, a, x, small, size, direct);
        return;
    case 0:
    case 3:
    case 10:
        idx = (flags & 0xff) - 1;
        switch (flags & 0xf000) {
        case 0xe000:
            if (small) {
                target_020955c4(self + 0x13000, buf, size, kind);
            } else {
                target_020955c4(self + 0x13100, buf + 0x100, size - 0x100, kind);
            }
            return;
        case 0xc000:
            if (idx == -1) {
                return;
            }
            x = target_0202d188(a, idx);
            target_0202b578(self, buf, a, x, small, size, direct);
            return;
        case 0xb000:
            if (idx == -1) {
                return;
            }
            x = target_0202d284(a, idx);
            target_0202b578(self, buf, a, x, small, size, direct);
            return;
        }
        if (idx == -1) {
            return;
        }
        x = target_020285b4(a, idx & 0xff);
        if (direct) {
            AT(u32, self, 0x28b18) = 2;
            if (small) {
                lastSize = size;
                target_02006ec8(target_0219f920, x, buf, size);
            } else {
                lastSize = size - 0x100;
                target_02006ec8(target_0219f920, x + 0x100, buf + 0x100, size - 0x100);
            }
        } else {
            if (small) {
                lastSize = size;
                target_02006d1c(target_0219f920, x, buf, size);
            } else {
                lastSize = size - 0x100;
                target_02006d1c(target_0219f920, x + 0x100, buf + 0x100, size - 0x100);
            }
        }
        if (target_0202d95c(buf, 0, lastSize) != 0 && target_0202da58(buf) != 0) {
            return;
        }
        if (kind == 0) {
            u8 *slot = data + a * 0xb6 + b * 2 + 0x600;
            AT(u16, slot, 0xe0) = 0;
            target_02028b90(data, a, b, slot);
        } else if (kind == 3) {
            AT(u16, data, a * 6 + b * 2 + 0x93e) = 0;
        } else if (kind == 10) {
            AT(u16, data, a * 4 + b * 2 + 0x6d4) = 0;
        }
        target_0202d760(buf);
        return;
    case 6:
        idx = (flags & 0xff) - 1;
        if (idx == -1) {
            return;
        }
        x = target_020285b4(a, idx & 0xff);
        if (direct) {
            AT(u32, self, 0x28b18) = 2;
            if (small) {
                lastSize = size;
                target_02006ec8(target_0219f920, x, buf, size);
            } else {
                lastSize = size - 0x100;
                target_02006ec8(target_0219f920, x + 0x100, buf + 0x100, size - 0x100);
            }
        } else {
            if (small) {
                lastSize = size;
                target_02006d1c(target_0219f920, x, buf, size);
            } else {
                lastSize = size - 0x100;
                target_02006d1c(target_0219f920, x + 0x100, buf + 0x100, size - 0x100);
            }
        }
        if (target_0202d95c(buf, 0, lastSize) != 0 && target_0202da58(buf) != 0) {
            return;
        }
        if (a == 0) {
            AT(u16, data, b * 2 + 0x902) = 0;
        }
        return;
    case 2:
        /* copy one 0x100-byte record field by field (padding bytes untouched) */
        src = self + 0x23004 + b * 0x100;
        COPY_RANGE(buf, src, 0, 0xab);
        COPY_RANGE(buf, src, 0xac, 0xd3);
        COPY_RANGE(buf, src, 0xd4, 0xe2);
        COPY_RANGE(buf, src, 0xe4, 0x100);
        return;
    }
}
