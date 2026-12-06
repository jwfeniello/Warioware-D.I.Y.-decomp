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

static inline u32 AidMask(u8 *self, u32 aid) {
    u32 m = 1 << aid;
    return target_0201996c(self, 0) & m;
}

#define U32(p, o) (*(u32 *)((p) + (o)))

#pragma always_inline on
static inline bool IsCtl(u8 *e) {
    switch (e[0]) {
    case 8:
    case 9:
    case 10:
        return true;
    }
    return false;
}

extern "C" void main_0201b56c_usa_ServiceSendQueue(u8 *self, u8 *queue) {
    if (target_02019c30(self) != 0)
        return;
    u8 *msg = *(u8 **)(queue + 0x48);
    if (msg != 0) {
        switch (msg[0]) {
        case 3:
            if (msg[4] == self[4])
                self[0x1516] = 1;
            break;
        case 6: {
            u32 i;
            u32 n = U32(self, 0x1a8);
            for (i = 0; i < n; i++) {
                u8 *e = self + 0x28 + i * 12;
                if (U32(e, 0) == U32(msg, 4) && msg[0x10] == e[4]) {
                    e[6] = 1;
                    break;
                }
            }
            break;
        }
        }
        target_0201bfc8(self, msg);
    }
    target_020186dc(queue);
    if (U32(self, 0x8ac) == 0)
        return;
    u8 *found = 0;
    for (u32 i = 0; i < U32(self, 0x8ac); i++) {
        if (*(u8 **)(self + i * 4 + 0x7ac) == 0)
            target_0201856c(0xba4);
        u8 *e = ((u8 **)(self + 0x7ac))[i];
        if (*(u16 *)(e + 0x12) != 0)
            continue;
        if (U32(queue, 0x28) == 0xe) {
            if (IsCtl(e)) {
                found = e;
                break;
            }
        } else if (!IsCtl(e)) {
            found = e;
            break;
        }
    }
    if (found == 0)
        return;
    u32 aid = found[0x10];
    if (aid >= 16 || (self + aid * 12)[0x1520] == 0) {
        target_0201856c(0xbc5);
        return;
    }
    *(u16 *)(found + 0x12) = *(u16 *)(found + 0x14);
    target_0201b79c(queue, found);
    U32(queue, 0x4c) = U32(self, 0x8b0);
    u32 mask = AidMask(self, found[0x10]);
    target_02018744(queue, 0);
    U32(queue, 0x34) = mask;
    if (mask == 0)
        target_0201856c(0xbdc);
    target_020199fc(self, queue);
    target_0201c338(self, self + 0x8b0);
}
