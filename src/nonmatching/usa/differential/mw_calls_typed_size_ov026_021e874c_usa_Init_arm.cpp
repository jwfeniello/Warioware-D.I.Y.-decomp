typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

#define F32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define F8(p, o) (*(u8 *)((u8 *)(p) + (o)))

extern "C" void target_0200136c(void *);
extern "C" void target_020ab084(char *, const char *, ...);
extern "C" void target_02009380(void *, const void *, s32, s32);
extern "C" void target_01ff82f0(void *, s32, s32);
extern "C" void target_01ff8398(void *, s32);
extern "C" void target_01ff87cc(void *, s32, s32);
extern "C" void target_02008e20(void *, s32);
extern "C" s32 target_0200b288(void *, const void *, s32);
extern "C" s32 target_0200b360(void *, const void *, s32);
extern "C" void target_0200604c(void *, s32);
extern "C" void target_02010eb0(void *, void *);

extern "C" u8 target_021eda88[];
extern "C" s32 target_021a2c38;
extern "C" s32 target_021a2c78;
extern "C" const char *target_021ed2f8[];
extern "C" const char *target_021ed220[];
extern "C" const char *target_021ed314[];
extern "C" const char *target_021ed384[];
extern "C" const char *target_021ed1a8[];
extern "C" const char *target_021ed190[];
extern "C" const char *target_021ed208[];
extern "C" const char *target_021ed1f0[];
extern "C" const char *target_021ed238[];
extern "C" const char *target_021ed250[];
extern "C" const char *target_021ed280[];
extern "C" const char *target_021ed298[];
extern "C" u8 target_021a0b5c[];
extern "C" u8 target_020ca010[];

#define MODE(t) F32(t, 0x43e54)
#define KIND(t) F32(t, 0x43e58)

extern "C" void ov026_021e874c_usa_Init(u8 *self)
{
    char buf1[0x80];
    char buf2[0x80];
    s32 i;
    s32 sub;

    target_0200136c(target_021eda88);
    F8(self, 0x43e64) = 0;
    F8(self, 0x43e65) = 0;
    F8(self, 0x43e66) = 1;
    switch (target_021a2c38) {
    case 2:
        sub = target_021a2c78;
        switch (sub) {
        case 6: case 15: case 19:
            MODE(self) = 3; break;
        case 7: case 16: case 20:
            MODE(self) = 4; break;
        case 8: case 17: case 21:
            MODE(self) = 5; break;
        default:
            MODE(self) = 2; break;
        }
        if (sub >= 0 && sub <= 8)
            KIND(self) = 0;
        else if (sub >= 9 && sub <= 17)
            KIND(self) = 2;
        else if (sub >= 18 && sub <= 21)
            KIND(self) = 1;
        break;
    case 3:
        MODE(self) = 1;
        F8(self, 0x43e64) = 1;
        F8(self, 0x43e66) = 0;
        break;
    case 8:
        F8(self, 0x43e65) = 1;
        /* fallthrough */
    case 6:
    case 11:
        F8(self, 0x43e66) = 0;
        /* fallthrough */
    default:
        MODE(self) = 0;
        F8(self, 0x43e64) = 1;
        break;
    }

    for (i = 0; i < 7; i++) {
        target_020ab084(buf1, target_021ed2f8[i], target_021ed220[MODE(self)]);
        target_02009380(self + 0x42334 + i * 0x14, buf1, 0, 0);
    }
    for (i = 0; i < 9; i++) {
        target_020ab084(buf2, target_021ed314[i], target_021ed220[MODE(self)]);
        target_02009380(self + 0x423c0 + i * 0x14, buf2, 0, 0);
    }
    for (i = 0; i < 14; i++) {
        target_02009380(self + 0x42474 + i * 0x14, target_021ed384[i], 0, 0);
    }
    target_01ff82f0(self + 0x4230c, 1, 1);
    target_01ff8398(self + 0x4230c, 0);
    target_02009380(self + 0x4258c, target_021ed1a8[MODE(self)], 0, 0);
    target_02009380(self + 0x425a0, target_021ed190[MODE(self)], 0, 0);
    target_02009380(self + 0x425b4, target_021ed208[MODE(self)], 0, 0);
    target_02009380(self + 0x425c8, target_021ed1f0[MODE(self)], 0, 0);
    target_01ff87cc(self + 0x4230c, 0x27, 0);
    target_02008e20(target_021a0b5c, 0);
    F32(self, 0x422ec) = target_0200b288(self + 0x422f4, target_021ed238[MODE(self)], 0);
    F32(self, 0x422f0) = target_0200b360(self + 0x422f8, target_021ed250[MODE(self)], 0);
    F32(self, 0x422fc) = target_0200b288(self + 0x42304, target_021ed280[MODE(self)], 0);
    F32(self, 0x42300) = target_0200b360(self + 0x42308, target_021ed298[MODE(self)], 0);
    switch (KIND(self)) {
    case 0: target_0200604c(target_020ca010, 0x3a); break;
    case 1: target_0200604c(target_020ca010, 0x3b); break;
    default: target_0200604c(target_020ca010, 0x39); break;
    }
    if (target_021a2c38 == 7)
        target_02010eb0(self + 0x38, self + 0x43ce4);
}
