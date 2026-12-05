typedef unsigned int u32;
typedef unsigned char u8;

#define U8(o) (*(u8 *)((u8 *)p + (o)))
#define U32(o) (*(u32 *)((u8 *)p + (o)))
#define PTR(o) ((void *)((u8 *)p + (o)))

extern "C" {
void target_02022d3c(void *p, u32 a, u32 b, u32 c);
void target_02022db8(void *p, u32 a, u32 b, u32 c);
void target_02023970(void *p);
u32 target_02024bf8(void *p, void *a, u32 b, u32 c, u32 d);
u32 target_02024db4(void *p, void *a, u32 b, u32 c);
void target_02024eac(void *p, u32 a, u32 b, u32 c);
void target_02024efc(void *p);
void target_02025108(void *p, u32 a);
void target_02025184(void *p);
void target_020251ac(void *p, u32 a, u32 b, u32 c);
void target_020251f4(void *p);
void target_02025244(void *p, u32 a, u32 b, u32 c);
void target_020252b0(void *p, u32 a, u32 b, u32 c);
void target_02025838(void *p, u32 a);
void target_02025878(void *p, u32 a, u32 b, u32 c, u32 d);
void target_020258d0(void *p, u32 a, u32 b, u32 c, u32 d);
void target_02025928(void *p, u32 a, u32 b, void *c);
void target_02025974(void *p, u32 a, u32 b, u32 c);
void target_02025980(void *p, u32 a, u32 b, u32 c, u32 d, u32 e);
void target_020259e0(void *p, u32 a, u32 b, u32 c, u32 d);
void target_02025a54(void *p, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
void target_02025ac0(void *p, u32 a, u32 b, u32 c, u32 d);
void target_02025b18(void *p, u32 a, u32 b, u32 c, u32 d, u32 e);
void target_02025bb8(void *p, u32 a, u32 b, u32 c);
void target_02025c24(void *p, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g);
void target_02025c9c(void *p, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
u8 target_02022e04(void *p, void *a, u32 b, u32 c);
u8 target_02022f04(void *p);
u32 target_0202364c(void *p);
u32 target_02023664(void *p);
u32 target_02023684(void *p);
unsigned long long target_020956d8(u32 a, u32 b, u32 c, u32 d);
u32 target_02024770(void *p, u32 a, u32 b, u32 c);
u32 target_02245634(u32 a, u32 b);
void target_02024fd8(void *p, void *a, u32 b, u32 c);
void target_02216c7c(void *a, void *b);
}

extern "C" void main_020225b4_usa_Function(void *p, u32 a1, u32 a2, u32 a3) {
    u32 r;
    u32 L2 = a2;
    u32 L3 = a3;
    u32 L1;
    if (U8(0x31a9) == 0) {
        U8(0x3117) = 0;
        U8(0x312d) = 0;
        U8(0x3140) = 0;
        U8(0x3148) = 0;
        U8(0x3149) = 0;
        U8(0x314b) = 0;
        U8(0x314c) = 0;
        U8(0x314d) = 0;
        U8(0x315c) = 0;
        U8(0x315d) = 0;
        U8(0x316c) = 0;
        U8(0x317c) = 0;
        U8(0x317e) = 0;
        U32(0x3180) = 0;
    }
    U32(0xf74) = U32(0xf70);
    if (U8(0x3113)) {
        target_02022d3c(p, U32(0xf74), L2, L3);
        U8(0x3113) = 0;
    }
    if (U8(0x3114)) {
        target_02022db8(p, U8(0x3115), L2, L3);
        U8(0x3114) = 0;
    }
    if (U8(0x3116)) {
        target_02023970(p);
        U8(0x3116) = 0;
    }
    L3 = (u32)PTR(0x3000);
    if (U8(0x3117)) {
        L2 = U32(0x3124);
        L3 = U32(0x3128);
        r = target_02024bf8(p, PTR(0x3118), U32(0x3124), U32(0x3128), U8(0x312c));
        if (r != 1) {
            L2 = 1;
            U8(0x3117) = 0;
            U8(0x31dc) = 1;
            U32(0x31e0) = r;
        }
    }
    if (U8(0x312d)) {
        L2 = U32(0x313c);
        r = target_02024db4(p, PTR(0x3130), L2, L3);
        if (r != 1) {
            L2 = 1;
            U8(0x312d) = 0;
            U8(0x31dc) = 1;
            U32(0x31e0) = r;
        }
    }
    if (U8(0x3140)) {
        target_02024eac(p, U32(0x3144), L2, L3);
        U8(0x3140) = 0;
        U8(0x31dc) = 1;
    }
    if (U8(0x3148)) {
        target_02024efc(p);
        U8(0x3148) = 0;
        U8(0x31dc) = 1;
    }
    if (U8(0x3149)) {
        U8(0x3149) = 0;
        target_02025108(p, U8(0x314a));
    }
    if (U8(0x314b)) {
        U8(0x314b) = 0;
        U8(0xfc7) = 0;
    }
    if (U8(0xfc3)) {
        if (U8(0x314c)) {
            U8(0x314c) = 0;
            L2 = 0;
            target_02025184(p);
        }
        if (U8(0x314d)) {
            U8(0x314d) = 0;
            L2 = U32(0x3154);
            L3 = U32(0x3158);
            target_020251ac(p, U32(0x3150), U32(0x3154), U32(0x3158));
        }
        if (U8(0x315c)) {
            U8(0x315c) = 0;
            L2 = 0;
            target_020251f4(p);
        }
        if (U8(0x315d)) {
            U8(0x315d) = 0;
            L2 = U32(0x3164);
            L3 = U32(0x3168);
            target_02025244(p, U32(0x3160), U32(0x3164), U32(0x3168));
        }
        if (U8(0x316c)) {
            U8(0x316c) = 0;
            L2 = U32(0x3174);
            L3 = U32(0x3178);
            target_020252b0(p, U32(0x3170), U32(0x3174), U32(0x3178));
        }
    } else {
        U8(0x314c) = 0;
        U8(0x314d) = 0;
        U8(0x315c) = 0;
        U8(0x315d) = 0;
        U8(0x316c) = 0;
    }
    if (U8(0x317c)) {
        U8(0x317c) = 0;
        target_02025838(p, U8(0x317d));
    }
    if (U8(0x317e)) {
        U8(0x317e) = 0;
        U8(0xff4) = 0;
    }
    if (U8(0xfec)) {
        L3 = (u32)PTR(0x3000);
        switch (U32(0x3180)) {
        case 1:
            L2 = U32(0x3188);
            L3 = U32(0x318c);
            target_02025878(p, U32(0x3184), U32(0x3188), U32(0x318c), U32(0x3190));
            break;
        case 2:
            L2 = U32(0x3188);
            L3 = U32(0x318c);
            target_020258d0(p, U32(0x3184), U32(0x3188), U32(0x318c), U32(0x3190));
            break;
        case 3:
            L2 = U32(0x3188);
            target_02025928(p, U32(0x3184), L2, PTR(0x3000));
            break;
        case 4:
            L2 = U32(0x3188);
            L3 = U32(0x318c);
            target_02025974(p, U32(0x3184), U32(0x3188), U32(0x318c));
            break;
        case 5:
            L2 = U32(0x3188);
            L3 = U32(0x318c);
            target_02025980(p, U32(0x3184), U32(0x3188), U32(0x318c), U32(0x3190), U32(0x3194));
            break;
        case 6:
            L2 = U32(0x3188);
            L3 = U32(0x318c);
            target_020259e0(p, U32(0x3184), U32(0x3188), U32(0x318c), U32(0x3190));
            break;
        case 7:
            L2 = U32(0x3188);
            L3 = U32(0x318c);
            target_02025a54(p, U32(0x3184), U32(0x3188), U32(0x318c), U32(0x3190), U32(0x3194), U32(0x3198));
            break;
        case 8:
            L2 = U32(0x3188);
            L3 = U32(0x318c);
            target_02025ac0(p, U32(0x3184), U32(0x3188), U32(0x318c), U32(0x3190));
            break;
        case 9:
            L2 = U32(0x3188);
            L3 = U32(0x318c);
            target_02025b18(p, U32(0x3184), U32(0x3188), U32(0x318c), U32(0x3190), U32(0x3194));
            break;
        case 10:
            L2 = U32(0x3188);
            L3 = U32(0x318c);
            target_02025bb8(p, U32(0x3184), U32(0x3188), U32(0x318c));
            break;
        case 11:
            L2 = U32(0x3188);
            L3 = U32(0x318c);
            target_02025c24(p, U32(0x3184), U32(0x3188), U32(0x318c), U32(0x3190), U32(0x3194), U32(0x3198), U32(0x319c));
            break;
        case 12:
            L2 = U32(0x3188);
            L3 = U32(0x318c);
            target_02025c9c(p, U32(0x3184), U32(0x3188), U32(0x318c), U32(0x3190), U32(0x3194), U32(0x3198));
            break;
        }
        U32(0x3180) = 0;
    } else {
        U32(0x3180) = 0;
    }
    U32(0x31a4) = U32(4);
    U8(0x31a8) = U8(0xf63);
    L2 = U8(0xf63);
    U8(0x31a9) = target_02022e04(p, PTR(0x3000), L2, L3);
    U8(0x31aa) = target_02022f04(p);
    U8(0x31ab) = U32(0xf84) != 0;
    U8(0x31ac) = (U8(0xf8e) != 0 && U32(0xf84) != 0);
    U32(0x31b0) = target_0202364c(p);
    U32(0x31b4) = target_02023664(p);
    U8(0x31b8) = U8(0xf8f);
    U32(0x31bc) = target_02023684(p);
    L2 = U8(0xf8f);
    L1 = (u32)PTR(0x3000);
    if (U32(0x78) != 0) {
        L1 = U32(0x31c0);
        if (L1 != 0) {
            L2 = 0x40;
            L1 = (u32)(target_020956d8(U32(0x78), L1, 0x40, L3) >> 32);
        }
    }
    U8(0x31c4) = (target_02024770(p, L1, L2, L3) & 4) != 0;
    U32(0x31c8) = target_02245634(U32(0x78), U32(0x90));
    target_02024fd8(p, PTR(0x3000), L2, L3);
    U8(0x31e4) = U8(0xfc3);
    U8(0x31e5) = (U8(0xfc5) != 0 && U8(0xfc1) == 0);
    U8(0x31e6) = (U8(0xfdd) != 0 || U8(0xfc6) != 0);
    U8(0x31e7) = U8(0xfc7);
    U32(0x31e8) = U32(0xfcc);
    if (U8(0x31e4)) {
        target_02216c7c(PTR(0x31ec), PTR(0x31f0));
    }
    U8(0x31f4) = U8(0xfec);
    U8(0x31f5) = (U8(0xfee) != 0 && U8(0xfea) == 0);
    U8(0x31f6) = U32(0xff0) != 0;
    U8(0x31f7) = U8(0xff4);
    if (U8(3)) {
        U8(0x31f8) = U8(2);
        U8(3) = 0;
    } else {
        U8(2) = U8(0x31f8);
    }
}
