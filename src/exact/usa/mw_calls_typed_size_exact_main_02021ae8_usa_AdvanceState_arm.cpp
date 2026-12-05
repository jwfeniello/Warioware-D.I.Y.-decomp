typedef unsigned char u8; typedef unsigned int u32;
#define STATE(s) (*(u32 *)((s) + 0xf80))
extern "C" void target_02020b8c(int);
extern "C" void target_02023d6c(u8 *, int, int);
extern "C" void target_02023d04(u8 *, int);
extern "C" void target_0209561c(void *, int, u32);
extern "C" void target_02024728(u8 *);

extern "C" int main_02021ae8_usa_AdvanceState(u8 *s, int ev)
{
    int abort = 0, reset = 0, clear = 0, flag7 = 0;
    switch (STATE(s)) {
    case 0:
        break;
    case 1:
        if (ev == 1) { STATE(s) = 5; reset = 1; flag7 = 1; }
        else STATE(s) = 0;
        break;
    case 2:
        if (ev == 1) { STATE(s) = 5; reset = 1; }
        else STATE(s) = 0;
        break;
    case 3:
        if (ev == 0) target_02023d6c(s, 1, 6);
        else if (ev == 1) { target_02023d6c(s, 3, 0); STATE(s) = 4; }
        else if (ev == 2) STATE(s) = 0;
        else target_02020b8c(0x6c3);
        break;
    case 4:
        if (ev == 0) target_02023d6c(s, 1, 7);
        else if (ev == 1) { STATE(s) = 5; reset = 1; clear = 1; }
        else if (ev == 2) { target_02023d6c(s, 1, 5); STATE(s) = 3; }
        else target_02020b8c(0x6de);
        break;
    case 5:
        if (s[0x31a9] != 0) STATE(s) = 6;
        else abort = 1;
        break;
    case 6:
        break;
    case 7:
        if (ev == 1) {
            target_02023d6c(s, 1, 0xb);
            STATE(s) = 8;
            if (s[0x31aa] == 0) { s[0x3113] = 0; s[0x3114] = 1; }
        } else if (ev == 2) STATE(s) = 6;
        else target_02020b8c(0x70f);
        break;
    case 8:
        if (s[0x31aa] == 0) abort = 1;
        else { target_02023d6c(s, 1, 0xc); STATE(s) = 9; }
        break;
    case 9:
        if (ev == 0) { target_02023d6c(s, 2, 0); STATE(s) = 10; }
        else target_02020b8c(0x72a);
        break;
    case 10:
        if (ev == 3) STATE(s) = 0;
        else target_02020b8c(0x737);
        break;
    default:
        target_02020b8c(0x742);
        break;
    }
    if (abort) return 0;
    target_02023d04(s, ev);
    if (reset) {
        target_02023d6c(s, 1, 8);
        if (clear || flag7) {
            s[2] = 1;
            s[3] = 1;
            target_02023d6c(s, 2, 0);
            target_02023d6c(s, 1, 4);
            if (clear) {
                target_0209561c(*(void **)(s + 0x78), 0, 0x40);
                target_02024728(s);
            }
            s[0xf6e] = 1;
        }
        s[0x3113] = 1;
        s[0x3114] = 0;
    }
    return 1;
}
