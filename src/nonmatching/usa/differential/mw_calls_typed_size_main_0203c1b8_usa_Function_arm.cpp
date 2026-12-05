typedef unsigned char u8;
typedef short s16;

#define I32(p, o) (*(int *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))

struct Builder {
    u8 data[0x28];
};

extern "C" {
extern u8 target_021a0a38[];
u8 *target_0203cccc(void *);
void target_0200ea20(void *, int);
void target_01ff81c4(Builder *);
void target_01ff81fc(Builder *);
void target_01ff82f0(Builder *, int, int);
void target_0203c3c8(void *, void *, int, int, void *, void *, void *, int);
}

extern "C" void main_0203c1b8_usa_Function(u8 *obj) {
    u8 *text = target_0203cccc(obj);
    for (int i = 0; i < 0x41; i++)
        target_0200ea20(obj + 0x6e0 + i * 0x170, 0);
    Builder b;
    target_01ff81c4(&b);
    target_01ff82f0(&b, 2, 2);
    for (int i = 0; i < 0x41; i++) {
        if (text == 0 || *text == 0)
            break;
        u8 *entry = obj + 0x6e0 + i * 0x170;
        target_0203c3c8(obj, entry, 0, 0, &b, target_021a0a38, &text, 0);
        target_0200ea20(entry, 1);
        if (I32(obj, 0xb4d0) == 0) {
            S16(entry, 0x14) = (i % 13) * 16 + 0x2c;
            S16(entry, 0x16) = (i / 13) * 16 + 0x54;
        } else {
            S16(entry, 0x14) = (i % 13) * 16 + 0x4c;
            S16(entry, 0x16) = (i / 13) * 16 + 0x6c;
        }
    }
    target_01ff81fc(&b);
}
