typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;


extern "C" u8 *target_021a2b34;
extern "C" u8 target_020c090c[];
extern "C" void target_0201d3a0(u8 *self);
extern "C" u32 target_02094b6c(void);
extern "C" void target_02094b80(u32 state);
extern "C" int target_0201a64c(u8 *self, int a);
extern "C" void target_0201bb20(u8 *self, int aid, int flag);
extern "C" void target_0201af2c(u8 *self);
extern "C" void target_0201cce4(u8 *self);
extern "C" void target_0201bac4(u8 *self, u32 flags);
extern "C" void target_0201b520(u8 *self);
extern "C" void target_0201ace4(u8 *self);
extern "C" int target_0201d4f8(u8 *self);
extern "C" void target_0201c4c0(u8 *self);
extern "C" int target_0201d4bc(u8 *self);
extern "C" void target_0201b56c(u8 *self, u8 *queue);
extern "C" u32 target_0201d3ec(u8 *self);
extern "C" u32 target_0201d454(u8 *self);
extern "C" void target_0201856c(int line);
extern "C" u8 *target_0201c9d4(u8 *self);
extern "C" void target_0201a67c(const void *v, u8 *dst, int f);
extern "C" void target_0201a6dc(const void *v, u8 *dst, int f);
extern "C" void target_0201a73c(const void *v, u8 *dst, int f);
extern "C" u16 target_0201c684(u8 *self, u32 a, u32 b);
extern "C" int target_0201996c(u8 *self, int a);
extern "C" void target_0201c3f8(u8 *self, u32 a, int f);
extern "C" int target_0209f914(void *cb, u32 a, u8 *buf, u32 size, int b, int c, int d);
extern "C" void target_0201fdf4(void);

#define B(o) (*(u8 *)(self + (o)))
#define W(o) (*(u32 *)(self + (o)))

typedef u32 (*PackFn)(u8 *item, u8 *dst, u32 size);

extern "C" void main_0201a108_usa_WirelessUpdate(u8 *self) {
    u8 *cfg = target_021a2b34;
    target_0201d3a0(self);
    if (B(0x1515) == 0 && B(4) != 0x10) {
        if (B(4) == 0) {
            B(0x1515) = 1;
        } else {
            u32 s = target_02094b6c();
            if (B(0x1514) >= 2 && target_0201a64c(self, 0) != 0) {
                B(0x1515) = 1;
                target_0201bb20(self, B(4), 1);
            }
            target_02094b80(s);
        }
    }
    target_0201af2c(self);
    target_0201cce4(self);
    if (*(u16 *)(self + 0x1518) != 0) {
        target_0201bac4(self, *(u16 *)(self + 0x1518));
        *(u16 *)(self + 0x1518) = 0;
    }
    target_0201b520(self);
    target_0201ace4(self);
    if (target_0201d4f8(self) != 0)
        return;
    target_0201c4c0(self);
    if (target_0201d4bc(self) == 0)
        return;
    target_0201b56c(self, self + 0x8f4);
    target_0201b56c(self, self + 0x944);
    int parent = B(4) == 0;
    u32 size = parent ? target_0201d3ec(self) : target_0201d454(self);
    u32 header = parent ? 4 : 2;
    u32 extra = *(u32 *)(cfg + 0x28) * (parent ? cfg[0x24] + 1 : 1);
    u32 room = size - (extra + header);
    if (size > W(0x1628))
        target_0201856c(0x72b);
    W(0x1630) = 0;
    for (int i = 0;; i++) {
        int limit = cfg[0x34];
        if (limit < *(s32 *)(target_020c090c + 0x1c))
            limit = *(s32 *)(target_020c090c + 0x1c);
        if (!(i < limit))
            break;
        u8 *buf = W(0x1620) + W(0x1628) * i + (u8 *)0;
        if ((u32)(buf + size) > W(0x1620) + W(0x1624))
            target_0201856c(0x747);
        u8 *body = buf + header;
        int stop = 1;
        for (u32 j = 0; j < header; j++)
            buf[j] = 0;
        u8 *item = target_0201c9d4(self);
        if (item == 0) {
            if (parent) {
                target_0201a67c(target_020c090c + 8, buf, 0);
                target_0201a6dc(target_020c090c + 4, buf, 0);
                target_0201a73c(target_020c090c, buf, 0);
            } else {
                target_0201a67c(target_020c090c + 6, buf, 0);
                target_0201a6dc(target_020c090c + 2, buf, 0);
            }
        } else {
            u32 kind = *(u32 *)(item + 0x28);
            u32 slot = 10;
            *(u32 *)(item + 0x10) = room;
            u32 len = (*(PackFn *)(*(u8 **)item + 0x14))(item, body + extra, room);
            if (len >= 0x100)
                target_0201856c(0x78f);
            if (parent) {
                u16 a = kind;
                target_0201a67c(&a, buf, 0);
                u16 b = len;
                target_0201a6dc(&b, buf, 0);
                u16 c = target_0201c684(self, *(u32 *)(item + 0x34), *(u32 *)(item + 0x24));
                target_0201a73c(&c, buf, 0);
            } else {
                u16 a = kind;
                target_0201a67c(&a, buf, 0);
                u16 b = len;
                target_0201a6dc(&b, buf, 0);
            }
            u32 s = target_02094b6c();
            for (u32 k = 0; k < 10; k++) {
                if (W(0x1634 + k * 16) == 0) {
                    slot = k;
                    break;
                }
            }
            if (slot >= 10)
                target_0201856c(0x7ac);
            u32 *entry = (u32 *)(self + slot * 16 + 0x1634);
            entry[0] = (u32)item;
            entry[1] = len;
            entry[2] = W(0x162c);
            W(0x162c) = W(0x162c) == 0xffffffff ? 0 : W(0x162c) + 1;
            target_02094b80(s);
            s = target_02094b6c();
            W(0x1630)++;
            target_02094b80(s);
            if (B(4) == 0 && target_0201996c(self, 0) == 0) {
                target_0201c3f8(self, entry[2], 0);
            } else if (target_0209f914((void *)target_0201fdf4, entry[2], buf, (u16)size, 0xffff, 0xc, 2) == 2) {
                stop = 0;
            } else {
                target_0201c3f8(self, entry[2], 1);
            }
        }
        if (stop)
            return;
    }
}
