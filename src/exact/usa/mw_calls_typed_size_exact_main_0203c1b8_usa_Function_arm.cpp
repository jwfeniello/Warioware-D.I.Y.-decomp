/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawTextEditorObjectLabel main_0203c1b8_usa_Function
#define SetControlVisibility target_0200ea20
#define gFont target_021a0a38
#define GetObjectKindLabelText target_0203cccc
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitCanvasSurface target_01ff82f0
#define DrawGlyph target_0203c3c8
/* NAMES END */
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
extern u8 gFont[];
u8 *GetObjectKindLabelText(void *);
void SetControlVisibility(void *, int);
void ConstructImageBuffer(Builder *);
void DestructImageBuffer(Builder *);
void InitCanvasSurface(Builder *, int, int);
void DrawGlyph(void *, void *, int, int, void *, void *, void *, int);
}

extern "C" void DrawTextEditorObjectLabel(Obj *obj) {
    u8 *text = GetObjectKindLabelText(obj);
    u8 *table = gFont;
    for (int i = 0; i < 0x41; i++)
        SetControlVisibility(&obj->entries[i], 0);
    Builder b;
    ConstructImageBuffer(&b);
    InitCanvasSurface(&b, 2, 2);
    for (int i = 0; i < 0x41; i++) {
        if (text == 0 || *text == 0)
            break;
        DrawGlyph(obj, &obj->entries[i], 0, 0, &b, table, &text, 0);
        SetControlVisibility(&obj->entries[i], 1);
        if (obj->mode == 0) {
            obj->entries[i].x = (i % 13) * 16 + 0x2c;
            obj->entries[i].y = (i / 13) * 16 + 0x54;
        } else {
            obj->entries[i].x = (i % 13) * 16 + 0x4c;
            obj->entries[i].y = (i / 13) * 16 + 0x6c;
        }
    }
    DestructImageBuffer(&b);
}
