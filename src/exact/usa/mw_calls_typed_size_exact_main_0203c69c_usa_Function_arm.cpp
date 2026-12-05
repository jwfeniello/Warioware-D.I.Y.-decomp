typedef unsigned char u8;

#define I32(p, o) (*(int *)((u8 *)(p) + (o)))

struct Builder {
    u8 data[0x28];
};

struct Elem { u8 pad[0xc8]; u8 sub[0x170 - 0xc8]; };
extern "C" {
int target_0200aa84(void *);
void target_01ff81c4(Builder *);
void target_01ff81fc(Builder *);
void target_01ff82f0(Builder *, int, int);
void target_01ff8398(Builder *, int);
void target_01ff8724(Builder *, int, int);
}

extern "C" void main_0203c69c_usa_Function(u8 *obj) {
    Builder b;
    target_01ff81c4(&b);
    target_01ff82f0(&b, 2, 2);
    target_01ff8398(&b, 0);
    for (int i = 0; i < I32(obj, 0xb4d8); i++)
        target_01ff8724(&b, 0x18, target_0200aa84(((Elem *)(obj + 0x7870))[i].sub) << 7);
    target_01ff81fc(&b);
}
