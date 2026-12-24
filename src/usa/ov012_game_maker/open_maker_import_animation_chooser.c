#include "wwdiy/microgame_maker.h"
#include "wwdiy/save.h"

void ConstructImageBuffer(CanvasSurface *);
void DestructImageBuffer(CanvasSurface *);
void InitCanvasSurface(CanvasSurface *, int columns, int rows);
void FillCanvas(CanvasSurface *, int color);
void CopyCanvasToVram(CanvasSurface *, int target, int offset);
void FillTilemapRange(BgLayer *, int);
void SetControlVisibility(void *, int visible);
void MoveDisplayObjectTo(MakerList *, int x, int y, int frames, int);
void SetEntryAnimation(MakerWidget *, int state, int animation);
void SetHelpText(SceneHelpText *, char *);
void DrawSpriteText_020376c4(MakerWidget *, char *text, int color);
void DrawPromptTextLayer(MicrogameMaker *, CanvasSurface *, char *);
void RenderObjectThumbnail(MicrogameMaker *, unsigned char *game, CanvasSurface *, int object, int animation);
void LayoutMakerAnimationPreviews(MicrogameMaker *, int object, int);
void UpdateMakerImportAnimationsButton(MicrogameMaker *);
void DrawMakerImportAnimationRow(MicrogameMaker *, int row);
extern unsigned char *gSaveWriteRecord;       /* MAKER_GAME_SYMBOL: here the other game */
extern unsigned char gMessageBank[];
extern int gMakerObject;
int GetSpriteTileNumber(void *image);
char *GetMessageString(unsigned char *bank, int message);
char *GetObjectArtName(unsigned char *game, int object, int animation);
int GetObjectArtFrameCount(unsigned char *game, int object, int animation);

#pragma always_inline on
static inline int GetTileNumber(MakerWidget *widget) { return GetSpriteTileNumber(&widget->image); }

/* Opens the animation chooser of an object import ("Which of these do you
 * want?"): the picture, the name and the frame count of each animation of
 * the object picked in the object picker (importWidgets[IMPORT_CURSOR].id),
 * hidden for an animation without frames, with its "Gimme"/"Nah" toggle and
 * art cost (DrawMakerImportAnimationRow). Puts the object picker away and
 * slides the chooser in next to the free capacity; the help line explains
 * the toggles. */
void OpenMakerImportAnimationChooser(MicrogameMaker *scene) {
    CanvasSurface picture;
    int object;
        int animation;

    MENU_CONTROL_BITS(MAKER_CONTROL(scene))->locked = 0;
    DrawPromptTextLayer(scene, &scene->promptImage, GetMessageString(gMessageBank, MAKER_MSG_PICK_ANIMATIONS));
    ConstructImageBuffer(&picture);
    InitCanvasSurface(&picture, 4, 4);
    FillCanvas(&picture, 0);
    unsigned char **game = &gSaveWriteRecord;
    object = scene->importWidgets[IMPORT_CURSOR].id;
    for (animation = 0; animation < MAKER_ANIMATIONS; animation++) {
        int frames = GetObjectArtFrameCount(*game, object, animation);
        int exists = frames >= 1;
        if (exists) {
            DrawSpriteText_020376c4(&scene->importAnimationWidgets[IMPORT_NAME + animation], GetObjectArtName(*game, object, animation), 0xE);
            RenderObjectThumbnail(scene, *game, &picture, object, animation);
            CopyCanvasToVram(&picture, 0x18, GetTileNumber(&scene->importAnimationWidgets[IMPORT_PICTURE + animation]) << 7);
        }
        SetControlVisibility(&scene->importAnimationWidgets[IMPORT_TOGGLE + animation], exists);
        SetControlVisibility(&scene->importAnimationWidgets[IMPORT_PICTURE + animation], exists);
        SetControlVisibility(&scene->importAnimationWidgets[IMPORT_NAME + animation], exists);
        SetControlVisibility(&scene->importAnimationWidgets[IMPORT_LABEL + animation], exists);
        SetControlVisibility(&scene->importAnimationWidgets[IMPORT_FRAMES + animation], exists);
        SetControlVisibility(&scene->importAnimationWidgets[IMPORT_TENS + animation], exists);
        SetControlVisibility(&scene->importAnimationWidgets[IMPORT_ONES + animation], exists);
        SetEntryAnimation(&scene->importAnimationWidgets[IMPORT_FRAMES + animation], 0, frames);
    }
    for (int row = 0; row < MAKER_ANIMATIONS; row++)
        DrawMakerImportAnimationRow(scene, row);
    UpdateMakerImportAnimationsButton(scene);
    SetControlVisibility(&scene->importList, 0);
    SetControlVisibility(&scene->importAnimationList, 1);
    LayoutMakerAnimationPreviews(scene, gMakerObject, 1);
    MoveDisplayObjectTo(&scene->capacityList, 8, 0, 8, 4);
    FillTilemapRange(gBgLayers, 0);
    SetHelpText(MAKER_HELP_BAR(scene), GetMessageString(gMessageBank, MAKER_MSG_HELP_GIMME));
    DestructImageBuffer(&picture);
}
