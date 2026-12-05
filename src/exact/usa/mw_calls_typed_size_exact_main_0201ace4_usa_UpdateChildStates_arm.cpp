typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;


extern "C" u32 target_020199c0(u8 *self);
extern "C" void target_0201bb20(u8 *self, int aid, int flag);

#define E(i, o) (*(u8 *)(self + (i) * 12 + (o)))

extern "C" void main_0201ace4_usa_UpdateChildStates(u8 *self) {
    u8 mark[16];
    int any = 0;
    int hasOne = 0;
    u32 i;
    for (i = 0; i < 16; i++) {
        mark[i] = 0;
        if (E(i, 0x1528) == 0)
            continue;
        u8 a = E(i, 0x1520);
        if (a == 0 || *(u16 *)(self + i * 12 + 0x1522) != 0) {
            if (E(i, 0x1529) != 0)
                mark[i] = a != 0 ? 1 : 2;
        }
        E(i, 0x1528) = 0;
        E(i, 0x1529) = 0;
        any = 1;
        if (mark[i] == 1)
            hasOne = 1;
    }
    if (!any)
        return;
    int ready = self[4] == 0 ? 1 : 0;
    if (!ready)
        return;
    if (target_020199c0(self) < 2)
        return;
    u8 aid;
    if (hasOne) {
        for (aid = 1; aid < 16; aid++) {
            u8 a = E(aid, 0x1520);
            if (a != 0)
                target_0201bb20(self, aid, a);
        }
    } else {
        for (aid = 1; aid < 16; aid++) {
            if (mark[aid] != 0) {
                u8 a = E(aid, 0x1520);
                if (a == 0)
                    target_0201bb20(self, aid, a);
            }
        }
    }
}
