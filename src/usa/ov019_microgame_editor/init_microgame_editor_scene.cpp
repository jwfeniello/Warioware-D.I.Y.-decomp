typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;

#include "wwdiy/canvas.h"
#include "wwdiy/display.h"
#include "wwdiy/menu_ui.h"
#include "wwdiy/microgame_editor.h"
#include "wwdiy/save_access.h"
#include "wwdiy/scene.h"

/* The scene as the receiver of its callbacks: its control base, at 0x38. The
 * conversion to it tests for null; &editor->control compiles differently. */
struct SceneHead {
    u8 pad[0x38];
};
struct SceneControlBase {
    u8 entry;
};
struct EditorScene : SceneHead, SceneControlBase {};
typedef void (EditorScene::*EditorStep)();
typedef void (SceneControlBase::*ControlStep)();
#define RECEIVER ((void *)static_cast<SceneControlBase *>((EditorScene *)editor))
/* Entry `index` of gMicrogameEditorCallbacks as a callback of the control base. */
#define EDITOR_CALLBACK(index) static_cast<ControlStep>(((EditorStep *)gMicrogameEditorCallbacks)[index])
#define SET_CALLBACK(slot, index) (*(ControlStep *)&(slot) = EDITOR_CALLBACK(index))

extern "C" {
void InitLessonCursorShown(MicrogameEditor *);
void InitializeScenePromptControls(MicrogameEditor *);
void LoadMessageBank(void *banks, int bank);
void ResetScreenSettings(ScreenSettings *);
void ApplyDisplaySettings(ScreenSettings *);
void ResetBackgroundLayers(BgLayer *);
void SetTilemapFormatAndSize(BgLayer *, short size, int format);
void ResetAllBackgroundLayers(BgLayer *);
void SetRomDirectory(const void *directory);
void LoadCharacterGraphicsFile(int target, const void *path, int offset, int compressed);
void LoadPaletteFileForTarget(void *palettes, int target, const void *path, int offset);
void LoadEditorBackgrounds(MicrogameEditor *, int updatePalettes);
void LoadScreenTilemap(void *tilemap, const void *path, int offset, int compressed);
void LoadObjCharFile(int target, const void *path, int offset, int compressed);
int LoadCellBankFile(int *cells, const void *path, int compressed);
int LoadAnimationBankFile(int *animations, const void *path, int compressed);
void ClearVramTile(int target, int tile);
int LoadCanvasCharFileWithFormat(void *canvas, const void *path, int offset, int compressed);
int LoadCanvasCharFile(void *canvas, const void *path, int offset, int compressed);
void InitCanvasSurface(void *canvas, int widthTiles, int heightTiles);
void LoadSceneExtendedPalettes(void);
int RebuildObjectOrder(u8 *game);
void SetMicrogameDisplayGame(EditorDisplay *, u8 *game, int target);
void ReloadMicrogameDisplayArt(EditorDisplay *);
unsigned NextMicrogameRandomValue(void *random);
void ResetMicrogameRuntime(MicrogameRuntime *, int seed);
void AttachSpriteWidgetToVector(EditorPanel *, EditorControl *, const void *layouts, int count, void *receiver,
                                int cells, int animations, int character);
void SetSlideOutDown(void *, int distance), SetDiagonalSlideOutMotion(void *, int distance),
    SetSlideInFromBottomLeft(void *, int distance), SetSlideInFromRight(void *, short distance),
    SetSlideInFromTop(void *, int distance), SetSlideInFromLeft(void *, int distance),
    SetSlideInFromBottom(void *, int distance), SetSlideOutLeft(void *, int distance),
    StartWidgetMotionSequence(void *);
int IsEditedGameComplete(MicrogameEditor *);
int IsNewRuleLocked(MicrogameEditor *);
void SetEntryAnimation(EditorControl *, int state, int offset);
void SetControlVisibility(void *, unsigned char visible);
void FinishSpriteImageAnimation(void *image);
void SetEditorPlaybackSpeedWidget(MicrogameEditor *, int held);
void MoveDisplayObjectSidewaysThen(void *, short dx, unsigned short frames, void *receiver, SceneCallback done);
void JumpMotionToEnd(void *motion);
int InsertChild(EditorPanel *, void *child, int index);
int AddDisplayChild(void *container, void *child);
/* AddDisplayChild again, declared without its result. An unused result
 * still takes part in the register allocation; the retail code of the
 * layer order view comes out only when the call that adds the diagonal
 * card has none, that of the scene's own children only with it. */
void AddDiagonalCard(void *container, void *child);
void SetSpriteAnimParams(EditorControl *, int cells, int animations, int character);
void SetSpriteAnimationIndex(void *image, short sequence);
void ClearMotion(void *motion);
void PushAnimationChangeKeyframe(void *motion, int time, int animation);
short GetDisplayObjectX(void *);
short GetDisplayObjectY(void *);
void StartWidgetMotionToPosition(void *, short x, short y, unsigned short start, unsigned short end, unsigned char curve);
void AnimateEditorSlotControlMove(MicrogameEditor *, int from, int to);
void MoveLeftThen(void *, int distance, unsigned short frames, void *receiver, ControlStep done);
void MoveDisplayObjectTo(void *, short x, int y, unsigned short frames, unsigned char curve);
int GetSpriteTileNumber(void *image);
void SetWidgetListVisibility(void *container, int visible);
int ResumeTutorialScript(void *script);
void SetUpSceneBalloon(MicrogameEditor *);
void HideMask(void *mask);
void SetUpEventProcSprite(void *script, int cells, int animations, int character, short animation);
void SetChildrenReceiver(void *container, void *receiver);
void InitializePromptTextLayers(MicrogameEditor *, const char *message, u8 alternate, int attach);
void *GetMessageString(void *banks, int message);
void ShowBarTextThenDefault(MicrogameEditor *, void *text);
void SlideHelpTextOut(MicrogameEditor *);
void FinishHelpTextSlide(MicrogameEditor *);
void FillCanvas(void *canvas, int color);
void FillCanvasRect(void *canvas, int x, int y, unsigned width, unsigned height, int color);
int HasBackgroundPixels(u8 *game);
void WritePackedTileRegion(void *canvas, u8 *packed);
void SetTileLayer(void *layer, void *canvas, u32 target, unsigned short tile);
void DrawWorkCreationTitle(EditorControl *);
void DrawAllObjectSlotPreviews(MicrogameEditor *);
void RefreshEditorObjectToolbar(MicrogameEditor *, int reset, int refresh, int mode);
int IsSaveFlag2ClearOrEditLocked(void);
void PlaySoundIfEnabled(void *player, int sound);
void JumpObjectMotionToEnd(void *);
int HasAnyMicrogameObject(u8 *game);
void SelectEditorObjectsTab(MicrogameEditor *, void *button);
int LoadScreenSoundGroup(void *sound, int group);
void StartDisplayFade(void *fade, int mode, int duration, int hold, unsigned char toBlack);

extern SceneCallback gNoCallback;
extern int gEditLock;
extern u8 gSound[], gMessageBank[], gRandom[];
extern BgLayer gBgLayers[], gMainBg1, gMainBg2, gMainBg3, gSubBg0, gSubBg1, gSubBg3;
extern ScreenSettings gScreens[];
extern u8 gMicrogameEditorCallbacks[0x874];
/* Layout tables of the panels' controls (EditorButtonLayout records). */
extern u8 InitMicrogameEditorScene_data_02208a3c[], InitMicrogameEditorScene_data_02208abc[],
    InitMicrogameEditorScene_data_02208afc[], InitMicrogameEditorScene_data_02208b3c[],
    InitMicrogameEditorScene_data_02208b7c[], InitMicrogameEditorScene_data_02208bfc[],
    InitMicrogameEditorScene_data_02208c7c[], InitMicrogameEditorScene_data_02208d3c[],
    InitMicrogameEditorScene_data_02208e3c[], InitMicrogameEditorScene_data_02208f7c[],
    InitMicrogameEditorScene_data_022090bc[], InitMicrogameEditorScene_data_022091fc[],
    InitMicrogameEditorScene_data_0220933c[], InitMicrogameEditorScene_data_022094bc[],
    InitMicrogameEditorScene_data_0220967c[], InitMicrogameEditorScene_data_0220993c[],
    gAreaControlLayout[], gArtButtonLayout[], gArtPlaybackButtonLayout[],
    gDirectionButtonLayout[], gEditorObjectButtonLayout[], gEditorToolbarLayout[],
    gOptionButtonLayout[], gPositionControlLayout[], gRowButtonLayout[], gRuleButtonLayout[],
    gRuleItemButtonLayout[], gSpeedButtonLayout[], gTimeControlLayout[],
    gTimeRangeControlLayout[], gTrialPlayButtonLayout[], target_02209c3c[], target_0220c870[];
extern u8 InitMicrogameEditorScene_data_02208a7c[];
extern u8 gMicrogameEditorFolder[]; /* Menu/GTC */
extern u8 str_GTCEB_NCGR_P[], str_GTCEO0_NCLR[], str_GTCE0_NSCR[], str_GTCEOB_NCGR_P[],
    str_GTCEOT_NCGR_P[], str_GTCET_NCER[], str_GTCET_NANR[], str_GTCEB_NCER[], str_GTCEB_NANR[],
    str_GTCEBParts_NCGR_P[], str_GTCEOTab_NCGR_P[], str_GTCEBack0_NSCR[], str_GTCEBack1_NSCR[],
    str_GTCEBack2_NSCR[], str_GTCEBack3_NSCR[], str_GTCESel0_NSCR[], str_GTCESel1_NSCR[],
    str_GTCESel6_NSCR[], str_GTCESel7_NSCR[], str_GTCEPlace1_NSCR[], str_Menu_Misc_ov019[],
    str_MBaseBWindow1_NCGR[], str_MBaseOCanvasBg_NCGR_P_ov019[], str_MBaseWindow1_NSCR_ov019[],
    str_MBaseWindow2_NSCR_ov019[], str_MBaseWindow3_NSCR[];
}

/* A word of a screen's settings that wwdiy/scene.h does not name. */
#define SCREEN_WORD(screen, offset) (*(int *)((u8 *)&(screen) + (offset)))
#define GRAPHICS_BOTH_ENGINES (GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE)
#define EDITOR_PROMPT_BANK 0x14
#define EDITOR_HELP_BANK 0x15
#define EDITOR_SOUNDS 0x1e
#define EDITOR_MUSIC 0x168
#define GAME_BACKGROUND 0x100
#define EDITED_GAME ((u8 *)gSaveManager.writeRecord)
#define LENGTH_LONG 1

/* The cell and animation banks of the top and the bottom screen. */
#define TOP_CELLS editor->words24C8[4], editor->words24C8[5]
#define BOTTOM_CELLS editor->words24C8[6], editor->words24C8[7]
/* Makes the controls of a panel from their layout table. */
#define ATTACH_TOP(panel, controls, layouts, count)                                                \
    AttachSpriteWidgetToVector(&editor->panel, controls, layouts, count, RECEIVER, TOP_CELLS, 0)
#define ATTACH_BOTTOM(panel, controls, layouts, count)                                             \
    AttachSpriteWidgetToVector(&editor->panel, controls, layouts, count, RECEIVER, BOTTOM_CELLS, 0)

/* Bit fields of the controls: DisplayFlags (0x20), the motion's flags (0x2C)
 * and the OAM attributes (0x164). */
struct MotionFlags {
    u8 reversed : 1, rest : 7;
};
struct SpriteAttributes {
    u16 tile : 10, priority : 2, palette : 4;
};
#define FLAGS(object) ((DisplayFlags *)&(object)->flags)
#pragma always_inline on
static inline void SetLocked(EditorControl *control) { FLAGS(control)->locked = 1; }
static inline void SetLocked(EditorPanel *panel) { FLAGS(panel)->locked = 1; }
static inline void SetRunning(EditorControl *control, int on) { FLAGS(control)->running = on; }
static inline void SetRunning(EditorSprite *sprite, int on) { FLAGS(sprite)->running = on; }
static inline void SetEnabled(EditorControl *control, int on) { FLAGS(control)->enabled = on; }
static inline void SetEnabled(EditorPanel *panel, int on) { FLAGS(panel)->enabled = on; }
static inline void SetEnabled(EditorSprite *sprite, int on) { FLAGS(sprite)->enabled = on; }
static inline void SetReversed(EditorControl *control, int on) { ((MotionFlags *)&control->inputFlags)->reversed = on; }
static inline void SetReversed(EditorPanel *panel, int on) { ((MotionFlags *)&panel->inputFlags)->reversed = on; }
static inline void SetPriority(EditorControl *control, int priority) {
    ((SpriteAttributes *)&control->attr164)->priority = priority;
}
static inline void SetAnimation(EditorControl *control, int animation) {
    SetSpriteAnimationIndex(control->image, animation);
}
/* The attribute adds to the cell's own tile, so this one draws from tile
 * 0x300 + `offset`, where the name labels are. */
static inline void SetLabelTile(EditorControl *control, int offset) {
    int first = 0x300 - GetSpriteTileNumber(control->image) + offset;
    ((SpriteAttributes *)&control->attr164)->tile = first;
}
static inline void FinishMotion(EditorControl *control) { JumpMotionToEnd(control->animation); }

/* The scene's widgets that the header keeps as bytes. */
#define WIDGET(bytes) ((EditorControl *)editor->bytes)
#define SCRIPT ((EventProc *)editor->promptSprite)
#define CANVAS ((CanvasSurface *)editor->canvas2B878)
#define FADE ((SceneFade *)editor->listControl)

/* Sets up the microgame editor when the scene opens. In order: the message
 * banks 0x14 and 0x15, the screen layers, the GTCE* graphics, cells and
 * tilemaps of Menu/GTC and the window graphics of Menu/Misc, the two
 * displays and the preview runtime of the edited game; then every panel gets
 * its controls from its layout table, every control its slide, receiver and
 * callbacks, and the panels are hung under the scene's control in drawing
 * order. It ends with the opening notice 0x15001c ("This is the Assembly
 * area, where you assemble games."), the preview canvas (the game's
 * background, or blank), the object view and, for a game without objects, a
 * switch to the Objects tab. In a lesson the toolbar shows controls 1 and
 * 23-25 in place of control 0. */
extern "C" void InitMicrogameEditorScene(MicrogameEditor *editor) {
    if (gEditLock == EDIT_SESSION_LESSON)
        InitLessonCursorShown(editor);
    InitializeScenePromptControls(editor);
    LoadMessageBank(gMessageBank, EDITOR_PROMPT_BANK);
    LoadMessageBank(gMessageBank, EDITOR_HELP_BANK);
    ResetScreenSettings(gScreens);
    gScreens[SCREEN_MAIN].bg0ScreenSize = 1;
    SCREEN_WORD(gScreens[SCREEN_MAIN], 0x4c) = 1;
    gScreens[SCREEN_MAIN].bg3CharBase = 5;
    gScreens[SCREEN_SUB].bg0ScreenSize = 2;
    gScreens[SCREEN_SUB].bg1CharBase = 3;
    gScreens[SCREEN_SUB].bg2CharBase = 3;
    SCREEN_WORD(gScreens[SCREEN_SUB], 0x4c) = 2;
    gScreens[SCREEN_SUB].bg3CharBase = 5;
    SCREEN_WORD(gScreens[SCREEN_MAIN], 0x70) = 2;
    ApplyDisplaySettings(gScreens);
    ResetBackgroundLayers(gBgLayers);
    SetTilemapFormatAndSize(gBgLayers, 3, 0);
    SetTilemapFormatAndSize(&gMainBg1, 1, 0);
    SetTilemapFormatAndSize(&gMainBg2, 1, 0);
    SetTilemapFormatAndSize(&gMainBg3, 3, 0);
    SetTilemapFormatAndSize(&gSubBg0, 2, 0);
    SetTilemapFormatAndSize(&gSubBg1, 1, 0);
    SetTilemapFormatAndSize(&gSubBg3, 2, 0);
    ResetAllBackgroundLayers(gBgLayers);

    SetRomDirectory(gMicrogameEditorFolder);
    LoadCharacterGraphicsFile(GRAPHICS_BOTH_ENGINES | GRAPHICS_BG | 0, str_GTCEB_NCGR_P, 0, 1);
    LoadPaletteFileForTarget(gPalettes, GRAPHICS_BOTH_ENGINES | GRAPHICS_OBJ, str_GTCEO0_NCLR, 0);
    LoadEditorBackgrounds(editor, 1);
    LoadScreenTilemap(gBgLayers, str_GTCE0_NSCR, 0, 0);
    LoadObjCharFile(GRAPHICS_MAIN_ENGINE, str_GTCEOB_NCGR_P, 0, 1);
    LoadObjCharFile(GRAPHICS_SUB_ENGINE, str_GTCEOT_NCGR_P, 0, 1);
    editor->words24C8[0] = LoadCellBankFile(&editor->words24C8[4], str_GTCET_NCER, 0);
    editor->words24C8[1] = LoadAnimationBankFile(&editor->words24C8[5], str_GTCET_NANR, 0);
    editor->words24C8[2] = LoadCellBankFile(&editor->words24C8[6], str_GTCEB_NCER, 0);
    editor->words24C8[3] = LoadAnimationBankFile(&editor->words24C8[7], str_GTCEB_NANR, 0);
    ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 0, 0);
    ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 3, 0);
    ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 3, 0);
    ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 3, 1);
    LoadCanvasCharFileWithFormat(editor->images[0], str_GTCEBParts_NCGR_P, 0, 1);
    LoadCanvasCharFile(editor->images[2], str_GTCEOTab_NCGR_P, 0, 1);
    InitCanvasSurface(editor->images2848[2], 4, 4);
    LoadScreenTilemap(editor->tilemaps[0], str_GTCEBack0_NSCR, 0, 0);
    LoadScreenTilemap(editor->tilemaps[1], str_GTCEBack1_NSCR, 0, 0);
    LoadScreenTilemap(editor->tilemaps[2], str_GTCEBack2_NSCR, 0, 0);
    LoadScreenTilemap(editor->tilemaps[3], str_GTCEBack3_NSCR, 0, 0);
    LoadScreenTilemap(editor->tilemaps[4], str_GTCESel0_NSCR, 0, 0);
    LoadScreenTilemap(editor->tilemaps[5], str_GTCESel1_NSCR, 0, 0);
    LoadScreenTilemap(editor->tilemaps[6], str_GTCESel6_NSCR, 0, 0);
    LoadScreenTilemap(editor->tilemaps[7], str_GTCESel7_NSCR, 0, 0);
    LoadScreenTilemap(editor->tilemaps[8], str_GTCEPlace1_NSCR, 0, 0);
    SetRomDirectory(str_Menu_Misc_ov019);
    LoadCanvasCharFileWithFormat(editor->images[1], str_MBaseBWindow1_NCGR, 0, 0);
    LoadCanvasCharFileWithFormat(editor->images2848[3], str_MBaseOCanvasBg_NCGR_P_ov019, 0, 1);
    LoadScreenTilemap(editor->tilemaps[9], str_MBaseWindow1_NSCR_ov019, 0, 0);
    LoadScreenTilemap(editor->tilemaps[10], str_MBaseWindow2_NSCR_ov019, 0, 0);
    LoadScreenTilemap(editor->tilemaps[11], str_MBaseWindow3_NSCR, 0, 0);
    LoadSceneExtendedPalettes();

    RebuildObjectOrder(EDITED_GAME);
    DISPLAY_VIRTUAL(&editor->stageDisplay)->Reset();
    SetMicrogameDisplayGame(&editor->stageDisplay, EDITED_GAME, GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ);
    editor->stageDisplay.particles = &editor->confettiPanel;
    editor->stageDisplay.bgPalette = 1;
    editor->stageDisplay.objPalette = 1;
    editor->stageDisplay.extraOams = 2;
    ReloadMicrogameDisplayArt(&editor->stageDisplay);
    DISPLAY_VIRTUAL(&editor->ruleDisplay)->Reset();
    SetMicrogameDisplayGame(&editor->ruleDisplay, EDITED_GAME, GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ);
    ResetMicrogameRuntime(&editor->runtime, NextMicrogameRandomValue(gRandom));
    editor->runtime.game = EDITED_GAME;
    editor->runtime.paused = 1;

    /* The panels and their controls. */
    ATTACH_BOTTOM(panel29F0, editor->controls2AC8, gEditorToolbarLayout, 30);
    ATTACH_BOTTOM(panel55E8, editor->controls56C0, gTrialPlayButtonLayout, 9);
    ATTACH_TOP(panel63B0, editor->controls6488, InitMicrogameEditorScene_data_022094bc, 7);
    ATTACH_TOP(topBar, editor->topBarButtons, InitMicrogameEditorScene_data_0220933c, 6);
    ATTACH_BOTTOM(objectPanel, editor->objectButtons, gEditorObjectButtonLayout, 32);
    ATTACH_TOP(objectInfoPanel, editor->objectInfoControls, InitMicrogameEditorScene_data_0220993c, 12);
    ATTACH_TOP(previewPanel, editor->controlsEDB0, InitMicrogameEditorScene_data_02208d3c, 4);
    ATTACH_TOP(panelF370, &editor->controlF448, InitMicrogameEditorScene_data_02208abc, 1);
    ATTACH_TOP(panelF7E8, editor->controlsF8C0, InitMicrogameEditorScene_data_02208c7c, 3);
    ATTACH_TOP(panelFE28, editor->controlsFF00, InitMicrogameEditorScene_data_0220967c, 11);
    ATTACH_TOP(examplePanel, editor->exampleControls, InitMicrogameEditorScene_data_022091fc, 5);
    ATTACH_TOP(panel117F0, &editor->control118C8, InitMicrogameEditorScene_data_02208afc, 1);
    ATTACH_TOP(panel11A38, &editor->control11B10, InitMicrogameEditorScene_data_02208b3c, 1);
    ATTACH_TOP(listPanelA, editor->listControlsA, target_0220c870, 7);
    ATTACH_TOP(listPanelB, editor->listControlsB, target_02209c3c, 22);
    ATTACH_BOTTOM(rulePanel, editor->ruleButtons, gRuleButtonLayout, 8);
    ATTACH_BOTTOM(ruleItemPanel, editor->ruleItemButtons, gRuleItemButtonLayout, 13);
    ATTACH_BOTTOM(optionPanel, editor->optionButtons, gOptionButtonLayout, 11);
    ATTACH_BOTTOM(rowPanel, editor->rowButtons, gRowButtonLayout, 5);
    ATTACH_BOTTOM(artPanel, editor->artButtons, gArtButtonLayout, 33);
    ATTACH_BOTTOM(artPlaybackPanel, editor->artPlaybackButtons, gArtPlaybackButtonLayout, 10);
    ATTACH_BOTTOM(timePanel, editor->timeControls, gTimeControlLayout, 5);
    ATTACH_BOTTOM(timeCounter, editor->timeCounterControls, InitMicrogameEditorScene_data_02208e3c, 5);
    ATTACH_BOTTOM(timeRangePanel, editor->timeRangeControls, gTimeRangeControlLayout, 6);
    ATTACH_BOTTOM(rangeStartCounter, editor->rangeStartCounterControls, InitMicrogameEditorScene_data_02208f7c, 5);
    ATTACH_BOTTOM(rangeEndCounter, editor->rangeEndCounterControls, InitMicrogameEditorScene_data_022090bc, 5);
    ATTACH_BOTTOM(positionPanel, editor->positionControls, gPositionControlLayout, 3);
    ATTACH_BOTTOM(areaPanel, &editor->areaControl, gAreaControlLayout, 1);
    ATTACH_BOTTOM(speedPanel, editor->speedButtons, gSpeedButtonLayout, 6);
    ATTACH_BOTTOM(directionPanel, editor->directionButtons, gDirectionButtonLayout, 11);
    ATTACH_BOTTOM(confirmPanel, editor->confirmRowMarkers, InitMicrogameEditorScene_data_02208b7c, 2);
    ATTACH_BOTTOM(panel21678, &editor->control22DB8, InitMicrogameEditorScene_data_02208a3c, 1);
    ATTACH_BOTTOM(panel22F28, editor->controls23000, InitMicrogameEditorScene_data_02208bfc, 2);

    /* The toolbar: how each button slides in, and what a lesson changes. */
    SetSlideOutDown(&editor->controls2AC8[0], 32);
    SetDiagonalSlideOutMotion(&editor->controls2AC8[1], 32);
    SetSlideInFromBottomLeft(&editor->controls2AC8[2], 32);
    SetSlideInFromRight(&editor->controls2AC8[3], 32);
    SetSlideInFromTop(&editor->controls2AC8[4], 32);
    SetSlideInFromRight(&editor->controls2AC8[5], 32);
    SetSlideInFromRight(&editor->controls2AC8[6], 64);
    SetSlideInFromRight(&editor->controls2AC8[7], 64);
    SetSlideInFromRight(&editor->controls2AC8[8], 64);
    SetSlideInFromRight(&editor->controls2AC8[9], 64);
    SetSlideInFromRight(&editor->controls2AC8[10], 64);
    SetSlideInFromLeft(&editor->controls2AC8[11], 64);
    SetSlideInFromLeft(&editor->controls2AC8[12], 64);
    SetSlideInFromLeft(&editor->controls2AC8[13], 64);
    SetSlideInFromLeft(&editor->controls2AC8[14], 64);
    SetSlideInFromBottom(&editor->controls2AC8[15], 64);
    SetSlideInFromBottom(&editor->controls2AC8[16], 64);
    SetSlideInFromBottom(&editor->controls2AC8[17], 64);
    SetSlideInFromBottomLeft(&editor->controls2AC8[18], 32);
    SetSlideInFromBottom(&editor->controls2AC8[19], 32);
    SetSlideInFromBottom(&editor->controls2AC8[20], 32);
    SetSlideInFromBottom(&editor->controls2AC8[21], 32);
    SetSlideInFromBottom(&editor->controls2AC8[22], 32);
    SetSlideOutLeft(&editor->controls2AC8[23], 32);
    SetSlideOutLeft(&editor->controls2AC8[24], 32);
    SetSlideOutLeft(&editor->controls2AC8[25], 32);
    StartWidgetMotionSequence(&editor->controls2AC8[26]);
    StartWidgetMotionSequence(&editor->controls2AC8[27]);
    SetSlideInFromRight(&editor->controls2AC8[28], 64);
    SetSlideInFromLeft(&editor->controls2AC8[29], 64);
    SetEntryAnimation(&editor->controls2AC8[1], IsEditedGameComplete(editor), 0);
    SetPriority(&editor->controls2AC8[11], 3);
    SetPriority(&editor->controls2AC8[9], 3);
    SetPriority(&editor->controls2AC8[12], 3);
    SetPriority(&editor->controls2AC8[10], 3);
    SetControlVisibility(&editor->controls2AC8[0], gEditLock != EDIT_SESSION_LESSON);
    SetControlVisibility(&editor->controls2AC8[1], gEditLock == EDIT_SESSION_LESSON);
    SetControlVisibility(&editor->controls2AC8[23], gEditLock == EDIT_SESSION_LESSON);
    SetControlVisibility(&editor->controls2AC8[24], gEditLock == EDIT_SESSION_LESSON);
    SetControlVisibility(&editor->controls2AC8[25], gEditLock == EDIT_SESSION_LESSON);
    SetEntryAnimation(&editor->controls2AC8[26], 0, 1);
    FinishSpriteImageAnimation(editor->controls2AC8[26].image);
    SetControlVisibility(&editor->controls2AC8[28], !IsNewRuleLocked(editor));
    SetPriority(&editor->controls2AC8[4], 1);
    SetPriority(&editor->controls2AC8[26], 1);
    SetPriority(&editor->controls2AC8[27], 1);

    /* The playback controls. */
    SetSlideOutDown(&editor->panel55E8, 32);
    SET_CALLBACK(editor->controls56C0[7].hold8C, 170);
    SET_CALLBACK(editor->controls56C0[7].hold94, 169);
    SetEditorPlaybackSpeedWidget(editor, 0);
    SetControlVisibility(&editor->controls56C0[8], 0);
    for (int i = 4; i <= 6; i++)
        SetEntryAnimation(&editor->controls56C0[i], 0, i - 4 == editor->playbackSpeed);

    /* The time display and the top bar. */
    StartWidgetMotionSequence(&editor->panel63B0);
    SetLocked(&editor->panel63B0);
    SetEntryAnimation(&editor->controls6488[3], 0, editor->playbackSpeed * 2);
    editor->controls6488[3].imageF4 = 0;
    SetEntryAnimation(&editor->controls6488[1], 0, EDITED_GAME[GAME_LENGTH_SETTING] == LENGTH_LONG);
    SetControlVisibility(&editor->controls6488[6], 0);
    SetEnabled(&editor->topBar, 0);
    for (int i = 0; i < 2; i++) {
        MoveDisplayObjectSidewaysThen(&editor->topBarButtons[i], 72, 8, RECEIVER, gNoCallback);
        FinishMotion(&editor->topBarButtons[i]);
    }
    SetEntryAnimation(&editor->topBarButtons[5], 0, gEditLock);

    /* The stage: a touch area over it and two markers per object. */
    WIDGET(widget7CA0)->x = 128;
    WIDGET(widget7CA0)->y = 96;
    WIDGET(widget7CA0)->halfWidth = 96;
    WIDGET(widget7CA0)->halfHeight = 64;
    WIDGET(widget7CA0)->receiver = RECEIVER;
    SET_CALLBACK(WIDGET(widget7CA0)->onPress, 168);
    InsertChild(&editor->firstTabPanel, editor->widget7CA0, 0);
    for (int i = 0; i < EDITOR_OBJECTS; i++) {
        SetSpriteAnimParams(&editor->controls9468[i], BOTTOM_CELLS, 0);
        SetAnimation(&editor->controls9468[i], 0x34);
        SetPriority(&editor->controls9468[i], 2);
        editor->controls9468[i].id = 0x34;
        SetControlVisibility(&editor->controls9468[i], 0);
        SetLocked(&editor->controls9468[i]);
        SetEnabled(&editor->controls9468[i], 0);
        SetSpriteAnimParams(&editor->controls7ED8[i], BOTTOM_CELLS, 0);
        SetPriority(&editor->controls7ED8[i], 2);
        SetLocked(&editor->controls7ED8[i]);
        SetRunning(&editor->controls7ED8[i], 0);
        SetEnabled(&editor->controls7ED8[i], 0);
    }
    SetSpriteAnimParams(&editor->control7D68, BOTTOM_CELLS, 0);
    SetAnimation(&editor->control7D68, 0x4d);
    SetPriority(&editor->control7D68, 2);

    /* The info panel of the chosen object, with its art preview. */
    SetControlVisibility(&editor->objectInfoControls[11], 0);
    SetControlVisibility(&editor->objectInfoControls[10], 0);
    ClearMotion(editor->objectInfoControls[10].animation);
    PushAnimationChangeKeyframe(editor->objectInfoControls[10].animation, 0, -1);
    PushAnimationChangeKeyframe(editor->objectInfoControls[10].animation, 30, -1);
    SetReversed(&editor->objectInfoControls[10], 1);
    editor->artPreview.x = 136;
    editor->artPreview.y = 60;
    editor->artPreview.target = GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ;
    editor->artPreview.layer = 1;
    editor->artPreview.started = 1;
    editor->artPreview.receiver = RECEIVER;
    SET_CALLBACK(editor->artPreview.onUpdate, 167);
    SetEnabled(&editor->artPreview, 1);
    AddDisplayChild(&editor->objectInfoPanel, &editor->artPreview);
    editor->objectInfoPanel.receiver = RECEIVER;
    SetControlVisibility(&editor->objectInfoPanel, 0);
    SetLocked(&editor->objectInfoPanel);
    SET_CALLBACK(editor->objectInfoControls[1].onFinish, 166);
    SET_CALLBACK(editor->objectInfoControls[2].onFinish, 165);
    StartWidgetMotionToPosition(&editor->objectInfoControls[1], GetDisplayObjectX(&editor->objectInfoControls[1]) - 88,
                                GetDisplayObjectY(&editor->objectInfoControls[1]), 15, 29, 2);
    StartWidgetMotionToPosition(&editor->objectInfoControls[2], GetDisplayObjectX(&editor->objectInfoControls[2]) - 88,
                                GetDisplayObjectY(&editor->objectInfoControls[2]), 15, 29, 2);
    SetReversed(&editor->objectInfoControls[1], 1);
    SetReversed(&editor->objectInfoControls[2], 1);
    for (int i = 0; i < EDITOR_OBJECTS; i++) {
        EditorSprite *sprite = &editor->ruleDisplay.sprites[i];
        sprite->offsetY = 24;
        InsertChild(&editor->previewPanel, sprite, 0);
    }
    for (int i = 0; i <= 2; i++) {
        AnimateEditorSlotControlMove(editor, i, i + 1);
        FinishMotion(&editor->controlsEDB0[i]);
    }
    AddDisplayChild(&editor->previewPanel, &editor->panelF370);
    AddDisplayChild(&editor->previewPanel, &editor->panelF7E8);
    AddDisplayChild(&editor->previewPanel, &editor->panelFE28);
    AddDisplayChild(&editor->previewPanel, &editor->examplePanel);
    AddDisplayChild(&editor->previewPanel, &editor->panel117F0);
    AddDisplayChild(&editor->panelECD8, &editor->panel11A38);
    SetLocked(&editor->previewPanel);
    SetLocked(&editor->panelECD8);

    /* The pages of the preview panel on the top screen. */
    editor->spriteF6D0.x = 96;
    editor->spriteF6D0.y = 64;
    editor->spriteF6D0.offsetX = 32;
    editor->spriteF6D0.offsetY = 56;
    editor->spriteF6D0.target = GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ;
    editor->spriteF6D0.layer = 3;
    editor->spriteF6D0.started = 1;
    editor->spriteF6D0.playback = 2;
    AddDisplayChild(&editor->panelF370, &editor->spriteF6D0);
    editor->spriteF5B8.x = 96;
    editor->spriteF5B8.y = 64;
    editor->spriteF5B8.offsetX = 32;
    editor->spriteF5B8.offsetY = 56;
    editor->spriteF5B8.target = GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ;
    editor->spriteF5B8.layer = 3;
    editor->spriteF5B8.started = 1;
    editor->spriteF5B8.playback = 2;
    editor->spriteF5B8.switchMarker = &editor->controlsF8C0[1];
    editor->spriteF5B8.centreMarker = &editor->controlsF8C0[0];
    AddDisplayChild(&editor->panelF370, &editor->spriteF5B8);
    SetControlVisibility(&editor->panelF370, 0);
    editor->panelF370.receiver = RECEIVER;
    editor->controlsF8C0[1].id = 0x34;
    editor->spriteFD10.x = 100;
    editor->spriteFD10.y = 128;
    editor->spriteFD10.target = GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ;
    editor->spriteFD10.started = 1;
    editor->spriteFD10.playback = 2;
    editor->spriteFD10.switchMarker = &editor->controlsF8C0[1];
    editor->spriteFD10.centreMarker = &editor->controlsF8C0[0];
    AddDisplayChild(&editor->panelF7E8, &editor->spriteFD10);
    SetControlVisibility(&editor->panelF7E8, 0);
    editor->panelF7E8.receiver = RECEIVER;
    MoveLeftThen(&editor->controlsFF00[2], 88, 10, RECEIVER, EDITOR_CALLBACK(164));
    MoveLeftThen(&editor->controlsFF00[3], 88, 10, RECEIVER, EDITOR_CALLBACK(163));
    SET_CALLBACK(editor->controlsFF00[2].onRewound, 162);
    SET_CALLBACK(editor->controlsFF00[3].onRewound, 161);
    SetControlVisibility(&editor->controlsFF00[5], 0);
    SetPriority(&editor->controlsFF00[0], 2);
    editor->sprite10ED0.x = 128;
    editor->sprite10ED0.y = 128;
    editor->sprite10ED0.target = GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ;
    editor->sprite10ED0.layer = 1;
    editor->sprite10ED0.started = 1;
    editor->sprite10ED0.playback = 2;
    AddDisplayChild(&editor->panelFE28, &editor->sprite10ED0);
    SetControlVisibility(&editor->panelFE28, 0);
    editor->panelFE28.receiver = RECEIVER;
    SET_CALLBACK(editor->panelFE28.onUpdate, 160);
    editor->examplePanel.receiver = RECEIVER;
    SetControlVisibility(&editor->panel117F0, 0);
    SetPriority(&editor->control118C8, 2);
    SetPriority(&editor->control11B10, 2);
    for (int i = 0; i < 13; i++)
        SetPriority(&editor->ruleItemButtons[i], 1);
    for (int i = 0; i < 4; i++) {
        /* On the art buttons 20-23. */
        editor->artSlotPreviews[i].x = ((EditorButtonLayout *)gArtButtonLayout)[i + 20].x + 5;
        editor->artSlotPreviews[i].y = ((EditorButtonLayout *)gArtButtonLayout)[i + 20].y;
        editor->artSlotPreviews[i].layer = 1;
        editor->artSlotPreviews[i].playback = 0;
        AddDisplayChild(&editor->artPanel, &editor->artSlotPreviews[i]);
    }
    SetPriority(&editor->artButtons[32], 3);

    /* The set-up panels: time, position, area, direction. */
    SET_CALLBACK(editor->timeControls[4].hold8C, 71);
    SET_CALLBACK(editor->timeControls[4].hold94, 123);
    AddDisplayChild(&editor->timePanel, &editor->timeCounter);
    SET_CALLBACK(editor->timeRangeControls[4].hold8C, 121);
    SET_CALLBACK(editor->timeRangeControls[4].hold94, 195);
    SET_CALLBACK(editor->timeRangeControls[5].hold8C, 155);
    SET_CALLBACK(editor->timeRangeControls[5].hold94, 14);
    MoveDisplayObjectTo(&editor->rangeEndCounter, 0, -16, 8, 4);
    SetReversed(&editor->rangeEndCounter, 0);
    AddDisplayChild(&editor->timeRangePanel, &editor->rangeStartCounter);
    AddDisplayChild(&editor->timeRangePanel, &editor->rangeEndCounter);
    editor->positionSprite.playback = 0;
    editor->positionSprite.wordDC = 1;
    editor->positionSprite.x = 128;
    editor->positionSprite.y = 96;
    editor->positionSprite.receiver = RECEIVER;
    SET_CALLBACK(editor->positionSprite.onPress, 153);
    SET_CALLBACK(editor->positionSprite.hold8C, 152);
    SET_CALLBACK(editor->positionSprite.hold94, 67);
    SET_CALLBACK(editor->positionSprite.onUpdate, 150);
    editor->positionSprite.layer = 2;
    SetRunning(&editor->positionSprite, 1);
    SetEnabled(&editor->positionSprite, 1);
    InsertChild(&editor->positionPanel, &editor->positionSprite, 1);
    editor->referenceSprite.playback = 0;
    editor->referenceSprite.x = 128;
    editor->referenceSprite.y = 96;
    InsertChild(&editor->positionPanel, &editor->referenceSprite, 0);
    SET_CALLBACK(editor->areaControl.hold8C, 149);
    SET_CALLBACK(editor->areaControl.onUpdate, 148);
    ((DisplayFlags21 *)&editor->areaControl.touchState)->bit3 = 1;
    editor->sprite1F860.playback = 0;
    editor->sprite1F860.x = 128;
    editor->sprite1F860.y = 104;
    AddDisplayChild(&editor->directionPanel, &editor->sprite1F860);
    SetPriority(&editor->directionButtons[8], 1);
    SetPriority(&editor->directionButtons[9], 2);
    for (int i = 0; i < 2; i++)
        SetPriority(&editor->confirmRowMarkers[i], 1);

    /* The layer order view: a button per object, its label, number and place. */
    editor->controls23000[0].drawOrder = 20;
    SET_CALLBACK(editor->controls23000[0].onUpdate, 147);
    for (int i = 0; i < EDITOR_OBJECTS; i++) {
        SetSpriteAnimParams(&editor->controls21828[i], BOTTOM_CELLS, 0);
        SetAnimation(&editor->controls21828[i], i + 0x38);
        editor->controls21828[i].x = i * 11 + 54;
        editor->controls21828[i].y = 135 - i * 5;
        editor->controls21828[i].halfWidth = 12;
        editor->controls21828[i].halfHeight = 12;
        editor->controls21828[i].id = i;
        editor->controls21828[i].receiver = RECEIVER;
        SET_CALLBACK(editor->controls21828[i].onPress, 146);
        SET_CALLBACK(editor->controls21828[i].callback74, 145);
        SET_CALLBACK(editor->controls21828[i].hold8C, 144);
        SET_CALLBACK(editor->controls21828[i].hold94, 143);
        AddDiagonalCard(&editor->panel21750, &editor->controls21828[i]);
        /* The row in the list on the left. */
        SetSpriteAnimParams(&editor->controls24870[i], BOTTOM_CELLS, 0);
        SetAnimation(&editor->controls24870[i], 0xda);
        SetPriority(&editor->controls24870[i], 2);
        editor->controls24870[i].x = i + 92;
        editor->controls24870[i].y = 74 - i * 14;
        SetSpriteAnimParams(&editor->controls232E0[i], BOTTOM_CELLS, 0);
        SetAnimation(&editor->controls232E0[i], i + 0x38);
        SetPriority(&editor->controls232E0[i], 2);
        editor->controls232E0[i].x = i + 92;
        editor->controls232E0[i].y = 74 - i * 14;
        SetSpriteAnimParams(&editor->controls25E00[i], BOTTOM_CELLS, 0);
        SetAnimation(&editor->controls25E00[i], 0x2b);
        SetLabelTile(&editor->controls25E00[i], i * 4);
        SetPriority(&editor->controls25E00[i], 2);
        editor->controls25E00[i].x = i + 52;
        editor->controls25E00[i].y = 74 - i * 14;
        AddDisplayChild(&editor->panel22F28, &editor->controls24870[i]);
        AddDisplayChild(&editor->panel22F28, &editor->controls232E0[i]);
        AddDisplayChild(&editor->panel22F28, &editor->controls25E00[i]);
    }
    editor->panel21750.padBC[24] = 1;
    InsertChild(&editor->panel21678, &editor->panel21750, 0);
    for (int i = 0; i < 40; i++) {
        SetSpriteAnimParams(&editor->confetti[i], BOTTOM_CELLS, 0);
        SetAnimation(&editor->confetti[i], 0x79);
        editor->confetti[i].id = i;
        SetLocked(&editor->confetti[i]);
        editor->confetti[i].receiver = RECEIVER;
        AddDisplayChild(&editor->confettiPanel, &editor->confetti[i]);
    }
    editor->confettiPanel.receiver = RECEIVER;
    SetWidgetListVisibility(&editor->confettiPanel, 0);
    SetLocked(&editor->confettiPanel);
    SetEnabled(&editor->confettiPanel, 0);
    FADE->receiver = RECEIVER;
    ((DisplayFlags21 *)&editor->listControl[0x21])->blocksTouch = 1;

    AddDisplayChild(&editor->control, &editor->previewPanel);
    AddDisplayChild(&editor->control, &editor->panelECD8);
    AddDisplayChild(&editor->control, &editor->topBar);
    AddDisplayChild(&editor->control, &editor->listPanelB);
    AddDisplayChild(&editor->control, &editor->listPanelA);
    AddDisplayChild(&editor->control, &editor->objectInfoPanel);
    AddDisplayChild(&editor->control, &editor->panel21678);
    AddDisplayChild(&editor->control, &editor->panel22F28);
    AddDisplayChild(&editor->control, &editor->confirmPanel);
    AddDisplayChild(&editor->control, &editor->directionPanel);
    AddDisplayChild(&editor->control, &editor->speedPanel);
    AddDisplayChild(&editor->control, &editor->areaPanel);
    AddDisplayChild(&editor->control, &editor->positionPanel);
    AddDisplayChild(&editor->control, &editor->timePanel);
    AddDisplayChild(&editor->control, &editor->timeRangePanel);
    AddDisplayChild(&editor->control, &editor->artPlaybackPanel);
    AddDisplayChild(&editor->control, &editor->artPanel);
    AddDisplayChild(&editor->control, &editor->objectPanel);
    AddDisplayChild(&editor->control, &editor->rowPanel);
    AddDisplayChild(&editor->control, &editor->optionPanel);
    AddDisplayChild(&editor->control, &editor->ruleItemPanel);
    AddDisplayChild(&editor->control, &editor->rulePanel);
    AddDisplayChild(&editor->control, &editor->panel63B0);
    AddDisplayChild(&editor->control, &editor->firstTabPanel);
    AddDisplayChild(&editor->control, &editor->confettiPanel);
    AddDisplayChild(&editor->control, &editor->panel55E8);
    AddDisplayChild(&editor->control, &editor->panel29F0);
    AddDisplayChild(&editor->control, &editor->sceneControlC84);
    AddDisplayChild(&editor->control, &editor->pad110[140]);
    AddDisplayChild(&editor->control, &editor->control2B2B4);
    AddDisplayChild(&editor->control, editor->padEDC);
    AddDisplayChild(&editor->control, editor->textWidget);
    AddDisplayChild(&editor->control, editor->listControl);
    AddDisplayChild(&editor->control, editor->promptSprite);
    if (ResumeTutorialScript(editor->promptSprite)) {
        SetUpSceneBalloon(editor);
        HideMask(editor->textWidget);
        WIDGET(textWidget)->receiver = RECEIVER;
        SetSpriteAnimParams(&editor->control2B2B4, BOTTOM_CELLS, 0);
        DISPLAY_VIRTUAL(&editor->control2B2B4)->ApplyLayout(InitMicrogameEditorScene_data_02208a7c, RECEIVER);
        SetControlVisibility(&editor->control2B2B4, 0);
        editor->control2B2B4.pad18[0] = 1;
        SetUpEventProcSprite(editor->promptSprite, BOTTOM_CELLS, 0, 0x7a);
        SCRIPT->list.receiver = RECEIVER;
        SCRIPT->animation = (MenuSprite *)editor->listControl;
        SCRIPT->balloon = (TutorialBalloon *)editor->padEDC;
        SCRIPT->control120 = (MenuSprite *)&editor->control2B2B4;
        SCRIPT->mask = (MenuMask *)editor->textWidget;
        SCRIPT->promptList = (int)&editor->pad110[140];
        SCRIPT->promptTiles = (int)editor->tilemaps[9];
        SCRIPT->unknownD8 = 0x280;
        SET_CALLBACK(SCRIPT->callback2E0, 142);
    }
    editor->control.receiver = RECEIVER;
    SetChildrenReceiver(&editor->control, RECEIVER);
    SetWidgetListVisibility(&editor->control, 0);
    SetControlVisibility(&editor->panel29F0, 1);
    SetControlVisibility(&editor->panel55E8, 1);
    SetControlVisibility(&editor->panel63B0, 1);
    SetControlVisibility(&editor->topBar, 1);
    SetControlVisibility(&editor->previewPanel, 1);
    SetControlVisibility(editor->padEDC, 1);
    SetControlVisibility(editor->promptSprite, 1);
    InitializePromptTextLayers(editor, 0, 0, 1);
    if (gEditLock != 3)
        ShowBarTextThenDefault(editor, GetMessageString(gMessageBank, 0x15001c));
    SlideHelpTextOut(editor);
    FinishHelpTextSlide(editor);
    SetControlVisibility(&editor->sceneWidgetD4C, 0);

    /* The preview canvas. */
    CANVAS->format = 0;
    InitCanvasSurface(CANVAS, 32, 24);
    FillCanvas(CANVAS, 0);
    CANVAS->clipLeft = 32;
    CANVAS->clipRight = 224;
    CANVAS->clipTop = 32;
    CANVAS->clipBottom = 160;
    if (HasBackgroundPixels(EDITED_GAME))
        WritePackedTileRegion(CANVAS, EDITED_GAME + GAME_BACKGROUND);
    else
        FillCanvasRect(CANVAS, 32, 32, 192, 128, 14);
    SetTileLayer(editor->tileGraphics[0], editor->canvas2B878, GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 3, 1);
    SetTileLayer(editor->tileGraphics[1], editor->canvas2B878, GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 3, 1);
    SetTileLayer(editor->tileGraphics[2], editor->canvas2B8F8, GRAPHICS_BOTH_ENGINES | GRAPHICS_BG | 3, 1);
    DrawWorkCreationTitle(&editor->topBarButtons[3]);
    DrawAllObjectSlotPreviews(editor);
    RefreshEditorObjectToolbar(editor, 1, 1, 0);
    if (IsSaveFlag2ClearOrEditLocked())
        PlaySoundIfEnabled(editor->sound29E8, EDITOR_MUSIC);
    JumpObjectMotionToEnd(&editor->controls2AC8[4]);
    JumpObjectMotionToEnd(&editor->controls2AC8[5]);
    if (!HasAnyMicrogameObject(EDITED_GAME))
        SelectEditorObjectsTab(editor, 0);
    LoadScreenSoundGroup(gSound, EDITOR_SOUNDS);
    StartDisplayFade(editor->listControl, SCENE_FADE_IN, 16, 1, 1);
    FADE->done = gNoCallback;
    if (IsSaveFlag2ClearOrEditLocked())
        PlaySoundIfEnabled(editor->sound29E8, EDITOR_MUSIC);
}
