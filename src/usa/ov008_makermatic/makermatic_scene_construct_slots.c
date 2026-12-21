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
int __cxa_vec_ctor();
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
    __cxa_vec_ctor(scene->thumbnails, MAKERMATIC_SLOTS, sizeof(CanvasSurface), ConstructImageBuffer, DestructImageBuffer);
    ConstructImageBuffer(&scene->messageImage);
    __cxa_vec_ctor(scene->comicPanels, MAKERMATIC_COMIC_PANELS, sizeof(CanvasSurface), ConstructImageBuffer, DestructImageBuffer);
    ConstructTilemap(&scene->canvasFrame);
    ConstructTilemap(&scene->windowFrames[0]);
    ConstructTilemap(&scene->windowFrames[1]);
    ConstructTilemap(&scene->windowFrames[2]);
    ConstructTilemap(&scene->backTilemap);
    ConstructSoundPlayer(scene->sounds[0]);
    ConstructSoundPlayer(scene->sounds[1]);
    ConstructSoundPlayer(scene->sounds[2]);
    ConstructDisplayContainerB(&scene->categoryList);
    __cxa_vec_ctor(scene->categories, MAKERMATIC_CATEGORY_SPRITES, sizeof(MakerMaticSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&scene->list23714);
    __cxa_vec_ctor(scene->slotButtons, MAKERMATIC_SLOT_BUTTONS, sizeof(MakerMaticSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&scene->slotButtonList);
    __cxa_vec_ctor(scene->slots, MAKERMATIC_SLOT_SPRITES, sizeof(MakerMaticSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&scene->slotList);
    __cxa_vec_ctor(scene->lengthSprites, MAKERMATIC_LENGTH_SPRITES, sizeof(MakerMaticSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&scene->lengthList);
    __cxa_vec_ctor(scene->shortMarks, MAKERMATIC_SHORT_MARKS, sizeof(MakerMaticSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&scene->shortList);
    __cxa_vec_ctor(scene->longMarks, MAKERMATIC_LONG_MARKS, sizeof(MakerMaticSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&scene->longList);
    __cxa_vec_ctor(scene->patternSprites, MAKERMATIC_PATTERN_SPRITES, sizeof(MakerMaticSprite), ConstructSpriteB, DestructSprite);
    ConstructDisplayContainerB(&scene->patternList);
    __cxa_vec_ctor(scene->comicSprites, MAKERMATIC_COMIC_SPRITES, sizeof(MakerMaticSprite), ConstructSpriteB, DestructSprite);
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
