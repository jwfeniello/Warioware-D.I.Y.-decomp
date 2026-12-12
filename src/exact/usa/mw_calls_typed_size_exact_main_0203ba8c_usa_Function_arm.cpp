/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define DrawTextEntryGlyphs main_0203ba8c_usa_Function
#define gFont target_021a0a38
#define DynamicCast target_020b6384
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaySoundEffect target_02005ba4
#define IsBlankChar target_0203ce5c
#define SetSelectedEntrySprite target_0203c8e4
#define InitCanvasSurface target_01ff82f0
#define DrawGlyph target_0203c3c8
#define RefreshTextEditorLines target_0203c970
/* NAMES END */
typedef unsigned char u8;

class Receiver;
typedef void (Receiver::*Callback)(void *);

struct Cell { u8 b[3]; };
struct Big { u8 d[0x170]; };
struct Small { u8 d[0x28]; };

extern "C" {
extern u8 target_020c0544[];
extern u8 target_020c0588[];
extern u8 target_020c1bf0[];
extern u8 gFont[];
u8 *DynamicCast(void *, void *, void *, int);
void SetSpriteAnimationIndex(void *, int);
void PlaySoundEffect(void *, int);
int IsBlankChar(void *, void *);
void SetSelectedEntrySprite(void *, int);
void InitCanvasSurface(void *, int, int);
void DrawGlyph(void *, void *, int, int, void *, void *, void *, int);
void RefreshTextEditorLines(void *);
}

#define IDX (*(int *)(obj + 0xb4dc))
#define CELLS ((Cell *)(obj + 0xb4e0))

#pragma always_inline on
static inline bool IsBlank(u8 *obj, Cell *c) { return IsBlankChar(obj, c) == 0; }

extern "C" void DrawTextEntryGlyphs(u8 *obj, u8 *source) {
    if (source)
        source = DynamicCast(source, target_020c0544, target_020c0588, -1);
    SetSpriteAnimationIndex(source + 0xc8, 0x13);
    PlaySoundEffect(obj + 0x6d8, 0x14);
    if (IDX == 0 && CELLS[IDX].b[0] == 0)
        return;
    if (!IsBlank(obj, &CELLS[IDX])) {
        if (IDX >= 1) {
            IDX = IDX - 1;
            SetSelectedEntrySprite(obj, 0);
        }
    }
    for (int i = 0; i < 3; i++)
        (obj + IDX * 3)[0xb4e0 + i] = 0;
    void *local = target_020c1bf0;
    InitCanvasSurface(((Small *)(obj + 0x138))[IDX].d, 2, 2);
    DrawGlyph(obj, ((Big *)(obj + 0x7870))[IDX].d, 1, 0, ((Small *)(obj + 0x138))[IDX].d, gFont, &local, 1);
    Receiver *target = *(Receiver **)(obj + 0x58);
    if (target != 0 && *(Callback *)(obj + 0xb640) != 0)
        (target->*(*(Callback *)(obj + 0xb640)))(obj);
    RefreshTextEditorLines(obj);
}
