typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

#define U8(b, o) (*(u8 *)((u8 *)(b) + (o)))
#define U32(b, o) (*(u32 *)((u8 *)(b) + (o)))
#define S32(b, o) (*(s32 *)((u8 *)(b) + (o)))
#define S16(b, o) (*(s16 *)((u8 *)(b) + (o)))
#define CAST(p, t) ((p) ? target_020b6384((p), target_020c0544, (t), -1) : (void *)0)

extern "C" u8 target_020c0544[], target_020c27f8[], target_020c27c8[], target_020c2840[];
extern "C" u8 target_020c27b0[], target_020c27e0[], target_020c2798[], target_020c2828[];
extern "C" u8 target_021cc990[], target_021cc99c[], target_021a4d24[], target_021a2d24[];
extern "C" u8 target_021cad24[], target_020b83c8[], target_020b8398[], target_021b5df3[];
extern "C" u8 target_01ffe200[];
extern "C" u32 target_021a5850;
extern "C" void *target_021cb850;

extern "C" void *target_020b6384(void *, void *, void *, int);
extern "C" void target_0204c6d4(void *, u8 *, void *);
extern "C" void target_021f51f4(void *);
extern "C" void target_021ea640(void *);
extern "C" void target_021ebde8(void *, int);
extern "C" void target_021e02bc(void *, int, int, int);
extern "C" void target_021e029c(void *);
extern "C" void target_021ff720(void *, int);
extern "C" void target_021e0270(void *, int, int);
extern "C" void target_021e0250(void *);
extern "C" void target_021ea050(void *, int);
extern "C" void target_021ea080(void *);
extern "C" void target_021ea0a0(void *);
extern "C" void target_021ea0c0(void *, int, int);
extern "C" void target_021ea0ec(void *);
extern "C" int target_0202a48c(void *, int, int);
extern "C" void target_0202a478(void *, int, int, int);
extern "C" void target_0202c25c(void *);
extern "C" void target_01ff81c4(void *);
extern "C" void target_01ff82f0(void *, int, int);
extern "C" void target_01ff8398(void *, int);
extern "C" void target_01ff81fc(void *);
extern "C" void target_0202ce24(void *, void *, int, int, int, int, int, int, int, int);
extern "C" void target_0202cf38(void *, void *, int, int, int, int, int);
extern "C" int target_0202d3c4(void);
extern "C" void target_0202a688(void *, int, int, int);
extern "C" int target_0202a4b4(void *, int, int);
extern "C" void target_0202a4a0(void *, int, int, int);
extern "C" int target_01ff8024(void *);
extern "C" void target_020307fc(u32, u32, int, int);
extern "C" void target_0202b3e8(void *);
extern "C" void target_0202a4c8(void *, int, int, int);
extern "C" void target_0202c288(void *, int, int);
extern "C" void target_021ed180(void *);
extern "C" void target_0202b2c0(void *);

extern "C" int main_0204a69c_usa_Function(u8 *self)
{
    u8 flag;
    u8 buf[0x28];
    void *p;
    u8 *base;
    int i;

    if (self[0xd5] != 0)
        return 0;
    flag = 0;
    target_0204c6d4(self, &flag, target_021cc99c);
    p = CAST(*(void **)(self + 8), target_020c27f8);
    if (p)
        target_021f51f4(p);
    p = CAST(*(void **)(self + 8), target_020c27c8);
    if (p) {
        target_021ea640(p);
        target_021ebde8(p, 0);
    }
    p = CAST(*(void **)(self + 8), target_020c2840);
    if (p)
        U8(p, 0x22458) = 0;

    switch (S32(target_021cc990, 0xd0)) {
    case 4:
        p = CAST(*(void **)(self + 8), target_020c27b0);
        if (p) {
            target_021e02bc(p, 0, 1, 2);
            target_021e029c(p);
        }
        break;
    case 7:
        p = CAST(*(void **)(self + 8), target_020c27e0);
        if (p)
            target_021ff720(p, 1);
        break;
    case 10:
        p = CAST(*(void **)(self + 8), target_020c27b0);
        if (p) {
            target_021e0270(p, 0, 2);
            target_021e0270(p, 1, 0);
            target_021e0270(p, 1, 1);
            target_021e0250(p);
            target_021e029c(p);
        }
        break;
    case 11:
        p = CAST(*(void **)(self + 8), target_020c27b0);
        if (p) {
            target_021e0270(p, 0, 2);
            target_021e0270(p, 1, 1);
            target_021e029c(p);
        }
        break;
    case 12:
        p = CAST(*(void **)(self + 8), target_020c27b0);
        if (p)
            target_021e0270(p, 1, 1);
        break;
    case 15:
        p = CAST(*(void **)(self + 8), target_020c2798);
        if (p) {
            target_021ea050(p, 0);
            target_021ea050(p, 1);
            target_021ea050(p, 2);
            target_021ea080(p);
            target_021ea0a0(p);
        }
        break;
    case 16:
    case 17:
        p = CAST(*(void **)(self + 8), target_020c2798);
        if (p) {
            target_021ea050(p, 2);
            target_021ea0a0(p);
        }
        break;
    case 18:
        p = CAST(*(void **)(self + 8), target_020c2798);
        if (p) {
            target_021ea050(p, 2);
            target_021ea0c0(p, 0, 1);
            target_021ea0c0(p, 2, 0);
            target_021ea0c0(p, 2, 1);
            target_021ea0ec(p);
        }
        break;
    case 19:
        p = CAST(*(void **)(self + 8), target_020c2798);
        if (p)
            target_021ea0ec(p);
        break;
    case 0x41:
        base = target_021a2d24;
        if (U8(target_021a4d24, 0xa82) == 0) {
            U8(base, 0x2a82) = 1;
            for (i = 0; i < 0x12; i++) {
                if (!target_0202a48c(base, 0, i))
                    target_0202a478(base, 0, i, 3);
            }
            if (!target_0202a48c(base, 0, 0x5a))
                target_0202a478(base, 0, 0x5a, 3);
        }
        U32(base, 0x2b2c) |= 0x2000;
        U8(target_021cad24, 0xb08) = 1;
        target_0202c25c(target_021a2d24);
        break;
    case 0x42:
        target_021a5850 |= 0x4000;
        U8(target_021cad24, 0xb08) = 1;
        target_0202c25c(target_021a2d24);
        break;
    case 0x43:
        if (flag == 0) {
            u8 *tbl = target_020b83c8;
            target_01ff81c4(buf);
            target_01ff82f0(buf, 8, 8);
            target_01ff8398(buf, 0);
            target_0202ce24(target_021cb850, buf, 0, 0, 0, 0, 0, 0x40, 0x40, 1);
            for (i = 0; i < 9; i++) {
                u8 *e = tbl + i * 16;
                if (S32(e, 0x18) >= 0)
                    target_0202cf38(target_021cb850, buf, S32(e, 0x18), S32(e, 0x1c),
                                    S32(e, 0x20), S16(e, 0x24), S16(e, 0x26));
            }
            target_01ff81fc(buf);
        } else {
            u32 a, b;
            int c;
            base = target_021a2d24;
            if (U8(target_021a4d24, 0xc31) == 0)
                U8(base, 0x2c31) = 1;
            if (!target_0202a48c(base, 1, 0)) {
                U8(base, 0x2c31) = 5;
                target_0202a478(base, 1, 0, 1);
                target_0202a688(base, 1, 0, target_0202d3c4());
            }
            if (!target_0202a48c(base, 2, 0)) {
                for (i = 0; i < 0x5a; i += 0x12) {
                    target_0202a478(base, 2, i, 1);
                    target_0202a688(base, 2, i, target_0202d3c4());
                }
            }
            if (U8(base, 0x2b1d) == 0)
                U8(base, 0x2b1d) = 1;
            if (U8(base, 0x2b1e) == 0)
                U8(base, 0x2b1e) = 1;
            if (U8(base, 0x2b1f) == 0)
                U8(base, 0x2b1f) = 1;
            if (!target_0202a4b4(base, 0, 0))
                target_0202a4a0(base, 0, 0, 1);
            U32(base, 0x2b2c) |= 0x8000;
            a = U32(base, 0x6c8);
            b = U32(target_021cad24, 0xb2c);
            c = target_01ff8024(target_01ffe200);
            target_020307fc(b, a, c, target_0202d3c4());
            {
                s8 *src = *(s8 **)(target_020b8398 + 0x18);
                u8 *dst = target_021b5df3;
                for (i = 0; i < 4; i++)
                    *dst++ = src[i];
            }
            target_0202b3e8(target_021a2d24);
            target_0202a4c8(target_021a2d24, 0, 0, 3);
            target_0202c288(target_021a2d24, 0, 0);
            U8(target_021cad24, 0xb08) = 1;
            target_0202c25c(target_021a2d24);
            p = CAST(*(void **)(self + 8), target_020c2828);
            if (p)
                target_021ed180(p);
        }
        break;
    }
    target_0202b2c0(target_021a2d24);
    return 0;
}
