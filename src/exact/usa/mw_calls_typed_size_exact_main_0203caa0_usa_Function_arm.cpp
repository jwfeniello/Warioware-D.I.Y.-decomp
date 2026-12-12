/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define LoadTextEditorLinesFromString main_0203caa0_usa_Function
#define GetUtf8SequenceLength target_020011ec
/* NAMES END */
typedef unsigned char u8;

#define I32(p, o) (*(int *)((u8 *)(p) + (o)))
#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))

extern "C" int GetUtf8SequenceLength(u8 *);

extern "C" void LoadTextEditorLinesFromString(u8 *obj, u8 *src) {
    for (int i = 0; i < I32(obj, 0xb4d8); i++) {
        int j;
        int n = GetUtf8SequenceLength(src);
        if (n == 0)
            return;
        u8 *row = obj + i * 3;
        for (j = 0; j < n; j++) {
            u8 c = *src++;
            u8 *p = row + j;
            p[0xb4e0] = c;
            p[0xb54c] = c;
        }
    }
}
