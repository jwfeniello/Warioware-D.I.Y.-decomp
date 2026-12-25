#include "wwdiy/message_board.h"
#include "wwdiy/save.h"
#include "wwdiy/scene.h"

typedef unsigned char u8;
typedef unsigned int u32;

/* The scene as the receiver of its callbacks: its control base, at 0x38. The
 * conversion to it tests for null. */
struct SceneHead {
  u8 pad[0x38];
};
struct SceneControlBase {
  u8 entry;
};
struct MessageBoardScene : SceneHead, SceneControlBase {};
#define RECEIVER(board) static_cast<SceneControlBase *>((MessageBoardScene *)(board))

extern "C" {
void ReleaseMessageBoardResources(MessageBoard *);
void InitializeScenePromptControls(MessageBoard *);
void LoadMessageBank(void *bank, int index);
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
void AttachSpriteWidgetToVector(MenuList *, MenuSprite *, void *layout, int count, void *receiver,
                                int cells, int animations, int);
void AddDisplayChild(void *parent, void *child);
void SetControlVisibility(void *, int visible);
void StartDisplayFade(SceneFade *, int, int frames, int, int);
void SizeMenuScrollBar(MessageBoard *);
void DrawThreadTitle(MessageBoard *, int thread);
int GetTilemapCellByIndex(void *map, int index);
void FillTileRect_02008ec0(void *map, int x, int y, int width, int height, int cell);
void CopyTilemapRectangle(void *map, int x, int y, int width, int height, void *from, int fromX, int fromY);
void AdvanceStepSequence(BoardSequence *, int time);
void UpdateSpriteImageMatrix(void *image);
void PlaySoundOnce(void *sound, int id);

extern u8 gMessageBank[], str_Menu_Browser[], str_BrowserB1_NCLR[], str_BrowserO1_NCLR[],
    str_BrowserB0_NCGR_P[], str_BrowserB1_NCGR_P[], str_BrowserO0_NCGR_P[], str_BrowserO1_NCGR_P[],
    str_BrowserBPC_NSCR[], str_BrowserBThread_NSCR[], str_BrowserBPCstart_NSCR[],
    str_BrowserTWindow_NSCR[], str_BrowserTPC_NSCR[], str_Browser0_NCER_P[], str_Browser0_NANR_P[],
    str_Browser1_NCER[], str_Browser1_NANR[];
/* The layout tables of the scene's lists. */
extern u8 target_021e1d2c[], SetUpMessageBoard_data_021e236c[], SetUpMessageBoard_data_021e1018[],
    target_021e206c[], SetUpMessageBoard_data_021e10d8[], SetUpMessageBoard_data_021e0f98[];
/* With fewer than eight threads: the top and height of the row background to
 * clear below the last row, by the last row's number. */
extern const int SetUpMessageBoard_data_021e0f60[], SetUpMessageBoard_data_021e0f7c[];
extern u8 gBoardThreadOrder[];
extern SaveManager gSaveManager;
extern SceneCallback gNoCallback;
}

/* A word of a screen's settings that wwdiy/scene.h does not name. */
#define SCREEN_WORD(screen, offset) (*(int *)((u8 *)&gScreens[screen] + (offset)))
/* Fields of a sprite's image (SpriteImage, wwdiy/widget.h). */
#define IMAGE_PRIORITY 0x16
#define IMAGE_FLAGS 0x17 /* bit 0 affine */
#define LOAD_PALETTE(target, path) LoadPaletteFile(&PaletteFor(target), path, 0)

static inline PaletteBuffer &PaletteFor(int target) {
  return gPalettes[GetPaletteIndexForTarget(target)];
}

#pragma always_inline on
/* A row's sprite: the row plus its column (enum BoardRowColumn). */
static inline MenuSprite *RowSprite(MessageBoard *board, int index) {
  return &board->rowSprites[index];
}

static inline void SetBgPriority(MenuSprite *sprite) {
  sprite->attributes =
      (sprite->attributes & ~SCENE_SPRITE_PRIORITY_MASK) | (2 << SCENE_SPRITE_PRIORITY_SHIFT);
}

static inline void SetPriority(MenuSprite *sprite, int priority) {
  sprite->image[IMAGE_PRIORITY] = priority;
}

/* Builds the message board: loads the pictures and messages of both screens,
 * attaches its lists and buttons to their layout tables, counts the threads,
 * draws the row backgrounds and the titles of the first rows, and starts
 * with the start screen (BOARD_STEP_START). */
extern "C" void SetUpMessageBoard(MessageBoard *board) {
  ReleaseMessageBoardResources(board);
  InitializeScenePromptControls(board);
  LoadMessageBank(gMessageBank, 0x21);
  ResetScreenSettings(gScreens);
  SCREEN_WORD(SCREEN_SUB, 0x08) = 0;
  SCREEN_WORD(SCREEN_MAIN, 0x24) = 2;
  gScreens[SCREEN_MAIN].bgPriority[0] = 1;
  SCREEN_WORD(SCREEN_MAIN, 0x68) = 2;
  gScreens[SCREEN_MAIN].bgPriority[2] = 0;
  SCREEN_WORD(SCREEN_SUB, 0x14) = 2;
  gScreens[SCREEN_SUB].bgPriority[0] = 2;
  SCREEN_WORD(SCREEN_SUB, 0x68) = 3;
  gScreens[SCREEN_MAIN].layers = SCREEN_LAYER_BG0 | 0x02 | SCREEN_LAYER_BG2 | SCREEN_LAYER_OBJ;
  gScreens[SCREEN_SUB].layers = SCREEN_LAYER_BG0 | 0x02 | SCREEN_LAYER_OBJ;
  ApplyDisplaySettings(gScreens);

  SetRomDirectory(str_Menu_Browser);
  LOAD_PALETTE(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, str_BrowserB1_NCLR);
  LOAD_PALETTE(GRAPHICS_SUB_ENGINE | GRAPHICS_BG, str_BrowserB1_NCLR);
  LOAD_PALETTE(GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ, str_BrowserO1_NCLR);
  LOAD_PALETTE(GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ, str_BrowserO1_NCLR);
  LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, str_BrowserB0_NCGR_P, 0, 1);
  LoadCharacterGraphicsFile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG, str_BrowserB1_NCGR_P, 0, 1);
  LoadObjCharFile(GRAPHICS_MAIN_ENGINE, str_BrowserO0_NCGR_P, 0, 1);
  LoadObjCharFile(GRAPHICS_SUB_ENGINE, str_BrowserO1_NCGR_P, 0, 1);
  ResetBackgroundLayers(gBgLayers);
  SetTilemapFormatAndSize(&gSubBg0, 2, 0);
  SetTilemapFormatAndSize(&gMainBg1, 2, 0);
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
  LoadScreenTilemap(gBgLayers, str_BrowserBPC_NSCR, 0, 0);
  LoadScreenTilemap(&gMainBg1, str_BrowserBThread_NSCR, 0, 0);
  LoadScreenTilemap(&gMainBg2, str_BrowserBPCstart_NSCR, 0, 0);
  LoadScreenTilemap(&gSubBg0, str_BrowserTWindow_NSCR, 0, 0);
  LoadScreenTilemap(&gSubBg1, str_BrowserTPC_NSCR, 0, 0);
  gBgLayers[0].visible = 1;
  gBgLayers[1].visible = 1;
  gBgLayers[4].visible = 1;
  gBgLayers[5].visible = 1;
  board->sprites.files[0] = (void *)LoadCellBankFile(&board->sprites.cells, str_Browser0_NCER_P, 1);
  board->sprites.files[1] = (void *)LoadAnimationBankFile(&board->sprites.animations, str_Browser0_NANR_P, 1);
  board->detailSpriteFiles.files[0] =
      (void *)LoadCellBankFile(&board->detailSpriteFiles.cells, str_Browser1_NCER, 0);
  board->detailSpriteFiles.files[1] =
      (void *)LoadAnimationBankFile(&board->detailSpriteFiles.animations, str_Browser1_NANR, 0);
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 0, 0);
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 1, 0);
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 2, 0);
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 3, 0);
  ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 0, 0);
  ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 1, 0);
  ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 2, 0);
  ClearVramTile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 3, 0);

  AttachSpriteWidgetToVector(&board->backList, &board->backButton, target_021e1d2c, 1, RECEIVER(board),
                             board->sprites.cells, board->sprites.animations, 0);
  AttachSpriteWidgetToVector(&board->rowList, board->rowSprites, SetUpMessageBoard_data_021e236c, 5 * BOARD_ROW_SPRITES, RECEIVER(board),
                             board->sprites.cells, board->sprites.animations, 0);
  AttachSpriteWidgetToVector(&board->cursorList, &board->cursor, SetUpMessageBoard_data_021e1018, 3, RECEIVER(board),
                             board->sprites.cells, board->sprites.animations, 0);
  AttachSpriteWidgetToVector(&board->scrollBarList, board->scrollBar, target_021e206c, BOARD_BAR_SPRITES, RECEIVER(board),
                             board->sprites.cells, board->sprites.animations, 0);
  AttachSpriteWidgetToVector(&board->detailList, board->detail, SetUpMessageBoard_data_021e10d8, BOARD_DETAIL_SPRITES, RECEIVER(board),
                             board->detailSpriteFiles.cells, board->detailSpriteFiles.animations, 0);
  AttachSpriteWidgetToVector(&board->startList, board->startSprites, SetUpMessageBoard_data_021e0f98, 2, RECEIVER(board),
                             board->sprites.cells, board->sprites.animations, 0);
  AddDisplayChild(&board->base.control, &board->rowList);
  AddDisplayChild(&board->base.control, &board->cursorList);
  AddDisplayChild(&board->base.control, &board->scrollBarList);
  AddDisplayChild(&board->base.control, &board->detailList);
  AddDisplayChild(&board->base.control, &board->backList);
  AddDisplayChild(&board->base.control, &board->startList);
  AddDisplayChild(&board->base.control, &board->fade);
  board->fade.receiver = RECEIVER(board);
  board->fade.flag21 = 1;

  /* The rows' sprites lie behind the cursor, their "new" marks in front. */
  for (int i = 0; i < BOARD_ROW_SPRITES; i++) {
    SetBgPriority(RowSprite(board, i));
    SetBgPriority(RowSprite(board, i + BOARD_ROW_NUMBER));
    SetBgPriority(RowSprite(board, i + BOARD_ROW_ICON));
    SetBgPriority(RowSprite(board, i + BOARD_ROW_NEW));
    SetPriority(RowSprite(board, i), 2);
    SetPriority(RowSprite(board, i + BOARD_ROW_NUMBER), 2);
    SetPriority(RowSprite(board, i + BOARD_ROW_ICON), 2);
    SetPriority(RowSprite(board, i + BOARD_ROW_NEW), 0);
  }
  board->cursor.image[IMAGE_PRIORITY] = 1;
  board->listTopEnd.image[IMAGE_PRIORITY] = 3;
  board->listBottomEnd.image[IMAGE_PRIORITY] = 3;

  board->threadCount = 0;
  for (int i = 0; i < BOARD_THREADS; i++) {
    if (gSaveManager.record.threadStates[i] != BOARD_THREAD_NONE)
      board->threadCount++;
  }
  if (board->threadCount == 0)
    SetControlVisibility(&board->cursor, 0);
  SizeMenuScrollBar(board);
  int last = board->threadCount - 1;
  int thread = gBoardThreadOrder[board->selectedRow];
  board->selectedThread = thread;
  if (!board->titleDrawn[thread])
    DrawThreadTitle(board, thread);
  board->listBottomEnd.y = board->rowSprites[0].y + last * BOARD_ROW_HEIGHT + 15;

  /* The row backgrounds (main BG1): none below the last thread. */
  void *map = &gMainBg1;
  int blank = GetTilemapCellByIndex(map, 0);
  if (board->threadCount == 0) {
    FillTileRect_02008ec0(map, 2, 0, 27, 19, blank);
    FillTileRect_02008ec0(map, 2, 0, 27, 1, blank);
    FillTileRect_02008ec0(map, 2, 0, 27, 1, blank);
    FillTileRect_02008ec0(map, 1, 46, 28, 18, blank);
  } else if (last < BOARD_PAGE_ROWS) {
    FillTileRect_02008ec0(map, 2, SetUpMessageBoard_data_021e0f60[last], 27,
                          SetUpMessageBoard_data_021e0f7c[last], blank);
    FillTileRect_02008ec0(map, 2, 0, 27, 1, blank);
    FillTileRect_02008ec0(map, 2, 0, 27, 1, blank);
    FillTileRect_02008ec0(map, 1, 46, 28, 18, blank);
  } else {
    CopyTilemapRectangle(map, 0, 19, 28, 19, map, 0, 0);
    CopyTilemapRectangle(map, 0, 38, 28, 19, map, 0, 0);
    FillTileRect_02008ec0(map, 2, 0, 27, 1, blank);
    FillTileRect_02008ec0(map, 1, 46, 28, 18, blank);
  }

  board->sequence.next = BOARD_STEP_START;
  AdvanceStepSequence(&board->sequence, 0);
  board->detailY = BOARD_DETAIL_HIDDEN_Y;
  gScreens[SCREEN_SUB].bgScroll[0][1] = -board->detailY;
  board->detailList.y = board->detailY;
  board->scrollY = -BOARD_BG_REPEAT_PIXELS;
  gScreens[SCREEN_MAIN].bgScroll[1][1] = board->scrollY;
  board->rowList.y = -board->scrollY % BOARD_ROW_GROUP_PIXELS;
  board->cursorList.y = -board->scrollY;
  board->backList.flags |= SCENE_CONTROL_LOCKED;
  board->rowList.flags |= SCENE_CONTROL_LOCKED;
  board->scrollBarList.flags |= SCENE_CONTROL_LOCKED;
  board->startSprites[1].image[IMAGE_FLAGS] = (board->startSprites[1].image[IMAGE_FLAGS] & ~1) | 1;
  UpdateSpriteImageMatrix(board->startSprites[1].image);
  if (board->threadCount == 0)
    SetControlVisibility(&board->rowList, 0);
  for (int i = 0; i < BOARD_ROWS_DRAWN; i++) {
    if (!board->titleDrawn[i])
      DrawThreadTitle(board, i);
  }
  StartDisplayFade(&board->fade, 1, 16, 1, 1);
  board->fade.done = gNoCallback;
  PlaySoundOnce(board->base.sounds[1], BOARD_MUSIC);
}
