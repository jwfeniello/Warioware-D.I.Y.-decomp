/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetUpInstrumentPicker ov018_021de834_usa_InitWidgets
#define AddDisplayChild target_02010eb0
#define gNoteEditorCallbacks target_02207820
#define InitCanvasSurface target_01ff82f0
#define LoadCanvasCharFileWithFormat target_01ff8540
#define SetSpriteAnimParams target_020118bc
#define gMusicEditorFolder target_0220a098
#define str_GTSEOTone0_NCGR_P target_0220a0a4
#define str_GTSEOTone1_NCGR_P target_0220a0b8
#define SetUpInstrumentPicker_data_021fb130 target_021fb130
#define SetRomDirectory target_0200136c
#define SetControlVisibility target_0200ea20
/* NAMES END */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef short s16;

typedef void (*VFn)(void *obj, void *data, void *owner);

extern "C" {
extern u8 gMusicEditorFolder[];
extern u8 str_GTSEOTone0_NCGR_P[];
extern u8 str_GTSEOTone1_NCGR_P[];
extern u8 target_02208ad8[];
extern u8 target_022094d8[];
extern u8 SetUpInstrumentPicker_data_021fb130[];
extern u8 gNoteEditorCallbacks[];
void SetRomDirectory(void *p);
void InitCanvasSurface(void *p, int a, int b);
void LoadCanvasCharFileWithFormat(void *p, void *s, int a, int b);
void SetSpriteAnimParams(void *p, int a, int b, int c);
void AddDisplayChild(void *p, void *q);
void SetControlVisibility(void *p, int on);
}

#define FLD(p, off, T) (*(T *)((u8 *)(p) + (off)))

/* Sets up the instrument picker (MusicInstrumentPicker) with the scene's
 * sprite files: loads the two icon sheets, attaches the 40 widgets of the
 * melodic page and the 47 of the rhythm page to their layout tables and
 * numbers the group tabs, instrument, kit and drum buttons. */
extern "C" void SetUpInstrumentPicker(u8 *self, int a1, int a2, int a3, u16 a5)
{
    int i;
    s16 v;
    u8 *base;
    u8 *obj;

    SetRomDirectory(gMusicEditorFolder);
    InitCanvasSurface(self + 0xd8, 2, 2);
    for (i = 0; i < 14; i++)
        InitCanvasSurface(self + 0x150 + i * 0x28, 2, 2);
    LoadCanvasCharFileWithFormat(self + 0x100, str_GTSEOTone0_NCGR_P, 0, 1);
    LoadCanvasCharFileWithFormat(self + 0x128, str_GTSEOTone1_NCGR_P, 0, 1);

    v = (s16)(a5 - 0x41);
    base = self + 0x458;
    for (i = 0; i < 40; i++) {
        obj = base + i * 0x170;
        SetSpriteAnimParams(obj, a1, a2, a3);
        FLD(self + i * 0x170, 0x5c6, s16) = v;
        (*(VFn *)(*(u8 **)obj + 0x38))(obj, target_02208ad8 + i * 64, self);
        AddDisplayChild(self + 0x380, obj);
    }
    for (i = 1; i <= 6; i++) FLD(self + i * 0x170, 0x514, u8) = 6 - i;
    for (i = 10; i <= 17; i++) FLD(self + i * 0x170, 0x514, u8) = i - 10;
    for (i = 23; i <= 34; i++) FLD(self + i * 0x170, 0x514, u8) = SetUpInstrumentPicker_data_021fb130[i - 23];

    FLD(self, 0x3d8, u8 *) = self;
    FLD(self, 0x3dc, u32) = FLD(gNoteEditorCallbacks, 0x2b0, u32);
    FLD(self, 0x3e0, u32) = FLD(gNoteEditorCallbacks, 0x2b4, u32);
    FLD(self, 0xea8, u8) &= ~1;
    FLD(self, 0x3b38, u8) &= ~1;

    base = self + 0x3eb0;
    for (i = 0; i < 47; i++) {
        obj = base + i * 0x170;
        SetSpriteAnimParams(obj, a1, a2, a3);
        FLD(self + i * 0x170, 0x401e, s16) = v;
        (*(VFn *)(*(u8 **)obj + 0x38))(obj, target_022094d8 + i * 64, self);
        AddDisplayChild(self + 0x3dd8, obj);
    }
    for (i = 1; i <= 8; i++) FLD(self + i * 0x170, 0x3f6c, u8) = i - 1;
    for (i = 14; i <= 27; i++) FLD(self + i * 0x170, 0x3f6c, u8) = i - 14;
    for (i = 28; i <= 41; i++) {
        u16 *p = &FLD(base + i * 0x170, 0x164, u16);
        *p = (*p & ~0xc00) | 0xc00;
    }
    FLD(self, 0x7fa0, u8) &= ~1;
    AddDisplayChild(self, self + 0x380);
    AddDisplayChild(self, self + 0x3dd8);
    SetControlVisibility(self, 0);
}
