typedef unsigned char u8;

#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define I32(p, o) (*(int *)((u8 *)(p) + (o)))

typedef void (*Handler)(void *, void *);

extern "C" {
extern u8 target_020c0544[];
extern u8 target_020c0588[];
extern u8 target_020c1bf0[];
extern u8 target_021a0a38[];
u8 *target_020b6384(void *, void *, void *, int);
void target_0200aa2c(void *, int);
void target_02005ba4(void *, int);
int target_0203ce5c(void *, void *);
void target_0203c8e4(void *, int);
void target_01ff82f0(void *, int, int);
void target_0203c3c8(void *, void *, int, int, void *, void *, void *, int);
void target_0203c970(void *);
}

extern "C" void main_0203ba8c_usa_Function(u8 *obj, u8 *source) {
    if (source)
        source = target_020b6384(source, target_020c0544, target_020c0588, -1);
    target_0200aa2c(source + 0xc8, 0x13);
    target_02005ba4(obj + 0x6d8, 0x14);
    int idx = I32(obj, 0xb4dc);
    if (idx == 0 && U8(obj, 0xb4e0 + idx * 3) == 0)
        return;
    if (target_0203ce5c(obj, obj + 0xb4e0 + idx * 3) != 0) {
        if (I32(obj, 0xb4dc) >= 1) {
            I32(obj, 0xb4dc) = I32(obj, 0xb4dc) - 1;
            target_0203c8e4(obj, 0);
        }
    }
    for (int i = 0; i < 3; i++)
        U8(obj, 0xb4e0 + I32(obj, 0xb4dc) * 3 + i) = 0;
    void *local = target_020c1bf0;
    target_01ff82f0(obj + 0x138 + I32(obj, 0xb4dc) * 0x28, 2, 2);
    idx = I32(obj, 0xb4dc);
    target_0203c3c8(obj, obj + 0x7870 + idx * 0x170, 1, 0, obj + 0x138 + idx * 0x28, target_021a0a38, &local, 1);
    u8 *target = *(u8 **)(obj + 0x58);
    if (target != 0 && I32(obj, 0xb640) != 0) {
        int adj = I32(obj, 0xb644);
        u8 *self = target + (adj >> 1);
        Handler fn;
        if (adj & 1)
            fn = *(Handler *)(*(u8 **)self + I32(obj, 0xb640));
        else
            fn = (Handler)I32(obj, 0xb640);
        fn(self, obj);
    }
    target_0203c970(obj);
}
