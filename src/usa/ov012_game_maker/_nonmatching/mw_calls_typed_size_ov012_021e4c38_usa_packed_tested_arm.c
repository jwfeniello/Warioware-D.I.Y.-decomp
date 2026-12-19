/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenMakerImportAnimationChooser ov012_021e4c38_usa_packed_v0
#define SetControlVisibility target_0200ea20
#define gSaveWriteRecord target_021cb850
#define DrawMakerImportAnimationRow target_021e95a0
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define ConstructImageBuffer target_01ff81c4
#define DestructImageBuffer target_01ff81fc
#define InitCanvasSurface target_01ff82f0
#define FillCanvas target_01ff8398
#define CopyCanvasToVram target_01ff8724
#define FillTilemapRange target_02008e20
#define MoveDisplayObjectTo target_0200f084
#define SetEntryAnimation target_02011960
#define SetHelpText target_020176c4
#define DrawSpriteText_020376c4 target_020376c4
#define DrawPromptTextLayer target_02038ca0
#define RenderObjectThumbnail target_021e75e4
#define LayoutMakerAnimationPreviews target_021e896c
#define UpdateMakerImportAnimationsButton target_021e94fc
#define gMakerObject target_021a2c98
#define GetSpriteTileNumber target_0200aa84
#define GetObjectArtName target_02031018
#define GetObjectArtFrameCount target_02031458
#define gBgLayers target_021a0ad0
/* NAMES END */
#include "wwdiy/microgame_maker.h"
#include "wwdiy/save.h"
typedef int s32;

void ConstructImageBuffer(CanvasSurface *);
void DestructImageBuffer(CanvasSurface *);
void InitCanvasSurface(CanvasSurface *, s32 columns, s32 rows);
void FillCanvas(CanvasSurface *, s32 color);
void CopyCanvasToVram(CanvasSurface *, s32 target, s32 offset);
void FillTilemapRange(BgLayer *, s32);
void SetControlVisibility(void *, s32 visible);
void MoveDisplayObjectTo(MakerList *, s32 frames, s32, s32 x, s32 y);
void SetEntryAnimation(void *, s32, s32 animation);
void SetHelpText(SceneHelpText *, char *);
void DrawSpriteText_020376c4(s32 widget, s32 text, s32 color);
void DrawPromptTextLayer(MicrogameMaker *, CanvasSurface *, char *);
void RenderObjectThumbnail(MicrogameMaker *, u8 *game, CanvasSurface *, s32 object, s32 animation);
void LayoutMakerAnimationPreviews(MicrogameMaker *, s32 object, s32);
void UpdateMakerImportAnimationsButton(MicrogameMaker *);
void DrawMakerImportAnimationRow(MicrogameMaker *, s32 row);
extern u8 *gSaveWriteRecord;       /* MAKER_GAME_SYMBOL: here the other game */
extern u8 gMessageBank[];
extern s32 gMakerObject;
s32 GetSpriteTileNumber(s32 image);
char *GetMessageString(u8 *bank, s32 message);
s32 GetObjectArtName(u8 *game, s32 object, s32 animation);
s32 GetObjectArtFrameCount(u8 *game, s32 object, s32 animation);

#define PICTURE ((CanvasSurface *)&picture)
#define MAKER_WIDGET_SIZE 0x170
/* The address of importAnimationWidgets[group + animation] as an integer;
 * a member access compiles differently. */
#define WIDGET(group) (((animation + (group)) * MAKER_WIDGET_SIZE) + (s32) widgets)

/* Opens the animation chooser of an object import ("Which of these do you
 * want?"): the picture, the name and the frame count of each animation of
 * the object picked in the object picker (importWidgets[IMPORT_CURSOR].id),
 * hidden for an animation without frames, with its "Gimme"/"Nah" toggle and
 * art cost (DrawMakerImportAnimationRow). Puts the object picker away and
 * slides the chooser in next to the free capacity; the help line explains
 * the toggles.
 * Draft: not matching yet. */
void OpenMakerImportAnimationChooser(MicrogameMaker *scene) {
    /* Should be a CanvasSurface: then the stack frame has the retail size
     * (0x2C bytes) and only register choices still differ (34 words). Kept as
     * one word so that this draft compiles as before. */
    s32 picture;
    s32 frames;
    s32 button;
    s32 row;
    s32 animation;
    s32 exists;
    u8 object;
    u8 *widgets;

    MENU_CONTROL_BITS(MAKER_CONTROL(scene))->locked = 0;
    DrawPromptTextLayer(scene, &scene->promptImage, GetMessageString(gMessageBank, MAKER_MSG_PICK_ANIMATIONS));
    ConstructImageBuffer(PICTURE);
    InitCanvasSurface(PICTURE, 4, 4);
    FillCanvas(PICTURE, 0);
    object = scene->importWidgets[IMPORT_CURSOR].id;
    animation = 0;
    widgets = (u8 *)scene->importAnimationWidgets;
    do {
        frames = GetObjectArtFrameCount(gSaveWriteRecord, object, animation);
        exists = frames >= 1;
        if (exists != 0) {
            DrawSpriteText_020376c4(WIDGET(IMPORT_NAME), GetObjectArtName(gSaveWriteRecord, object, animation), 0xE);
            RenderObjectThumbnail(scene, gSaveWriteRecord, PICTURE, object, animation);
            CopyCanvasToVram(PICTURE, 0x18, GetSpriteTileNumber(WIDGET(IMPORT_PICTURE) + OFFSET_OF(MakerWidget, image)) << 7);
        }
        SetControlVisibility(WIDGET(0), exists);
        SetControlVisibility(WIDGET(IMPORT_PICTURE), exists);
        SetControlVisibility(WIDGET(IMPORT_NAME), exists);
        SetControlVisibility(WIDGET(IMPORT_LABEL), exists);
        button = (animation + IMPORT_FRAMES) * MAKER_WIDGET_SIZE;
        SetControlVisibility(widgets + button, exists);
        SetControlVisibility(WIDGET(IMPORT_TENS), exists);
        SetControlVisibility(WIDGET(IMPORT_ONES), exists);
        SetEntryAnimation(widgets + button, 0, frames);
        animation += 1;
    } while (animation < MAKER_ANIMATIONS);
    for (row = 0; row < MAKER_ANIMATIONS; row++) {
        DrawMakerImportAnimationRow(scene, row);
    }
    UpdateMakerImportAnimationsButton(scene);
    SetControlVisibility(&scene->importList, 0);
    SetControlVisibility(&scene->importAnimationList, 1);
    LayoutMakerAnimationPreviews(scene, gMakerObject, 1);
    MoveDisplayObjectTo(&scene->capacityList, 8, 0, 8, 4);
    FillTilemapRange(gBgLayers, 0);
    SetHelpText(MAKER_HELP_BAR(scene), GetMessageString(gMessageBank, MAKER_MSG_HELP_GIMME));
    DestructImageBuffer(PICTURE);
}
