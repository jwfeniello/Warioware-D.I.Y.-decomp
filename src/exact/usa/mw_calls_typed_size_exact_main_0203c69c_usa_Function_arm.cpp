/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawTextEditorGlyphCanvas main_0203c69c_usa_Function
#define GetSpriteTileNumber target_0200aa84
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define CopyCanvasToVram target_01ff8724
/* NAMES END */
typedef unsigned char u8;

#define I32(p, o) (*(int *)((u8 *)(p) + (o)))

struct Builder {
    u8 data[0x28];
};

struct Elem { u8 pad[0xc8]; u8 sub[0x170 - 0xc8]; };
extern "C" {
int GetSpriteTileNumber(void *);
void ConstructImageBuffer(Builder *);
void DestructImageBuffer(Builder *);
void InitCanvasSurface(Builder *, int, int);
void FillCanvas(Builder *, int);
void CopyCanvasToVram(Builder *, int, int);
}

extern "C" void DrawTextEditorGlyphCanvas(u8 *obj) {
    Builder b;
    ConstructImageBuffer(&b);
    InitCanvasSurface(&b, 2, 2);
    FillCanvas(&b, 0);
    for (int i = 0; i < I32(obj, 0xb4d8); i++)
        CopyCanvasToVram(&b, 0x18, GetSpriteTileNumber(((Elem *)(obj + 0x7870))[i].sub) << 7);
    DestructImageBuffer(&b);
}
