typedef unsigned char u8;
typedef unsigned short u16;

#define I32(p, o) (*(int *)((u8 *)(p) + (o)))
#define FONT_INFO(dec) (*(u8 **)((dec)->table + 8))

struct Builder {
    u8 data[0x28];
};

struct Decoder {
    u8 *table;
    int (*next)(u8 **);
};

extern "C" {
int target_0208a018(Decoder *, int);
u8 *target_0208a060(Decoder *, int);
int target_0200aa84(void *);
void target_01ff8398(Builder *, int);
void target_01ff8488(Builder *, int, int, int, int);
void target_01ff89bc(Builder *, int, int, int);
void target_01ff8724(Builder *, int, int);
void target_01ff87cc(Builder *, int, int);
}

extern "C" void main_0203c3c8_usa_DrawGlyph(u8 *obj, u8 *entry, int clear, int alt, Builder *b, Decoder *dec,
                                             u8 **text, u8 blend) {
    while (**text == '\r' || **text == '\n')
        (*text)++;
    int code = dec->next(text);
    int glyph = target_0208a018(dec, code);
    int base = target_0200aa84(entry + 0xc8);
    if (glyph == 0xffff) {
        target_01ff8398(b, 0);
        target_01ff8724(b, 0x18, base << 7);
        return;
    }
    u8 *info = FONT_INFO(dec);
    u8 *bits = info + 8 + glyph * *(u16 *)(info + 2);
    if (glyph == 0xffff || bits == 0)
        return;
    target_0208a060(dec, glyph);
    unsigned h = FONT_INFO(dec)[1];
    u8 *cw = target_0208a060(dec, glyph);
    int left = 7 - ((unsigned)cw[1] >> 1);
    int top = 8 - (h >> 1);
    if (clear)
        target_01ff8398(b, 0);
    else if (alt)
        target_01ff8488(b, 0, I32(obj, 0x114), 0, I32(obj, 0x118));
    else
        target_01ff8488(b, 0, I32(obj, 0xec), 0, I32(obj, 0xf0));
    int row = 0;
    int bit = 0;
    for (; row < FONT_INFO(dec)[1]; row++) {
        for (int col = 0; col < FONT_INFO(dec)[0]; col++) {
            if ((u8)(*bits << bit) & 0x80)
                target_01ff89bc(b, left + col, top + row, 1);
            if (bit == 7) {
                bit = 0;
                bits++;
            } else {
                bit++;
            }
        }
    }
    if (blend)
        target_01ff87cc(b, 0x18, base << 7);
    else
        target_01ff8724(b, 0x18, base << 7);
}
