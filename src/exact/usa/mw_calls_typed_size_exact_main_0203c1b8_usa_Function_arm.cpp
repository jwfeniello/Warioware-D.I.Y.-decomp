typedef unsigned char u8;
typedef short s16;

struct Builder {
    u8 data[0x28];
};

struct Entry {
    u8 pad0[0x14];
    s16 x;
    s16 y;
    u8 pad18[0x170 - 0x18];
};

struct Obj {
    u8 pad0[0x6e0];
    Entry entries[0x41];
    u8 padEnd[0xb4d0 - 0x6e0 - 0x41 * 0x170];
    int mode;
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

extern "C" void main_0203c1b8_usa_Function(Obj *obj) {
    u8 *text = target_0203cccc(obj);
    u8 *table = target_021a0a38;
    for (int i = 0; i < 0x41; i++)
        target_0200ea20(&obj->entries[i], 0);
    Builder b;
    target_01ff81c4(&b);
    target_01ff82f0(&b, 2, 2);
    for (int i = 0; i < 0x41; i++) {
        if (text == 0 || *text == 0)
            break;
        target_0203c3c8(obj, &obj->entries[i], 0, 0, &b, table, &text, 0);
        target_0200ea20(&obj->entries[i], 1);
        if (obj->mode == 0) {
            obj->entries[i].x = (i % 13) * 16 + 0x2c;
            obj->entries[i].y = (i / 13) * 16 + 0x54;
        } else {
            obj->entries[i].x = (i % 13) * 16 + 0x4c;
            obj->entries[i].y = (i / 13) * 16 + 0x6c;
        }
    }
    target_01ff81fc(&b);
}
