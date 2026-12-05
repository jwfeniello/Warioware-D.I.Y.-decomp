typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;


extern "C" int target_02019c30(u8 *self);
extern "C" void target_0201bfc8(u8 *self, u8 *msg);
extern "C" void target_020186dc(u8 *queue);
extern "C" void target_0201856c(int line);
extern "C" void target_0201b79c(u8 *queue, u8 *entry);
extern "C" u32 target_0201996c(u8 *self, int a);
extern "C" void target_02018744(u8 *queue, int a);
extern "C" void target_020199fc(u8 *self, u8 *queue);
extern "C" void target_0201c338(u8 *self, u8 *p);

#define U32(p, o) (*(u32 *)((p) + (o)))

extern "C" void main_0201b56c_usa_ServiceSendQueue(u8 *self, u8 *queue) {
    if (target_02019c30(self) != 0)
        return;
    u8 *msg = *(u8 **)(queue + 0x48);
    if (msg != 0) {
        if (msg[0] == 3) {
            if (msg[4] == self[4])
                self[0x1516] = 1;
        } else if (msg[0] == 6) {
            u32 n = U32(self, 0x1a8);
            for (u32 i = 0; i < n; i++) {
                u8 *e = self + 0x28 + i * 12;
                if (U32(e, 0) == U32(msg, 4) && msg[0x10] == e[4]) {
                    e[6] = 1;
                    break;
                }
            }
        }
        target_0201bfc8(self, msg);
    }
    target_020186dc(queue);
    if (U32(self, 0x8ac) == 0)
        return;
    u8 *found = 0;
    for (u32 i = 0; i < U32(self, 0x8ac); i++) {
        if (*(u8 **)(self + 0x7ac + i * 4) == 0)
            target_0201856c(0xba4);
        u8 *e = *(u8 **)(self + 0x7ac + i * 4);
        if (*(u16 *)(e + 0x12) != 0)
            continue;
        u8 t = e[0];
        int ctl = t == 8 || t == 9 || t == 10;
        if (U32(queue, 0x28) == 0xe) {
            if (ctl) {
                found = e;
                break;
            }
        } else if (!ctl) {
            found = e;
            break;
        }
    }
    if (found == 0)
        return;
    u32 aid = found[0x10];
    if (aid >= 16 || self[aid * 12 + 0x1520] == 0) {
        target_0201856c(0xbc5);
        return;
    }
    *(u16 *)(found + 0x12) = *(u16 *)(found + 0x14);
    target_0201b79c(queue, found);
    U32(queue, 0x4c) = U32(self, 0x8b0);
    u32 bit = found[0x10];
    u32 mask = target_0201996c(self, 0) & (1 << bit);
    target_02018744(queue, 0);
    U32(queue, 0x34) = mask;
    if (mask == 0)
        target_0201856c(0xbdc);
    target_020199fc(self, queue);
    target_0201c338(self, self + 0x8b0);
}
