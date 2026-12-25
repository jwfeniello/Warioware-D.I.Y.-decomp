#include "wwdiy/play_stage.h"
#include "wwdiy/scene.h"
#include "wwdiy/record_player.h"
#include "wwdiy/save_access.h"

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
struct RecordPlayerScene : SceneHead, SceneControlBase {};
#define RECEIVER(player) static_cast<SceneControlBase *>((RecordPlayerScene *)(player))

/* Bits of a control's flags (offset 0x20). */
struct ControlFlags {
  u8 low : 5, touchable : 1, bit6 : 1, locked : 1;
};
#define CONTROL_FLAGS(control) ((ControlFlags *)&(control).flags)

/* A method of NitroSystem's character canvas: slot 1 clears it. */
typedef void (*ClearCanvas)(void *canvas, int color);
#define CLEAR_CANVAS(canvas, color) (*(ClearCanvas **)((canvas) + 20))[1](canvas, color)

extern "C" {
void ShutdownSceneResources_021e009c(RecordPlayer *);
void InitializeScenePromptControls(RecordPlayer *);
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
void LoadScreenTilemap(void *map, void *path, int, int);
u32 LoadCellBankFile(void *cells, void *path, int offset);
u32 LoadAnimationBankFile(void *animations, void *path, int offset);
void ClearVramTile(int target, int tile);
void AttachSpriteWidgetToVector(SceneList *, RecordSprite *, void *layout, int count, void *receiver,
                                int cells, int animations, int);
void AddDisplayChild(void *parent, void *child);
void SetControlVisibility(void *control, int visible);
void SetSpriteAnimationIndex(void *image, short animation);
void StartDisplayFade(SceneFade *, int, int frames, int, int);
void ClearVramTile(int target, int tile);
int GetBackgroundMapAddress(int target);
int LoadCreationHeader(void *manager, void *header, int kind, int source, int index);
void FinishCreationLoad(void *manager, void *header);
int IsCreationHeaderValid(void *header);
void MI_CpuCopy8(const void *from, void *to, u32 size);
void InitCanvasSurface(CanvasSurface *, int widthTiles, int heightTiles);
void NNS_G2dCharCanvasInitForOBJ1D(void *canvas, u8 *characters, int width, int height, int colorBits);
void NNS_G2dCharCanvasInitForBG(void *canvas, u8 *characters, int width, int height, int colorBits);
void NNS_G2dMapScrToCharText(int map, int width, int height, int x, int y, int mapWidth, int firstCharacter,
                             int palette);
void NNS_G2dTextCanvasInit(void *text, void *canvas, void *font, int, int);
void DrawOrientedText(void *text, int x, int y, int color, int flags, void *string);
void FormatTwoLineText(char *text, void *out);
void BuildRecordBankPlaylist(RecordPlayer *, int bank);
void BuildRecordPlayOrder(RecordPlayer *, int shuffle);
int LoadPlaylistRecord(RecordPlayer *, int index);
void DrawRecordCardLabels(RecordPlayer *);
void InitTempoTiming(MusicTiming *, int);
void SetRecordBeatSpeed(RecordPlayer *);
void CopyTilemapRectangle(void *map, int x, int y, int width, int height, void *tilemap, int, int);
void UpdateRecordList(RecordPlayer *);
int sprintf(char *out, const char *format, ...);

extern u8 str_Menu_RRoom[], str_RRoomB_NCLR[], str_RRoomO_NCLR[], str_RRoomB_NCGR_P[],
    str_RRoomO_NCGR_P[], str_RRoom1_NSCR[], str_RRoomScroll_NSCR[], str_RRoom0_NSCR[], str_RRoom_NCER[],
    str_RRoom_NANR[];
/* The layout tables of the scene's lists. */
extern u8 gRecordButtonLayout[], gRecordClockLayout[], gRecordBankLayout[], gRecordListLayout[],
    SetUpRecordPlayer_data_021e4240[], SetUpRecordPlayer_data_021e42c0[],
    SetUpRecordPlayer_data_021e4200[], SetUpRecordPlayer_data_021e44c0[],
    SetUpRecordPlayer_data_021e48c0[], SetUpRecordPlayer_data_021e4340[];
extern const char SetUpRecordPlayer_data_021e6ec8[]; /* minutes and seconds */
extern u8 gSaveWorkBuffer[], gFont[];
extern short *gRecordBankX[];
extern SceneCallback gNoCallback;
}

/* A word of a screen's settings that wwdiy/scene.h does not name. */
#define SCREEN_WORD(screen, offset) (*(int *)((u8 *)&gScreens[screen] + (offset)))
#define LOAD_PALETTE(target, path) LoadPaletteFile(&PaletteFor(target), path, 0)

static inline PaletteBuffer &PaletteFor(int target) {
  return gPalettes[GetPaletteIndexForTarget(target)];
}

static inline void SetAnimation(RecordSprite *sprite, int animation) {
  SetSpriteAnimationIndex(sprite->image, animation);
}

static inline RecordSprite *BankDisc(RecordPlayer *player, int bank) {
  int disc = bank + RECORD_BANK_DISC;
  return &player->banks[disc];
}

static inline int SongBpm(int tempo) {
  return tempo == -1 ? RECORD_DEFAULT_BPM : tempo * 10 + 60;
}

/* Builds the record room: loads the palettes and pictures of both screens,
 * attaches every list and button to its layout table, reads the header of
 * each record (its title, author and length go to slots, its description is
 * drawn into cardTitles), places the discs of the banks that hold records,
 * loads the first record and draws the texts of the list's rows. */
extern "C" void SetUpRecordPlayer(RecordPlayer *player) {
  ShutdownSceneResources_021e009c(player);
  InitializeScenePromptControls(player);
  ResetScreenSettings(gScreens);
  SCREEN_WORD(SCREEN_SUB, 0x08) = 0;
  gScreens[SCREEN_SUB].bg3CharBase = 1;
  SCREEN_WORD(SCREEN_SUB, 0x24) = 0;
  gScreens[SCREEN_SUB].bg1CharBase = 4;
  SCREEN_WORD(SCREEN_SUB, 0x68) = 1;
  gScreens[SCREEN_MAIN].bgPriority[0] = 1;
  SCREEN_WORD(SCREEN_SUB, 0x4c) = 0;
  gScreens[SCREEN_MAIN].bg3CharBase = 1;
  SCREEN_WORD(SCREEN_MAIN, 0x70) = 3;
  gScreens[SCREEN_MAIN].layers = SCREEN_LAYER_BG0 | SCREEN_LAYER_BG3 | SCREEN_LAYER_OBJ;
  gScreens[SCREEN_SUB].layers = SCREEN_LAYER_BG0 | SCREEN_LAYER_OBJ;
  ApplyDisplaySettings(gScreens);
  SetRomDirectory(str_Menu_RRoom);
  LOAD_PALETTE(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, str_RRoomB_NCLR);
  LOAD_PALETTE(GRAPHICS_SUB_ENGINE | GRAPHICS_BG, str_RRoomB_NCLR);
  LOAD_PALETTE(GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ, str_RRoomO_NCLR);
  LOAD_PALETTE(GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ, str_RRoomO_NCLR);
  LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, str_RRoomB_NCGR_P, 0, 1);
  LoadCharacterGraphicsFile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG, str_RRoomB_NCGR_P, 0, 1);
  LoadObjCharFile(GRAPHICS_MAIN_ENGINE, str_RRoomO_NCGR_P, 0, 1);
  LoadObjCharFile(GRAPHICS_SUB_ENGINE, str_RRoomO_NCGR_P, 0, 1);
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
  LoadScreenTilemap(gBgLayers, str_RRoom1_NSCR, 0, 0);
  LoadScreenTilemap(&gMainBg3, str_RRoomScroll_NSCR, 0, 0);
  LoadScreenTilemap(&gSubBg0, str_RRoom0_NSCR, 0, 0);
  gBgLayers[0].visible = 1;
  gBgLayers[3].visible = 1;
  gBgLayers[4].visible = 1;
  LoadScreenTilemap(player->tiles, str_RRoomScroll_NSCR, 0, 0);
  player->spriteFiles.files[0] = (void *)LoadCellBankFile(&player->spriteFiles.cells, str_RRoom_NCER, 0);
  player->spriteFiles.files[1] =
      (void *)LoadAnimationBankFile(&player->spriteFiles.animations, str_RRoom_NANR, 0);
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, 0);
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 1, 0);
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 2, 0);
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 3, 0);

  AttachSpriteWidgetToVector(&player->buttonList, player->buttons, gRecordButtonLayout, RECORD_BUTTONS,
                             RECEIVER(player), player->spriteFiles.cells, player->spriteFiles.animations,
                             0);
  AttachSpriteWidgetToVector(&player->displayList, player->display, gRecordClockLayout, RECORD_DISPLAYS,
                             RECEIVER(player), player->spriteFiles.cells, player->spriteFiles.animations,
                             0);
  AttachSpriteWidgetToVector(&player->bankList, player->banks, gRecordBankLayout, RECORD_BANK_WIDGETS,
                             RECEIVER(player), player->spriteFiles.cells, player->spriteFiles.animations,
                             0);
  AttachSpriteWidgetToVector(&player->listList, player->list, gRecordListLayout, RECORD_LIST_WIDGETS,
                             RECEIVER(player), player->spriteFiles.cells, player->spriteFiles.animations,
                             0);
  AttachSpriteWidgetToVector(&player->speakerList, player->speakers, SetUpRecordPlayer_data_021e4240, 2,
                             RECEIVER(player), player->spriteFiles.cells, player->spriteFiles.animations,
                             0);
  AttachSpriteWidgetToVector(&player->beatList, player->beatSprites, SetUpRecordPlayer_data_021e42c0, 2,
                             RECEIVER(player), player->spriteFiles.cells, player->spriteFiles.animations,
                             0);
  AttachSpriteWidgetToVector(&player->playingList, &player->playingSprite, SetUpRecordPlayer_data_021e4200,
                             1, RECEIVER(player), player->spriteFiles.cells, player->spriteFiles.animations,
                             0);
  AttachSpriteWidgetToVector(&player->lightList, player->beatLights, SetUpRecordPlayer_data_021e44c0, 0x10,
                             RECEIVER(player), player->spriteFiles.cells, player->spriteFiles.animations,
                             0);
  AttachSpriteWidgetToVector(&player->meterList, player->meters[0], SetUpRecordPlayer_data_021e48c0,
                             MUSIC_TRACKS * RECORD_LEVEL_BARS, RECEIVER(player), player->spriteFiles.cells,
                             player->spriteFiles.animations, 0);
  AttachSpriteWidgetToVector(&player->cardList, player->card, SetUpRecordPlayer_data_021e4340, RECORD_CARDS,
                             RECEIVER(player), player->spriteFiles.cells, player->spriteFiles.animations,
                             0);
  AddDisplayChild(&player->base.control, &player->buttonList);
  AddDisplayChild(&player->base.control, &player->displayList);
  AddDisplayChild(&player->base.control, &player->bankList);
  AddDisplayChild(&player->base.control, &player->listList);
  AddDisplayChild(&player->base.control, &player->speakerList);
  AddDisplayChild(&player->base.control, &player->beatList);
  AddDisplayChild(&player->base.control, &player->playingList);
  AddDisplayChild(&player->base.control, &player->lightList);
  AddDisplayChild(&player->base.control, &player->meterList);
  AddDisplayChild(&player->base.control, &player->cardList);
  AddDisplayChild(&player->base.control, &player->fade);

  player->fade.receiver = RECEIVER(player);
  player->fade.flag21 = 1;

  for (int i = 0; i < RECORD_BANKS; i++) {
    if (player->recordBanks[i].source == -1)
      continue;
    if (player->recordBanks[i].source == RECORD_SOURCE_SAVED)
      SetAnimation(&player->banks[i + RECORD_BANK_DISC], player->recordBanks[i].page + 98);
    else
      SetAnimation(&player->banks[i + RECORD_BANK_DISC], player->recordBanks[i].page + 103);
  }

  /* Read the headers of all records. A bank without any has no disc. */
  bool any = false;
  player->shownBanks = 0;
  for (int i = 0; i < RECORD_BANKS; i++) {
    if (player->recordBanks[i].source == -1)
      continue;
    bool found = false;
    RecordFile *file = (RecordFile *)gSaveWorkBuffer;

    for (int j = 0; j < RECORD_BANK_SLOTS; j++) {
      if (!LoadCreationHeader(&gSaveManager, file, 1,
                              player->recordBanks[i].source == RECORD_SOURCE_BUILTIN ? 1 : 0,
                              player->recordBanks[i].page * RECORD_BANK_SLOTS + j))
        continue;
      FinishCreationLoad(&gSaveManager, file);
      if (!IsCreationHeaderValid(file))
        continue;
      MI_CpuCopy8(file->title, player->slots[i][j].title, sizeof(player->slots[i][j].title));
      MI_CpuCopy8(file->text48, player->slots[i][j].author, sizeof(player->slots[i][j].author));
      player->slots[i][j].length = ((CreationHeader *)file)->length;
      InitCanvasSurface(&player->cardTitles[i * RECORD_BANK_SLOTS + j], 24, 4);
      u8 canvas[24];
      NNS_G2dCharCanvasInitForBG(canvas, player->cardTitles[i * RECORD_BANK_SLOTS + j].pixels, 24, 4, 4);
      NNS_G2dMapScrToCharText(GetBackgroundMapAddress(0x24), 24, 4, 5, 20, 32, 0x180, 0);
      u8 text[16];
      NNS_G2dTextCanvasInit(text, canvas, gFont, 0, 1);
      CLEAR_CANVAS(canvas, 1);
      file->text5B[sizeof(file->text5B) - 1] = 0;
      char *note = file->text5B;
      if (note != 0 && *note != 0) {
        u16 lines[0x26];
        FormatTwoLineText(note, lines);
        DrawOrientedText(text, 96, 4, 15, 0x211, lines);
      }
      found = true;
    }
    if (!found) {
      player->banks[i + RECORD_BANK_DISC].press = gNoCallback;
      SetControlVisibility(&player->banks[i + RECORD_BANK_DISC], 0);
    } else {
      player->recordBanks[i].position = player->shownBanks;
      any = true;
      player->shownBanks++;
    }
  }
  for (int i = 0; i < RECORD_BANKS; i++) {
    if (player->recordBanks[i].position >= 0) {
      player->banks[i + RECORD_BANK_DISC].x =
          gRecordBankX[player->shownBanks - 1][player->recordBanks[i].position];
      BankDisc(player, i)->priority = player->recordBanks[i].position + 1;
    }
  }

  /* Start with the first record of all banks, if there is one. */
  BuildRecordBankPlaylist(player, 0);
  BuildRecordPlayOrder(player, player->shuffle);
  if (any) {
    if (LoadPlaylistRecord(player, player->order[player->current]))
      DrawRecordCardLabels(player);
    InitTempoTiming(&player->timing, 0);
    player->timing.option = ((u8 *)player->record)[RECORD_SONG_OPTION_OFFSET];
    player->timing.bpm = SongBpm(((u8 *)player->record)[RECORD_SONG_TEMPO_OFFSET]);
    SetRecordBeatSpeed(player);
  } else {
    CONTROL_FLAGS(player->buttons[RECORD_BUTTON_PLAY])->locked = 1;
    CONTROL_FLAGS(player->buttons[RECORD_BUTTON_STOP])->locked = 1;
    CONTROL_FLAGS(player->buttons[RECORD_BUTTON_NEXT])->locked = 1;
    CONTROL_FLAGS(player->buttons[RECORD_BUTTON_PREVIOUS])->locked = 1;
    CONTROL_FLAGS(player->buttons[RECORD_BUTTON_REPEAT])->locked = 1;
    CONTROL_FLAGS(player->buttons[RECORD_BUTTON_SHUFFLE])->locked = 1;
    CONTROL_FLAGS(player->buttons[RECORD_BUTTON_VOLUME])->locked = 1;
    CONTROL_FLAGS(player->displayList)->locked = 1;
    CONTROL_FLAGS(player->bankList)->locked = 1;
    CONTROL_FLAGS(player->listList)->locked = 1;
    SetControlVisibility(&player->list[RECORD_LIST_HIGHLIGHT], 0);
    SetControlVisibility(&player->list[RECORD_LIST_PLAY_MARKER], 0);
    SetControlVisibility(&player->cardList, 0);
  }
  gScreens[SCREEN_MAIN].bgScroll[3][0] = -4;
  gScreens[SCREEN_MAIN].bgScroll[3][1] = -0x52;
  void *map = &gMainBg3;
  CopyTilemapRectangle(map, 0, 0, 29, 4, player->tiles, 0, 0);
  CopyTilemapRectangle(map, 0, 4, 29, 4, player->tiles, 0, 0);
  CopyTilemapRectangle(map, 0, 8, 29, 4, player->tiles, 0, 0);
  CopyTilemapRectangle(map, 0, 12, 29, 4, player->tiles, 0, 0);
  CopyTilemapRectangle(map, 0, 28, 29, 4, player->tiles, 0, 0);
  UpdateRecordList(player);
  for (int i = RECORD_LIST_DRAG_LABEL; i <= RECORD_LIST_DROP_MARKER; i++)
    SetControlVisibility(&player->list[i], 0);
  for (int i = 0; i < RECORD_BANKS; i++) {
    for (int j = 0; j < RECORD_BANK_SLOTS; j++) {
      /* The title, the length and the author, in the three pieces of a row. */
      InitCanvasSurface(&player->rowTitles[0][i * RECORD_BANK_SLOTS + j], 10, 2);
      u8 canvas[24];
      NNS_G2dCharCanvasInitForOBJ1D(canvas, player->rowTitles[0][i * RECORD_BANK_SLOTS + j].pixels, 10, 2,
                                    4);
      CLEAR_CANVAS(canvas, 0);
      u8 text[16];
      NNS_G2dTextCanvasInit(text, canvas, gFont, 0, 1);
      DrawOrientedText(text, 0, 9, 1, 0x20a, player->slots[i][j].title);
    }
  }
  for (int i = 0; i < RECORD_BANKS; i++) {
    for (int j = 0; j < RECORD_BANK_SLOTS; j++) {
      InitCanvasSurface(&player->rowTitles[1][i * RECORD_BANK_SLOTS + j], 4, 2);
      int length = player->slots[i][j].length;
      int seconds = length % 60;
      char time[8];
      sprintf(time, SetUpRecordPlayer_data_021e6ec8, length / 60, seconds / 10, seconds % 10);
      u8 canvas[24];
      NNS_G2dCharCanvasInitForOBJ1D(canvas, player->rowTitles[1][i * RECORD_BANK_SLOTS + j].pixels, 4, 2,
                                    4);
      CLEAR_CANVAS(canvas, 0);
      u8 text[16];
      NNS_G2dTextCanvasInit(text, canvas, gFont, 0, 1);
      DrawOrientedText(text, 16, 9, 1, 0x212, time);
    }
  }
  for (int i = 0; i < RECORD_BANKS; i++) {
    for (int j = 0; j < RECORD_BANK_SLOTS; j++) {
      InitCanvasSurface(&player->rowTitles[2][i * RECORD_BANK_SLOTS + j], 8, 2);
      u8 canvas[24];
      NNS_G2dCharCanvasInitForOBJ1D(canvas, player->rowTitles[2][i * RECORD_BANK_SLOTS + j].pixels, 8, 2,
                                    4);
      CLEAR_CANVAS(canvas, 0);
      u8 text[16];
      NNS_G2dTextCanvasInit(text, canvas, gFont, 0, 1);
      DrawOrientedText(text, 0, 9, 1, 0x20a, player->slots[i][j].author);
    }
  }
  CONTROL_FLAGS(player->speakerList)->touchable = 0;
  CONTROL_FLAGS(player->beatList)->touchable = 0;
  CONTROL_FLAGS(player->playingList)->touchable = 0;
  CONTROL_FLAGS(player->lightList)->touchable = 0;
  CONTROL_FLAGS(player->meterList)->touchable = 0;
  CONTROL_FLAGS(player->cardList)->touchable = 0;
  StartDisplayFade(&player->fade, 1, 16, 1, 1);
  player->fade.done = gNoCallback;
}
