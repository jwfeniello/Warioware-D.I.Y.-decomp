typedef unsigned char u8;
typedef int s32;

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))

extern "C" {
extern u8 target_021a2d24[];
void target_02011960(u8 *p, s32 a, s32 b);
void target_0200aa2c(u8 *p, s32 v);
s32 target_02029620(u8 *g, s32 a, s32 i);
}

extern "C" void main_0203fe68_usa_Function(u8 *self)
{
    s32 mode = F(self, s32, 0x9988);
    if (mode == 2) {
        mode = 0;
    }
    for (s32 i = 0; i < 5; i++) {
        u8 *b = self + 0x89b4 + i * 0x170;
        target_02011960(b, mode, 0);
        if (F(self, s32, 0x9984) == 0 && mode == 1) {
            target_02011960(b, F(self, s32, 0x9988), 0);
            if (target_021a2d24[0x2a82 + i] == 0) {
                target_0200aa2c(b + 0xc8, 0xa4);
            } else if (target_02029620(target_021a2d24, 0, i) == 0) {
                target_02011960(b, 2, 0);
            }
        }
    }
}
