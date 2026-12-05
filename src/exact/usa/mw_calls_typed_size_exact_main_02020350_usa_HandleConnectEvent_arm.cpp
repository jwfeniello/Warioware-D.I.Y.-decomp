typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
extern "C" void target_0201ef74(u8 *, int);
extern "C" void target_0201ef1c(u8 *, int);
extern "C" void target_0201eef0(u8 *, int);
extern "C" void target_0201f248(u8 *, int, u32, void *, void *);
#define FAIL(s, code) do { target_0201ef74(s, code); target_0201ef1c(s, 5); } while (0)

extern "C" void main_02020350_usa_HandleConnectEvent(u8 *s, u8 *e)
{
    u16 st = *(u16 *)(e + 2);
    if (st != 0) {
        switch (st) {
        case 0xc:
            if (s[0x1c92] < 4) {
                s[0x1c91] = 1;
                return;
            }
            FAIL(s, 2);
            return;
        case 0xb:
            FAIL(s, 3);
            return;
        case 1:
            FAIL(s, 3);
            return;
        default:
            FAIL(s, 5);
            return;
        }
    }
    switch (*(u16 *)(e + 8)) {
    case 8:
        return;
    case 7:
        s[0x17c9] = (u8)*(u16 *)(e + 0xa);
        target_0201eef0(s, 5);
        target_0201f248(s, 1, 0, s + 0x17cc, e + 0x10);
        return;
    case 6:
        return;
    case 9:
        target_0201f248(s, 0, s[0x17c9], 0, 0);
        FAIL(s, 4);
        return;
    case 0x1a:
        target_0201f248(s, 0, s[0x17c9], 0, 0);
        return;
    default:
        FAIL(s, 5);
        return;
    }
}
