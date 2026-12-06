typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
#define ENTRY(s, i) ((s) + 0x1fa4 + (i) * 0xc4)
#define ENTRY_USED(p) (*(u16 *)((p) + 0xc0))
extern "C" void target_0201ef74(u8 *, int);
extern "C" void target_0201ef1c(u8 *, int);
extern "C" void target_0201eef0(u8 *, int);
extern "C" void target_02093df0(void *, u32);
extern "C" void target_02093e4c(void);
extern "C" int target_0201f390(u8 *, u8 *, u32);
extern "C" int target_020a8d1c(const void *, const void *, u32);
extern "C" void target_020956d8(const void *, void *, u32);
extern "C" void target_0201856c(int);

extern "C" void main_02020120_usa_HandleScanResult(u8 *s, u8 *e)
{
    int other = 0;
    int found; u8 *buf; int i; u8 *ent; int n;
    u16 status = *(u16 *)(e + 2);
    s[0x23c1] = 0;
    if (status != 0) {
        target_0201ef74(s, 5);
        target_0201ef1c(s, 4);
        return;
    }
    switch (*(u16 *)(e + 8)) {
    case 4:
        break;
    case 5:
        target_02093df0(*(u8 **)(s + 0x1c30), 0xc0);
        target_02093e4c();
        if (target_0201f390(s, e + 0x38, *(u16 *)(e + 0x36))) {
            if (*(u32 *)(e + 0x48) != *(u32 *)(s + 0x1754)) other = 1;
            if ((e[0x43] & 3) != 1 || other) {
                i = 0;
                buf = *(u8 **)(s + 0x1c30);
                n = s[0x25];
                for (; i < n; i++) {
                    ent = ENTRY(s, i);
                    if (ENTRY_USED(ent) != 0 && target_020a8d1c(buf + 4, ent + 4, 6) == 0) {
                        ENTRY_USED(ent) = 0;
                        break;
                    }
                }
            } else {
                buf = *(u8 **)(s + 0x1c30);
                found = -1;
                i = 0;
                n = s[0x25];
                for (; i < n; i++) {
                    ent = ENTRY(s, i);
                    if (ENTRY_USED(ent) != 0) {
                        if (target_020a8d1c(buf + 4, ent + 4, 6) == 0) { found = i; break; }
                    } else if (found == -1) {
                        found = i;
                    }
                }
                if (found != -1) {
                    ent = ENTRY(s, found);
                    target_020956d8(buf, ent, 0xc0);
                    ENTRY_USED(ent) = 1;
                }
            }
        }
        break;
    default:
        target_0201856c(0x239e);
        break;
    }
    target_0201eef0(s, 4);
}
