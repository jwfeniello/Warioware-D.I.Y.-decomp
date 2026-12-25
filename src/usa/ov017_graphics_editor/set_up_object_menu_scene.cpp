#include "wwdiy/graphics_editor.h"
#include "wwdiy/menu_ui.h"
#include "wwdiy/save_access.h"
#include "wwdiy/scene.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* The scene as the receiver of its callbacks: its control base, at 0x38. The
 * conversion to it tests for null. */
struct SceneHead {
  u8 pad[0x38];
};
struct SceneControlBase {
  u8 entry;
};
struct ObjectMenuScene : SceneHead, SceneControlBase {};
typedef void (SceneControlBase::*ControlStep)();
typedef void (ObjectMenuScene::*ObjectMenuStep)();
#define RECEIVER(menu) static_cast<SceneControlBase *>((ObjectMenuScene *)(menu))
#define MENU_STEP(index) static_cast<ControlStep>(((ObjectMenuStep *)gObjectMenuCallbacks)[index])
/* The empty callback. */
#define NO_STEP (*(ControlStep *)&gNoCallback)
#define SET_STEP(field, index) (*(ControlStep *)&(field) = MENU_STEP(index))

/* The entries of gObjectMenuCallbacks that the set-up installs. */
enum ObjectMenuCallback {
  MENU_CB_SCRIPT_2E0 = 89,     /* LeaveGraphicsObjectMenu */
  MENU_CB_UPDATE_PLAYER = 90,  /* UpdateAnimationPlayer */
  MENU_CB_DRAG_CURSOR_2 = 91,  /* DragFrameResizeCursor */
  MENU_CB_DRAG_CURSOR = 92,    /* DragFrameResizeCursor */
  MENU_CB_DROP_CURSOR = 93,    /* StopAndPlaySoundIfFlagged */
};

struct LowestBit {
  u8 on : 1, rest : 7;
};

/* The first virtual functions of the sprites. */
struct SpriteVirtuals {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void slot8();
  virtual void slot9();
  virtual void slot10();
  virtual void slot11();
  virtual void slot12();
  virtual void slot13();
  /* Applies a row of a layout table. */
  virtual void attach(const void *layout, void *receiver);
};
#define ATTACH(sprite, layout) ((SpriteVirtuals *)(sprite))->attach(layout, RECEIVER(menu))
/* The first virtual functions of the scenes. */
struct SceneVirtuals {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void slot8();
  virtual void slot9();
  virtual void slot10();
  virtual void slot11();
  virtual void slot12();
  virtual void slot13();
  virtual void slot14();
  virtual void slot15();
  virtual void showOverlayControl(); /* ShowEditorOverlayControl: slides the mode icon in */
};

/* The members graphics_editor.h keeps as bytes, and the base class. */
#define SCENE(menu) ((SceneBase *)(menu))
#define SCRIPT(menu) ((EventProc *)(menu)->promptSprite)
#define MASK(menu) ((MenuMask *)(menu)->textWidget)
#define FADE(menu) ((MenuList *)(menu)->fadeControl)
#define KEYBOARD(menu) ((Keyboard *)&(menu)->nameEditor)

/* The sprite resources: cells and animations. */
#define SPRITES menu->spriteParams[0], menu->spriteParams[1]

extern "C" {
void ReleaseObjectMenuResources(GraphicsObjectMenu *);
void InitializeScenePromptControls(GraphicsObjectMenu *);
void SetTilemapFormatAndSize(BgLayer *, int, int);
void FreeHeapLocked(void *);
void SetSlideInFromRight(void *, int distance);
void LoadKeyboard(Keyboard *, int, int, int, int);
void StartSceneHelpText(GraphicsObjectMenu *, const char *text);
u8 *GetGameBackground(u8 *game);
u8 *GetObjectName(u8 *game, int object);
void WritePackedTileRegion(GraphicsSurface *, u8 *packed);
void InitCanvasSurface(GraphicsSurface *, int width, int height);
void SetTileLayer(GraphicsTileLayer *, GraphicsSurface *, int target, int palette);
void DrawWorkCreationTitle(GraphicsWidget *label);
void ShowObjectNameLabel(GraphicsObjectMenu *);
void HideLockedArtButtons(GraphicsObjectMenu *);
void ResetKeyboardResult(Keyboard *);
void SetKeyboardOriginalText(Keyboard *, const u8 *text);
void SetUpObjectNameEditor(GraphicsObjectMenu *);
void OpenObjectFrameEditor(GraphicsObjectMenu *);
void UpdateObjectMenuButtons(GraphicsObjectMenu *);
void JumpObjectMotionToStart(void *);
void HideHelpTextLayer(GraphicsObjectMenu *);
void PlayMotionWithCallback(void *, int, ControlStep done);
void ResetScreenSettings(ScreenSettings *);
void ApplyDisplaySettings(ScreenSettings *);
void SetRomDirectory(void *path);
void LoadMessageBank(void *bank, int index);
void *GetMessageString(void *bank, int message);
void LoadCharacterGraphicsFile(int target, void *path, int offset, int compressed);
void LoadObjCharFile(int target, void *path, int offset, int compressed);
void LoadPaletteFileForTarget(PaletteBuffer *, int target, void *path, int);
void FillTilemapRange(BgLayer *, int);
void LoadScreenTilemap(void *map, void *path, int, int);
u32 LoadCellBankFile(void *cells, void *path, int offset);
u32 LoadAnimationBankFile(void *animations, void *path, int offset);
void ClearVramTile(int target, int tile);
int AddDisplayChild(void *parent, void *child);
void SetControlVisibility(void *control, int visible);
void SetSpriteAnimationIndex(void *image, short animation);
void SetSpriteAnimParams(void *sprite, int cells, int animations, int);
void SetEntryAnimation(GraphicsWidget *, int animation, int frame);
void AttachSpriteWidgetToVector(void *list, GraphicsWidget *, void *layout, int count, void *receiver,
                                int cells, int animations, int);
void SetSlideInFromBottom(void *, int distance);
void SetSlideInFromLeft(void *, int distance);
void SetDiagonalSlideOutMotion(void *, int distance);
void JumpObjectMotionToEnd(void *);
void ClearMotion(void *motion);
void PushShownMotionKeyframe(void *motion, int time, int animation, int x, int y, int curve);
int ResumeTutorialScript(EventProc *);
void SetUpSceneBalloon(GraphicsObjectMenu *);
void HideMask(MenuMask *);
void SetUpEventProcSprite(EventProc *, int cells, int animations, int, int animation);
void StartDisplayFade(void *fade, int mode, int frames, int, int);
int strcmp(const void *, const void *);
void LoadScreenSoundGroup(void *sound, int group);
int IsSaveFlag2ClearOrEditLocked(void);
void PlayMusicOnce(void *sound, int sequence);
void LoadCanvasCharFileWithFormat(GraphicsSurface *, void *path, int offset, int compressed);

extern u8 gObjectMenuDirectory[], str_GTOECanvas_NSCR[], str_GTOEB_NCLR[], str_GTOEO_NCLR[], str_GTOEB_NCGR_P[],
    str_GTOEO_NCGR_P[], str_GTOE_NCER_P[], str_GTOE_NANR_P[], str_Menu_Misc_02206d10[],
    str_MBaseBWindow0_NCGR_02206d1c[], str_MBaseOCanvasBg_NCGR_P_02206d30[], str_MBaseWindow0_NSCR_02206d48[],
    str_MBaseWindow1_NSCR_02206d5c[], str_MBaseWindow2_NSCR_02206d70[], str_MBasePoint0_NSCR_02206d84[],
    str_MBasePoint1_NSCR_02206d98[];
/* The layout tables of the scene's widgets. */
extern u8 gMenuButtonLayouts[], gAnimationWidgetLayouts[], gObjectWidgetLayouts[], gSizePickerLayouts[],
    gResizeWidgetLayouts[], gObjectSlideLayouts[], gModeIconLayout[], gSourceNameLayouts[], gFramePanelLayouts[],
    gCostWidgetLayouts[], gDigitLayouts[], gSizeIconLayout[], gObjectMenuBalloonLayout[];
extern u8 gMessageBank[], gSound[];
extern int gEditLock, gGraphicsMenuObject, gGraphicsObjectExisted;
extern BgLayer gSubBg3;
extern SceneCallback gObjectMenuCallbacks[], gNoCallback;
}

/* A word of a screen's settings that wwdiy/scene.h does not name. */
#define SCREEN_WORD(screen, offset) (*(int *)((u8 *)&gScreens[screen] + (offset)))

/* These helpers have to be inlined for the code to match. */
#pragma always_inline on
static inline void SetPriority(GraphicsWidget *widget, int priority) {
  widget->imagePriority = priority;
}

static inline void SetBit0(u8 *flags, int on) {
  ((LowestBit *)flags)->on = on;
}

static inline void SetAnimation(GraphicsWidget *widget, int animation) {
  SetSpriteAnimationIndex(widget->image, animation);
}

/* The title of a creation, ended at its full length. */
static inline u8 *TitleOf(u8 *record) {
  record[0x34] = 0;
  return record + 0x1C;
}

/* ov017 0x021F76DC: sets up the object screen: loads its messages, graphics and
 * backgrounds, builds the sprites of its panels and shows the object with the
 * animation chosen last, or the name screen for a new object. */
extern "C" void SetUpObjectMenuScene(GraphicsObjectMenu *menu) {
  ReleaseObjectMenuResources(menu);
  InitializeScenePromptControls(menu);
  LoadMessageBank(gMessageBank, 0x10);
  LoadMessageBank(gMessageBank, 0x11);
  LoadMessageBank(gMessageBank, 0x0E);
  LoadMessageBank(gMessageBank, 0x0F);
  ResetScreenSettings(gScreens);
  SCREEN_WORD(SCREEN_SUB, 0x08) = 0;
  gScreens[SCREEN_SUB].layers = 0x1B;
  SCREEN_WORD(SCREEN_SUB, 0x68) = 1;
  SCREEN_WORD(SCREEN_SUB, 0x24) = 1;
  gScreens[SCREEN_SUB].bg1CharBase = 4;
  gScreens[SCREEN_SUB].bg3CharBase = 5;
  if (gEditLock == 1)
    gScreens[SCREEN_SUB].layers &= ~2;
  ApplyDisplaySettings(gScreens);
  /* Graphics, palettes and the sprite sets. */
  SetRomDirectory(gObjectMenuDirectory);
  SetTilemapFormatAndSize(&gMainBg2, 1, 0);
  LoadScreenTilemap(&menu->tilemaps[5], str_GTOECanvas_NSCR, 0, 0);
  LoadPaletteFileForTarget(gPalettes, 0x34, str_GTOEB_NCLR, 0);
  LoadPaletteFileForTarget(gPalettes, 0x38, str_GTOEO_NCLR, 0);
  LoadCharacterGraphicsFile(0x34, str_GTOEB_NCGR_P, 0, 1);
  LoadObjCharFile(0x30, str_GTOEO_NCGR_P, 0, 1);
  gBgLayers[0].visible = 1;
  gBgLayers[1].visible = 1;
  gBgLayers[2].visible = 1;
  gBgLayers[3].visible = 1;
  gBgLayers[4].visible = 1;
  gBgLayers[5].visible = 1;
  gBgLayers[6].visible = 1;
  gBgLayers[7].visible = 1;
  FillTilemapRange(&gMainBg1, 0);
  FillTilemapRange(&gMainBg2, 0);
  FillTilemapRange(&gMainBg3, 0);
  FillTilemapRange(&gSubBg0, 0);
  FillTilemapRange(&gSubBg1, 0);
  FillTilemapRange(&gSubBg2, 0);
  FillTilemapRange(&gSubBg3, 0);
  if (menu->heap24C8 != 0) {
    FreeHeapLocked(menu->heap24C8);
    menu->heap24C8 = 0;
  }
  if (menu->heap24CC != 0) {
    FreeHeapLocked(menu->heap24CC);
    menu->heap24CC = 0;
  }
  menu->heap24C8 = (void *)LoadCellBankFile(&menu->spriteParams[0], str_GTOE_NCER_P, 1);
  menu->heap24CC = (void *)LoadAnimationBankFile(&menu->spriteParams[1], str_GTOE_NANR_P, 1);
  SetRomDirectory(str_Menu_Misc_02206d10);
  LoadCanvasCharFileWithFormat(&menu->promptImage, str_MBaseBWindow0_NCGR_02206d1c, 0, 0);
  LoadCanvasCharFileWithFormat(&menu->images25A0[0], str_MBaseOCanvasBg_NCGR_P_02206d30, 0, 1);
  LoadScreenTilemap(&menu->tilemaps[0], str_MBaseWindow0_NSCR_02206d48, 0, 0);
  LoadScreenTilemap(&menu->tilemaps[1], str_MBaseWindow1_NSCR_02206d5c, 0, 0);
  LoadScreenTilemap(&menu->tilemaps[2], str_MBaseWindow2_NSCR_02206d70, 0, 0);
  LoadScreenTilemap(&menu->tilemaps[3], str_MBasePoint0_NSCR_02206d84, 0, 0);
  LoadScreenTilemap(&menu->tilemaps[4], str_MBasePoint1_NSCR_02206d98, 0, 0);
  ClearVramTile(0x25, 0);

  AttachSpriteWidgetToVector(&menu->menuList, menu->menuButtons, gMenuButtonLayouts, 10, RECEIVER(menu),
                             SPRITES, 0);
  AttachSpriteWidgetToVector(&menu->animationList, menu->animationWidgets, gAnimationWidgetLayouts, 34,
                             RECEIVER(menu), SPRITES, 0);
  AttachSpriteWidgetToVector(&menu->objectList, menu->objectWidgets, gObjectWidgetLayouts, 16,
                             RECEIVER(menu), SPRITES, 0);
  AttachSpriteWidgetToVector(&menu->sizePickerList, menu->sizePickerWidgets, gSizePickerLayouts, 7,
                             RECEIVER(menu), SPRITES, 0);
  AttachSpriteWidgetToVector(&menu->resizePanel, menu->resizeWidgets, gResizeWidgetLayouts, 3,
                             RECEIVER(menu), SPRITES, 0);
  AttachSpriteWidgetToVector(&menu->slidePanel, menu->slideWidgets, gObjectSlideLayouts, 6, RECEIVER(menu),
                             SPRITES, 0);
  AttachSpriteWidgetToVector(&menu->modeIconList, &menu->modeIcon, gModeIconLayout, 1, RECEIVER(menu),
                             SPRITES, 0);
  AttachSpriteWidgetToVector(&menu->sourceNameList, menu->sourceNameWidgets, gSourceNameLayouts, 2,
                             RECEIVER(menu), SPRITES, 0);
  AttachSpriteWidgetToVector(&menu->framePanel, menu->framePanelWidgets, gFramePanelLayouts, 2,
                             RECEIVER(menu), SPRITES, 0);
  AttachSpriteWidgetToVector(&menu->costList, menu->costWidgets, gCostWidgetLayouts, 4, RECEIVER(menu),
                             SPRITES, 0);
  AttachSpriteWidgetToVector(&menu->digitList, menu->digits, gDigitLayouts, 4, RECEIVER(menu), SPRITES, 0);
  AttachSpriteWidgetToVector(&menu->sizeIconList, &menu->sizeIcon, gSizeIconLayout, 1, RECEIVER(menu),
                             SPRITES, 0);

  SetDiagonalSlideOutMotion(&menu->menuButtons[MENU_BUTTON_EXIT], 32);
  SetSlideInFromRight(&menu->menuButtons[MENU_BUTTON_EDIT], 48);
  SetSlideInFromRight(&menu->menuButtons[MENU_BUTTON_CREATE], 48);
  SetSlideInFromBottom(&menu->menuButtons[MENU_BUTTON_COPY], 32);
  SetSlideInFromBottom(&menu->menuButtons[MENU_BUTTON_DELETE], 32);
  SetSlideInFromBottom(&menu->menuButtons[MENU_BUTTON_RENAME], 32);
  SetSlideInFromBottom(&menu->menuButtons[MENU_BUTTON_COPY_FROM_OBJECT], 32);
  SetSlideInFromRight(&menu->menuButtons[MENU_BUTTON_OK], 48);
  SetSlideInFromLeft(&menu->menuButtons[MENU_BUTTON_CANCEL], 48);
  SetSlideInFromLeft(&menu->menuButtons[MENU_BUTTON_BACK], 48);
  menu->objectList.receiver = RECEIVER(menu);
  SetControlVisibility(&menu->objectList, 0);

  /* The four animations: a picture with the marks of its four frames. */
  for (int i = 0; i < 4; i++) {
    AddDisplayChild(&menu->listC3B8, &menu->listsC490[i]);
    SetSpriteAnimParams(&menu->widgetsC7F0[i], SPRITES, 0);
    SetSpriteAnimParams(&menu->widgetsCDB0[i], SPRITES, 0);
    SetSpriteAnimParams(&menu->animationPreviewSprites[i], SPRITES, 0);
    menu->widgetsC7F0[i].imageEngine = GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ;
    menu->widgetsCDB0[i].imageEngine = GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ;
    menu->animationPreviewSprites[i].imageEngine = GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ;
    SetAnimation(&menu->widgetsC7F0[i], 0x3A);
    SetAnimation(&menu->animationPreviewSprites[i], i + 0xA5);
    menu->widgetsC7F0[i].x = 5;
    menu->animationPreviewSprites[i].x = 5;
    AddDisplayChild(&menu->listsC490[i], &menu->widgetsC7F0[i]);
    AddDisplayChild(&menu->listsC490[i], &menu->widgetsCDB0[i]);
    AddDisplayChild(&menu->listsC490[i], &menu->animationPreviewSprites[i]);
    for (int j = 0; j < 4; j++) {
      SetSpriteAnimParams(&menu->frameMarks[i][j], SPRITES, 0);
      menu->frameMarks[i][j].imageEngine = GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ;
      SetAnimation(&menu->frameMarks[i][j], j + 0x86);
      AddDisplayChild(&menu->listsC490[i], &menu->frameMarks[i][j]);
    }
  }

  SetPriority(&menu->resizeWidgets[0], 1);
  SET_STEP(menu->resizeWidgets[RESIZE_CURSOR].releaseCallback, MENU_CB_DROP_CURSOR);
  SET_STEP(menu->resizeWidgets[RESIZE_CURSOR].hold8C, MENU_CB_DRAG_CURSOR);
  SET_STEP(menu->resizeWidgets[RESIZE_CURSOR].hold94, MENU_CB_DRAG_CURSOR_2);

  /* The animation player. */
  for (int i = 0; i < 4; i++) {
    SetSpriteAnimParams(&menu->previewFrameSprites[i], SPRITES, 0);
    SetAnimation(&menu->previewFrameSprites[i], i + 0xA5);
    menu->previewFrameSprites[i].imageEngine = GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ;
    AddDisplayChild(&menu->previewList, &menu->previewFrames[i]);
    AddDisplayChild(&menu->previewFrames[i], &menu->previewFrameSprites[i]);
    SetSpriteAnimParams(&menu->previewSizeIcon, SPRITES, 0);
    SetAnimation(&menu->previewSizeIcon, 0x55);
    menu->previewSizeIcon.imageEngine = GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ;
    AddDisplayChild(&menu->previewList, &menu->previewSizeIcon);
    SetSpriteAnimParams(&menu->widgetBB18, SPRITES, 0);
    SetAnimation(&menu->widgetBB18, 0x3A);
    menu->widgetBB18.imageEngine = GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ;
    AddDisplayChild(&menu->previewList, &menu->widgetBB18);
    SetSpriteAnimParams(&menu->previewFrameNumbers[i], SPRITES, 0);
    SetAnimation(&menu->previewFrameNumbers[i], i + 0x7A);
    menu->previewFrameNumbers[i].imageEngine = GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ;
    menu->previewFrameNumbers[i].x = i * 11 + 41;
    menu->previewFrameNumbers[i].y = 26;
    AddDisplayChild(&menu->previewList, &menu->previewFrameNumbers[i]);
  }
  menu->previewList.receiver = RECEIVER(menu);
  SET_STEP(menu->previewList.updateCallback, MENU_CB_UPDATE_PLAYER);
  SetSpriteAnimParams(&menu->previewSpeedIcon, SPRITES, 0);
  menu->previewSpeedIcon.imageEngine = GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ;
  menu->previewSpeedIcon.x = 56;
  menu->previewSpeedIcon.y = 7;
  AddDisplayChild(&menu->previewList, &menu->previewSpeedIcon);

  /* The object's name slides in from the right. */
  for (int i = 0; i < 2; i++) {
    GraphicsWidget *label = &menu->slideWidgets[i + 1];
    ClearMotion(label->motion);
    PushShownMotionKeyframe(label->motion, 0, -1, 72, 0, 4);
    PushShownMotionKeyframe(label->motion, 8, -1, 0, 0, 0);
  }
  SetEntryAnimation(&menu->slideWidgets[5], 0, gEditLock);
  menu->sourceNameList.receiver = RECEIVER(menu);
  menu->framePanel.receiver = RECEIVER(menu);
  menu->costList.receiver = RECEIVER(menu);
  FADE(menu)->receiver = RECEIVER(menu);
  SetBit0(&menu->fadeControl[0x21], 1);

  /* The scene draws its controls in this order. */
  AddDisplayChild(&SCENE(menu)->control, &menu->sizePickerList);
  AddDisplayChild(&SCENE(menu)->control, &menu->animationList);
  AddDisplayChild(&SCENE(menu)->control, &menu->menuList);
  AddDisplayChild(&SCENE(menu)->control, &menu->previewList);
  AddDisplayChild(&SCENE(menu)->control, &menu->objectList);
  AddDisplayChild(&SCENE(menu)->control, &menu->resizePanel);
  AddDisplayChild(&SCENE(menu)->control, &menu->listC3B8);
  AddDisplayChild(&SCENE(menu)->control, &menu->sizeIconList);
  AddDisplayChild(&SCENE(menu)->control, &menu->slidePanel);
  AddDisplayChild(&SCENE(menu)->control, &menu->modeIconList);
  AddDisplayChild(&SCENE(menu)->control, &menu->sourceNameList);
  AddDisplayChild(&SCENE(menu)->control, &menu->framePanel);
  AddDisplayChild(&SCENE(menu)->control, &menu->costList);
  AddDisplayChild(&SCENE(menu)->control, &menu->digitList);
  AddDisplayChild(&SCENE(menu)->control, menu->controlC84);
  AddDisplayChild(&SCENE(menu)->control, KEYBOARD(menu));
  AddDisplayChild(&SCENE(menu)->control, &SCENE(menu)->promptList);
  AddDisplayChild(&SCENE(menu)->control, &menu->widgetF278);
  AddDisplayChild(&SCENE(menu)->control, SCENE(menu)->panel);
  AddDisplayChild(&SCENE(menu)->control, MASK(menu));
  AddDisplayChild(&SCENE(menu)->control, FADE(menu));
  AddDisplayChild(&SCENE(menu)->control, SCRIPT(menu));
  if (ResumeTutorialScript(SCRIPT(menu)) != 0) {
    SetUpSceneBalloon(menu);
    HideMask(MASK(menu));
    MASK(menu)->receiver = RECEIVER(menu);
    SetSpriteAnimParams(&menu->widgetF278, SPRITES, 0);
    ATTACH(&menu->widgetF278, gObjectMenuBalloonLayout);
    SetControlVisibility(&menu->widgetF278, 0);
    menu->widgetF278.pad18[0] = 1;
    SetUpEventProcSprite(SCRIPT(menu), SPRITES, 0, 41);
    SCRIPT(menu)->list.receiver = RECEIVER(menu);
    SCRIPT(menu)->animation = (MenuSprite *)FADE(menu);
    SCRIPT(menu)->balloon = (TutorialBalloon *)(SCENE(menu)->panel);
    SCRIPT(menu)->control120 = (MenuSprite *)&menu->widgetF278;
    SCRIPT(menu)->mask = MASK(menu);
    SCRIPT(menu)->promptList = (int)(&SCENE(menu)->promptList);
    SCRIPT(menu)->promptTiles = (int)&menu->tilemaps[1];
    SCRIPT(menu)->unknownD8 = 0x200;
    SET_STEP(SCRIPT(menu)->callback2E0, MENU_CB_SCRIPT_2E0);
  }
  KEYBOARD(menu)->list.receiver = RECEIVER(menu);
  KEYBOARD(menu)->alternateKeys = 1;
  LoadKeyboard(KEYBOARD(menu), 0x370, 9, 104, 52);
  StartSceneHelpText(menu, 0);

  /* The game's background behind the objects. */
  InitCanvasSurface(&menu->images25A0[1], 24, 16);
  WritePackedTileRegion(&menu->images25A0[1], GetGameBackground(gSaveManager.EditedGameSlot()));
  SetTileLayer(&menu->backgroundLayer, &menu->images25A0[1], 0x27, 2);
  DrawWorkCreationTitle(&menu->slideWidgets[4]);
  ShowObjectNameLabel(menu);
  SetAnimation(&menu->modeIcon, gGraphicsObjectExisted == 0 ? 0x9E : 0x9F);
  HideLockedArtButtons(menu);
  switch (gGraphicsObjectExisted) {
  case 0:
    ResetKeyboardResult(KEYBOARD(menu));
    SetKeyboardOriginalText(KEYBOARD(menu),
                            GetObjectName(gSaveManager.EditedGameSlot(), gGraphicsMenuObject));
    SetUpObjectNameEditor(menu);
    JumpObjectMotionToStart(menu->controlC84);
    break;
  case 1:
    OpenObjectFrameEditor(menu);
    UpdateObjectMenuButtons(menu);
    JumpObjectMotionToEnd(&menu->menuButtons[MENU_BUTTON_EDIT]);
    JumpObjectMotionToEnd(&menu->menuButtons[MENU_BUTTON_CREATE]);
    JumpObjectMotionToEnd(&menu->menuButtons[MENU_BUTTON_COPY]);
    JumpObjectMotionToEnd(&menu->menuButtons[MENU_BUTTON_DELETE]);
    JumpObjectMotionToEnd(&menu->menuButtons[MENU_BUTTON_RENAME]);
    JumpObjectMotionToEnd(&menu->menuButtons[MENU_BUTTON_COPY_FROM_OBJECT]);
    JumpObjectMotionToEnd(&menu->menuButtons[MENU_BUTTON_OK]);
    JumpObjectMotionToEnd(&menu->menuButtons[MENU_BUTTON_CANCEL]);
    JumpObjectMotionToEnd(&menu->menuButtons[MENU_BUTTON_BACK]);
    break;
  }
  if (gEditLock == 3) {
    ((SceneVirtuals *)menu)->showOverlayControl();
    HideHelpTextLayer(menu);
    PlayMotionWithCallback(&menu->modeIcon, 0, NO_STEP);
    JumpObjectMotionToEnd(&menu->modeIcon);
  }
  StartDisplayFade(FADE(menu), 1, 16, 1, 1);
  FADE(menu)->done = gNoCallback;
  /* A creation with the title "Mario Paint" gets its own music. */
  void *paint = GetMessageString(gMessageBank, 0xE0022);
  bool isMarioPaint = strcmp(TitleOf(gSaveManager.EditedGameSlot()), paint) == 0;
  LoadScreenSoundGroup(gSound, isMarioPaint ? 27 : 25);
  if (IsSaveFlag2ClearOrEditLocked() != 0)
    PlayMusicOnce(gSound, isMarioPaint ? 271 : 356);
}
