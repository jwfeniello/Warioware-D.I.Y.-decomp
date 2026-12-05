typedef unsigned char u8;

struct Builder {
    u8 data[0x28];
};

struct Decoder {
    void *table;
    int (*next)(u8 **);
};

extern "C" {
extern Decoder target_021a0a38;
u8 *target_0203cccc(void *);
void target_01ff81c4(Builder *);
void target_01ff81fc(Builder *);
void target_01ff82f0(Builder *, int, int);
void target_0203c3c8(void *, void *, int, int, void *, void *, void *, int);
}

extern "C" void main_0203c304_usa_Function(u8 *obj, int index, int mode) {
    u8 *text = target_0203cccc(obj);
    Decoder *dec = &target_021a0a38;
    for (int i = 0; i < index; i++) {
        dec->next(&text);
        while (*text == '\r' || *text == '\n')
            text++;
    }
    Builder b;
    target_01ff81c4(&b);
    target_01ff82f0(&b, 2, 2);
    target_0203c3c8(obj, obj + 0x6e0 + index * 0x170, 0, mode, &b, dec, &text, 0);
    target_01ff81fc(&b);
}
