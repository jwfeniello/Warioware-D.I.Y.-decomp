#include "wwdiy/record_dj.h"
#include "wwdiy/save.h"
#include "wwdiy/scene.h"

typedef unsigned char u8;
typedef unsigned int u32;
typedef void (*ClearCanvas)(void *canvas, int color);

/* The scene as the receiver of its callbacks: its control base, at 0x38. The
 * conversion to it tests for null. */
struct SceneHead {
  u8 pad[0x38];
};
struct SceneControlBase {
  u8 entry;
};
struct RecordDjScene : SceneHead, SceneControlBase {};
#define RECEIVER(dj) static_cast<SceneControlBase *>((RecordDjScene *)(dj))

/* The first virtual functions of the sprites; 4 sends one an event. */
struct SpriteVirtuals {
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void onEvent(int event);
};
#define RECORD_DJ_SELECT_EVENT 0x8000

extern "C" {
void DestroySceneBuffers(RecordDj *);
void InitializeScenePromptControls(RecordDj *);
void ResetScreenSettings(ScreenSettings *);
void ApplyDisplaySettings(ScreenSettings *);
void SetRomDirectory(void *path);
int GetPaletteIndexForTarget(int target);
int LoadPaletteFile(PaletteBuffer *, void *path, int offset);
void LoadCharacterGraphicsFile(int target, void *path, int offset, int compressed);
void LoadObjCharFile(int target, void *path, int offset, int compressed);
void ResetBackgroundLayers(BgLayer *);
void SetTilemapFormatAndSize(BgLayer *, int, int);
void FillTilemapRange(BgLayer *, int);
void LoadScreenTilemap(BgLayer *, void *path, int, int);
u32 LoadCellBankFile(void *cells, void *path, int offset);
u32 LoadAnimationBankFile(void *animations, void *path, int offset);
void ClearVramTile(int target, int tile);
void AttachSpriteWidgetToVector(SceneList *, RecordDjSprite *, void *layout, int count,
                                void *receiver, int cells, int animations, int);
void AddDisplayChild(void *parent, void *child);
void DrawSpriteText_0203753c(RecordDjSprite *, char *text, int);
int GetSpriteTileNumber(void *image);
void NNS_G2dCharCanvasInitForOBJ1D(void *canvas, u32 characters, int width, int height, int colorBits);
void NNS_G2dCharCanvasInitForBG(void *canvas, int characters, int width, int height, int colorBits);
void NNS_G2dMapScrToCharText(int map, int width, int height, int x, int y, int mapWidth, int firstCharacter,
                             int palette);
void NNS_G2dTextCanvasInit(void *text, void *canvas, void *font, int, int);
void DrawOrientedText(void *text, int x, int y, int color, int flags, void *string);
void FormatCaseBrand(void *out, char *text, int);
void FormatTwoLineText(char *text, void *out);
int GetGraphicsTileBase(int target);
int GetBackgroundMapAddress(int target);
void SetEntryAnimation(RecordDjSprite *, int animation, int frame);
void SetControlVisibility(RecordDjSprite *, int visible);
void SetSpriteAnimationIndex(void *image, short animation);
void InitTempoTiming(MusicTiming *, int step);
void HighlightRecordDjPattern(RecordDj *);
void ShowRecordDjPitch(RecordDj *);
void FinishSpriteImageAnimation(void *image);
void UpdateSpriteImageMatrix(void *image);
int GetTransferWorkerHolder(void);
void *GetTransferHolder(void);
int Transfer_GetLinkLevel(void *);
void StartDisplayFade(SceneFade *, int, int frames, int, int);

extern u8 str_Menu_RPlay[], str_RPlayB_NCLR[], str_RPlayO_NCLR[], str_RPlayB_NCGR_P[], str_RPlayO_NCGR_P[],
    str_RPlayDJ1_NSCR[], str_RPlayDJ0_NSCR[], str_RPlay_NCER[], str_RPlay_NANR[];
extern u8 gRecordDjExitLayout[], gRecordDjControlLayout[], gRecordDjPatternLayout[], gRecordDjTrackLayout[],
    gRecordDjEffectLayout[], gRecordDjPadLayout[], gRecordDjSpeakerLayout[], gRecordDjMeterLayout[],
    gRecordDjCardLayout[];
extern u8 target_021a0a30[]; /* a second font, used for the card's RECORD_DJ_CARD_TEXT35 */
extern u8 target_0219f010[]; /* a global whose layout is unknown */
extern SceneCallback gNoCallback;
}

/* A word of a screen's settings that wwdiy/scene.h does not name. */
#define SCREEN_WORD(screen, offset) (*(int *)((u8 *)&gScreens[screen] + (offset)))
#define SUB_CARD_TARGET (GRAPHICS_SUB_ENGINE | GRAPHICS_BG)
#define LOAD_PALETTE(target, path) LoadPaletteFile(&PaletteFor(target), path, 0)

static inline PaletteBuffer &PaletteFor(int target) {
  return gPalettes[GetPaletteIndexForTarget(target)];
}

static inline int SongBpm(int tempo) {
  return tempo == -1 ? 120 : tempo * 10 + 60;
}

/* The button of the chosen effect. */
static inline RecordDjSprite *EffectButton(RecordDj *dj) {
  int button = dj->effect + RECORD_DJ_EFFECT_BUTTON;
  return &dj->effectControls[button];
}

/* Builds the record DJ screen: loads the pictures and messages of both
 * screens, attaches its lists, buttons and meters to their layout tables,
 * fills in the record's card on the sub screen and puts the knobs and the
 * timing at their start. */
extern "C" void SetUpRecordDj(RecordDj *dj) {
  DestroySceneBuffers(dj);
  InitializeScenePromptControls(dj);
  ResetScreenSettings(gScreens);
  SCREEN_WORD(SCREEN_SUB, 0x08) = 0;
  gScreens[SCREEN_SUB].bg3CharBase = 1;
  SCREEN_WORD(SCREEN_SUB, 0x24) = 0;
  SCREEN_WORD(SCREEN_SUB, 0x30) = 4;
  SCREEN_WORD(SCREEN_SUB, 0x68) = 1;
  gScreens[SCREEN_MAIN].bgPriority[0] = 1;
  gScreens[SCREEN_MAIN].layers = SCREEN_LAYER_BG0 | 0x02 | SCREEN_LAYER_OBJ;
  gScreens[SCREEN_SUB].layers = SCREEN_LAYER_BG0 | SCREEN_LAYER_OBJ;
  ApplyDisplaySettings(gScreens);

  SetRomDirectory(str_Menu_RPlay);
  LOAD_PALETTE(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, str_RPlayB_NCLR);
  LOAD_PALETTE(GRAPHICS_SUB_ENGINE | GRAPHICS_BG, str_RPlayB_NCLR);
  LOAD_PALETTE(GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ, str_RPlayO_NCLR);
  LOAD_PALETTE(GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ, str_RPlayO_NCLR);
  LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, str_RPlayB_NCGR_P, 0, 1);
  LoadCharacterGraphicsFile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG, str_RPlayB_NCGR_P, 0, 1);
  LoadObjCharFile(GRAPHICS_MAIN_ENGINE, str_RPlayO_NCGR_P, 0, 1);
  LoadObjCharFile(GRAPHICS_SUB_ENGINE, str_RPlayO_NCGR_P, 0, 1);
  ResetBackgroundLayers(gBgLayers);
  SetTilemapFormatAndSize(&gSubBg1, 1, 0);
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
  LoadScreenTilemap(gBgLayers, str_RPlayDJ1_NSCR, 0, 0);
  LoadScreenTilemap(&gSubBg0, str_RPlayDJ0_NSCR, 0, 0);
  gBgLayers[0].visible = 1;
  gBgLayers[4].visible = 1;
  dj->spriteFiles.files[0] = (void *)LoadCellBankFile(&dj->spriteFiles.cells, str_RPlay_NCER, 0);
  dj->spriteFiles.files[1] = (void *)LoadAnimationBankFile(&dj->spriteFiles.animations, str_RPlay_NANR, 0);
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 0, 0);
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 1, 0);
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 2, 0);
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 3, 0);

  AttachSpriteWidgetToVector(&dj->exitList, &dj->exitButton, gRecordDjExitLayout, 1, RECEIVER(dj),
                             dj->spriteFiles.cells, dj->spriteFiles.animations, 0);
  AttachSpriteWidgetToVector(&dj->controlList, dj->controls, gRecordDjControlLayout, RECORD_DJ_CONTROLS, RECEIVER(dj),
                             dj->spriteFiles.cells, dj->spriteFiles.animations, 0);
  AttachSpriteWidgetToVector(&dj->patternList, dj->patternButtons, gRecordDjPatternLayout, RECORD_DJ_PATTERN_BUTTONS, RECEIVER(dj),
                             dj->spriteFiles.cells, dj->spriteFiles.animations, 0);
  AttachSpriteWidgetToVector(&dj->trackList, dj->trackButtons, gRecordDjTrackLayout, MUSIC_TRACKS, RECEIVER(dj),
                             dj->spriteFiles.cells, dj->spriteFiles.animations, 0);
  AttachSpriteWidgetToVector(&dj->effectList, dj->effectControls, gRecordDjEffectLayout, RECORD_DJ_EFFECT_CONTROLS, RECEIVER(dj),
                             dj->spriteFiles.cells, dj->spriteFiles.animations, 0);
  AttachSpriteWidgetToVector(&dj->padList, dj->pads, gRecordDjPadLayout, RECORD_DJ_PADS, RECEIVER(dj),
                             dj->spriteFiles.cells, dj->spriteFiles.animations, 0);
  AttachSpriteWidgetToVector(&dj->speakerList, dj->speakers, gRecordDjSpeakerLayout, 2, RECEIVER(dj),
                             dj->spriteFiles.cells, dj->spriteFiles.animations, 0);
  AttachSpriteWidgetToVector(&dj->meterList, dj->meters[0], gRecordDjMeterLayout, MUSIC_TRACKS * RECORD_DJ_LEVEL_BARS, RECEIVER(dj),
                             dj->spriteFiles.cells, dj->spriteFiles.animations, 0);
  AttachSpriteWidgetToVector(&dj->cardList, dj->card, gRecordDjCardLayout, RECORD_DJ_CARDS, RECEIVER(dj),
                             dj->spriteFiles.cells, dj->spriteFiles.animations, 0);
  AddDisplayChild(&dj->base.control, &dj->exitList);
  AddDisplayChild(&dj->base.control, &dj->controlList);
  AddDisplayChild(&dj->base.control, &dj->patternList);
  AddDisplayChild(&dj->base.control, &dj->trackList);
  AddDisplayChild(&dj->base.control, &dj->effectList);
  AddDisplayChild(&dj->base.control, &dj->padList);
  AddDisplayChild(&dj->base.control, &dj->speakerList);
  AddDisplayChild(&dj->base.control, &dj->meterList);
  AddDisplayChild(&dj->base.control, &dj->cardList);
  AddDisplayChild(&dj->base.control, &dj->fade);
  dj->fade.receiver = RECEIVER(dj);
  dj->fade.flag21 = 1;

  /* The record's card. Each text is cut at its field's end first. The
   * canvases are NitroSystem's (SceneCharCanvas, SceneTextCanvas); slot 1 of
   * a char canvas's methods clears it. The address of gSaveWriteRecord goes
   * through a number: written plainly the compiler loads it again each time. */
#define RECORD (*(RecordFile **)(u32)&gSaveWriteRecord)
  u8 *vram = (u8 *)SCENE_SUB_OBJ_VRAM;
  {
    RecordFile *record = RECORD;
    record->title[24] = 0;
    DrawSpriteText_0203753c(&dj->card[RECORD_DJ_CARD_TITLE], record->title, 0);
  }
  {
    int tile = GetSpriteTileNumber(dj->card[RECORD_DJ_CARD_TEXT48].image);
    u8 canvas[24];
    NNS_G2dCharCanvasInitForOBJ1D(canvas, (u32)vram + tile * SCENE_OBJ_TILE_BYTES, 8, 2, 4);
    (*(ClearCanvas **)(canvas + 20))[1](canvas, 0);
    u8 text[16];
    NNS_G2dTextCanvasInit(text, canvas, gFont, 0, 1);
    RecordFile *record = RECORD;
    record->text48[18] = 0;
    DrawOrientedText(text, 32, 9, 1, 0x212, record->text48);
  }
  SetEntryAnimation(&dj->card[RECORD_DJ_CARD_A5], RECORD->unknownA5, 0);
  if (RECORD->unknownA5 == 0) {
    int tile = GetSpriteTileNumber(dj->card[RECORD_DJ_CARD_TEXT35].image);
    u8 canvas[24];
    NNS_G2dCharCanvasInitForOBJ1D(canvas, (u32)vram + tile * SCENE_OBJ_TILE_BYTES, 8, 4, 4);
    (*(ClearCanvas **)(canvas + 20))[1](canvas, 0);
    u8 text[16];
    NNS_G2dTextCanvasInit(text, canvas, target_021a0a30, 0, 2);
    RecordFile *record = RECORD;
    record->text35[18] = 0;
    u8 brand[256];
    FormatCaseBrand(brand, record->text35, 1);
    DrawOrientedText(text, 32, 17, 14, 0x412, brand);
    SetControlVisibility(&dj->card[RECORD_DJ_CARD_TEXT35], 1);
  } else {
    SetControlVisibility(&dj->card[RECORD_DJ_CARD_TEXT35], 0);
  }
  u8 noteCanvas[24];
  NNS_G2dCharCanvasInitForBG(noteCanvas, GetGraphicsTileBase(SUB_CARD_TARGET) + 0x2c00, 24, 4, 4);
  NNS_G2dMapScrToCharText(GetBackgroundMapAddress(SUB_CARD_TARGET), 24, 4, 5, 19, 32, 0x160, 0);
  u8 noteText[16];
  NNS_G2dTextCanvasInit(noteText, noteCanvas, gFont, 0, 1);
  RecordFile *record = RECORD;
  record->text5B[72] = 0;
  char *note = record->text5B;
  if (note && *note) {
    u8 lines[76];
    FormatTwoLineText(note, lines);
    DrawOrientedText(noteText, 96, 4, 15, 0x211, lines);
  }

  /* The song starts at its first pattern (-1 when it has none); the counts
   * and the tempo are read unsigned. */
  dj->playing = 0;
  dj->pattern = 0;
  if (RECORD_DJ_UBYTE(RECORD->song.pattern_count) == 0)
    dj->pattern = -1;
  dj->nextPattern = dj->pattern + 1;
  if (RECORD_DJ_UBYTE(RECORD->song.pattern_count) == 0)
    dj->nextPattern = -1;
  if (RECORD_DJ_UBYTE(RECORD->song.pattern_count) <= 1)
    dj->nextPattern = 0;
  dj->loopPattern = 0;
  InitTempoTiming(&dj->timing, 0);
  dj->timing.option = RECORD_DJ_UBYTE(RECORD->song.option);
  dj->timing.bpm = SongBpm(RECORD_DJ_UBYTE(RECORD->song.tempo));
  SetSpriteAnimationIndex(dj->card[RECORD_DJ_CARD_TEMPO].image,
                          (short)(RECORD_DJ_UBYTE(RECORD->song.tempo) + 24));
  if (RECORD_DJ_UBYTE(RECORD->song.option) != 0) {
    SetSpriteAnimationIndex(dj->card[RECORD_DJ_CARD_OPTION].image, 43);
    SetControlVisibility(&dj->card[RECORD_DJ_CARD_OPTION], 1);
  } else {
    SetSpriteAnimationIndex(dj->card[RECORD_DJ_CARD_OPTION].image, 44);
    SetControlVisibility(&dj->card[RECORD_DJ_CARD_OPTION], 0);
  }

  /* The buttons of patterns the song does not have can't be pressed. */
  for (int i = RECORD_DJ_UBYTE(RECORD->song.pattern_count); i < RECORD_DJ_PATTERN_BUTTONS; i++) {
    SetEntryAnimation(&dj->patternButtons[i], 0, 2);
    dj->patternButtons[i].press = gNoCallback;
  }
  SetEntryAnimation(&dj->controls[RECORD_DJ_LABEL], 0, dj->pattern << 1);
  HighlightRecordDjPattern(dj);
  ((SpriteVirtuals *)&dj->patternButtons[dj->pattern])->onEvent(RECORD_DJ_SELECT_EVENT);
  ShowRecordDjPitch(dj);
  SetEntryAnimation(EffectButton(dj), 0, 1);
  FinishSpriteImageAnimation(EffectButton(dj)->image);
  dj->controls[RECORD_DJ_DISC].affine = 1;
  UpdateSpriteImageMatrix(dj->controls[RECORD_DJ_DISC].image);

  dj->pads[RECORD_DJ_PAD_BOTTOM].priority = 0;
  dj->pads[RECORD_DJ_PAD_FACE + RECORD_DJ_PAD_BOTTOM].priority = 0;
  dj->pads[RECORD_DJ_PAD_LEFT].priority = 1;
  dj->pads[RECORD_DJ_PAD_FACE + RECORD_DJ_PAD_LEFT].priority = 1;
  dj->pads[RECORD_DJ_PAD_RIGHT].priority = 1;
  dj->pads[RECORD_DJ_PAD_FACE + RECORD_DJ_PAD_RIGHT].priority = 1;
  dj->pads[RECORD_DJ_PAD_TOP].priority = 2;
  dj->pads[RECORD_DJ_PAD_FACE + RECORD_DJ_PAD_TOP].priority = 2;

  if (GetTransferWorkerHolder() != 0) {
    SetControlVisibility(&dj->card[RECORD_DJ_CARD_TRANSFER], 1);
    SetSpriteAnimationIndex(
        dj->card[RECORD_DJ_CARD_TRANSFER].image,
        (short)(RECORD_DJ_TRANSFER_ANIMATION - Transfer_GetLinkLevel(GetTransferHolder())));
  } else {
    SetControlVisibility(&dj->card[RECORD_DJ_CARD_TRANSFER], 0);
  }
  dj->effectLevel = 0x800;
  target_0219f010[0xec] = 63;
  dj->effectControls[RECORD_DJ_EFFECT_KNOB].y =
      (RECORD_DJ_EFFECT_TOP + RECORD_DJ_EFFECT_BOTTOM) / 2;
  StartDisplayFade(&dj->fade, 1, 16, 1, 1);
  dj->fade.done = gNoCallback;
}
