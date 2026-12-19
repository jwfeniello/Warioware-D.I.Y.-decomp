/* WarioWare D.I.Y., ARM946E-S. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressEditorOrderObject ov019_021f0d80_usa_global_method_raw
#define PlaceDisplayObject target_0200ef44
#define gSaveWriteRecord target_021cb850
#define SetSpriteAnimationIndex target_0200aa2c
#define PlaceDisplayObjectAt target_0200ef78
#define GetObjectName target_02030f94
#define CountActiveMicrogameObjects target_020313b4
#define gMicrogameEditorCallbacks target_0220b5e0
#define str_GTCEPri1_NSCR target_0220f344
#define PlaySoundEffect target_02005ba4
#define SetControlVisibility target_0200ea20
#define MoveMotionIntoPosition target_0200ee98
#define PositionObjectSelectionCursor target_021e9ab0
#define LoadEditorBackgrounds target_021f168c
#define DrawObjectLabelText target_021f17e0
#define ShowObjectInfoPanel target_02203568
#define PositionEditorPanel_02204278 target_02204278
#define gMicrogameEditorFolder target_0220f170
#define gBgLayers target_021a0ad0
/* NAMES END */
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef unsigned char u8;
typedef signed char s8;

struct Pad56_21f0d80 { int words[14]; };
struct SceneBase_21f0d80 { int base; void Handle(); };
struct SceneDerived_21f0d80 : Pad56_21f0d80, SceneBase_21f0d80 { void Handle(); };
typedef void (SceneDerived_21f0d80::*DerivedFn)();
typedef void (SceneBase_21f0d80::*BaseFn)();

struct Entry_21f0d80 {
    u8 pad_0[0xc8];
    u8 sub_c8[0xde - 0xc8];
    u8 order;
    u8 pad_df[0x164 - 0xdf];
    u16 low : 12;
    u16 mode : 4;
    u8 pad_166[0x170 - 0x166];
};

struct Arg_21f0d80 {
    u8 pad_0[0xbc];
    u8 selection;
};

struct Scene_21f0d80 {
    u8 pad_0[0x29d8];
    u8 sound_29d8[0x21828 - 0x29d8];
    Entry_21f0d80 a[15];
    Entry_21f0d80 current;
    u8 widget_22f28[0x40];
    u8 active : 1;
    u8 pad_22f69[0x232e0 - 0x22f69];
    Entry_21f0d80 b[15];
    Entry_21f0d80 c[15];
    Entry_21f0d80 d[15];
    u8 pad_27390[0x2b74d - 0x27390];
    s8 ids[0x2b768 - 0x2b74d];
    s32 selected;
    u8 pad_2b76c[0x2b814 - 0x2b76c];
    s32 selected2;
};

extern "C" void *GetObjectName(s32, s32);
extern "C" s32 CountActiveMicrogameObjects(s32);
extern "C" s32 gSaveWriteRecord;
extern "C" DerivedFn gMicrogameEditorCallbacks[];
extern "C" u8 str_GTCEPri1_NSCR[];
extern "C" void PlaySoundEffect(void *, s32);
extern "C" void SetSpriteAnimationIndex(void *, s32);
extern "C" void SetControlVisibility(void *, s32);
extern "C" void MoveMotionIntoPosition(void *);
extern "C" void PlaceDisplayObject(void *, s32, s32);
extern "C" void PlaceDisplayObjectAt(void *, void *);
extern "C" void PositionObjectSelectionCursor(Scene_21f0d80 *);
extern "C" void LoadEditorBackgrounds(Scene_21f0d80 *, s32);
extern "C" void DrawObjectLabelText(Scene_21f0d80 *, s32, Entry_21f0d80 *, void *, s32);
extern "C" void ShowObjectInfoPanel(Scene_21f0d80 *);
extern "C" void PositionEditorPanel_02204278(Scene_21f0d80 *, BaseFn);

struct Object_0220f170 {
    void method_0200136c();
};
extern "C" Object_0220f170 gMicrogameEditorFolder;
struct Object_021a0ad0 {
    void method_02009380(void *, s32, s32);
};
extern "C" Object_021a0ad0 gBgLayers;
struct Object_021a0b0c {
    void method_02009770(s32, s32, s32, s32, s32);
};
extern "C" Object_021a0b0c target_021a0b0c;

/* Press handler of an object's card in the layer order view: selects the
 * object, shows its name panel, brings its card and label to the front and
 * spreads the labels of the others around it. */
extern "C" void PressEditorOrderObject(Scene_21f0d80 *self, Arg_21f0d80 *arg)
{
    Entry_21f0d80 *e;
    s16 x;
    Entry_21f0d80 *c;
    s16 y;
    Entry_21f0d80 *b;
    s32 priority;
    Entry_21f0d80 *d;
    s32 sel;
    s32 found;
    s32 i;
    s32 id;
    s32 count;

    self->active = 1;
    SetControlVisibility(self->widget_22f28, 1);
    gMicrogameEditorFolder.method_0200136c();
    gBgLayers.method_02009380(str_GTCEPri1_NSCR, 0, 0);
    target_021a0b0c.method_02009770(3, 4, 0x1e1, 0x20, 5);
    PlaceDisplayObjectAt(&self->current, &self->a[self->selected]);
    sel = arg->selection;
    if (self->selected != sel) {
        self->selected = sel;
        self->selected2 = sel;
        ShowObjectInfoPanel(self);
        PositionEditorPanel_02204278(self, static_cast<BaseFn>(gMicrogameEditorCallbacks[173]));
    }
    MoveMotionIntoPosition(&self->a[self->selected]);
    count = CountActiveMicrogameObjects(gSaveWriteRecord);
    for (found = 0; found < count; found++) {
        if (self->selected == self->ids[found]) {
            break;
        }
    }
    for (i = 0; i < count; i++) {
        id = self->ids[i];
        if (i == found) {
            e = &self->a[id];
            e->order = 0;
            e->mode = 0;
            c = &self->c[id];
            SetSpriteAnimationIndex(c->sub_c8, 0xdb);
            c->order = 0;
            b = &self->b[id];
            d = &self->d[id];
            b->order = 0;
            d->mode = 0;
            d->order = 0;
            PlaceDisplayObjectAt(&self->current, e);
            self->current.order = 0;
        } else {
            e = &self->a[id];
            e->mode = 2;
            e->order = i + 1;
            c = &self->c[id];
            c->order = i + 1;
            b = &self->b[id];
            b->order = i + 1;
            d = &self->d[id];
            d->mode = 2;
            d->order = i + 1;
            SetSpriteAnimationIndex(c->sub_c8, 0xda);
        }
        x = i - found + 0x5d;
        y = 0x4a - (x - 0x5d + 1) * 14;
        PlaceDisplayObject(c, x, y);
        PlaceDisplayObject(b, x, y);
        PlaceDisplayObject(d, (s16)(x - 0x2e), y);
        if (i <= found) {
            priority = 0xe;
        } else {
            priority = 0xc;
        }
        DrawObjectLabelText(self, id, d, GetObjectName(gSaveWriteRecord, id), priority);
    }
    PositionObjectSelectionCursor(self);
    LoadEditorBackgrounds(self, 0);
    PlaySoundEffect(self->sound_29d8, 0xd4);
}
