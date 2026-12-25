#include "wwdiy/play_stage.h"
#include "wwdiy/scene.h"
#include "wwdiy/main_menu.h"
#include "wwdiy/save_access.h"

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
struct MainMenuScene : SceneHead, SceneControlBase {};
typedef void (SceneControlBase::*ControlStep)();
typedef void (MainMenuScene::*MenuStep)();
#define RECEIVER(menu) static_cast<SceneControlBase *>((MainMenuScene *)(menu))
/* An entry of gMainMenuCallbacks (enum MainMenuCallback) for the scene's control. */
#define MENU_STEP(index) static_cast<ControlStep>(((MenuStep *)gMainMenuCallbacks)[index])
#define NO_STEP (*(ControlStep *)&gNoCallback)

extern "C" {
void FreeMainMenuResources(MainMenu *);
void ResetScreenSettings(ScreenSettings *);
void ApplyDisplaySettings(ScreenSettings *);
void SetRomDirectory(void *path);
void LoadMessageBank(void *bank, int index);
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
void AttachSpriteWidgetToVector(SceneList *, SceneSprite *, void *layout, int count, void *receiver,
                                int cells, int animations, int);
void AddDisplayChild(void *parent, void *child);
void SetEntryAnimation(SceneSprite *, int animation, int frame);
void StartDisplayFade(SceneFade *, int, int frames, int, int);
void *GetMessageString(void *bank, int message);
void ClearAllBgLayers(BgLayer *);
int LoadPaletteFileToBuffer(PaletteBuffer *, void *path, int from, int to, int size);
void LoadCanvasCharFileWithFormat(CanvasSurface *, void *path, int, int);
void ClearVramTile(int target, int tile);
void CopyTilemap(BgLayer *, int x, int y, void *tilemap);
void SetEntryAnimation(SceneSprite *, int animation, int frame);
void MoveLeftThen(SceneSprite *, int distance, int frames, void *receiver, ControlStep done);
int ResumeTutorialScript(MainMenuScriptPanel *);
void SetUpSceneBalloon(MainMenu *);
void ShowMainMenuSign(MainMenu *);
int FX_Inv(int);
void *GetMessageString(void *bank, int message);
void SizePromptToText(MainMenu *, void *tilemap, void *text, int width, int, int, int, int);
void ShowDateTimeQuestion(MainMenu *);
void ShowPromptChoice2(MainMenu *, void *, ControlStep onFirst, ControlStep onSecond, ControlStep onOpen,
                       ControlStep confirmFirst, ControlStep confirmSecond);
void ShowPromptSingleA(MainMenu *, ControlStep onClose, ControlStep onOpen);

extern u8 str_Menu_MainMenu[], str_MainMenuB_00_NCLR[], str_MainMenuO_00_NCLR[],
    str_MainMenuB_01_NCLR[], str_MainMenuB_07_NCLR[], str_MainMenuB_08_NCLR[],
    str_MainMenuB_00_NCGR_P[], str_MainMenuB_07_NCGR_P[], str_MainMenuB_06Affin_NCGR_P[],
    str_MainMenuO_00_NCGR_P[], str_MainMenuB_00_NSCR[], str_MainMenuSkyAffin_NSCR[],
    str_MainMenuSignBoard_NSCR[], str_MainMenuO_00_NCER[], str_MainMenuO_00_NANR[],
    str_Menu_Misc_ov001[], str_MBaseWindow2_NSCR_ov001[];
/* The layout tables of the scene's lists. */
extern u8 gMainMenuButtonLayout[], SetUpMainMenu_data_021e03f0[], gMainMenuList3A9CLayout[],
    SetUpMainMenu_data_021e03b0[];
/* The buildings' files by enum MainMenuOption: the picture that scrolls in
 * (characters 021e0628, tilemap 021e063c) and the one that zooms (characters
 * 021e0650, tilemap 021e0664, palette 021e0678). */
extern u8 *SetUpMainMenu_data_021e0628[], *SetUpMainMenu_data_021e063c[], *target_021e0650[],
    *target_021e0664[], *target_021e0678[];
extern u8 gMessageBank[];
extern int gMainMenuSelection, gMainMenuOpenFlag[];
extern SceneCallback gMainMenuCallbacks[], gNoCallback;
}

/* A word of a screen's settings that wwdiy/scene.h does not name. */
#define SCREEN_WORD(screen, offset) (*(int *)((u8 *)&gScreens[screen] + (offset)))
#define LOAD_PALETTE(target, path) LoadPaletteFile(&PaletteFor(target), path, 0)

static inline PaletteBuffer &PaletteFor(int target) {
  return gPalettes[GetPaletteIndexForTarget(target)];
}

/* Loads `size` bytes of a palette file into the palette of `target`, at the
 * same offset as in the file. */
static inline void LoadPalettePart(int target, void *path, int offset, int size) {
  LoadPaletteFileToBuffer(&gPalettes[GetPaletteIndexForTarget(target)], path, offset, offset, size);
}

static inline void MoveCursor(SceneSprite *cursor, SceneSprite *building) {
  short y = building->y;
  short x = building->x;
  cursor->x = x;
  cursor->y = y;
}

/* Loads the main menu's graphics, places its sprites and shows the selected
 * building, then asks what is due at the start: the date and time on a new
 * save, a warning when the date went back or the cartridge was used in
 * another system, or starts the tutorial script that waits. */
extern "C" void SetUpMainMenu(MainMenu *menu) {
  FreeMainMenuResources(menu);
  LoadMessageBank(gMessageBank, MAIN_MENU_MESSAGE_BANK);
  LoadMessageBank(gMessageBank, MAIN_MENU_MESSAGE_BANK_B);
  ResetScreenSettings(gScreens);
  SCREEN_WORD(SCREEN_SUB, 0x08) = 2;
  gScreens[SCREEN_MAIN].layers = SCREEN_LAYER_BG0 | 0x02 | SCREEN_LAYER_OBJ;
  gScreens[SCREEN_SUB].layers = SCREEN_LAYER_BG0 | 0x02 | SCREEN_LAYER_BG3 | SCREEN_LAYER_OBJ;
  gScreens[SCREEN_SUB].bgPriority[0] = 0;
  SCREEN_WORD(SCREEN_SUB, 0x68) = 1;
  gScreens[SCREEN_SUB].bgPriority[2] = 2;
  SCREEN_WORD(SCREEN_SUB, 0x70) = 3;
  gScreens[SCREEN_SUB].bg0ScreenSize = 1;
  SCREEN_WORD(SCREEN_SUB, 0x24) = 1;
  SCREEN_WORD(SCREEN_SUB, 0x38) = 1;
  SCREEN_WORD(SCREEN_SUB, 0x50) = 1;
  gScreens[SCREEN_SUB].bg0CharBase = 1;
  gScreens[SCREEN_SUB].bg1CharBase = 5;
  gScreens[SCREEN_SUB].bg2CharBase = 3;
  gScreens[SCREEN_SUB].bg3CharBase = 7;
  ApplyDisplaySettings(gScreens);
  SetRomDirectory(str_Menu_MainMenu);

  LOAD_PALETTE(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, str_MainMenuB_00_NCLR);
  LOAD_PALETTE(GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ, str_MainMenuO_00_NCLR);
  LOAD_PALETTE(GRAPHICS_SUB_ENGINE | GRAPHICS_OBJ, str_MainMenuO_00_NCLR);
  LoadPalettePart(GRAPHICS_SUB_ENGINE | GRAPHICS_BG, str_MainMenuB_01_NCLR, 0x40, 0xe0);
  LoadPalettePart(GRAPHICS_SUB_ENGINE | GRAPHICS_BG, str_MainMenuB_07_NCLR, 0x100, 0x20);
  LoadPalettePart(GRAPHICS_SUB_ENGINE | GRAPHICS_BG, str_MainMenuB_08_NCLR, 0x120, 0x20);

  LoadCharacterGraphicsFile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, str_MainMenuB_00_NCGR_P, 0, 1);
  LoadCharacterGraphicsFile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG, str_MainMenuB_07_NCGR_P, 0, 1);
  LoadCharacterGraphicsFile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 3, str_MainMenuB_06Affin_NCGR_P, 0, 1);
  LoadObjCharFile(GRAPHICS_MAIN_ENGINE, str_MainMenuO_00_NCGR_P, 0, 1);
  LoadObjCharFile(GRAPHICS_SUB_ENGINE, str_MainMenuO_00_NCGR_P, 0, 1);
  ResetBackgroundLayers(gBgLayers);
  ClearAllBgLayers(gBgLayers);
  SetTilemapFormatAndSize(&gSubBg0, 3, 0);
  SetTilemapFormatAndSize(&gSubBg1, 3, 0);
  LoadScreenTilemap(gBgLayers, str_MainMenuB_00_NSCR, 0, 0);
  LoadScreenTilemap(&gSubBg3, str_MainMenuSkyAffin_NSCR, 0, 0);
  gBgLayers[0].visible = 1;
  gBgLayers[1].visible = 1;
  gBgLayers[4].visible = 1;
  gBgLayers[5].visible = 1;
  gBgLayers[6].visible = 1;
  gBgLayers[7].visible = 1;
  FillTilemapRange(&gMainBg1, 0);

  for (int i = 0; i < MAIN_MENU_OPTIONS; i++) {
    LoadCanvasCharFileWithFormat(&menu->pictures[i], SetUpMainMenu_data_021e0628[i], 0, 1);
    LoadScreenTilemap(&menu->pictureTilemaps[i], SetUpMainMenu_data_021e063c[i], 0, 0);
  }
  LoadScreenTilemap(&menu->signTilemap, str_MainMenuSignBoard_NSCR, 0, 0);
  menu->sprites.files[0] = (void *)LoadCellBankFile(&menu->sprites.cells, str_MainMenuO_00_NCER, 0);
  menu->sprites.files[1] =
      (void *)LoadAnimationBankFile(&menu->sprites.animations, str_MainMenuO_00_NANR, 0);
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG, 0);
  ClearVramTile(GRAPHICS_MAIN_ENGINE | GRAPHICS_BG | 1, 0);

  AttachSpriteWidgetToVector(&menu->buttonList, menu->buttons, gMainMenuButtonLayout, MAIN_MENU_BUTTONS,
                             RECEIVER(menu), menu->sprites.cells, menu->sprites.animations, 0);
  AttachSpriteWidgetToVector(&menu->list36E4, menu->sprites37BC, SetUpMainMenu_data_021e03f0, 2,
                             RECEIVER(menu), menu->sprites.cells, menu->sprites.animations, 0);
  AttachSpriteWidgetToVector(&menu->list3A9C, menu->sprites3B74, gMainMenuList3A9CLayout, 2, RECEIVER(menu),
                             menu->sprites.cells, menu->sprites.animations, 0);
  AttachSpriteWidgetToVector(&menu->signList, menu->sign, SetUpMainMenu_data_021e03b0, 1, RECEIVER(menu),
                             menu->sprites.cells, menu->sprites.animations, 0);
  AddDisplayChild(&menu->base.control, &menu->buttonList);
  AddDisplayChild(&menu->base.control, &menu->list36E4);
  AddDisplayChild(&menu->base.control, &menu->list3A9C);
  AddDisplayChild(&menu->base.control, &menu->signList);
  AddDisplayChild(&menu->base.control, &menu->fade);
  AddDisplayChild(&menu->base.control, &menu->scriptPanel);
  AddDisplayChild(&menu->base.control, &menu->base.promptList);

  if (ResumeTutorialScript(&menu->scriptPanel) != 0) {
    SetUpSceneBalloon(menu);
    menu->scriptPanel.receiver = RECEIVER(menu);
    menu->scriptPanel.fade = &menu->fade;
    menu->scriptPanel.panel = menu->base.panel;
    *(ControlStep *)&menu->scriptPanel.done = MENU_STEP(MAIN_MENU_CALLBACK_SCRIPT_MODE);
  }

  /* The buildings that are still closed do not answer a touch. The first open
   * one is selected when the menu opens for the first time. */
  bool found = false;
  if (gMainMenuSelection != 0) found = true;
  for (int i = 0; i <= MAIN_MENU_OPTIONS - 1; i++) {
    if (gSaveManager.record.progressFlags[gMainMenuOpenFlag[i]] != 0) {
      if (!found)
        gMainMenuSelection = i;
      found = true;
    } else {
      SetEntryAnimation(&menu->buttons[i], 0, 1);
      *(ControlStep *)&menu->buttons[i].press = NO_STEP;
    }
  }

  LoadPalettePart(GRAPHICS_SUB_ENGINE | GRAPHICS_BG, target_021e0678[gMainMenuSelection], 0, 0x40);
  LoadCharacterGraphicsFile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 1,
                            SetUpMainMenu_data_021e0628[gMainMenuSelection], 0, 1);
  LoadCharacterGraphicsFile(GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 2, target_021e0650[gMainMenuSelection], 0,
                            1);
  LoadScreenTilemap(&gSubBg1, SetUpMainMenu_data_021e063c[gMainMenuSelection], 0, 0);
  LoadScreenTilemap(&gSubBg2, target_021e0664[gMainMenuSelection], 0, 0);
  for (int i = MAIN_MENU_BUTTON_HIGHLIGHT; i <= MAIN_MENU_BUTTON_HIGHLIGHT + MAIN_MENU_OPTIONS - 1; i++)
    SetEntryAnimation(&menu->buttons[i], 0, 0);
  SetEntryAnimation(&menu->buttons[gMainMenuSelection + MAIN_MENU_BUTTON_HIGHLIGHT], 0, 1);
  SetEntryAnimation(&menu->buttons[MAIN_MENU_BUTTON_CURSOR], 0, gMainMenuSelection);
  MoveCursor(&menu->buttons[MAIN_MENU_BUTTON_CURSOR], &menu->buttons[gMainMenuSelection]);
  MoveLeftThen(menu->sign, 0x68, 8, RECEIVER(menu), NO_STEP);
  ShowMainMenuSign(menu);
  menu->fade.receiver = RECEIVER(menu);
  menu->fade.flag21 = 1;
  FillTilemapRange(&gSubBg0, 0);
  CopyTilemap(&gSubBg0, 0, 4, &menu->signTilemap);

  /* The zoom of the two pictures of the top screen and its centre
   * (MAIN_MENU_BG2_MATRIX, MAIN_MENU_BG3_MATRIX). */
  SCREEN_WORD(SCREEN_SUB, 0x8c) = -0x22;
  SCREEN_WORD(SCREEN_SUB, 0x90) = -0x25;
  SCREEN_WORD(SCREEN_SUB, 0x84) = 0x8e;
  SCREEN_WORD(SCREEN_SUB, 0x88) = 0x82;
  int scale = FX_Inv(menu->zoomBg2);
  SCREEN_WORD(SCREEN_SUB, 0x74) = scale;
  SCREEN_WORD(SCREEN_SUB, 0x78) = 0;
  SCREEN_WORD(SCREEN_SUB, 0x7c) = 0;
  SCREEN_WORD(SCREEN_SUB, 0x80) = scale;
  SCREEN_WORD(SCREEN_SUB, 0xa4) = 0x9a;
  SCREEN_WORD(SCREEN_SUB, 0xa8) = 0x9a;
  scale = FX_Inv(menu->zoomBg3);
  SCREEN_WORD(SCREEN_SUB, 0x94) = scale;
  SCREEN_WORD(SCREEN_SUB, 0x98) = 0;
  SCREEN_WORD(SCREEN_SUB, 0x9c) = 0;
  SCREEN_WORD(SCREEN_SUB, 0xa0) = scale;
  StartDisplayFade(&menu->fade, 1, 0x10, 1, 1);
  *(ControlStep *)&menu->fade.done = NO_STEP;
  SetRomDirectory(str_Menu_Misc_ov001);
  LoadScreenTilemap(&menu->windowTilemap, str_MBaseWindow2_NSCR_ov001, 0, 0);

  if (!(gSaveManager.record.flags & SAVE_FLAG_STARTED)) {
    ShowDateTimeQuestion(menu);
    ShowPromptChoice2(menu, 0, MENU_STEP(MAIN_MENU_CALLBACK_DATE_WARNING),
                      MENU_STEP(MAIN_MENU_CALLBACK_SET_DATE), NO_STEP, NO_STEP, NO_STEP);
  } else if (gSaveManager.DayWentBack()) {
    SizePromptToText(menu, &menu->windowTilemap,
                     GetMessageString(gMessageBank, MAIN_MENU_MESSAGE(MAIN_MENU_MESSAGE_DATE_BEHIND)),
                     MAIN_MENU_PROMPT_WIDTH, MAIN_MENU_PROMPT_ARGS);
    ShowPromptSingleA(menu, NO_STEP, NO_STEP);
    gSaveManager.SetDayWentBack(0);
  } else if (gSaveManager.SavedLaterElsewhere()) {
    SizePromptToText(menu, &menu->windowTilemap,
                     GetMessageString(gMessageBank, MAIN_MENU_MESSAGE(MAIN_MENU_MESSAGE_OTHER_SYSTEM)),
                     MAIN_MENU_PROMPT_WIDTH, MAIN_MENU_PROMPT_ARGS);
    ShowPromptSingleA(menu, MENU_STEP(MAIN_MENU_CALLBACK_ASK_DATE), NO_STEP);
    gSaveManager.SetSavedLaterElsewhere(0);
  }
}
