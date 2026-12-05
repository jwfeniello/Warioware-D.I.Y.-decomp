typedef unsigned char u8; typedef unsigned int u32;
extern "C" int target_0201e430(u8 *);
extern "C" int target_0201e46c(u8 *);
extern "C" void target_0201e300(u8 *, int);
extern "C" u32 target_02094b6c(void);
extern "C" void target_02094b80(u32);
extern "C" void target_020956d8(const void *, void *, u32);

extern "C" int main_0201dce8_usa_StartChannelSession(u8 *s, u32 value, u8 flag)
{
    if (target_0201e430(s) == 3 && target_0201e46c(s) == 0) {
        target_0201e300(s, 0xa);
        if (target_0201e430(s) == 0xa) {
            volatile u32 irq = target_02094b6c();
            s[0x23c3] = 1;
            *(u32 *)(s + 0x1754) = value;
            s[0x1a60] = flag;
            s[0x1a61] = flag;
            *(u32 *)(s + 0x1758) = value;
            s[0x1b44] = 1;
            target_020956d8(s + 0x1758, s + 0x1ad4, 0x70);
            target_02094b80(irq);
            return 1;
        }
    }
    return 0;
}
