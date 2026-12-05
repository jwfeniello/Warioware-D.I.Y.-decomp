typedef unsigned char u8; typedef unsigned int u32;
#define REC(s, i) ((s) + 0x17ca + (i) * 0x23)
#define LINK(s) (*(u8 **)((s) + 0x1750))
extern "C" u32 target_02094b6c(void);
extern "C" void target_02094b80(u32);
extern "C" u32 target_0201e18c(u8 *);
extern "C" void target_02019fe8(u8 *, u32);
extern "C" void target_0201a75c(u8 *, u32, int);
extern "C" void target_0201de24(u8 *, u32);

extern "C" void main_0201f048_usa_UpdateChannelStates(u8 *s)
{
    u8 b[16], a[16], prev[16];
    u32 i;
    u32 irq = target_02094b6c();
    for (i = 0; i < 16; i++) {
        u8 *r = REC(s, i);
        prev[i] = r[0];
        a[i] = r[0x21];
        b[i] = r[0x22];
        r[0] = r[0x20];
        r[0x21] = 0;
        r[0x22] = 0;
    }
    target_02094b80(irq);
    if (target_0201e18c(s) != 0xff && a[target_0201e18c(s)] != 0)
        target_02019fe8(LINK(s), target_0201e18c(s));
    for (i = 0; i < 16; i++) {
        if (a[i] == 0 && b[i] == 0) continue;
        int on = prev[i];
        if (on != 0 && b[i] != 0) {
            on = 0;
            target_0201a75c(LINK(s), i, 0);
        } else if (on == 0 && a[i] != 0) {
            on = 1;
            target_0201a75c(LINK(s), i, 1);
        }
        if (on == 0) {
            if (REC(s, i)[0] != 0) target_0201a75c(LINK(s), i, 1);
        } else {
            if (REC(s, i)[0] == 0) target_0201a75c(LINK(s), i, 1);
        }
        if (s[0x23c3] != 0 && s[0x1a61] == 0 && REC(s, i)[0] != 0) target_0201de24(s, i);
    }
}
