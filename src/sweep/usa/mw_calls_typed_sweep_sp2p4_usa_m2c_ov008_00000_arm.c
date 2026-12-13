/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ConstructMakerMaticScene ov008_021de4e0_usa_m2c_sweep_sp2p4_byte
#define ShowMakerSlotScreen ov008_021e0e6c_usa_m2c_sweep_sp2p4_byte
#define EndMakerSlotCopy ov008_021e0f7c_usa_m2c_sweep_sp2p4_byte
#define SelectMakerSlot ov008_021e1748_usa_m2c_sweep_sp2p4_natural
#define ReturnFromMakerNameEntry ov008_021e209c_usa_m2c_sweep_sp2p4_natural
#define ConstructArrayElements target_020b5f70
#define ConstructMenuControlBaseB target_0200feb4
#define ConstructWidgetList_02011758 target_02011758
#define DestructWidget_02012898 target_02012898
#define SeekControlAnimationToEnd target_0200e360
#define ConstructTilemap target_02008c18
#define SetControlVisibility target_0200ea20
#define ConstructImageBuffer target_01ff81c4
#define InitSoundHandle target_02005b54
#define StartScreenFadeOnce target_02005f30
#define CheckFileExistsWhenIdle target_0200604c
#define LoadScreenTilemap target_02009380
#define GetMessageString target_0200c3cc
#define IsStorageFlag2Clear target_02039df4
#define gBgLayers target_021a0ad0
#define gMessageBank target_021a2760
#define DestructImageBuffer target_01ff81fc
#define ResetAnimationIfActive target_0200e460
#define DrawEditorPromptBackground target_02038ca0
#define ShowMakerGameThumbnail target_021e2d8c
#define UpdateMakerSlotButtons target_021e2f18
#define FocusMakerSlot target_021e3118
#define DrawMakerSlotContents target_021e3244
#define LoadTwoResources target_0200136c
#define ConstructResourceHandle target_0200138c
#define CloseControlIfOpen target_0200e4a4
#define SetAnimationActive target_0200ee2c
#define SetEntryAnimation target_02011960
#define ConstructListControl target_02011f90
#define InitWidgetArray target_0201683c
#define InitPreviewDescriptor target_02016854
#define GetSpriteTileOffsetForEngine target_020168f8
#define SetModeIfChanged target_020176c4
#define CommitSaveWithWorkerSync target_0202c25c
#define ConstructSceneBase target_02035084
#define ActivateButtonAndPlaySound target_02037bd4
#define ConstructPromptSprite target_02039e10
#define ConstructKeyboard target_0203a888
#define SetUpMakerSlotScreen target_021e08e0
#define DrawMakerGameThumbnails target_021e2c6c
#define gSaveManager target_021a2d24
#define gSaveManagerHigh target_021cad24
/* NAMES END */
#include "wwdiy/makermatic.h"
#include "wwdiy/save.h"

/* The constructors are declared without prototypes: with prototypes the
 * calls of ConstructMakerMaticScene compile with other instruction scheduling. */
int ConstructImageBuffer();
int DestructImageBuffer();
void LoadTwoResources(const char *folder);
int ConstructResourceHandle();
int InitSoundHandle();
void StartScreenFadeOnce(void *player, int sequence);
void CheckFileExistsWhenIdle(void *player, int file);
int ConstructTilemap();
void LoadScreenTilemap(void *layer, const char *name, int x, int y);
void SeekControlAnimationToEnd(void *control);
void ResetAnimationIfActive(void *control);
void CloseControlIfOpen(void *control);
void SetControlVisibility(void *control, int visible);
void SetAnimationActive(void *control, int active);
int ConstructMenuControlBaseB();
void SetEntryAnimation(void *sprite, int a, int animation);
int ConstructListControl();
int InitWidgetArray();
void InitPreviewDescriptor(void *preview, void *canvas, int mode, int b);
void GetSpriteTileOffsetForEngine(void *preview);
void SetModeIfChanged(void *text, const char *message);
void CommitSaveWithWorkerSync(void *manager);
int ConstructSceneBase();
void ActivateButtonAndPlaySound(void *scene, void *button, int a, int b, int c);
void DrawEditorPromptBackground(void *scene, CanvasSurface *image, const char *text);
int ConstructPromptSprite();
int ConstructKeyboard();
int ConstructArrayElements();
void SetUpMakerSlotScreen(MakerMatic *scene);
void DrawMakerGameThumbnails(MakerMatic *scene);
void ShowMakerGameThumbnail(MakerMatic *scene);
void UpdateMakerSlotButtons(MakerMatic *scene);
void FocusMakerSlot(MakerMatic *scene);
void DrawMakerSlotContents(MakerMatic *scene);
int ConstructWidgetList_02011758();
int DestructWidget_02012898();
const char *GetMessageString(void *bank, int message);
int IsStorageFlag2Clear(void);

extern unsigned char target_020ca010[];   /* probably the menu music player */
extern BgLayer gBgLayers[8];
extern unsigned char gMessageBank[];
extern SaveManager gSaveManager;
extern SaveManagerHigh gSaveManagerHigh;
/* The vtables (see DestructRecordScene). */
extern unsigned char target_021e5710[];
extern unsigned char target_021e5978[];
extern unsigned char target_021e59d8[];
extern unsigned char target_021e5a48[];
extern char target_021e63a4[];  /* "Menu/Studio" */
extern char target_021e64e4[];  /* "StudioG0.NSCR" */
extern char target_021e64f4[];  /* "StudioR0.NSCR" */
extern char target_021e6504[];  /* "StudioM.NSCR" */

#define MAKERMATIC_VIRTUAL_VTABLE(scene) \
    (*(void **)((unsigned char *)(scene) + MAKERMATIC_VIRTUAL_BASE))

/* Builds the scene: the virtual base, the base class, then the members in
 * layout order; the files are loaded later by InitNameEntryScene. */
void *ConstructMakerMaticScene(MakerMatic *scene) {
    ConstructResourceHandle((unsigned char *)scene + MAKERMATIC_VIRTUAL_BASE);
    ConstructSceneBase(scene, target_021e5710);
    scene->base.vtable = target_021e5978;
    MAKERMATIC_VIRTUAL_VTABLE(scene) = target_021e5a48;
    scene->base.control.vtable = target_021e59d8;
    ConstructArrayElements(scene->thumbnails, MAKERMATIC_SLOTS, sizeof(CanvasSurface), ConstructImageBuffer, DestructImageBuffer);
    ConstructImageBuffer(&scene->messageImage);
    ConstructArrayElements(scene->comicPanels, MAKERMATIC_COMIC_PANELS, sizeof(CanvasSurface), ConstructImageBuffer, DestructImageBuffer);
    ConstructTilemap(&scene->canvasFrame);
    ConstructTilemap(&scene->windowFrames[0]);
    ConstructTilemap(&scene->windowFrames[1]);
    ConstructTilemap(&scene->windowFrames[2]);
    ConstructTilemap(&scene->backTilemap);
    InitSoundHandle(scene->sounds[0]);
    InitSoundHandle(scene->sounds[1]);
    InitSoundHandle(scene->sounds[2]);
    ConstructMenuControlBaseB(&scene->categoryList);
    ConstructArrayElements(scene->categories, MAKERMATIC_CATEGORY_SPRITES, sizeof(MakerMaticSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->list23714);
    ConstructArrayElements(scene->slotButtons, MAKERMATIC_SLOT_BUTTONS, sizeof(MakerMaticSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->slotButtonList);
    ConstructArrayElements(scene->slots, MAKERMATIC_SLOT_SPRITES, sizeof(MakerMaticSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->slotList);
    ConstructArrayElements(scene->lengthSprites, MAKERMATIC_LENGTH_SPRITES, sizeof(MakerMaticSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->lengthList);
    ConstructArrayElements(scene->shortMarks, MAKERMATIC_SHORT_MARKS, sizeof(MakerMaticSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->shortList);
    ConstructArrayElements(scene->longMarks, MAKERMATIC_LONG_MARKS, sizeof(MakerMaticSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->longList);
    ConstructArrayElements(scene->patternSprites, MAKERMATIC_PATTERN_SPRITES, sizeof(MakerMaticSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->patternList);
    ConstructArrayElements(scene->comicSprites, MAKERMATIC_COMIC_SPRITES, sizeof(MakerMaticSprite), ConstructWidgetList_02011758, DestructWidget_02012898);
    ConstructMenuControlBaseB(&scene->comicList);
    ConstructPromptSprite(&scene->promptSprite);
    ConstructListControl(&scene->fade);
    InitWidgetArray(&scene->preview);
    ConstructKeyboard(&scene->keyboard);
    scene->spriteFiles.files[0] = 0;
    scene->spriteFiles.files[1] = 0;
    scene->spriteFiles.palette = 0;
    scene->spriteFiles.characters = 0;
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
        CheckFileExistsWhenIdle(target_020ca010, MAKERMATIC_MUSIC_SLOTS_FILE + MAKERMATIC_KIND_GAME);
        if (IsStorageFlag2Clear() != 0) {
            StartScreenFadeOnce(target_020ca010, MAKERMATIC_MUSIC_SLOTS + MAKERMATIC_KIND_GAME);
        }
        break;
    case MAKERMATIC_KIND_RECORD:
        CheckFileExistsWhenIdle(target_020ca010, MAKERMATIC_MUSIC_SLOTS_FILE + MAKERMATIC_KIND_RECORD);
        if (IsStorageFlag2Clear() != 0) {
            StartScreenFadeOnce(target_020ca010, MAKERMATIC_MUSIC_SLOTS + MAKERMATIC_KIND_RECORD);
        }
        break;
    case MAKERMATIC_KIND_COMIC:
        CheckFileExistsWhenIdle(target_020ca010, MAKERMATIC_MUSIC_SLOTS_FILE + MAKERMATIC_KIND_COMIC);
        if (IsStorageFlag2Clear() != 0) {
            StartScreenFadeOnce(target_020ca010, MAKERMATIC_MUSIC_SLOTS + MAKERMATIC_KIND_COMIC);
        }
        break;
    }
    SeekControlAnimationToEnd(&scene->base.widgets[0]);
    SeekControlAnimationToEnd(&scene->slotButtons[MAKERMATIC_SLOT_BACK]);
    SeekControlAnimationToEnd(&scene->slotButtons[MAKERMATIC_SLOT_NEW]);
    SeekControlAnimationToEnd(&scene->slotButtons[MAKERMATIC_SLOT_EDIT]);
    SeekControlAnimationToEnd(&scene->slotButtons[MAKERMATIC_SLOT_DELETE]);
    SeekControlAnimationToEnd(&scene->slotButtons[MAKERMATIC_SLOT_COPY]);
    SeekControlAnimationToEnd(&scene->slotButtons[MAKERMATIC_SLOT_IMPORT]);
}

/* Ends copy mode (MAKERMATIC_CB_COPY_END, after a copy or its cancel):
 * unlocks input, saves if the save changed, shows the copy source slot
 * normally again and redraws the slot screen. */
void EndMakerSlotCopy(MakerMatic *scene) {
    scene->base.control.flags &= ~SCENE_CONTROL_LOCKED;
    if (gSaveManagerHigh.dirty != 0) {
        CommitSaveWithWorkerSync(&gSaveManager);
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
    DrawEditorPromptBackground(scene, &scene->messageImage, GetMessageString(gMessageBank, gMakerMaticKind + MAKERMATIC_MSG_WHICH));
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
    ActivateButtonAndPlaySound(scene, slot, 0, 0, 0);
    gMakerMaticSlot = (int)slot->id;
    ShowMakerGameThumbnail(scene);
    UpdateMakerSlotButtons(scene);
    FocusMakerSlot(scene);
    DrawMakerSlotContents(scene);
    InitPreviewDescriptor(&scene->preview, (void *)((gMakerMaticSlot * sizeof(CanvasSurface)) + (int)scene->thumbnails), MAKERMATIC_PREVIEW_MODE, 1);
    GetSpriteTileOffsetForEngine(&scene->preview);
}

/* Runs when the name entry closes without a name
 * (MAKERMATIC_CB_NAME_CANCELLED): hides the keyboard and shows the slot
 * screen again with the kind's background and texts. */
void ReturnFromMakerNameEntry(MakerMatic *scene) {
    SetControlVisibility(&scene->keyboard, 0);
    LoadTwoResources(target_021e63a4);
    switch (gMakerMaticKind) {
    case MAKERMATIC_KIND_GAME:
        LoadScreenTilemap(gBgLayers, target_021e64e4, 0, 0);
        break;
    case MAKERMATIC_KIND_RECORD:
        LoadScreenTilemap(gBgLayers, target_021e64f4, 0, 0);
        break;
    case MAKERMATIC_KIND_COMIC:
        LoadScreenTilemap(gBgLayers, target_021e6504, 0, 0);
        break;
    }
    SetControlVisibility(&scene->slotList, 1);
    SetAnimationActive(&scene->slotButtons[MAKERMATIC_SLOT_BACK], 1);
    ResetAnimationIfActive(&scene->slotButtons[MAKERMATIC_SLOT_BACK]);
    SetControlVisibility(&scene->slotButtons[MAKERMATIC_SLOT_NEW], 1);
    SetControlVisibility(&scene->slotButtons[MAKERMATIC_SLOT_EDIT], 1);
    CloseControlIfOpen(&scene->slotButtons[MAKERMATIC_SLOT_NEW]);
    scene->slotButtons[MAKERMATIC_SLOT_NEW].active = 1;
    ResetAnimationIfActive(&scene->slotButtons[MAKERMATIC_SLOT_NEW]);
    DrawEditorPromptBackground(scene, &scene->messageImage, GetMessageString(gMessageBank, gMakerMaticKind + MAKERMATIC_MSG_WHICH));
    SetModeIfChanged(scene->base.helpText, GetMessageString(gMessageBank, gMakerMaticKind + MAKERMATIC_HELP_SLOTS));
}
