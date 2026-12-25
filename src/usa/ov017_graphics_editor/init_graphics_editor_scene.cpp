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
struct PaintScene : SceneHead, SceneControlBase {};
typedef void (SceneControlBase::*ControlStep)();
typedef void (PaintScene::*PaintStep)();
#define RECEIVER(editor) static_cast<SceneControlBase *>((PaintScene *)(editor))
#define PAINT_STEP(index) static_cast<ControlStep>(((PaintStep *)gPaintScreenCallbacks)[index])
/* The empty callback. */
#define NO_STEP (*(ControlStep *)&gNoCallback)
#define SET_STEP(field, index) (*(ControlStep *)&(field) = PAINT_STEP(index))

/* The entries of gPaintScreenCallbacks that the set-up installs. */
enum PaintCallback {
  PAINT_CB_SELECT_SHAPE = 29,            /* OnGraphicsShapeOptionSelected */
  PAINT_CB_SELECT_STAMP_CATEGORY = 32,   /* SelectGraphicsStampCategory */
  PAINT_CB_SCRIPT_2E0 = 92,              /* EnableGraphicsEditorLayerFlags */
  PAINT_CB_SCRIPT_2F8 = 93,              /* ProcessFieldB318 */
  PAINT_CB_UPDATE_HIGHLIGHT = 94,        /* UpdateGraphicsEditorControlVisibility */
  PAINT_CB_HIDE_CURSOR = 95,             /* HideControlAndSetEntryAnimation_021eecfc */
  PAINT_CB_DRAW_ANIMATION_NAME = 96,     /* DrawPickerAnimationName */
  PAINT_CB_PICK_FRAME = 97,              /* SelectFramePickerFrame */
  PAINT_CB_SHOW_MODE_ICON = 98,          /* SetWidgetAnimationForEditorMode */
  PAINT_CB_NEXT_FRAME = 99,              /* SelectNextAnimationFrameButton */
  PAINT_CB_PREVIOUS_FRAME = 100,         /* SelectPrevAnimationFrameButton */
  PAINT_CB_ZOOM_OUT = 101,               /* PressZoomOutButton */
  PAINT_CB_ZOOM_IN = 102,                /* PressZoomInButton */
  PAINT_CB_NEXT_TOOL_PAGE = 103,         /* NextToolListPage */
  PAINT_CB_PREVIOUS_TOOL_PAGE = 104,     /* PreviousToolListPage */
  PAINT_CB_SELECT_PAGE_ITEM = 105,       /* SelectGraphicsPageItem */
  PAINT_CB_SELECT_COLOR = 106,           /* SelectGraphicsColor */
  PAINT_CB_SELECT_TOOL_9_OPTION = 107,   /* OnGraphicsMode9OptionSelected */
  PAINT_CB_SELECT_SELECTION_OPTION = 112, /* CommitGraphicsEditorLayer */
  PAINT_CB_SELECT_TOOL = 121,            /* ApplyGraphicsEditorToolMode */
  PAINT_CB_SELECT_TEXT_OPTION = 129,     /* OnTextOptionSelected */
};
#define PAINT_CALLBACKS 194

/* OAM attribute 2 of a sprite. */
struct SpriteAttributes {
  u16 character : 10, priority : 2, palette : 4;
};
/* Control flags at +0x20 (SCENE_CONTROL_LOCKED is the top bit). */
struct ControlFlags {
  u8 low : 4, bit4 : 1, touchable : 1, bit6 : 1, locked : 1;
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
#define ATTACH(sprite, layout) ((SpriteVirtuals *)(sprite))->attach(layout, RECEIVER(editor))
#define LAYOUT(table, index) (&((MenuLayout *)(table))[index])

/* The members graphics_editor.h keeps as bytes, and the base class. */
#define SCENE(editor) ((SceneBase *)(editor))
#define SCRIPT(editor) ((EventProc *)(editor)->textPanel)
#define MASK(editor) ((MenuMask *)(editor)->canvasControl.object)
#define FADE(editor) ((MenuList *)(editor)->fadeControl)

/* The sprite resources: cells and animations. */
#define MAIN_SPRITES editor->spriteParams[0], editor->spriteParams[1]
#define TOP_SPRITES editor->topSpriteParams[0], editor->topSpriteParams[1]
#define PICTURE_SPRITES editor->pictureSpriteParams[0], editor->pictureSpriteParams[1]

/* The sprite object inside the widgets (GraphicsWidget.image). */
struct SpriteImage {
  u8 pad0[0x18];
  int cells;
  int animations;
  u8 pad20[0xA4 - 0x20];
};

extern "C" {
void StartSceneBase(GraphicsEditor *);
int IsGraphicsEditTargetPart(GraphicsEditor *);
int GetObjectSize(u8 *game, int object);
u8 *GetObjectName(u8 *game, int object);
void ResetScreenSettings(ScreenSettings *);
void ApplyDisplaySettings(ScreenSettings *);
void SetRomDirectory(void *path);
void LoadMessageBank(void *bank, int index);
void *GetMessageString(void *bank, int message);
void LoadCharacterGraphicsFile(int target, void *path, int offset, int compressed);
void LoadObjCharFile(int target, void *path, int offset, int compressed);
void LoadPaletteFileForTarget(PaletteBuffer *, int target, void *path, int);
void LoadCanvasCharFileWithFormat(CanvasSurface *, void *path, int offset, int compressed);
void ResetBackgroundLayers(BgLayer *);
void ResetAllBackgroundLayers(BgLayer *);
void FillTilemapRange(BgLayer *, int);
void LoadScreenTilemap(void *map, void *path, int, int);
u32 LoadCellBankFile(void *cells, void *path, int offset);
u32 LoadAnimationBankFile(void *animations, void *path, int offset);
void LoadSceneExtendedPalettes(void);
void LoadGraphicsEditorResourceSet(GraphicsEditor *);
void ClearVramTile(int target, int tile);
int AddDisplayChild(void *parent, void *child);
void SetControlVisibility(void *control, int visible);
void ConstructSpriteB(void *sprite);
void InitSpriteImage(void *image);
void InitSpriteImageAnimation(void *image);
void DestructSpriteImage(void *image);
void DestructSoundPlayer(void *sound);
void DestructMotion(void *motion);
int GetSpriteTileNumber(void *image);
void UpdateSpriteImageMatrix(void *image);
void SetSpriteAnimationIndex(void *image, short animation);
void SetSpriteAnimParams(void *sprite, int cells, int animations, int);
void SetEntryAnimation(GraphicsWidget *, int animation, int frame);
void AddRadioButtonArray(GraphicsButtonGroup *, GraphicsButton *, void *layout, int count, void *receiver,
                         int cells, int animations, int);
void AddRadioButton(GraphicsButtonGroup *, GraphicsButton *, int, int, int);
void SetRadioChangeHandler(GraphicsButtonGroup *, void *receiver, ControlStep handler);
void SelectRadioButton(GraphicsButtonGroup *, short index);
void AttachSpriteWidgetToVector(void *list, GraphicsWidget *, void *layout, int count, void *receiver,
                                int cells, int animations, int);
void SetSlideOutUp(void *, int distance);
void SetSlideOutDown(void *, int distance);
void SetSlideOutLeft(void *, int distance);
void SetSlideOutRight(void *, int distance);
void SetSlideInFromTop(void *, int distance);
void SetSlideInFromBottom(void *, int distance);
void SetSlideInFromLeft(void *, int distance);
void SetSlideInFromBottomLeft(void *, int distance);
void SetDiagonalSlideOutMotion(void *, int distance);
void MoveLeftThen(void *, int distance, int frames, void *receiver, ControlStep done);
void MoveDisplayObjectBy(void *, int x, int y, int frames, int);
void MoveGraphicsWidget(GraphicsWidget *, short x, short y);
void SetMotionReverse(void *, int reverse);
void JumpMotionToEnd(void *motion);
void JumpObjectMotionToEnd(void *);
void ClearMotion(void *motion);
void PushShownMotionKeyframe(void *motion, int time, int animation, int x, int y, int curve);
void PushMotionKeyframe(void *motion, int time, int animation, int x, int y, int curve, int flags);
void SetCanvasFrameSprites(GraphicsEditor *);
int ResumeTutorialScript(EventProc *);
void SetUpSceneBalloon(GraphicsEditor *);
void HideMask(MenuMask *);
void SetUpEventProcSprite(EventProc *, int cells, int animations, int, int animation);
void InitCanvasSurface(CanvasSurface *, int width, int height);
void PlaceColorMark(GraphicsEditor *);
void DrawPatternToolIcon(GraphicsEditor *, int target);
void RenderColorButtonIcons(GraphicsEditor *);
int GetGraphicsEditTargetData(GraphicsEditor *, int target, int frame);
void ResetGraphicsCanvasForAssetType(GraphicsEditor *, int frame, int data);
void UploadTileLayer(GraphicsTileLayer *);
void CopyCanvasLayerBuffer(GraphicsCanvas *to, GraphicsCanvas *from);
void LoadRecordBackgroundPart(GraphicsEditor *, int source);
void LoadRecordFramePart(GraphicsEditor *, int source, int object, int animation, int frame);
void ClampCanvasScrollAndUpdateArrows(GraphicsEditor *);
void DrawSelectionFrame(GraphicsEditor *);
void ShowEditedImageOnSubScreen(GraphicsEditor *);
void DrawSpriteText_0203753c(GraphicsWidget *, const u8 *text);
void DrawSpriteText_020375f0(GraphicsWidget *, const void *text);
void DrawEditedAnimationName(GraphicsEditor *);
void LoadBackgroundBehindObject(GraphicsEditor *);
void RenderPreviousFrameOnionSkin(GraphicsEditor *);
void UpdateFrameIndicator(GraphicsEditor *);
void UpdateFrameAddDeleteButtons(GraphicsEditor *);
void UpdatePlayButtonIcon(GraphicsEditor *, int);
void UpdateFrameAnimationControls(GraphicsEditor *);
void UpdateFrameOverlayButton(GraphicsEditor *);
void UpdateGraphicsMenuObjects(GraphicsEditor *, int);
void InitializePromptTextLayers(GraphicsEditor *, void *text, int, int);
void ShowBarTextThenDefault(GraphicsEditor *, void *text);
void ShowDefaultBarText(GraphicsEditor *);
void SlideHelpTextOut(GraphicsEditor *);
void FinishHelpTextSlide(GraphicsEditor *);
int IsGraphicsEditLocked(GraphicsEditor *);
void RefreshGraphicsCanvasControls(GraphicsEditor *);
void HideLockedEditorControls(GraphicsEditor *);
void StartDisplayFade(void *fade, int mode, int frames, int, int);
int strcmp(const void *, const void *);
void LoadScreenSoundGroup(void *sound, int group);
int IsSaveFlag2ClearOrEditLocked(void);
void PlayMusicOnce(void *sound, int sequence);

extern u8 str_Menu_GTG_ov017[], str_GTGEB_NCGR_P[], str_GTGEB_NCLR_ov017[], str_GTGEO_NCLR[],
    str_GTGEOB_NCGR_P[], str_GTGEOT_NCGR_P[], str_GTGEB_NCER_P[], str_GTGEB_NANR_P[], str_GTGET_NCER[],
    str_GTGET_NANR[], str_GTGE1_NCER[], str_GTGE1_NANR[], str_GTGEOStampSetM_NCGR[],
    str_GTGEOStampSetG_NCGR[], str_GTGEBPaletteIconG_NCGR[], str_GTGEBPaletteIconM_NCGR[], str_GTGE0_NSCR[],
    str_GTGE1_NSCR[], str_GTGECanvas0_NSCR[], str_GTGECanvas1_NSCR[], str_GTGECanvas2_NSCR[],
    str_GTGECanvas3_NSCR[], str_GTGEFont_NSCR[], str_Menu_Misc_02205438[], str_MBaseBWindow0_NCGR_02205444[],
    str_MBaseOCanvasBg_NCGR_P_02205458[], str_MBaseWindow0_NSCR_02205470[], str_MBaseWindow1_NSCR_02205484[],
    str_MBaseWindow2_NSCR_02205498[], str_MBasePoint0_NSCR_022054ac[], str_MBasePoint1_NSCR_022054c0[];
/* The layout tables of the scene's widgets. */
extern MenuLayout gToolButtonLayouts[];
extern u8 gShapeButtonLayouts[], gStampCategoryLayouts[], gTextOptionLayouts[], gSelectionOptionLayouts[],
    gTool9OptionLayouts[], gPaintButtonLayouts[], gFrameWidgetLayouts[], gToolPanelLayouts[], gSlideWidgetLayouts[],
    gSubPanelLayouts[], gTextColorLayouts[], gFontLayouts[], gSpeedLayouts[], gPickerLayouts[],
    gColorButtonLayouts[], gPageItemLayouts[], gPaintBalloonLayout[];
/* The brush masks (GraphicsEditor.brushMask): three sizes, and tool 3's. */
extern const u8 gBrushMask0[], gBrushMask1[], gBrushMask2[], gBrushMask3[];
extern u8 gMessageBank[], gSound[];
extern int gGraphicsEditTarget, gGraphicsEditObject, gGraphicsEditAnimation, gGraphicsEditFrame, gEditLock;
extern int gGraphicsColorPage;
extern int gGraphicsPartSource;      /* the built-in game that has the part, see OpenJobPartPainter */
extern int gGraphicsPartNameMessage; /* the message with the part's name */
extern short gGraphicsEditColor, gGraphicsLastTool;
extern struct { u8 pad0[0xD0]; int file; } gTutorialScript;
extern u8 *gSaveWriteRecord;
extern BgLayer gSubBg3;
extern SceneCallback gPaintScreenCallbacks[PAINT_CALLBACKS], gNoCallback;
}

/* ComicData.panelStarted (wwdiy/comic_home.h): one flag per panel. */
#define COMIC_PANEL_STARTED 0x3100
/* A word of a screen's settings that wwdiy/scene.h does not name. */
#define SCREEN_WORD(screen, offset) (*(int *)((u8 *)&gScreens[screen] + (offset)))

/* These helpers have to be inlined for the code to match. */
#pragma always_inline on
static inline void SetPriority(GraphicsWidget *widget, int priority) {
  widget->imagePriority = priority;
}

static inline void SetLocked(u8 *flags, int on) {
  ((ControlFlags *)flags)->locked = on;
}

static inline void SetTouchable(u8 *flags, int on) {
  ((ControlFlags *)flags)->touchable = on;
}

static inline void SetBit0(u8 *flags, int on) {
  ((LowestBit *)flags)->on = on;
}

static inline void DisableTouch(GraphicsWidget *widget) {
  widget->touchDisabled = 1;
}

static inline void SetAnimation(GraphicsWidget *widget, int animation) {
  SetSpriteAnimationIndex(widget->image, animation);
}

static inline void SetEngine(GraphicsWidget *widget, short engine) {
  widget->imageEngine = engine | GRAPHICS_OBJ;
}

/* The title of a creation, ended at its full length. */
static inline u8 *TitleOf(u8 *record) {
  record[0x34] = 0;
  return record + 0x1C;
}

/* A panel of a comic is painted (or a part of one). */
static inline int IsComic() {
  return gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL || gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL_PART;
}

/* ov017 0x021E02C0: sets up the paint screen for gGraphicsEditTarget: a
 * background, a frame of an object, a comic panel or a part of a job. Bottom
 * screen: canvas, tools and palette; top screen: the picture and, for objects,
 * the animation player and the frame picker. */
extern "C" void InitGraphicsEditorScene(GraphicsEditor *editor) {
  StartSceneBase(editor);
  LoadMessageBank(gMessageBank, 0x0E);
  LoadMessageBank(gMessageBank, 0x0F);
  /* The target can be a part of a job, painted for a built-in game. */
  int isPart = IsGraphicsEditTargetPart(editor);
  if (isPart) {
    LoadMessageBank(gMessageBank, 0x34);
    LoadMessageBank(gMessageBank, 0x35);
  }
  if (gGraphicsEditTarget == GRAPHICS_EDIT_OBJECT || gGraphicsEditTarget == GRAPHICS_EDIT_OBJECT_PART)
    editor->objectSize = GetObjectSize(gSaveManager.EditedGame(), gGraphicsEditObject);
  editor->editorPanelOpen = 0;
  if (gTutorialScript.file == 0x43)
    editor->flag1CDCF = 1;

  ResetScreenSettings(gScreens);
  SCREEN_WORD(SCREEN_MAIN, 0x10) = 0x1B;
  SCREEN_WORD(SCREEN_MAIN, 0x04) = 3;
  SCREEN_WORD(SCREEN_SUB, 0x08) = 3;
  SCREEN_WORD(SCREEN_MAIN, 0x60) = 5;
  SCREEN_WORD(SCREEN_SUB, 0x30) = 3;
  SCREEN_WORD(SCREEN_SUB, 0x48) = 3;
  SCREEN_WORD(SCREEN_SUB, 0x60) = 5;
  SCREEN_WORD(SCREEN_SUB, 0x118) = 1;
  SCREEN_WORD(SCREEN_SUB, 0x11c) = 0;
  SCREEN_WORD(SCREEN_SUB, 0x120) = 0x1F;
  SCREEN_WORD(SCREEN_SUB, 0x124) = 0xC;
  SCREEN_WORD(SCREEN_SUB, 0x128) = 3;
  SCREEN_WORD(SCREEN_MAIN, 0x68) = 2;
  SCREEN_WORD(SCREEN_MAIN, 0x70) = 2;
  SCREEN_WORD(SCREEN_SUB, 0x70) = gGraphicsEditTarget == GRAPHICS_EDIT_OBJECT ? 3 : 1;
  ApplyDisplaySettings(gScreens);
  ResetBackgroundLayers(gBgLayers);
  ResetAllBackgroundLayers(gBgLayers);
  /* Graphics, palettes and the three sprite sets. */
  SetRomDirectory(str_Menu_GTG_ov017);
  LoadCharacterGraphicsFile(0x34, str_GTGEB_NCGR_P, 0, 1);
  LoadPaletteFileForTarget(gPalettes, 0x34, str_GTGEB_NCLR_ov017, 0);
  LoadPaletteFileForTarget(gPalettes, 0x38, str_GTGEO_NCLR, 0);
  LoadObjCharFile(0x10, str_GTGEOB_NCGR_P, 0, 1);
  LoadObjCharFile(0x20, str_GTGEOT_NCGR_P, 0, 1);
  editor->heap24C8 = (void *)LoadCellBankFile(&editor->spriteParams[0], str_GTGEB_NCER_P, 1);
  editor->heap24CC = (void *)LoadAnimationBankFile(&editor->spriteParams[1], str_GTGEB_NANR_P, 1);
  editor->heap24D8 = (void *)LoadCellBankFile(&editor->topSpriteParams[0], str_GTGET_NCER, 0);
  editor->heap24DC = (void *)LoadAnimationBankFile(&editor->topSpriteParams[1], str_GTGET_NANR, 0);
  editor->heap24E8 = (void *)LoadCellBankFile(&editor->pictureSpriteParams[0], str_GTGE1_NCER, 0);
  editor->heap24EC = (void *)LoadAnimationBankFile(&editor->pictureSpriteParams[1], str_GTGE1_NANR, 0);
  {
    /* The sheet of stamps goes to the tiles of animation 300. */
    GraphicsWidget stamp;
    ConstructSpriteB(&stamp);
    SetSpriteAnimParams(&stamp, MAIN_SPRITES, 0);
    SetAnimation(&stamp, 0x12C);
    int tile = GetSpriteTileNumber(stamp.image);
    LoadObjCharFile(0x10, IsComic() ? str_GTGEOStampSetM_NCGR : str_GTGEOStampSetG_NCGR, tile * 128, 0);
    DestructSpriteImage(stamp.image);
    DestructSoundPlayer(&stamp.sound);
    DestructMotion(stamp.motion);
  }
  gBgLayers[0].visible = 1;
  gBgLayers[1].visible = 1;
  gBgLayers[4].visible = 1;
  gBgLayers[5].visible = 1;
  gBgLayers[6].visible = 1;
  FillTilemapRange(&gMainBg1, 0);
  FillTilemapRange(&gMainBg3, 0);
  FillTilemapRange(&gSubBg0, 0);
  FillTilemapRange(&gSubBg3, 0);
  LoadCanvasCharFileWithFormat(&editor->images2524[0],
                               gGraphicsEditTarget != GRAPHICS_EDIT_COMIC_PANEL ? str_GTGEBPaletteIconG_NCGR
                                                                                : str_GTGEBPaletteIconM_NCGR,
                               0, 0);
  LoadScreenTilemap(&editor->tilemaps[0], str_GTGE0_NSCR, 0, 0);
  LoadScreenTilemap(&editor->tilemaps[2], str_GTGE1_NSCR, 0, 0);
  LoadScreenTilemap(&editor->tilemaps[4], str_GTGECanvas0_NSCR, 0, 0);
  LoadScreenTilemap(&editor->tilemaps[5], str_GTGECanvas1_NSCR, 0, 0);
  LoadScreenTilemap(&editor->tilemaps[6], str_GTGECanvas2_NSCR, 0, 0);
  LoadScreenTilemap(&editor->tilemaps[7], str_GTGECanvas3_NSCR, 0, 0);
  LoadScreenTilemap(&editor->tilemaps[11], str_GTGEFont_NSCR, 0, 0);
  LoadSceneExtendedPalettes();
  LoadGraphicsEditorResourceSet(editor);
  SetRomDirectory(str_Menu_Misc_02205438);
  LoadCanvasCharFileWithFormat(&editor->promptImage, str_MBaseBWindow0_NCGR_02205444, 0, 0);
  LoadCanvasCharFileWithFormat(&editor->objectBackdrop, str_MBaseOCanvasBg_NCGR_P_02205458, 0, 1);
  LoadScreenTilemap(&editor->tilemaps[8], str_MBaseWindow0_NSCR_02205470, 0, 0);
  LoadScreenTilemap(&editor->tilemaps[9], str_MBaseWindow1_NSCR_02205484, 0, 0);
  LoadScreenTilemap(&editor->tilemaps[10], str_MBaseWindow2_NSCR_02205498, 0, 0);
  LoadScreenTilemap(&editor->tilemaps[12], str_MBasePoint0_NSCR_022054ac, 0, 0);
  LoadScreenTilemap(&editor->tilemaps[13], str_MBasePoint1_NSCR_022054c0, 0, 0);

  /* The tools and their options; the lists of buttons. */
  AddRadioButtonArray(&editor->toolGroup, editor->toolButtons, gToolButtonLayouts, 10, RECEIVER(editor), MAIN_SPRITES, 0);
  AddRadioButtonArray(&editor->shapeGroup, editor->shapeButtons, gShapeButtonLayouts, 9,
                      RECEIVER(editor), MAIN_SPRITES, 0);
  AddRadioButtonArray(&editor->stampCategoryGroup, editor->stampCategoryButtons,
                      gStampCategoryLayouts, 5, RECEIVER(editor), MAIN_SPRITES, 0);
  AddRadioButtonArray(&editor->textOptionGroup, editor->textOptionButtons, gTextOptionLayouts, 5,
                      RECEIVER(editor), MAIN_SPRITES, 0);
  AddRadioButtonArray(&editor->selectionOptionGroup, editor->selectionOptionButtons,
                      gSelectionOptionLayouts, 2, RECEIVER(editor), MAIN_SPRITES, 0);
  AddRadioButtonArray(&editor->tool9OptionGroup, editor->tool9OptionButtons, gTool9OptionLayouts, 5,
                      RECEIVER(editor), MAIN_SPRITES, 0);
  AttachSpriteWidgetToVector(&editor->buttonList, editor->buttons, gPaintButtonLayouts, 32,
                             RECEIVER(editor), MAIN_SPRITES, 0);
  AttachSpriteWidgetToVector(&editor->frameList, editor->frameWidgets, gFrameWidgetLayouts, 18,
                             RECEIVER(editor), MAIN_SPRITES, 0);
  AttachSpriteWidgetToVector(&editor->toolPanelList, editor->toolPanel, gToolPanelLayouts, 9,
                             RECEIVER(editor), TOP_SPRITES, 0);
  AttachSpriteWidgetToVector(&editor->slidePanel, editor->slideWidgets, gSlideWidgetLayouts, 6,
                             RECEIVER(editor), TOP_SPRITES, 0);
  AttachSpriteWidgetToVector(&editor->subPanelList, editor->subPanelWidgets, gSubPanelLayouts, 3,
                             RECEIVER(editor), MAIN_SPRITES, 0);
  AttachSpriteWidgetToVector(&editor->textColorList, editor->textColorWidgets, gTextColorLayouts, 15,
                             RECEIVER(editor), MAIN_SPRITES, 0);
  AttachSpriteWidgetToVector(&editor->fontList, editor->fontWidgets, gFontLayouts, 9, RECEIVER(editor), MAIN_SPRITES, 0);
  AttachSpriteWidgetToVector(&editor->speedList, editor->speedWidgets, gSpeedLayouts, 7, RECEIVER(editor), MAIN_SPRITES, 0);
  AttachSpriteWidgetToVector(&editor->pickerList, editor->pickerWidgets, gPickerLayouts, 37,
                             RECEIVER(editor), MAIN_SPRITES, 0);

  for (int i = 0; i < 10; i++)
    SetSlideOutDown(&editor->toolButtons[i], 32);
  SetRadioChangeHandler(&editor->toolGroup, RECEIVER(editor), PAINT_STEP(PAINT_CB_SELECT_TOOL));
  SetSlideOutDown(&editor->toolGroup, 32);
  SetRadioChangeHandler(&editor->shapeGroup, RECEIVER(editor), PAINT_STEP(PAINT_CB_SELECT_SHAPE));
  SetSlideInFromBottom(&editor->shapeGroup, 32);
  SetRadioChangeHandler(&editor->stampCategoryGroup, RECEIVER(editor),
                        PAINT_STEP(PAINT_CB_SELECT_STAMP_CATEGORY));
  SetSlideInFromBottom(&editor->stampCategoryGroup, 32);
  SetControlVisibility(&editor->stampCategoryButtons[4], IsComic());
  SetRadioChangeHandler(&editor->textOptionGroup, RECEIVER(editor),
                        PAINT_STEP(PAINT_CB_SELECT_TEXT_OPTION));
  SetSlideInFromBottom(&editor->textOptionGroup, 32);
  SetRadioChangeHandler(&editor->selectionOptionGroup, RECEIVER(editor),
                        PAINT_STEP(PAINT_CB_SELECT_SELECTION_OPTION));
  SetSlideInFromTop(&editor->selectionOptionGroup, 32);
  SetSlideOutUp(&editor->selectionOptionButtons[0], 32);
  SetSlideOutUp(&editor->selectionOptionButtons[1], 32);
  SetRadioChangeHandler(&editor->tool9OptionGroup, RECEIVER(editor),
                        PAINT_STEP(PAINT_CB_SELECT_TOOL_9_OPTION));
  SetSlideInFromTop(&editor->tool9OptionGroup, 32);

  /* The 14 colours and the 11 stamps or glyphs of a page. */
  for (int i = 0; i < 14; i++) {
    SetSpriteAnimParams(&editor->colorButtons[i], MAIN_SPRITES, 0);
    ATTACH(&editor->colorButtons[i], LAYOUT(gColorButtonLayouts, i));
    AddRadioButton(&editor->colorGroup, &editor->colorButtons[i], 1, 1, 0);
  }
  SetRadioChangeHandler(&editor->colorGroup, RECEIVER(editor), PAINT_STEP(PAINT_CB_SELECT_COLOR));
  editor->colorGroup.flagDA = 1;
  editor->colorGroup.x = 128;
  editor->colorGroup.y = 16;
  editor->colorGroup.halfWidth = 114;
  editor->colorGroup.halfHeight = 10;
  SetSlideOutUp(&editor->colorGroup, 32);
  SetSpriteAnimParams(&editor->colorMark, MAIN_SPRITES, 0);
  SetAnimation(&editor->colorMark, 0x6C);
  SetSlideOutUp(&editor->colorMark, 32);
  for (int i = 0; i < 11; i++) {
    SetSpriteAnimParams(&editor->pageItemButtons[i], MAIN_SPRITES, 0);
    ATTACH(&editor->pageItemButtons[i], LAYOUT(gPageItemLayouts, i));
    AddRadioButton(&editor->pageItemGroup, &editor->pageItemButtons[i], 1, 1, 0);
  }
  SetRadioChangeHandler(&editor->pageItemGroup, RECEIVER(editor), PAINT_STEP(PAINT_CB_SELECT_PAGE_ITEM));
  editor->pageItemGroup.flagDA = 1;
  editor->pageItemGroup.x = 128;
  editor->pageItemGroup.y = 16;
  editor->pageItemGroup.halfWidth = 114;
  editor->pageItemGroup.halfHeight = 10;
  SetSlideInFromTop(&editor->pageItemGroup, 32);
  SetSpriteAnimParams(&editor->pageItemMark, MAIN_SPRITES, 0);
  SetAnimation(&editor->pageItemMark, 0x6D);
  SetSlideInFromTop(&editor->pageItemMark, 32);

  /* The buttons around the canvas. */
  SetSlideInFromBottomLeft(&editor->buttons[0], 32);
  SetDiagonalSlideOutMotion(&editor->buttons[BUTTON_PANEL], 32);
  SetSlideInFromBottomLeft(&editor->buttons[2], 32);
  SetSlideInFromBottomLeft(&editor->buttons[3], 32);
  SetSlideOutLeft(&editor->buttons[21], 32);
  SetSlideInFromLeft(&editor->buttons[5], 32);
  SetSlideInFromLeft(&editor->buttons[24], 32);
  SetSlideOutLeft(&editor->buttons[19], 32);
  SetSlideOutRight(&editor->buttons[20], 32);
  SetSlideInFromTop(&editor->buttons[6], 32);
  SetSlideInFromTop(&editor->buttons[7], 32);
  SetSlideInFromTop(&editor->buttons[8], 32);
  SetSlideInFromTop(&editor->buttons[9], 32);
  SetSlideInFromTop(&editor->buttons[10], 32);
  SetSlideInFromTop(&editor->buttons[11], 32);
  SetSlideInFromTop(&editor->buttons[12], 32);
  SetSlideInFromTop(&editor->buttons[13], 32);
  SetSlideInFromTop(&editor->buttons[14], 32);
  SetSlideInFromTop(&editor->buttons[15], 32);
  SetSlideInFromLeft(&editor->buttons[16], 32);
  SetSlideInFromLeft(&editor->buttons[17], 32);
  SetSlideInFromLeft(&editor->buttons[18], 32);
  SET_STEP(editor->buttons[19].callback9C, PAINT_CB_PREVIOUS_TOOL_PAGE);
  SET_STEP(editor->buttons[20].callback9C, PAINT_CB_NEXT_TOOL_PAGE);
  SET_STEP(editor->buttons[26].callback9C, PAINT_CB_ZOOM_IN);
  SET_STEP(editor->buttons[27].callback9C, PAINT_CB_ZOOM_OUT);
  SetSlideOutRight(&editor->buttons[22], 32);
  SetSlideOutRight(&editor->buttons[23], 32);
  SetEntryAnimation(&editor->buttons[23], 1, 0);
  if (isPart)
    editor->guideShown = 1;

  /* The first two frame widgets slide in from the right. */
  for (int i = 0; i < 2; i++) {
    GraphicsWidget *label = &editor->frameWidgets[i];
    ClearMotion(label->motion);
    PushShownMotionKeyframe(label->motion, 0, -1, 88, 0, 4);
    PushShownMotionKeyframe(label->motion, 8, -1, 0, 0, 0);
  }
  SET_STEP(editor->frameWidgets[FRAME_STEP_BUTTONS].callback9C, PAINT_CB_PREVIOUS_FRAME);
  SET_STEP(editor->frameWidgets[FRAME_STEP_BUTTONS + 1].callback9C, PAINT_CB_NEXT_FRAME);
  for (int i = 14; i <= 17; i++)
    SetControlVisibility(&editor->frameWidgets[i], 0);

  /* The bar with the names of the creation, object and animation. */
  SetTouchable(&editor->slidePanel.flags20, 0);
  {
    bool named = gGraphicsEditTarget == GRAPHICS_EDIT_OBJECT || isPart;
    SetControlVisibility(&editor->slideWidgets[1], named);
    SetControlVisibility(&editor->slideWidgets[2], named);
  }
  SetEntryAnimation(&editor->slideWidgets[5], 0, gEditLock);
  SetEntryAnimation(&editor->slideWidgets[0], 0, IsComic());
  MoveLeftThen(&editor->toolPanel[4], 32, 8, RECEIVER(editor), PAINT_STEP(PAINT_CB_SHOW_MODE_ICON));
  MoveLeftThen(&editor->toolPanel[5], 32, 8, RECEIVER(editor), NO_STEP);
  MoveLeftThen(&editor->toolPanel[1], 32, 8, RECEIVER(editor), NO_STEP);
  JumpMotionToEnd(editor->toolPanel[1].motion);
  SetControlVisibility(&editor->toolPanel[6], 0);
  SetControlVisibility(&editor->subPanelList, 0);
  SetPriority(&editor->textColorWidgets[TEXT_COLOR_CURSOR], 3);
  SetControlVisibility(&editor->textColorList, 0);
  SetControlVisibility(&editor->fontList, 0);
  SetBit0(&editor->fontWidgets[FONT_HINT_ICON].image[23], 1);
  UpdateSpriteImageMatrix(editor->fontWidgets[FONT_HINT_ICON].image);
  SetPriority(&editor->fontWidgets[FONT_CURSOR], 3);
  {
    /* The hint comes in from the left, moves along and leaves to the right. */
    GraphicsWidget *hint = &editor->fontWidgets[FONT_HINT_TEXT];
    ClearMotion(hint->motion);
    PushMotionKeyframe(hint->motion, 0, 421, -80, -40, 4, 1);
    PushMotionKeyframe(hint->motion, 10, 422, 0, 0, 0, 1);
    PushMotionKeyframe(hint->motion, 14, 422, 0, 0, 0, 1);
    PushMotionKeyframe(hint->motion, 16, 422, 16, 0, 1, 9);
    PushMotionKeyframe(hint->motion, 18, 422, 32, 0, 1, 9);
    PushMotionKeyframe(hint->motion, 20, 422, 48, 0, 1, 9);
    PushMotionKeyframe(hint->motion, 22, 422, 64, 0, 1, 9);
    PushMotionKeyframe(hint->motion, 24, 422, 80, 0, 1, 9);
    PushMotionKeyframe(hint->motion, 26, 422, 96, 0, 1, 9);
    PushMotionKeyframe(hint->motion, 28, 422, 112, 0, 1, 9);
    PushMotionKeyframe(hint->motion, 30, 422, 128, 0, 1, 9);
    PushMotionKeyframe(hint->motion, 32, 422, 144, 0, 1, 9);
    PushMotionKeyframe(hint->motion, 34, 422, 160, 0, 1, 9);
    PushMotionKeyframe(hint->motion, 36, 422, 160, 0, 1, 9);
    PushMotionKeyframe(hint->motion, 38, 421, 160, 0, 2, 1);
    PushMotionKeyframe(hint->motion, 48, 421, 240, -40, 0, 1);
  }
  SetControlVisibility(&editor->speedList, 0);
  SetPriority(&editor->speedWidgets[SPEED_CURSOR], 3);

  /* The frame picker: pictures of the four frames on both screens. */
  SetControlVisibility(&editor->pickerList, 0);
  SetControlVisibility(&editor->pickerAnimationPanel, 0);
  SetControlVisibility(&editor->pickerFramePanel, 0);
  SetBit0(&editor->pickerAnimationPanel.flags21, 1);
  for (int i = 0; i < GRAPHICS_CANVAS_FRAMES; i++) {
    SetSpriteAnimParams(&editor->widgets18458[i], TOP_SPRITES, 0);
    SetAnimation(&editor->widgets18458[i], 0x66);
    editor->widgets18458[i].imageEngine = 0x28;
    SetSpriteAnimParams(&editor->framePreviewSprites[i], TOP_SPRITES, 0);
    SetAnimation(&editor->framePreviewSprites[i], i + 0x99);
    editor->framePreviewSprites[i].imageEngine = 0x28;
    SetSpriteAnimParams(&editor->widgets18FD8[i], TOP_SPRITES, 0);
    editor->widgets18FD8[i].imageEngine = 0x28;
    SetSpriteAnimParams(&editor->widgets19598[i], TOP_SPRITES, 0);
    editor->widgets19598[i].imageEngine = 0x28;
    AddDisplayChild(&editor->lists180F8[i], &editor->widgets18458[i]);
    AddDisplayChild(&editor->lists180F8[i], &editor->widgets18FD8[i]);
    AddDisplayChild(&editor->lists180F8[i], &editor->framePreviewSprites[i]);
    AddDisplayChild(&editor->lists180F8[i], &editor->widgets19598[i]);
    AddDisplayChild(&editor->pickerAnimationPanel, &editor->lists180F8[i]);

    SetSpriteAnimParams(&editor->widgets1A100[i], MAIN_SPRITES, 0);
    SetAnimation(&editor->widgets1A100[i], 0x66);
    SetSpriteAnimParams(&editor->pickerFrames[i], MAIN_SPRITES, 0);
    SetAnimation(&editor->pickerFrames[i], i + 0x99);
    SetSpriteAnimParams(&editor->widgets1AC80[i], MAIN_SPRITES, 0);
    SetSpriteAnimParams(&editor->widgets1B240[i], MAIN_SPRITES, 0);
    AddDisplayChild(&editor->pickerFrameSlots[i], &editor->widgets1A100[i]);
    AddDisplayChild(&editor->pickerFrameSlots[i], &editor->widgets1AC80[i]);
    AddDisplayChild(&editor->pickerFrameSlots[i], &editor->pickerFrames[i]);
    AddDisplayChild(&editor->pickerFrameSlots[i], &editor->widgets1B240[i]);
    SET_STEP(editor->pickerFrameSlots[i].pressCallback, PAINT_CB_PICK_FRAME);
    editor->pickerFrameSlots[i].id = i;
    editor->pickerFrameSlots[i].receiver = RECEIVER(editor);
    AddDisplayChild(&editor->pickerFramePanel, &editor->pickerFrameSlots[i]);
  }
  SetSpriteAnimParams(&editor->widget19B58, TOP_SPRITES, 0);
  SetAnimation(&editor->widget19B58, 0x94);
  editor->widget19B58.imageEngine = 0x28;
  AddDisplayChild(&editor->pickerAnimationPanel, &editor->widget19B58);
  SetSpriteAnimParams(&editor->widget1B800, MAIN_SPRITES, 0);
  SetAnimation(&editor->widget1B800, 0x94);
  AddDisplayChild(&editor->pickerFramePanel, &editor->widget1B800);
  SetSlideOutLeft(&editor->pickerWidgets[PICKER_BACK_BUTTON], 48);
  for (int i = 0; i < 2; i++) {
    MoveDisplayObjectBy(&editor->pickerWidgets[i + PICKER_NAME_WIDGETS], 72, 0, 8, 4);
    SetMotionReverse(&editor->pickerWidgets[i + PICKER_NAME_WIDGETS], 1);
  }
  editor->pickerWidgets[PICKER_NAME_WIDGETS + 1].receiver = RECEIVER(editor);
  SET_STEP(editor->pickerWidgets[PICKER_NAME_WIDGETS + 1].callback, PAINT_CB_DRAW_ANIMATION_NAME);

  /* Cursors of the tools. */
  SetSpriteAnimParams(&editor->toolCursors[0], TOP_SPRITES, 0);
  SetPriority(&editor->toolCursors[0], 1);
  SetControlVisibility(&editor->toolCursors[0], 0);
  editor->toolCursors[0].imageEngine = 0x18;
  SetSpriteAnimParams(&editor->toolCursors[1], TOP_SPRITES, 0);
  SetPriority(&editor->toolCursors[1], 1);
  SetControlVisibility(&editor->toolCursors[1], 0);
  editor->toolCursors[1].imageEngine = 0x28;
  SetCanvasFrameSprites(editor);
  SetSpriteAnimParams(&editor->toolCursors[2], MAIN_SPRITES, 0);
  SetControlVisibility(&editor->toolCursors[2], 0);
  editor->toolCursors[2].receiver = RECEIVER(editor);
  editor->toolCursors[2].imageEngine = 0x38;
  editor->toolCursors[2].touchDisabled = 1;
  SetAnimation(&editor->toolCursors[2], 0x2C);
  SetBit0(&editor->toolCursors[2].image[23], 1);
  UpdateSpriteImageMatrix(editor->toolCursors[2].image);
  SET_STEP(editor->toolCursors[2].callbackA4, PAINT_CB_HIDE_CURSOR);
  SetSpriteAnimParams(&editor->toolCursors[TOOL_HIGHLIGHT], MAIN_SPRITES, 0);
  SetControlVisibility(&editor->toolCursors[TOOL_HIGHLIGHT], 0);
  editor->toolCursors[TOOL_HIGHLIGHT].receiver = RECEIVER(editor);
  editor->toolCursors[TOOL_HIGHLIGHT].imageEngine = 0x38;
  SetPriority(&editor->toolCursors[TOOL_HIGHLIGHT], 3);
  editor->toolCursors[TOOL_HIGHLIGHT].touchDisabled = 1;
  SET_STEP(editor->toolCursors[TOOL_HIGHLIGHT].callback, PAINT_CB_UPDATE_HIGHLIGHT);
  SetSpriteAnimParams(&editor->toolCursors[4], MAIN_SPRITES, 0);
  SetControlVisibility(&editor->toolCursors[4], 0);
  editor->toolCursors[4].imageEngine = 0x38;
  editor->toolCursors[4].touchDisabled = 1;
  for (int i = 0; i < 2; i++) {
    int engine = i == 0 ? GRAPHICS_MAIN_ENGINE : GRAPHICS_SUB_ENGINE;
    SetSpriteAnimParams(&editor->sweepWidgets[i], MAIN_SPRITES, 0);
    SetControlVisibility(&editor->sweepWidgets[i], 0);
    SetEngine(&editor->sweepWidgets[i], engine);
    DisableTouch(&editor->sweepWidgets[i]);
  }

  for (int i = 0; i < GRAPHICS_CANVAS_FRAMES; i++) {
    /* The animation player on the top screen. */
    SetSpriteAnimParams(&editor->backdropSprites[i], TOP_SPRITES, 0);
    SetAnimation(&editor->backdropSprites[i], 0x66);
    SetPriority(&editor->backdropSprites[i], 3);
    editor->backdropSprites[i].imageEngine = 0x28;
    {
      SpriteImage picture;
      InitSpriteImage(&picture);
      picture.cells = editor->spriteParams[0];
      picture.animations = editor->spriteParams[1];
      if (picture.animations != 0) {
        InitSpriteImageAnimation(&picture);
        SetSpriteAnimationIndex(&picture, 0);
      }
      SetSpriteAnimationIndex(&picture, 0x99);
      SetSpriteAnimParams(&editor->objectFrameSprites[i], PICTURE_SPRITES,
                          (u16)GetSpriteTileNumber(&picture));
      DestructSpriteImage(&picture);
    }
    SetAnimation(&editor->objectFrameSprites[i], i);
    editor->objectFrameSprites[i].imageEngine = 0x28;
    SetSpriteAnimParams(&editor->frameBorders[i], TOP_SPRITES, 0);
    editor->frameBorders[i].imageEngine = 0x28;
    SetSpriteAnimParams(&editor->frameNumbers[i], TOP_SPRITES, 0);
    SetAnimation(&editor->frameNumbers[i], i + 0x88);
    editor->frameNumbers[i].imageEngine = 0x28;
    MoveGraphicsWidget(&editor->frameNumbers[i], -12 - (editor->objectSize + 1) * 8, -12);
    AddDisplayChild(&editor->playerFrames[i], &editor->backdropSprites[i]);
    AddDisplayChild(&editor->playerFrames[i], &editor->frameBorders[i]);
    AddDisplayChild(&editor->playerFrames[i], &editor->objectFrameSprites[i]);
    AddDisplayChild(&editor->playerFrames[i], &editor->frameNumbers[i]);
    AddDisplayChild(&editor->playerList, &editor->playerFrames[i]);
    SetSpriteAnimParams(&editor->playerNumbers[i], TOP_SPRITES, 0);
    editor->playerNumbers[i].imageEngine = 0x28;
    editor->playerNumbers[i].x = i * 11 + 169;
    editor->playerNumbers[i].y = 122;
    SetControlVisibility(&editor->playerNumbers[i], 0);
  }
  for (int i = 0; i < GRAPHICS_CANVAS_FRAMES; i++)
    AddDisplayChild(&editor->playerList, &editor->playerNumbers[i]);
  editor->playerList.receiver = RECEIVER(editor);
  SetLocked(&editor->playerList.flags20, 1);
  SetSpriteAnimParams(&editor->playerWidgets[PLAYER_SPEED], TOP_SPRITES, 0);
  editor->playerWidgets[PLAYER_SPEED].imageEngine = 0x28;
  editor->playerWidgets[PLAYER_SPEED].x = 184;
  editor->playerWidgets[PLAYER_SPEED].y = 104;
  SetControlVisibility(&editor->playerWidgets[PLAYER_SPEED], 0);
  AddDisplayChild(&editor->playerList, &editor->playerWidgets[PLAYER_SPEED]);
  SetSpriteAnimParams(&editor->playerWidgets[PLAYER_PLAYING], TOP_SPRITES, 0);
  editor->playerWidgets[PLAYER_PLAYING].imageEngine = 0x28;
  SetAnimation(&editor->playerWidgets[PLAYER_PLAYING], 0xCA);
  editor->playerWidgets[PLAYER_PLAYING].x = 128;
  editor->playerWidgets[PLAYER_PLAYING].y = 54;
  SetControlVisibility(&editor->playerWidgets[PLAYER_PLAYING], 0);
  AddDisplayChild(&editor->playerList, &editor->playerWidgets[PLAYER_PLAYING]);
  SetSpriteAnimParams(&editor->playerWidgets[PLAYER_EDITED_MARK], TOP_SPRITES, 0);
  editor->playerWidgets[PLAYER_EDITED_MARK].imageEngine = 0x28;
  SetAnimation(&editor->playerWidgets[PLAYER_EDITED_MARK], 0x94);
  AddDisplayChild(&editor->playerList, &editor->playerWidgets[PLAYER_EDITED_MARK]);
  SetSpriteAnimParams(&editor->playerWidgets[PLAYER_CURSOR], TOP_SPRITES, 0);
  editor->playerWidgets[PLAYER_CURSOR].imageEngine = 0x28;
  AddDisplayChild(&editor->playerList, &editor->playerWidgets[PLAYER_CURSOR]);
  FADE(editor)->receiver = RECEIVER(editor);
  SetBit0(&editor->fadeControl[0x21], 1);

  /* The scene draws its controls in this order. */
  AddDisplayChild(&SCENE(editor)->control, &editor->canvasControl);
  AddDisplayChild(&SCENE(editor)->control, &editor->pageItemGroup);
  AddDisplayChild(&SCENE(editor)->control, &editor->colorGroup);
  AddDisplayChild(&SCENE(editor)->control, &editor->tool9OptionGroup);
  AddDisplayChild(&SCENE(editor)->control, &editor->selectionOptionGroup);
  AddDisplayChild(&SCENE(editor)->control, &editor->stampCategoryGroup);
  AddDisplayChild(&SCENE(editor)->control, &editor->textOptionGroup);
  AddDisplayChild(&SCENE(editor)->control, &editor->shapeGroup);
  AddDisplayChild(&SCENE(editor)->control, &editor->toolGroup);
  AddDisplayChild(&SCENE(editor)->control, &editor->colorMark);
  AddDisplayChild(&SCENE(editor)->control, &editor->pageItemMark);
  AddDisplayChild(&SCENE(editor)->control, &editor->buttonList);
  AddDisplayChild(&SCENE(editor)->control, &editor->frameList);
  AddDisplayChild(&SCENE(editor)->control, &editor->toolPanelList);
  AddDisplayChild(&SCENE(editor)->control, &SCENE(editor)->promptList);
  AddDisplayChild(&SCENE(editor)->control, &editor->subPanelList);
  AddDisplayChild(&SCENE(editor)->control, &editor->textColorList);
  AddDisplayChild(&SCENE(editor)->control, &editor->fontList);
  AddDisplayChild(&SCENE(editor)->control, &editor->speedList);
  AddDisplayChild(&SCENE(editor)->control, &editor->toolCursors[0]);
  AddDisplayChild(&SCENE(editor)->control, &editor->toolCursors[1]);
  AddDisplayChild(&SCENE(editor)->control, &editor->pickerAnimationPanel);
  AddDisplayChild(&SCENE(editor)->control, &editor->pickerFramePanel);
  AddDisplayChild(&SCENE(editor)->control, &editor->pickerList);
  AddDisplayChild(&SCENE(editor)->control, &editor->toolCursors[2]);
  AddDisplayChild(&SCENE(editor)->control, &editor->toolCursors[TOOL_HIGHLIGHT]);
  AddDisplayChild(&SCENE(editor)->control, &editor->toolCursors[4]);
  AddDisplayChild(&SCENE(editor)->control, &editor->playerList);
  AddDisplayChild(&SCENE(editor)->control, &editor->slidePanel);
  AddDisplayChild(&SCENE(editor)->control, &editor->sweepWidgets[0]);
  AddDisplayChild(&SCENE(editor)->control, &editor->sweepWidgets[1]);
  AddDisplayChild(&SCENE(editor)->control, editor->controlC84);
  AddDisplayChild(&SCENE(editor)->control, &editor->widget1BF04);
  AddDisplayChild(&SCENE(editor)->control, SCENE(editor)->panel);
  AddDisplayChild(&SCENE(editor)->control, MASK(editor));
  AddDisplayChild(&SCENE(editor)->control, FADE(editor));
  AddDisplayChild(&SCENE(editor)->control, SCRIPT(editor));
  if (ResumeTutorialScript(SCRIPT(editor)) != 0) {
    SetUpSceneBalloon(editor);
    HideMask(MASK(editor));
    MASK(editor)->receiver = RECEIVER(editor);
    SetSpriteAnimParams(&editor->widget1BF04, MAIN_SPRITES, 0);
    ATTACH(&editor->widget1BF04, (MenuLayout *)gPaintBalloonLayout);
    SetControlVisibility(&editor->widget1BF04, 0);
    editor->widget1BF04.pad18[0] = 1;
    SetUpEventProcSprite(SCRIPT(editor), MAIN_SPRITES, 0, 190);
    SCRIPT(editor)->list.receiver = RECEIVER(editor);
    SCRIPT(editor)->animation = (MenuSprite *)FADE(editor);
    SCRIPT(editor)->balloon = (TutorialBalloon *)(SCENE(editor)->panel);
    SCRIPT(editor)->control120 = (MenuSprite *)&editor->widget1BF04;
    SCRIPT(editor)->mask = MASK(editor);
    SCRIPT(editor)->promptList = (int)(&SCENE(editor)->promptList);
    SCRIPT(editor)->promptTiles = (int)&editor->tilemaps[9];
    SCRIPT(editor)->unknownD8 = 0x200;
    SET_STEP(SCRIPT(editor)->callback2F8, PAINT_CB_SCRIPT_2F8);
    SET_STEP(SCRIPT(editor)->callback2E0, PAINT_CB_SCRIPT_2E0);
  }

  /* Fourteen colours per page of the palette picture. */
  editor->subEditItem =
      (gGraphicsColorPage - ((int)editor->images2524[0].heightTiles / 2 - (IsComic() ? 1 : 2))) * 14 +
      gGraphicsEditColor;
  /* The pen, the selection and the canvases. */
  InitCanvasSurface(&editor->glyphSurface, 4, 4);
  editor->brushMask = gBrushMask1;
  editor->selectionData = editor->selectionPixels;
  editor->selectionWidth = 16;
  editor->selectionHeight = 16;
  for (int i = 0; i < GRAPHICS_CANVAS_FRAMES; i++) {
    *(const u8 ***)editor->canvas[i][0].pad28 = &editor->brushMask;
    *(const u8 ***)editor->canvas[i][1].pad28 = &editor->brushMask;
  }
  editor->optionPage = gGraphicsColorPage;
  editor->optionToggle = 0;
  editor->optionValue = 0;
  PlaceColorMark(editor);
  DrawPatternToolIcon(editor, 0x38);
  RenderColorButtonIcons(editor);

  if (gGraphicsEditTarget == GRAPHICS_EDIT_BACKGROUND ||
      gGraphicsEditTarget == GRAPHICS_EDIT_BACKGROUND_PART)
    gGraphicsEditFrame = 0;
  switch (gGraphicsEditTarget) {
  case GRAPHICS_EDIT_BACKGROUND:
  case GRAPHICS_EDIT_COMIC_PANEL:
  case GRAPHICS_EDIT_BACKGROUND_PART:
  case GRAPHICS_EDIT_OBJECT_PART:
  case GRAPHICS_EDIT_COMIC_PANEL_PART:
    ResetGraphicsCanvasForAssetType(editor, gGraphicsEditFrame,
                                    GetGraphicsEditTargetData(editor, gGraphicsEditTarget,
                                                              gGraphicsEditFrame));
    UploadTileLayer(&editor->mainLayers[gGraphicsEditFrame]);
    UploadTileLayer(&editor->subLayers[gGraphicsEditFrame]);
    break;
  case GRAPHICS_EDIT_OBJECT:
    for (int i = 0; i < GRAPHICS_CANVAS_FRAMES; i++) {
      ResetGraphicsCanvasForAssetType(editor, i, GetGraphicsEditTargetData(editor, gGraphicsEditTarget, i));
      UploadTileLayer(&editor->subLayers[i]);
    }
    UploadTileLayer(&editor->mainLayers[gGraphicsEditFrame]);
    CopyCanvasLayerBuffer(&editor->backgroundUnderObject, &editor->mainCanvas[gGraphicsEditFrame]);
    break;
  }
  switch (gGraphicsEditTarget) {
  case GRAPHICS_EDIT_BACKGROUND_PART:
    LoadRecordBackgroundPart(editor, gGraphicsPartSource);
    break;
  case GRAPHICS_EDIT_OBJECT_PART:
    LoadRecordFramePart(editor, gGraphicsPartSource, gGraphicsEditObject, gGraphicsEditAnimation,
                        gGraphicsEditFrame);
    break;
  }
  /* Look at the middle of the canvas. */
  editor->targetScrollX = editor->canvasWidth / 2;
  editor->targetScrollY = editor->canvasHeight / 2;
  ClampCanvasScrollAndUpdateArrows(editor);
  DrawSelectionFrame(editor);
  ShowEditedImageOnSubScreen(editor);
  switch (gGraphicsEditTarget) {
  case GRAPHICS_EDIT_BACKGROUND:
    DrawSpriteText_0203753c(&editor->slideWidgets[4], TitleOf(gSaveManager.EditedGame()));
    break;
  case GRAPHICS_EDIT_OBJECT:
    DrawSpriteText_0203753c(&editor->slideWidgets[4], TitleOf(gSaveManager.EditedGameSlot()));
    DrawSpriteText_020375f0(&editor->slideWidgets[2],
                            GetObjectName(gSaveManager.EditedGameSlot(), gGraphicsEditObject));
    DrawEditedAnimationName(editor);
    LoadBackgroundBehindObject(editor);
    RenderPreviousFrameOnionSkin(editor);
    UpdateFrameIndicator(editor);
    UpdateFrameAddDeleteButtons(editor);
    UpdatePlayButtonIcon(editor, 1);
    UpdateFrameAnimationControls(editor);
    UpdateFrameOverlayButton(editor);
    UpdateGraphicsMenuObjects(editor, 1);
    break;
  case GRAPHICS_EDIT_COMIC_PANEL:
  case GRAPHICS_EDIT_COMIC_PANEL_PART:
    (gSaveManager.EditedGameSlot() + gGraphicsEditFrame)[COMIC_PANEL_STARTED] = 1;
    DrawSpriteText_0203753c(&editor->slideWidgets[4], TitleOf(gSaveManager.EditedGameSlot()));
    break;
  case GRAPHICS_EDIT_BACKGROUND_PART:
  case GRAPHICS_EDIT_OBJECT_PART:
    DrawSpriteText_0203753c(&editor->slideWidgets[4], TitleOf(gSaveManager.EditedGame()));
    SetAnimation(&editor->slideWidgets[1], 0xC0);
    DrawSpriteText_020375f0(&editor->slideWidgets[2],
                            GetMessageString(gMessageBank, gGraphicsPartNameMessage));
    break;
  }

  /* Only the first five tools are kept from the last visit. */
  editor->previousTool = gGraphicsLastTool;
  if (editor->previousTool >= 5)
    editor->previousTool = 1;
  InitializePromptTextLayers(editor,
                             GetMessageString(gMessageBank, gToolButtonLayouts[editor->previousTool].hint),
                             1, 1);
  if (gEditLock != 3) {
    switch (gGraphicsEditTarget) {
    case GRAPHICS_EDIT_BACKGROUND:
      ShowBarTextThenDefault(editor, GetMessageString(gMessageBank, 0xF009E));
      break;
    case GRAPHICS_EDIT_OBJECT:
      ShowBarTextThenDefault(editor, GetMessageString(gMessageBank, 0xF00A1));
      break;
    case GRAPHICS_EDIT_COMIC_PANEL:
      ShowBarTextThenDefault(editor, GetMessageString(gMessageBank, 0xF00A0));
      break;
    case GRAPHICS_EDIT_BACKGROUND_PART:
    case GRAPHICS_EDIT_OBJECT_PART:
    case GRAPHICS_EDIT_COMIC_PANEL_PART:
      ShowBarTextThenDefault(editor, GetMessageString(gMessageBank, 0xF009F));
      break;
    }
  } else {
    ShowDefaultBarText(editor);
    SlideHelpTextOut(editor);
    FinishHelpTextSlide(editor);
    SetControlVisibility(&editor->toolPanel[0], 0);
    SetMotionReverse(&editor->toolPanel[5], 0);
    JumpObjectMotionToEnd(&editor->toolPanel[5]);
  }
  if (IsGraphicsEditLocked(editor) != 0) {
    SlideHelpTextOut(editor);
    FinishHelpTextSlide(editor);
  }
  ClearVramTile(0x14, 0);
  ClearVramTile(0x15, 0);
  ClearVramTile(0x17, 0);
  ClearVramTile(0x17, 1);
  ClearVramTile(0x24, 0);
  ClearVramTile(0x27, 0);
  ClearVramTile(0x27, 1);
  SelectRadioButton(&editor->toolGroup, editor->previousTool);
  SelectRadioButton(&editor->shapeGroup, 0);
  SelectRadioButton(&editor->stampCategoryGroup, 0);
  SelectRadioButton(&editor->textOptionGroup, 0);
  SelectRadioButton(&editor->selectionOptionGroup, 0);
  SelectRadioButton(&editor->tool9OptionGroup, 0);
  SelectRadioButton(&editor->colorGroup, gGraphicsEditColor);
  SelectRadioButton(&editor->pageItemGroup, editor->textItem);
  RefreshGraphicsCanvasControls(editor);
  switch (editor->toolGroup.selected) {
  case 0:
    editor->brushMask = gBrushMask0;
    break;
  case 1:
    editor->brushMask = gBrushMask1;
    break;
  case 2:
    editor->brushMask = gBrushMask2;
    break;
  case 3:
    editor->brushMask = gBrushMask3;
    break;
  case 6:
    editor->brushMask = 0;
    break;
  }
  SetAnimation(&editor->toolPanel[0], gToolButtonLayouts[editor->previousTool].animations[0]);
  SetControlVisibility(&editor->toolPanel[8], gGraphicsEditTarget == GRAPHICS_EDIT_COMIC_PANEL);
  SetEntryAnimation(&editor->toolPanel[8], 0, gGraphicsEditFrame);
  HideLockedEditorControls(editor);
  StartDisplayFade(FADE(editor), 1, 16, 1, 1);
  FADE(editor)->done = gNoCallback;
  /* A creation with the title "Mario Paint" gets its own music. */
  void *paint = GetMessageString(gMessageBank, 0xE0022);
  u8 *title;
  switch (gGraphicsEditTarget) {
  case GRAPHICS_EDIT_COMIC_PANEL:
  case GRAPHICS_EDIT_COMIC_PANEL_PART:
    title = TitleOf(gSaveManager.EditedGame());
    break;
  default:
    title = TitleOf(gSaveManager.EditedGame());
    break;
  }
  editor->isMarioPaint = strcmp(title, paint) == 0;
  LoadScreenSoundGroup(gSound, editor->isMarioPaint ? 27 : 25);
  if (IsSaveFlag2ClearOrEditLocked() != 0)
    PlayMusicOnce(gSound, editor->isMarioPaint ? 271 : 356);
  JumpObjectMotionToEnd(&editor->buttons[22]);
  JumpObjectMotionToEnd(&editor->buttons[23]);
}
