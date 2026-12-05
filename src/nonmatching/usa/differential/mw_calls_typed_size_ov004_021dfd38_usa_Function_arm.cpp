typedef unsigned char u8;
typedef unsigned short u16;
typedef int s32;

extern "C" u8 target_021a2b72[];
extern "C" u8 target_021a2d24[];
extern "C" u8 target_021a2b5d[];
extern "C" u8 target_021a2b5c[];
extern "C" u8 target_021a2b7e[];
extern "C" u8 target_021a2b7a[];
extern "C" u8 target_021a2b7c[];
extern "C" u8 target_021a2b73[];
extern "C" u8 target_021a2b71[];
extern "C" u8 target_021a2b76[];
extern "C" u8 target_021a2b6d[];
extern "C" u8 target_021a2b64[];
extern "C" u8 target_021a2b6f[];
extern "C" u8 target_021a2b6c[];
extern "C" u8 target_020c0b5a[];
extern "C" u8 target_021a2b61[];
extern "C" u8 target_021a2b69[];
extern "C" u8 target_021e3e34(u8 *p);
extern "C" u8 target_021e3ea4(u8 *p);
extern "C" void target_021dfe7c(u8 *p);

#define B(x) (*(u8 *)(x))
#define H(x) (*(u16 *)(x))

extern "C" void ov004_021dfd38_usa_Function(u8 *p)
{
    u8 mode = B(target_021a2b72);
    u8 *g = target_021a2d24;
    if (mode == 0) {
        B(p + 0x2b48) = 1;
        B(target_021a2b5d) = 0;
        B(target_021a2b5c) = 0;
        B(target_021a2b6d) = B(g + 0x6b6);
        B(target_021a2b64) = B(g + 0x6b7);
        B(target_021a2b6f) = B(g + 0x6b8);
        u8 v = B(g + 0x2b23);
        H(target_020c0b5a) = 0xffff;
        H(target_021a2b7e) = 0;
        H(target_021a2b7a) = 0;
        H(target_021a2b7c) = 0;
        B(target_021a2b73) = 0;
        B(target_021a2b71) = 0;
        H(target_021a2b76) = 0;
        B(target_021a2b6c) = v;
        B(target_021a2b61) = target_021e3e34(p);
        B(target_021a2b69) = target_021e3ea4(p);
    } else if (mode == 1) {
        B(target_021a2b5d) = 6;
    } else if (mode == 2) {
        B(target_021a2b5d) = 7;
    }
    target_021dfe7c(p);
}
