#include "wwdiy/menu_ui.h"
#include "wwdiy/music.h"
#include "wwdiy/music_editor.h"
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
struct NoteScene : SceneHead, SceneControlBase {};
typedef void (SceneControlBase::*ControlStep)();
typedef void (NoteScene::*NoteStep)();
#define RECEIVER(editor) static_cast<SceneControlBase *>((NoteScene *)(editor))
/* An entry of gNoteEditorCallbacks (enum NoteEditorCallback) for the scene's
 * control. */
#define NOTE_STEP(index) static_cast<ControlStep>(((NoteStep *)gNoteEditorCallbacks)[index])
#define SET_STEP(field, index) (*(ControlStep *)&(field) = NOTE_STEP(index))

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

/* The members music_editor.h keeps as bytes, and the base class. */
#define SCENE(editor) ((SceneBase *)(editor))
#define SCRIPT(editor) ((EventProc *)(editor)->textPanel)
#define MASK(editor) ((MenuMask *)(editor)->sceneObject)
#define SURFACE(editor) ((CanvasSurface *)(editor)->imageBuffer)

#define GAME_SONG_OFFSET 0xB95A /* the song in a game file (docs/diy_music_format.md) */
#define NOTE_EDITOR_MESSAGE(index) (0x13 << 16 | (index))
/* The rows of a pattern of gMusicEditSong. */
#define STEP_ROWS(member) ((signed char (*)[MUSIC_STEPS])gMusicEditSong->member)

extern "C" {
void ReleaseSoundEditorResources_021e47a4(NoteEditor *);
void InitializeScenePromptControls(NoteEditor *);
void SaveUndoPattern(NoteEditor *);
void ResetScreenSettings(ScreenSettings *);
void ApplyDisplaySettings(ScreenSettings *);
void SetRomDirectory(void *path);
void LoadMessageBank(void *bank, int index);
void LoadCharacterGraphicsFile(int target, void *path, int offset, int compressed);
void LoadObjCharFile(int target, void *path, int offset, int compressed);
void ResetBackgroundLayers(BgLayer *);
void SetTilemapFormatAndSize(BgLayer *, int, int);
void FillTilemapRange(BgLayer *, int);
void LoadScreenTilemap(void *map, void *path, int, int);
u32 LoadCellBankFile(void *cells, void *path, int offset);
u32 LoadAnimationBankFile(void *animations, void *path, int offset);
void ClearVramTile(int target, int tile);
int AddDisplayChild(void *parent, void *child);
void SetControlVisibility(void *control, int visible);
void SetSpriteAnimationIndex(void *image, short animation);
void SetEntryAnimation(MusicWidget *, int animation, int frame);
void *GetMessageString(void *bank, int message);
void ResetAllBackgroundLayers(BgLayer *);
void LoadPaletteFileForTarget(PaletteBuffer *, int target, void *path, int);
void LoadSceneExtendedPalettes(void);
void SetSpriteAnimParams(void *sprite, void *cells, void *animations, int);
void SetSlideOutDown(void *, int distance);
void AddRadioButton(MusicButtonGroup *, MusicButton *, int, int, int);
void SetRadioChangeHandler(MusicButtonGroup *, void *receiver, ControlStep handler);
void SetMotionReverse(void *, int reverse);
void JumpObjectMotionToEnd(void *);
void SetSlideInFromBottom(void *, int distance);
void SetSlideOutRight(void *, int distance);
void SetSlideInFromBottomLeft(void *, int distance);
void SetDiagonalSlideOutMotion(void *, int distance);
void PushShownMotionKeyframe(void *motion, int time, int, int, int, int);
void MoveLeftThen(void *, int distance, int frames, void *receiver, SceneCallback done);
void SetSlideOutUp(void *, int distance);
void SetMusicWidgetPosition(MusicWidget *, short x, short y);
void SetUpInstrumentPicker(MusicInstrumentPicker *, void *cells, void *animations, int, int animation);
void InitCanvasSurface(CanvasSurface *, int width, int height);
void FillCanvas(CanvasSurface *, int color);
void SetTileLayer(void *layer, CanvasSurface *, int target, int palette);
void MapTileLayerToBg(void *layer, int, int, int, int, int, int);
void UploadTileLayer(void *layer);
void InitializePromptTextLayers(NoteEditor *, void *text, int, int);
void ShowBarTextThenDefault(NoteEditor *, void *text);
void ShowDefaultBarText(NoteEditor *);
void SlideHelpTextOut(NoteEditor *);
void FinishHelpTextSlide(NoteEditor *);
int IsEditedPatternLocked(NoteEditor *);
void SetSongGeneratorParams(SongGeneratorPanel *, void *cells, void *animations, short, u16 animation);
void InitTempoTiming(MusicTiming *, int);
void StartMicInput(void *);
int ResumeTutorialScript(EventProc *);
void SetUpSceneBalloon(NoteEditor *);
void HideMask(MenuMask *);
void SetUpEventProcSprite(EventProc *, void *cells, void *animations, int, int animation);
void ConfigureScoreWindow(NoteEditor *);
void SelectRadioButton(MusicButtonGroup *, short index);
void CopySoundTrackIcon(MusicInstrumentPicker *, MusicWidget *);
void UploadDrumPreviewTiles(MusicInstrumentPicker *);
void DrawSpriteText_0203753c(MusicWidget *, const u8 *text);
void LoadScoreBackgroundForTrack(NoteEditor *);
void RefreshScoreNoteSprites(NoteEditor *);
void RefreshReferenceNoteSprites(NoteEditor *);
void RefreshPatternOverview(NoteEditor *);
void UpdateTrackSelectorSprite(NoteEditor *);
void SetMusicSettingSpriteFrame107(NoteEditor *, int);
void SetMusicSettingSpriteFrame10C(NoteEditor *, int);
void PositionOverviewFrame(NoteEditor *);
void UpdateNoteSelectionHighlight_021eaf3c(NoteEditor *);
void HideScoreControlsWhileBusy(NoteEditor *);
void UpdateTrackIndicatorSprite(NoteEditor *);
void LoadScreenSoundGroup(void *sound, int group);
void AttachSpriteWidgetToVector(void *list, MusicWidget *, void *layout, int count, void *receiver, void *cells,
                                void *animations, int);
void StartDisplayFade(MusicListControl *, int mode, int frames, int, int);

extern u8 str_GTSEB_NCGR_P[], str_GTSEB0_NCLR[], str_GTSEO0_NCLR[], str_GTSE2_NSCR[],
    str_GTSEOB_NCGR_P[], str_GTSEOT_NCGR_P[], str_GTSEB_NCER_P[], str_GTSEB_NANR_P[],
    str_GTSET_NCER_P[], str_GTSET_NANR_P[], str_GTSE0_NSCR[], str_GTSE1_NSCR[], str_GTSE3_NSCR[],
    str_GTSETrack0_NSCR[], str_GTSETrack1_NSCR[], str_GTSEMask_NSCR[], str_GTSETone0_NSCR[],
    str_GTSETone1_NSCR[], str_GTSEHumming0_NSCR[], str_GTSEHumming1_NSCR[], str_Menu_Misc_0220a1fc[],
    str_MBaseWindow0_NSCR_ov018[], str_MBaseWindow1_NSCR_0220a21c[], str_MBaseWindow2_NSCR_0220a230[];
/* The layout tables of the scene's lists. */
extern u8 target_021fb398[], InitNoteEditorScene_data_021fb318[], target_02208798[], target_02208158[],
    target_02208258[], InitNoteEditorScene_data_021fb498[], InitNoteEditorScene_data_021fb198[],
    InitNoteEditorScene_data_021fc1f8[], InitNoteEditorScene_data_021fcf78[],
    InitNoteEditorScene_data_021fb658[], InitNoteEditorScene_data_021fb218[],
    InitNoteEditorScene_data_021fb298[], InitNoteEditorScene_data_021fba78[], target_02208398[],
    target_02208598[], InitNoteEditorScene_data_021fb158[];
extern u8 gMusicEditorFolder[], gMessageBank[], gSound[], gKeyboardKeyShapes[];
extern MusicSong *gMusicEditSong;
extern u8 *gMusicEditGame;      /* the game file the default song is in */
extern int gCopySourcePattern;  /* the pattern to copy the track from, or -1 */
extern int gMusicEditTrack, gMusicEditPatternIndex, gMusicEditOption, gMusicEditTempo, gEditLock;
extern u8 gMusicEditorMode;
extern SceneCallback gNoteEditorCallbacks[], gNoCallback;
}

/* A word of a screen's settings that wwdiy/scene.h does not name. */
#define SCREEN_WORD(screen, offset) (*(int *)((u8 *)&gScreens[screen] + (offset)))

/* A byte of a screen's settings that wwdiy/scene.h does not name. */
#define SCREEN_BYTE(screen, offset) (*((u8 *)&gScreens[screen] + (offset)))

/* These helpers have to be inlined for the code to match. */
#pragma always_inline on
static inline void SetPriority(MusicWidget *widget, int priority) {
  ((SpriteAttributes *)((u8 *)widget + 0x164))->priority = priority;
}

template <class T> static inline void SetLocked(T *control, int on) {
  ((ControlFlags *)&control->flags)->locked = on;
}

template <class T> static inline void SetBit4(T *control, int on) {
  ((ControlFlags *)&control->flags)->bit4 = on;
}

template <class T> static inline void SetTouchable(T *control, int on) {
  ((ControlFlags *)&control->flags)->touchable = on;
}

static inline void SetBit0(u8 *flags, int on) {
  ((LowestBit *)flags)->on = on;
}

static inline void SetAffine(MusicWidget *widget, int on) {
  ((LowestBit *)&widget->imageDF[0])->on = on;
}

static inline void SetAnimation(MusicWidget *widget, int animation) {
  SetSpriteAnimationIndex(widget->image, animation);
}

/* A key of the keyboard: the black keys start 4 pixels further left. */
static inline void PlaceKey(MusicWidget *key, u8 shape, int slot) {
  SetMusicWidgetPosition(key, shape >= KEY_BLACK ? -4 : 0, -slot * KEY_SLOT_HEIGHT + 72);
}

/* Sets up the pattern editor: loads its messages, graphics and widgets, sets
 * the callbacks of the score grid, the keyboard and the pickers, the timing
 * (from the song's option and tempo) and the microphone, and the scene script's
 * sprite when a script runs. Then draws the score. When gCopySourcePattern is a
 * pattern index, that pattern's current track is first copied into the pattern
 * being edited. */
extern "C" void InitNoteEditorScene(NoteEditor *editor) {
  ReleaseSoundEditorResources_021e47a4(editor);
  InitializeScenePromptControls(editor);
  LoadMessageBank(gMessageBank, 0x12);
  LoadMessageBank(gMessageBank, 0x13);

  /* Without a song: the one of the game being edited. */
  if (gMusicEditSong == 0) {
    gMusicEditGame = (u8 *)gSaveManager.writeRecord;
    gMusicEditSong = (MusicSong *)(gMusicEditGame + GAME_SONG_OFFSET);
  }

  /* Copies the current track from another pattern: its notes (the four drum
   * rows for the rhythm track), volume, pan and instrument. */
  if (gCopySourcePattern >= 0) {
    SaveUndoPattern(editor);
    if (gMusicEditTrack != MUSIC_RHYTHM_TRACK) {
      for (int i = 0; i < MUSIC_STEPS; i++)
        STEP_ROWS(patterns[gMusicEditPatternIndex].notes)[gMusicEditTrack][i] =
          STEP_ROWS(patterns[gCopySourcePattern].notes)[gMusicEditTrack][i];
    } else {
      for (int row = 0; row < MUSIC_DRUM_ROWS; row++)
        for (int i = 0; i < MUSIC_STEPS; i++)
          STEP_ROWS(patterns[gMusicEditPatternIndex].drums)[row][i] =
            STEP_ROWS(patterns[gCopySourcePattern].drums)[row][i];
    }
    gMusicEditSong->patterns[gMusicEditPatternIndex].volume[gMusicEditTrack] =
        ((u8 *)gMusicEditSong->patterns[gCopySourcePattern].volume)[gMusicEditTrack];
    gMusicEditSong->patterns[gMusicEditPatternIndex].pan[gMusicEditTrack] =
        ((u8 *)gMusicEditSong->patterns[gCopySourcePattern].pan)[gMusicEditTrack];
    gMusicEditSong->patterns[gMusicEditPatternIndex].instrument[gMusicEditTrack] =
        ((u8 *)gMusicEditSong->patterns[gCopySourcePattern].instrument)[gMusicEditTrack];
  }

  ResetScreenSettings(gScreens);
  SCREEN_WORD(SCREEN_MAIN, 0x04) = 3;
  gScreens[SCREEN_SUB].layers = SCREEN_LAYER_BG0 | 0x02 | SCREEN_LAYER_BG2 | SCREEN_LAYER_OBJ;
  SCREEN_WORD(SCREEN_MAIN, 0x34) = 1;
  gScreens[SCREEN_MAIN].bg3CharBase = 5;
  gScreens[SCREEN_SUB].bg1CharBase = 3;
  gScreens[SCREEN_SUB].bg2CharBase = 3;
  gScreens[SCREEN_MAIN].bgPriority[0] = 1;
  gScreens[SCREEN_MAIN].bgPriority[2] = 3;
  SCREEN_WORD(SCREEN_MAIN, 0x70) = 0;
  gScreens[SCREEN_SUB].blend[1] = 0xf;
  editor->blendLevel = 0;
  gScreens[SCREEN_MAIN].blend[3] = editor->blendLevel;
  SCREEN_WORD(SCREEN_MAIN, 0x128) = 16 - editor->blendLevel;
  SCREEN_WORD(SCREEN_SUB, 0x12c) = editor->blendLevel;
  ApplyDisplaySettings(gScreens);
  ResetBackgroundLayers(gBgLayers);
  SetTilemapFormatAndSize(&gMainBg2, 3, 0);
  SetTilemapFormatAndSize(&gSubBg1, 1, 0);
  ResetAllBackgroundLayers(gBgLayers);
  SetRomDirectory(gMusicEditorFolder);
  LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_BG, str_GTSEB_NCGR_P, 0,
                            1);
  LoadPaletteFileForTarget(gPalettes, GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_BG,
                           str_GTSEB0_NCLR, 0);
  LoadPaletteFileForTarget(gPalettes, GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ,
                           str_GTSEO0_NCLR, 0);
  LoadScreenTilemap(&gSubBg0, str_GTSE2_NSCR, 0, 0);
  LoadObjCharFile(GRAPHICS_MAIN_ENGINE, str_GTSEOB_NCGR_P, 0, 1);
  LoadObjCharFile(GRAPHICS_SUB_ENGINE, str_GTSEOT_NCGR_P, 0, 1);
  editor->paletteHandle = LoadCellBankFile(&editor->paletteFile, str_GTSEB_NCER_P, 1);
  editor->textureHandle = LoadAnimationBankFile(&editor->textureFile, str_GTSEB_NANR_P, 1);
  editor->handles24D8[0] = LoadCellBankFile(&editor->values24E0[0], str_GTSET_NCER_P, 1);
  editor->handles24D8[1] = LoadAnimationBankFile(&editor->values24E0[1], str_GTSET_NANR_P, 1);
  gBgLayers[0].visible = 1;
  gBgLayers[1].visible = 1;
  gBgLayers[2].visible = 1;
  gBgLayers[4].visible = 1;
  gBgLayers[5].visible = 1;
  gBgLayers[6].visible = 1;
  FillTilemapRange(&gMainBg1, 0);
  LoadScreenTilemap(&editor->images[3], str_GTSE0_NSCR, 0, 0);
  LoadScreenTilemap(&editor->images[4], str_GTSE1_NSCR, 0, 0);
  LoadScreenTilemap(&editor->images[5], str_GTSE3_NSCR, 0, 0);
  LoadScreenTilemap(&editor->images[6], str_GTSETrack0_NSCR, 0, 0);
  LoadScreenTilemap(&editor->images[7], str_GTSETrack1_NSCR, 0, 0);
  LoadScreenTilemap(&editor->images[8], str_GTSEMask_NSCR, 0, 0);
  LoadScreenTilemap(&editor->images[9], str_GTSETone0_NSCR, 0, 0);
  LoadScreenTilemap(&editor->images[10], str_GTSETone1_NSCR, 0, 0);
  LoadScreenTilemap(&editor->images[11], str_GTSEHumming0_NSCR, 0, 0);
  LoadScreenTilemap(&editor->images[12], str_GTSEHumming1_NSCR, 0, 0);
  SetRomDirectory(str_Menu_Misc_0220a1fc);
  LoadScreenTilemap(&editor->images[0], str_MBaseWindow0_NSCR_ov018, 0, 0);
  LoadScreenTilemap(&editor->images[1], str_MBaseWindow1_NSCR_0220a21c, 0, 0);
  LoadScreenTilemap(&editor->images[2], str_MBaseWindow2_NSCR_0220a230, 0, 0);
  LoadSceneExtendedPalettes();

  for (int i = 0; i < 4; i++) {
    SetSpriteAnimParams(&editor->toolButtons[i], editor->paletteFile, editor->textureFile, 0);
    ATTACH(&editor->toolButtons[i], LAYOUT(target_021fb398, i));
    SetSlideOutDown(&editor->toolButtons[i], 32);
    AddRadioButton(&editor->toolGroup, &editor->toolButtons[i], 1, 0, 0);
  }
  SetRadioChangeHandler(&editor->toolGroup, RECEIVER(editor), NOTE_STEP(NOTE_CB_SELECT_TOOL));
  SetSlideOutDown(&editor->toolGroup, 32);
  SetMotionReverse(&editor->toolButtons[NOTE_TOOL_MICROPHONE], gMusicEditTrack != MUSIC_RHYTHM_TRACK);
  JumpObjectMotionToEnd(&editor->toolButtons[NOTE_TOOL_MICROPHONE]);

  for (int i = 0; i < 2; i++) {
    SetSpriteAnimParams(&editor->buttons2D8C[i], editor->paletteFile, editor->textureFile, 0);
    ATTACH(&editor->buttons2D8C[i], LAYOUT(InitNoteEditorScene_data_021fb318, i));
    AddRadioButton(&editor->group2CA4, &editor->buttons2D8C[i], 1, 0, 0);
  }
  SetRadioChangeHandler(&editor->group2CA4, RECEIVER(editor), NOTE_STEP(NOTE_CB_SELECT_PASTE));
  SetSlideInFromBottom(&editor->group2CA4, 32);
  SetSlideOutDown(&editor->buttons2D8C[0], 32);
  SetSlideOutDown(&editor->buttons2D8C[1], 32);

  for (int i = 0; i < 13; i++) {
    SetSpriteAnimParams(&editor->widgets314C[i], editor->paletteFile, editor->textureFile, 0);
    ATTACH(&editor->widgets314C[i], LAYOUT(target_02208798, i));
    AddDisplayChild(&editor->list3074, &editor->widgets314C[i]);
  }
  SetSlideOutRight(&editor->widgets314C[3], 48);
  SetSlideOutRight(&editor->widgets314C[5], 48);
  SetSlideOutRight(&editor->widgets314C[4], 48);
  SetSlideInFromBottomLeft(&editor->widgets314C[0], 32);
  SetDiagonalSlideOutMotion(&editor->widgets314C[1], 32);
  SetSlideInFromBottomLeft(&editor->widgets314C[2], 32);
  SetSlideOutRight(&editor->widgets314C[6], 48);
  SetSlideOutRight(&editor->widgets314C[8], 48);
  SetSlideInFromBottom(&editor->widgets314C[10], 32);
  SetSlideInFromBottom(&editor->widgets314C[11], 32);
  SetSlideInFromBottom(&editor->widgets314C[12], 32);
  SetSlideOutDown(&editor->widgets314C[7], 32);
  SetControlVisibility(&editor->widgets314C[6], gMusicEditTempo == -1);
  SetControlVisibility(&editor->widgets314C[7], gMusicEditTempo != -1);

  for (int i = 0; i < 4; i++) {
    SetSpriteAnimParams(&editor->widgets44D4[i], editor->paletteFile, editor->textureFile, 0);
    ATTACH(&editor->widgets44D4[i], LAYOUT(target_02208158, i));
    AddDisplayChild(&editor->list43FC, &editor->widgets44D4[i]);
  }
  SetEntryAnimation(&editor->widgets44D4[2], gMusicEditorMode == 0, 0);

  for (int i = 0; i < 5; i++) {
    SetSpriteAnimParams(&editor->panelWidgets[i], editor->paletteFile, editor->textureFile, 0);
    ATTACH(&editor->panelWidgets[i], LAYOUT(target_02208258, i));
    AddDisplayChild(&editor->panelList, &editor->panelWidgets[i]);
  }
  SET_STEP(((MenuSprite *)&editor->panelWidgets[0])->hold8C, NOTE_CB_PANEL_HOLD_8C);
  SET_STEP(((MenuSprite *)&editor->panelWidgets[0])->hold94, NOTE_CB_PANEL_HOLD_94);
  SetLocked(&editor->panelWidgets[0], 1);
  SetControlVisibility(&editor->panelWidgets[1], 0);
  {
    MusicWidget *list = &editor->panelWidgets[0];
    MusicWidget *cursor = &editor->panelWidgets[2];
    MusicWidget *mark = &editor->panelWidgets[1];
    short y = 70 - editor->trackListShift * 13;
    SetBit0(&list->motionFlags, 1);
    SetBit0(&cursor->motionFlags, 1);
    SetBit0(&mark->motionFlags, 1);
    PushShownMotionKeyframe(list->motion, 0, -1, 0, 0, 4);
    PushShownMotionKeyframe(list->motion, 8, -1, 0, y, 0);
    PushShownMotionKeyframe(cursor->motion, 0, -1, 0, 0, 4);
    PushShownMotionKeyframe(cursor->motion, 8, -1, 0, y, 0);
    PushShownMotionKeyframe(mark->motion, 0, -1, 0, 0, 4);
    PushShownMotionKeyframe(mark->motion, 8, -1, 0, y, 0);
  }

  AttachSpriteWidgetToVector(&editor->list529C, editor->widgets5374, InitNoteEditorScene_data_021fb498, 7,
                             RECEIVER(editor), (void *)editor->values24E0[0], (void *)editor->values24E0[1],
                             0);
  SetTouchable(&editor->list529C, 0);
  SetEntryAnimation(&editor->widgets5374[3], 0, gEditLock);
  SetControlVisibility(&editor->widgets5374[4], gMusicEditTempo != -1);
  SetControlVisibility(&editor->widgets5374[5], gMusicEditOption == 1);
  SetControlVisibility(&editor->widgets5374[6], gMusicEditTempo != -1);
  if (gMusicEditPatternIndex != -1)
    SetEntryAnimation(&editor->widgets5374[4], 0, gMusicEditPatternIndex);
  if (gMusicEditOption != -1)
    SetEntryAnimation(&editor->widgets5374[5], 0, gMusicEditOption);
  if (gMusicEditTempo != -1)
    SetEntryAnimation(&editor->widgets5374[6], 0, gMusicEditTempo);

  AttachSpriteWidgetToVector(&editor->list5D84, editor->widgets5E5C, InitNoteEditorScene_data_021fb198, 2,
                             RECEIVER(editor), editor->paletteFile, editor->textureFile, 0);
  SetLocked(&editor->list5D84, 1);
  SetControlVisibility(&editor->widgets5E5C[0], 0);
  AttachSpriteWidgetToVector(&editor->overviewList, editor->overview, InitNoteEditorScene_data_021fc1f8, 54,
                             RECEIVER(editor), (void *)editor->values24E0[0], (void *)editor->values24E0[1],
                             0);
  SetLocked(&editor->overviewList, 1);
  SetControlVisibility(&editor->overview[3], 0);
  SetControlVisibility(&editor->overview[49], 1);
  editor->overview[1].motionY = gMusicEditTrack * 24;
  SetEntryAnimation(&editor->overview[2], 0, gMusicEditOption == 1 ? 3 : 0);
  SetTouchable(&editor->overviewList, 0);
  SetTouchable(&editor->list5D84, 0);
  MoveLeftThen(&editor->overview[53], 32, 8, RECEIVER(editor), gNoCallback);

  for (int i = 0; i < 4 * MUSIC_STEPS; i++) {
    SetSpriteAnimParams(&editor->noteSprites[i], editor->paletteFile, editor->textureFile, 0);
    ATTACH(&editor->noteSprites[i], LAYOUT(InitNoteEditorScene_data_021fcf78, i));
    SetTouchable(&editor->noteSprites[i], 0);
    AddDisplayChild(&editor->noteSpriteList, &editor->noteSprites[i]);
  }
  for (int i = 0; i < MUSIC_BEATS; i++) {
    SetSpriteAnimParams(&editor->beatWidgets[i], editor->paletteFile, editor->textureFile, 0);
    ATTACH(&editor->beatWidgets[i], LAYOUT(InitNoteEditorScene_data_021fb658, i));
    SetTouchable(&editor->beatWidgets[i], 0);
    AddDisplayChild(&editor->beatList, &editor->beatWidgets[i]);
  }
  SetSlideOutUp(&editor->beatList, 32);
  AddDisplayChild(&editor->noteSpriteList, &editor->beatList);
  SetLocked(&editor->noteSpriteList, 1);
  editor->noteSpriteList.x = 120 - editor->firstVisibleStep * NOTE_EDITOR_STEP_WIDTH;
  editor->noteSpriteList.y = 84;
  SetTouchable(&editor->noteSpriteList, 0);

  for (int i = 0; i < 32; i++) {
    SetSpriteAnimParams(&editor->widgets175BC[i], editor->paletteFile, editor->textureFile, 0);
    editor->widgets175BC[i].x = editor->noteSprites[i].x;
    SetBit4(&editor->widgets175BC[i], 0);
    SetTouchable(&editor->widgets175BC[i], 0);
    AddDisplayChild(&editor->list174E4, &editor->widgets175BC[i]);
  }
  SetControlVisibility(&editor->list174E4, 0);
  editor->list174E4.x = 120 - editor->firstVisibleStep * NOTE_EDITOR_STEP_WIDTH;
  editor->list174E4.y = 84;

  for (int i = 0; i < 2; i++) {
    SetSpriteAnimParams(&editor->widgets1A494[i], editor->paletteFile, editor->textureFile, 0);
    ATTACH(&editor->widgets1A494[i], LAYOUT(InitNoteEditorScene_data_021fb218, i));
    AddDisplayChild(&editor->list1A3BC, &editor->widgets1A494[i]);
  }
  SetControlVisibility(&editor->list1A3BC, 0);
  for (int i = 0; i < 2; i++) {
    SetSpriteAnimParams(&editor->widgets1A84C[i], editor->paletteFile, editor->textureFile, 0);
    ATTACH(&editor->widgets1A84C[i], LAYOUT(InitNoteEditorScene_data_021fb298, i));
    AddDisplayChild(&editor->list1A774, &editor->widgets1A84C[i]);
  }
  SetControlVisibility(&editor->list1A774, 0);
  for (int i = 0; i < 10; i++) {
    SetSpriteAnimParams(&editor->widgets1AC04[i], editor->paletteFile, editor->textureFile, 0);
    ATTACH(&editor->widgets1AC04[i], LAYOUT(InitNoteEditorScene_data_021fba78, i));
    AddDisplayChild(&editor->list1AB2C, &editor->widgets1AC04[i]);
  }
  SetControlVisibility(&editor->list1AB2C, 0);

  /* The touch areas of the score grid and the keyboard. */
  editor->listControl21C0C.x = 120;
  editor->listControl21C0C.y = 84;
  editor->listControl21C0C.touchWidth = 96;
  editor->listControl21C0C.touchHeight = 76;
  editor->listControl21C0C.owner = RECEIVER(editor);
  SET_STEP(editor->listControl21C0C.callback6C, NOTE_CB_GRID_PRESS);
  SET_STEP(editor->listControl21C0C.callback84, NOTE_CB_GRID_84);
  SET_STEP(editor->listControl21C0C.callback74, NOTE_CB_GRID_RELEASE);
  SET_STEP(editor->listControl21C0C.callback8C, NOTE_CB_GRID_HOLD_8C);
  SET_STEP(editor->listControl21C0C.callback94, NOTE_CB_GRID_HOLD_94);
  SET_STEP(editor->listControl21C0C.callback7C, NOTE_CB_GRID_LEAVE);
  editor->listControl21C0C.state3 = 1;
  editor->listControl21CD4.x = 16;
  editor->listControl21CD4.y = 84;
  editor->listControl21CD4.touchWidth = 8;
  editor->listControl21CD4.touchHeight = 76;
  editor->listControl21CD4.owner = RECEIVER(editor);
  SET_STEP(editor->listControl21CD4.callback6C, NOTE_CB_KEYS_PRESS);
  SET_STEP(editor->listControl21CD4.callback84, NOTE_CB_KEYS_84);
  SET_STEP(editor->listControl21CD4.callback74, NOTE_CB_KEYS_RELEASE);
  SET_STEP(editor->listControl21CD4.callback8C, NOTE_CB_KEYS_HOLD_8C);
  editor->listControl21CD4.state3 = 1;

  for (int i = 0; i < MUSIC_NOTE_SLOTS; i++) {
    SetSpriteAnimParams(&editor->keys[i], editor->paletteFile, editor->textureFile, 0);
    u8 shape = gKeyboardKeyShapes[i];
    PlaceKey(&editor->keys[i], shape, i);
    SetAnimation(&editor->keys[i], shape * 2 + KEY_ANIMATION);
    AddDisplayChild(&editor->keyList, &editor->keys[i]);
  }
  editor->keyList.x = 16;
  editor->keyList.y = 84;
  SetControlVisibility(&editor->keyList, 1);
  SetLocked(&editor->keyList, 1);
  for (int i = 0; i < 10; i++) {
    SetSpriteAnimParams(&editor->flyingNotes[i], editor->paletteFile, editor->textureFile, 0);
    AddDisplayChild(&editor->flyingNotesList, &editor->flyingNotes[i]);
  }
  SetControlVisibility(&editor->flyingNotesList, 0);
  for (int i = 0; i < MUSIC_DRUM_IDS; i++) {
    SetSpriteAnimParams(&editor->drumIcons[i], editor->paletteFile, editor->textureFile, 0);
    editor->drumIcons[i].x = 0;
    editor->drumIcons[i].y = -i * DRUM_SLOT_HEIGHT + 72;
    SetAnimation(&editor->drumIcons[i], i + 83);
    AddDisplayChild(&editor->drumIconList, &editor->drumIcons[i]);
  }
  editor->drumIconList.x = 16;
  editor->drumIconList.y = 84;
  SetControlVisibility(&editor->drumIconList, 0);
  SetLocked(&editor->drumIconList, 1);

  for (int i = 0; i < 8; i++) {
    SetSpriteAnimParams(&editor->volumePicker[i], editor->paletteFile, editor->textureFile, 0);
    ATTACH(&editor->volumePicker[i], LAYOUT(target_02208398, i));
    AddDisplayChild(&editor->volumePickerList, &editor->volumePicker[i]);
  }
  for (int i = 2; i <= 6; i++)
    editor->volumePicker[i].value = i - 2;
  SetControlVisibility(&editor->volumePickerList, 0);
  for (int i = 0; i < 8; i++) {
    SetSpriteAnimParams(&editor->panPicker[i], editor->paletteFile, editor->textureFile, 0);
    ATTACH(&editor->panPicker[i], LAYOUT(target_02208598, i));
    AddDisplayChild(&editor->panPickerList, &editor->panPicker[i]);
  }
  for (int i = 2; i <= 6; i++)
    editor->panPicker[i].value = i - 2;
  SetControlVisibility(&editor->panPickerList, 0);
  SET_STEP(editor->panPicker[1].callback5C, NOTE_CB_PAN_MARKER);
  SetSpriteAnimParams(&editor->noteLabel, editor->paletteFile, editor->textureFile, 0);
  SetLocked(&editor->noteLabel, 1);
  SetControlVisibility(&editor->noteLabel, 0);
  SetSpriteAnimParams(&editor->widget2207C, editor->paletteFile, editor->textureFile, 0);
  SetControlVisibility(&editor->widget2207C, 0);
  ((MenuSprite *)&editor->widget2207C)->receiver = RECEIVER(editor);
  ((MenuSprite *)&editor->widget2207C)->target =
      GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ;
  SET_STEP(editor->widget2207C.callbackA4, NOTE_CB_SPRITE_2207C_DONE);

  for (int row = 0; row < 2; row++) {
    for (int i = 0; i < 3; i++) {
      SetSpriteAnimParams(&editor->particles[row][i].widget, editor->paletteFile, editor->textureFile, 0);
      SetAnimation(&editor->particles[row][i].widget, i + 59);
      SetAffine(&editor->particles[row][i].widget, 1);
      if (row == 1)
        SetPriority(&editor->particles[row][i].widget, 3);
      AddDisplayChild(&editor->list1AB2C, &editor->particles[row][i].widget);
    }
  }

  editor->listControl22B34.owner = RECEIVER(editor);
  editor->listControl22B34.state0 = 1;
  SetUpInstrumentPicker(&editor->picker, editor->paletteFile, editor->textureFile, 0, 65);
  editor->picker.base.owner = RECEIVER(editor);
  SET_STEP(editor->picker.onInstrumentSelect, NOTE_CB_PICKER_INSTRUMENT);
  SET_STEP(editor->picker.onGroupSelect, NOTE_CB_PICKER_GROUP);
  editor->picker.song = gMusicEditSong;
  editor->picker.pattern = gMusicEditPatternIndex;
  editor->picker.track = gMusicEditTrack;
  SURFACE(editor)->format = 1;
  InitCanvasSurface(SURFACE(editor), 24, 19);
  FillCanvas(SURFACE(editor), 0);
  SetTileLayer(editor->object2BE6C, SURFACE(editor), GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 3, 2);
  MapTileLayerToBg(editor->object2BE6C, 3, 1, 0, 1, 0, 0);
  UploadTileLayer(editor->object2BE6C);
  InitializePromptTextLayers(editor, GetMessageString(gMessageBank, NOTE_EDITOR_MESSAGE(110)), 1, 1);
  if (gEditLock != 3) {
    ShowBarTextThenDefault(editor, GetMessageString(gMessageBank, NOTE_EDITOR_MESSAGE(107)));
  } else {
    ShowDefaultBarText(editor);
    SlideHelpTextOut(editor);
    FinishHelpTextSlide(editor);
    SetControlVisibility(&editor->overview[52], 0);
    SetMotionReverse(&editor->overview[53], 0);
    JumpObjectMotionToEnd(&editor->overview[53]);
  }
  if (IsEditedPatternLocked(editor) != 0) {
    SlideHelpTextOut(editor);
    FinishHelpTextSlide(editor);
  }
  SetSongGeneratorParams(&editor->generator, editor->paletteFile, editor->textureFile, 0, 318);
  SET_STEP(editor->generator.onStep, NOTE_CB_GENERATOR_STEP);
  SET_STEP(editor->generator.callback34F4, NOTE_CB_GENERATOR_COMPOSE);
  SET_STEP(editor->generator.callback34FC, NOTE_CB_GENERATOR_KEEP);
  SET_STEP(editor->generator.callback3504, NOTE_CB_GENERATOR_RESTORE);
  InitTempoTiming(&editor->timing, 0);
  editor->timing.option = gMusicEditOption == -1 ? 0 : gMusicEditOption;
  editor->timing.bpm = gMusicEditTempo == -1 ? 120 : gMusicEditTempo * 10 + 60;
  StartMicInput(editor->micInput);

  AddDisplayChild(&SCENE(editor)->control, &editor->list529C);
  AddDisplayChild(&SCENE(editor)->control, &editor->list5D84);
  AddDisplayChild(&SCENE(editor)->control, &editor->overviewList);
  AddDisplayChild(&SCENE(editor)->control, &editor->listControl21C0C);
  AddDisplayChild(&SCENE(editor)->control, &editor->toolGroup);
  AddDisplayChild(&SCENE(editor)->control, &editor->group2CA4);
  AddDisplayChild(&SCENE(editor)->control, &editor->list3074);
  AddDisplayChild(&SCENE(editor)->control, &editor->list174E4);
  AddDisplayChild(&SCENE(editor)->control, &editor->noteSpriteList);
  AddDisplayChild(&SCENE(editor)->control, &editor->panelList);
  AddDisplayChild(&SCENE(editor)->control, &editor->listControl21CD4);
  AddDisplayChild(&SCENE(editor)->control, &editor->drumIconList);
  AddDisplayChild(&SCENE(editor)->control, &editor->keyList);
  AddDisplayChild(&SCENE(editor)->control, &editor->flyingNotesList);
  AddDisplayChild(&SCENE(editor)->control, &editor->noteLabel);
  AddDisplayChild(&SCENE(editor)->control, &SCENE(editor)->promptList);
  AddDisplayChild(&SCENE(editor)->control, &editor->list43FC);
  AddDisplayChild(&SCENE(editor)->control, &editor->picker);
  AddDisplayChild(&SCENE(editor)->control, &editor->volumePickerList);
  AddDisplayChild(&SCENE(editor)->control, &editor->panPickerList);
  AddDisplayChild(&SCENE(editor)->control, &editor->generator);
  AddDisplayChild(&SCENE(editor)->control, &editor->list1A3BC);
  AddDisplayChild(&SCENE(editor)->control, &editor->list1A774);
  AddDisplayChild(&SCENE(editor)->control, &editor->list1AB2C);
  AddDisplayChild(&SCENE(editor)->control, &editor->widget2207C);
  AddDisplayChild(&SCENE(editor)->control, &editor->widget23000);
  AddDisplayChild(&SCENE(editor)->control, SCENE(editor)->panel);
  AddDisplayChild(&SCENE(editor)->control, MASK(editor));
  AddDisplayChild(&SCENE(editor)->control, &editor->listControl22B34);
  AddDisplayChild(&SCENE(editor)->control, SCRIPT(editor));
  if (ResumeTutorialScript(SCRIPT(editor)) != 0) {
    SetUpSceneBalloon(editor);
    HideMask(MASK(editor));
    MASK(editor)->receiver = RECEIVER(editor);
    SetSpriteAnimParams(&editor->widget23000, editor->paletteFile, editor->textureFile, 0);
    ATTACH(&editor->widget23000, (MenuLayout *)InitNoteEditorScene_data_021fb158);
    SetControlVisibility(&editor->widget23000, 0);
    editor->widget23000.pad18[0] = 1;
    SetUpEventProcSprite(SCRIPT(editor), editor->paletteFile, editor->textureFile, 0, 62);
    SCRIPT(editor)->list.receiver = RECEIVER(editor);
    SCRIPT(editor)->animation = (MenuSprite *)&editor->listControl22B34;
    SCRIPT(editor)->balloon = (TutorialBalloon *)(SCENE(editor)->panel);
    SCRIPT(editor)->control120 = (MenuSprite *)&editor->widget23000;
    SCRIPT(editor)->mask = MASK(editor);
    SCRIPT(editor)->promptList = (int)(&SCENE(editor)->promptList);
    SCRIPT(editor)->promptTiles = (int)&editor->images[1];
    SCRIPT(editor)->unknownD8 = 0x300;
    SET_STEP(SCRIPT(editor)->callback2E0, NOTE_CB_SCRIPT_LEAVE);
  }

  /* Tile 0 of the backgrounds, then the window that shows the score. */
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, 0);
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 1, 0);
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 2, 0);
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 3, 0);
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 3, 1);
  ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG, 0);
  ConfigureScoreWindow(editor);
  gScreens[SCREEN_SUB].windows[0][SCREEN_WINDOW_LEFT] = 0;
  gScreens[SCREEN_SUB].windows[0][SCREEN_WINDOW_TOP] = 0;
  gScreens[SCREEN_SUB].windows[0][SCREEN_WINDOW_RIGHT] = 0;
  gScreens[SCREEN_SUB].windows[0][SCREEN_WINDOW_BOTTOM] = 0;
  gScreens[SCREEN_SUB].windows[1][SCREEN_WINDOW_LEFT] = 0;
  gScreens[SCREEN_SUB].windows[1][SCREEN_WINDOW_TOP] = 0;
  gScreens[SCREEN_SUB].windows[1][SCREEN_WINDOW_RIGHT] = 0;
  gScreens[SCREEN_SUB].windows[1][SCREEN_WINDOW_BOTTOM] = 0;
  gScreens[SCREEN_SUB].windowInside = 0x1f;
  SCREEN_BYTE(SCREEN_SUB, 0xf8) = 0;
  gScreens[SCREEN_SUB].windowOutside = 0x1f;
  SCREEN_BYTE(SCREEN_SUB, 0x110) = 0;
  SCREEN_WORD(SCREEN_SUB, 0xfc) = 0x1f;
  SCREEN_BYTE(SCREEN_SUB, 0x100) = 1;
  gScreens[SCREEN_SUB].windowEnable = 3;
  gScreens[SCREEN_SUB].blend[0] = 2;
  SelectRadioButton(&editor->toolGroup, NOTE_TOOL_DRAW);
  SelectRadioButton(&editor->group2CA4, 0);
  editor->picker.pattern = gMusicEditPatternIndex;
  editor->picker.track = gMusicEditTrack;
  CopySoundTrackIcon(&editor->picker, &editor->widgets314C[3]);
  UploadDrumPreviewTiles(&editor->picker);

  /* The game's name, 24 characters at most. */
  u8 *game = gMusicEditGame;
  game[0x34] = 0;
  DrawSpriteText_0203753c(&editor->widgets5374[2], game + 0x1c);
  LoadScoreBackgroundForTrack(editor);
  RefreshScoreNoteSprites(editor);
  RefreshReferenceNoteSprites(editor);
  RefreshPatternOverview(editor);
  UpdateTrackSelectorSprite(editor);
  SetMusicSettingSpriteFrame107(editor, 0);
  SetMusicSettingSpriteFrame10C(editor, 0);
  PositionOverviewFrame(editor);
  UpdateNoteSelectionHighlight_021eaf3c(editor);
  HideScoreControlsWhileBusy(editor);
  UpdateTrackIndicatorSprite(editor);
  StartDisplayFade(&editor->listControl22B34, SCENE_FADE_IN, 16, 1, 1);
  *(SceneCallback *)&editor->listControl22B34.callback = gNoCallback;
  LoadScreenSoundGroup(gSound, 29);
}
