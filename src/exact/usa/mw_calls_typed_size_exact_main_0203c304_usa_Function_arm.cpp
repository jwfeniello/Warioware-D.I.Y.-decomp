/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RenderObjectKindLabel main_0203c304_usa_Function
#define gFont target_021a0a38
#define GetObjectKindLabelText target_0203cccc
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitCanvasSurface target_01ff82f0
#define DrawGlyph target_0203c3c8
/* NAMES END */
typedef unsigned char u8;

struct Builder {
    u8 data[0x28];
};

struct Decoder {
    void *table;
    int (*next)(u8 **);
};

extern "C" {
extern Decoder gFont;
u8 *GetObjectKindLabelText(void *);
void ConstructImageBuffer(Builder *);
void DestructImageBuffer(Builder *);
void InitCanvasSurface(Builder *, int, int);
void DrawGlyph(void *, void *, int, int, void *, void *, void *, int);
}

extern "C" void RenderObjectKindLabel(u8 *obj, int index, int mode) {
    u8 *text = GetObjectKindLabelText(obj);
    Decoder *dec = &gFont;
    for (int i = 0; i < index; i++) {
        dec->next(&text);
        while (*text == '\r' || *text == '\n')
            text++;
    }
    Builder b;
    ConstructImageBuffer(&b);
    InitCanvasSurface(&b, 2, 2);
    DrawGlyph(obj, obj + 0x6e0 + index * 0x170, 0, mode, &b, dec, &text, 0);
    DestructImageBuffer(&b);
}
