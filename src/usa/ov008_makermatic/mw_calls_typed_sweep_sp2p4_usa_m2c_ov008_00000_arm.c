/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMakerMaticScene ov008_021de4e0_usa_m2c_sweep_sp2p4_byte
#define ShowMakerSlotScreen ov008_021e0e6c_usa_m2c_sweep_sp2p4_byte
#define EndMakerSlotCopy ov008_021e0f7c_usa_m2c_sweep_sp2p4_byte
#define SelectMakerSlot ov008_021e1748_usa_m2c_sweep_sp2p4_natural
#define ReturnFromMakerNameEntry ov008_021e209c_usa_m2c_sweep_sp2p4_natural
#define ConstructArrayElements target_020b5f70
#define ConstructDisplayContainerB target_0200feb4
#define ConstructSpriteB target_02011758
#define DestructSprite target_02012898
#define JumpObjectMotionToEnd target_0200e360
#define gSound target_020ca010
#define ConstructTilemap target_02008c18
#define SetControlVisibility target_0200ea20
#define ConstructImageBuffer target_01ff81c4
#define ConstructSoundPlayer target_02005b54
#define PlayMusicOnce target_02005f30
#define LoadScreenSoundGroup target_0200604c
#define LoadScreenTilemap target_02009380
#define GetMessageString target_0200c3cc
#define IsSaveFlag2Clear target_02039df4
#define gBgLayers target_021a0ad0
#define gMessageBank target_021a2760
#define DestructImageBuffer target_01ff81fc
#define JumpObjectMotionToMiddle target_0200e460
#define DrawPromptTextLayer target_02038ca0
#define ShowMakerGameThumbnail target_021e2d8c
#define UpdateMakerSlotButtons target_021e2f18
#define FocusMakerSlot target_021e3118
#define DrawMakerSlotContents target_021e3244
#define SetRomDirectory target_0200136c
#define ConstructTask target_0200138c
#define JumpObjectMotionToForwardEnd target_0200e4a4
#define SetMotionReverse target_0200ee2c
#define SetEntryAnimation target_02011960
#define ConstructDisplayFade target_02011f90
#define InitTileLayer target_0201683c
#define SetTileLayer target_02016854
#define QueueTileLayerUpload target_020168f8
#define SetHelpText target_020176c4
#define WriteSaveAndWait target_0202c25c
#define ConstructSceneBase target_02035084
#define ShowButtonStateAndPlaySound target_02037bd4
#define ConstructSavingWindow target_02039e10
#define ConstructKeyboard target_0203a888
#define SetUpMakerSlotScreen target_021e08e0
#define DrawMakerGameThumbnails target_021e2c6c
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
#define vtable_CStudio_021e5978 target_021e5978
#define vtable_CStudio target_021e59d8
#define vtable_CStudio_021e5a48 target_021e5a48
#define str_Menu_Studio target_021e63a4
#define str_StudioG0_NSCR_021e64e4 target_021e64e4
#define str_StudioR0_NSCR_021e64f4 target_021e64f4
#define str_StudioM_NSCR_021e6504 target_021e6504
/* NAMES END */
#include "wwdiy/makermatic.h"
#include "wwdiy/save.h"

/* The constructors are declared without prototypes: with prototypes the
 * calls of ConstructMakerMaticScene compile with other instruction scheduling. */
int ConstructImageBuffer();
int DestructImageBuffer();
void SetRomDirectory(const char *folder);
int ConstructTask();
int ConstructSoundPlayer();
void PlayMusicOnce(void *player, int sequence);
void LoadScreenSoundGroup(void *player, int file);
int ConstructTilemap();
void LoadScreenTilemap(void *layer, const char *name, int x, int y);
void JumpObjectMotionToEnd(void *control);
void JumpObjectMotionToMiddle(void *control);
void JumpObjectMotionToForwardEnd(void *control);
void SetControlVisibility(void *control, int visible);
void SetMotionReverse(void *control, int active);
int ConstructDisplayContainerB();
void SetEntryAnimation(void *sprite, int a, int animation);
int ConstructDisplayFade();
int InitTileLayer();
void SetTileLayer(void *preview, void *canvas, int mode, int b);
void QueueTileLayerUpload(void *preview);
void SetHelpText(void *text, const char *message);
void WriteSaveAndWait(void *manager);
int ConstructSceneBase();
void ShowButtonStateAndPlaySound(void *scene, void *button, int a, int b, int c);
void DrawPromptTextLayer(void *scene, CanvasSurface *image, const char *text);
int ConstructSavingWindow();
int ConstructKeyboard();
int ConstructArrayElements();
void SetUpMakerSlotScreen(MakerMatic *scene);
void DrawMakerGameThumbnails(MakerMatic *scene);
void ShowMakerGameThumbnail(MakerMatic *scene);
void UpdateMakerSlotButtons(MakerMatic *scene);
void FocusMakerSlot(MakerMatic *scene);
void DrawMakerSlotContents(MakerMatic *scene);
int ConstructSpriteB();
int DestructSprite();
const char *GetMessageString(void *bank, int message);
int IsSaveFlag2Clear(void);

extern unsigned char gSound[];   /* probably the menu music player */
extern BgLayer gBgLayers[8];
extern unsigned char gMessageBank[];
extern SaveManager gSaveManager;
extern SaveManagerHigh gSaveManagerHigh;
/* The vtables (see DestructRecordScene). */
extern unsigned char target_021e5710[];
extern unsigned char vtable_CStudio_021e5978[];
extern unsigned char vtable_CStudio[];
extern unsigned char vtable_CStudio_021e5a48[];
extern char str_Menu_Studio[];  /* "Menu/Studio" */
extern char str_StudioG0_NSCR_021e64e4[];  /* "StudioG0.NSCR" */
extern char str_StudioR0_NSCR_021e64f4[];  /* "StudioR0.NSCR" */
extern char str_StudioM_NSCR_021e6504[];  /* "StudioM.NSCR" */

#define MAKERMATIC_VIRTUAL_VTABLE(scene) \
    (*(void **)((unsigned char *)(scene) + MAKERMATIC_VIRTUAL_BASE))

/* Builds the scene: the virtual base, the base class, then the members in
 * layout order; the files are loaded later by InitNameEntryScene. */
void *ConstructMakerMaticScene(MakerMatic *scene) {
    ConstructTask((unsigned char *)scene + MAKERMATIC_VIRTUAL_BASE);
    ConstructSceneBase(scene, target_021e5710);
    scene->base.vtable = vtable_CStudio_021e5978;
    MAKERMATIC_VIRTUAL_VTABLE(scene) = vtable_CStudio_021e5a48;
    scene->base.control.vtable = vtable_CStudio;
    ConstructArrayElements(scene->thumbnails, MAKERMATIC_SLOTS, sizeof(CanvasSurface), ConstructImageBuffer, DestructImageBuffer);
    ConstructImageBuffer(&scene->messageImage);
    ConstructArrayElements(scene->comicPanels, MAKERMATIC_COMIC_PANELS, sizeof(CanvasSurface), ConstructImageBuffer, DestructImageBuffer);
    ConstructTilemap(&scene->canvasFrame);
    ConstructTilemap(&scene->windowFrames[0]);
    ConstructTilemap(&scene->windowFrames[1]);
    ConstructTilemap(&scene->windowFrames[2]);
    ConstructTilemap(&scene->backTilemap);
    ConstructSoundPlayer(scene->sounds[0]);
    ConstructSoundPlayer(scene->sounds[1]);
    ConstructSoundPlayer(scene->sounds[2]);
    ConstructDisplayContainerB(&scene->categoryList);
    ConstructArrayElements(scene->categories, MAKERMATIC_CATEGORY_SPRITES, sizeof(MakerMaticSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&scene->list23714);
    ConstructArrayElements(scene->slotButtons, MAKERMATIC_SLOT_BUTTONS, sizeof(MakerMaticSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&scene->slotButtonList);
    ConstructArrayElements(scene->slots, MAKERMATIC_SLOT_SPRITES, sizeof(MakerMaticSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&scene->slotList);
    ConstructArrayElements(scene->lengthSprites, MAKERMATIC_LENGTH_SPRITES, sizeof(MakerMaticSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&scene->lengthList);
    ConstructArrayElements(scene->shortMarks, MAKERMATIC_SHORT_MARKS, sizeof(MakerMaticSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&scene->shortList);
    ConstructArrayElements(scene->longMarks, MAKERMATIC_LONG_MARKS, sizeof(MakerMaticSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&scene->longList);
    ConstructArrayElements(scene->patternSprites, MAKERMATIC_PATTERN_SPRITES, sizeof(MakerMaticSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&scene->patternList);
    ConstructArrayElements(scene->comicSprites, MAKERMATIC_COMIC_SPRITES, sizeof(MakerMaticSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&scene->comicList);
    ConstructSavingWindow(&scene->promptSprite);
    ConstructDisplayFade(&scene->fade);
    InitTileLayer(&scene->preview);
    ConstructKeyboard(&scene->keyboard);
    scene->spriteFiles.files[0] = 0;
    scene->spriteFiles.files[1] = 0;
    scene->spriteFiles.cells = 0;
    scene->spriteFiles.animations = 0;
    scene->copySource = -1;
    return scene;
}

/* Runs when the fade into the slot screen ends (MAKERMATIC_CB_SHOW_SLOTS):
 * sets the slot screen up, starts the kind's music, and puts the screen's
 * moving controls at the end of their animations. */
void ShowMakerSlotScreen(MakerMatic *scene) {
    SetUpMakerSlotScreen(scene);
    switch (gMakerMaticKind) {
    case MAKERMATIC_KIND_GAME:
        LoadScreenSoundGroup(gSound, MAKERMATIC_MUSIC_SLOTS_FILE + MAKERMATIC_KIND_GAME);
        if (IsSaveFlag2Clear() != 0) {
            PlayMusicOnce(gSound, MAKERMATIC_MUSIC_SLOTS + MAKERMATIC_KIND_GAME);
        }
        break;
    case MAKERMATIC_KIND_RECORD:
        LoadScreenSoundGroup(gSound, MAKERMATIC_MUSIC_SLOTS_FILE + MAKERMATIC_KIND_RECORD);
        if (IsSaveFlag2Clear() != 0) {
            PlayMusicOnce(gSound, MAKERMATIC_MUSIC_SLOTS + MAKERMATIC_KIND_RECORD);
        }
        break;
    case MAKERMATIC_KIND_COMIC:
        LoadScreenSoundGroup(gSound, MAKERMATIC_MUSIC_SLOTS_FILE + MAKERMATIC_KIND_COMIC);
        if (IsSaveFlag2Clear() != 0) {
            PlayMusicOnce(gSound, MAKERMATIC_MUSIC_SLOTS + MAKERMATIC_KIND_COMIC);
        }
        break;
    }
    JumpObjectMotionToEnd(&scene->base.widgets[0]);
    JumpObjectMotionToEnd(&scene->slotButtons[MAKERMATIC_SLOT_BACK]);
    JumpObjectMotionToEnd(&scene->slotButtons[MAKERMATIC_SLOT_NEW]);
    JumpObjectMotionToEnd(&scene->slotButtons[MAKERMATIC_SLOT_EDIT]);
    JumpObjectMotionToEnd(&scene->slotButtons[MAKERMATIC_SLOT_DELETE]);
    JumpObjectMotionToEnd(&scene->slotButtons[MAKERMATIC_SLOT_COPY]);
    JumpObjectMotionToEnd(&scene->slotButtons[MAKERMATIC_SLOT_IMPORT]);
}

/* Ends copy mode (MAKERMATIC_CB_COPY_END, after a copy or its cancel):
 * unlocks input, saves if the save changed, shows the copy source slot
 * normally again and redraws the slot screen. */
void EndMakerSlotCopy(MakerMatic *scene) {
    scene->base.control.flags &= ~SCENE_CONTROL_LOCKED;
    if (gSaveManagerHigh.dirty != 0) {
        WriteSaveAndWait(&gSaveManager);
    }
    /* The slot is addressed from the array as bytes: scene->slots[copySource]
     * compiles differently. */
    SetEntryAnimation((void *)((scene->copySource * MAKERMATIC_SPRITE_SIZE) + (int)scene->slots), 0, 0);
    scene->copySource = -1;
    DrawMakerGameThumbnails(scene);
    ShowMakerGameThumbnail(scene);
    UpdateMakerSlotButtons(scene);
    FocusMakerSlot(scene);
    DrawMakerSlotContents(scene);
    DrawPromptTextLayer(scene, &scene->messageImage, GetMessageString(gMessageBank, gMakerMaticKind + MAKERMATIC_MSG_WHICH));
}

/* Press handler of the two slots: chooses the pressed slot, unless copy mode
 * is on or it is chosen already, and redraws the slot screen and the
 * game thumbnail. */
void SelectMakerSlot(MakerMatic *scene, MakerMaticSprite *slot) {
    if (scene->copySource != -1) {
        return;
    }
    if (gMakerMaticSlot == slot->id) {
        return;
    }
    ShowButtonStateAndPlaySound(scene, slot, 0, 0, 0);
    gMakerMaticSlot = (int)slot->id;
    ShowMakerGameThumbnail(scene);
    UpdateMakerSlotButtons(scene);
    FocusMakerSlot(scene);
    DrawMakerSlotContents(scene);
    SetTileLayer(&scene->preview, (void *)((gMakerMaticSlot * sizeof(CanvasSurface)) + (int)scene->thumbnails), MAKERMATIC_PREVIEW_MODE, 1);
    QueueTileLayerUpload(&scene->preview);
}

/* Runs when the name entry closes without a name
 * (MAKERMATIC_CB_NAME_CANCELLED): hides the keyboard and shows the slot
 * screen again with the kind's background and texts. */
void ReturnFromMakerNameEntry(MakerMatic *scene) {
    SetControlVisibility(&scene->keyboard, 0);
    SetRomDirectory(str_Menu_Studio);
    switch (gMakerMaticKind) {
    case MAKERMATIC_KIND_GAME:
        LoadScreenTilemap(gBgLayers, str_StudioG0_NSCR_021e64e4, 0, 0);
        break;
    case MAKERMATIC_KIND_RECORD:
        LoadScreenTilemap(gBgLayers, str_StudioR0_NSCR_021e64f4, 0, 0);
        break;
    case MAKERMATIC_KIND_COMIC:
        LoadScreenTilemap(gBgLayers, str_StudioM_NSCR_021e6504, 0, 0);
        break;
    }
    SetControlVisibility(&scene->slotList, 1);
    SetMotionReverse(&scene->slotButtons[MAKERMATIC_SLOT_BACK], 1);
    JumpObjectMotionToMiddle(&scene->slotButtons[MAKERMATIC_SLOT_BACK]);
    SetControlVisibility(&scene->slotButtons[MAKERMATIC_SLOT_NEW], 1);
    SetControlVisibility(&scene->slotButtons[MAKERMATIC_SLOT_EDIT], 1);
    JumpObjectMotionToForwardEnd(&scene->slotButtons[MAKERMATIC_SLOT_NEW]);
    scene->slotButtons[MAKERMATIC_SLOT_NEW].active = 1;
    JumpObjectMotionToMiddle(&scene->slotButtons[MAKERMATIC_SLOT_NEW]);
    DrawPromptTextLayer(scene, &scene->messageImage, GetMessageString(gMessageBank, gMakerMaticKind + MAKERMATIC_MSG_WHICH));
    SetHelpText(scene->base.helpText, GetMessageString(gMessageBank, gMakerMaticKind + MAKERMATIC_HELP_SLOTS));
}
