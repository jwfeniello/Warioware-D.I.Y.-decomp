typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;


extern "C" u32 target_02094b6c(void);
extern "C" void target_02094b80(u32 state);
extern "C" void target_0201856c(int line);
extern "C" int target_020188dc(u8 *item, u32 a, u32 b);
extern "C" u8 *target_0201b4fc(u8 *self);
extern "C" void target_0201c868(u8 *self, u8 *item, int a, u32 b);
extern "C" void target_0201c3ac(u8 *self, u8 *entry);
extern "C" void target_0201c3c8(u8 *self);
extern "C" void target_0201b298(u8 *self, u8 *obj, int a);
extern "C" void target_02019b7c(u8 *self, u8 *obj);
extern "C" u32 target_0201c684(u8 *self, u32 a, u32 b);

typedef void (*VFn)(u8 *);

extern "C" void main_0201c4c0_usa_ProcessSendResults(u8 *self) {
    u8 done[10];
    u32 s = target_02094b6c();
    u32 i;
    for (i = 0; i < 10; i++)
        done[i] = self[0x1640 + i * 16];
    target_02094b80(s);
    for (i = 0; i < 10; i++) {
        if (done[i] == 0)
            continue;
        u8 *entry = self + 0x1634 + i * 16;
        u8 *item = *(u8 **)entry;
        if (item == 0)
            target_0201856c(0xeeb);
        if (item != 0 && target_020188dc(item, *(u32 *)(entry + 4), entry[0xd]) != 0) {
            u32 kind = *(u32 *)(item + 0x28);
            if (kind == 0xd || kind == 0xe) {
                u8 *msg = *(u8 **)(target_0201b4fc(self) + 0x48);
                if (msg != 0) {
                    u8 t = msg[0];
                    if (t == 8 || t == 9 || t == 10)
                        target_0201c868(self, item, 0xff, *(u32 *)(item + 0x18));
                }
            }
        }
        target_0201c3ac(self, entry);
    }
    target_0201c3c8(self);
    for (int j = 0; j < 16; j++) {
        u8 *o = *(u8 **)(self + 0x15e0 + j * 4);
        if (o == 0)
            continue;
        (*(VFn *)(*(u8 **)o + 0xc))(o);
        if (o[0x20] != 0) {
            o[0x21] = 1;
            target_0201b298(self, o, 0);
            target_02019b7c(self, o);
        } else if (target_0201c684(self, *(u32 *)(o + 0x34), *(u32 *)(o + 0x24)) == 0) {
            target_0201b298(self, o, 0);
            target_02019b7c(self, o);
        }
    }
}
