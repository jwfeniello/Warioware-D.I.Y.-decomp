/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define RefreshCreationModeScreen ov012_021e9884_usa_RefreshCreationModeScreen
#define SetControlVisibility target_0200ea20
#define QueueCanvasToVram target_01ff87cc
#define GetSpriteTileNumber target_0200aa84
#define gSaveManagerHigh target_021cad24
#define UpdateMakerHelpText target_021e9b10
#define LoadCreationObjectPreview target_021e7150
#define DrawCommandText target_021e74ec
#define DrawMakerGameTitle target_021e7594
#define DrawCreationModeBackgrounds target_021e787c
#define ChooseMakerItemIcon target_021e7b80
#define RefreshMakerPartButtons target_021e7c8c
#define DrawSongOverviewNotes target_021e8c5c
#define ShowCreationModeEntryControl target_021e8370
#define PositionAssemblyCursor target_021e9280
#define LayoutMakerInfoTab target_021e9324
#define StopSongPreview target_021e2acc
#define gScreens target_020c94f4
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_maker.h"
/* OAM attribute 2 of a tab button as bit fields: bits 10-11 the priority
 * (SCENE_SPRITE_PRIORITY_MASK); written through the bit field the code
 * matches. */
struct Attributes {
  unsigned short tile : 10, priority : 2, palette : 4;
};
/* A tab button (MakerButton) with its attributes as bit fields; indexed
 * as an array of this type, since through tabButtons[i].widget.attributes
 * the compiler adds the offset into the base and the loop differs. */
struct TabButtonView {
  u8 pad[0x164];
  struct Attributes attributes;
  u8 rest[0x174 - 0x166];
};
extern "C" {
extern struct { u8 pad[MAKER_GAME_OFFSET]; u8 *game; } gSaveManagerHigh;
extern int gMakerTab, gMakerAssemblyItem;
void SetControlVisibility(void *control, int visible), QueueCanvasToVram(CanvasSurface *canvas, int target, int offset);
int GetSpriteTileNumber(u8 *image);
void UpdateMakerHelpText(MicrogameMaker *scene);
void LoadCreationObjectPreview(MicrogameMaker *scene);
void DrawCommandText(MicrogameMaker *scene);
void DrawMakerGameTitle(MicrogameMaker *scene);
void DrawCreationModeBackgrounds(MicrogameMaker *scene);
void ChooseMakerItemIcon(MicrogameMaker *scene);
void RefreshMakerPartButtons(MicrogameMaker *scene);
void DrawSongOverviewNotes(MicrogameMaker *scene);
void ShowCreationModeEntryControl(MicrogameMaker *scene, int immediately);
void PositionAssemblyCursor(MicrogameMaker *scene, int immediately);
void LayoutMakerInfoTab(MicrogameMaker *scene, int immediately);
void StopSongPreview(MicrogameMaker *scene, MakerWidget *button);
}

/* Words of the sub screen's settings (gScreens[SCREEN_SUB]) set here:
 * + 0x08 (meaning unknown) and unknown60. */
#define SUB_SCREEN_WORD(offset) (((int *)&gScreens[SCREEN_SUB])[(offset) / 4])

/* Redraws the hub for the tab shown: the game's length, the tab buttons
 * (the tab shown in front), the help text, the sub screen settings, the
 * object preview, the command text (assembly) or the title (info), the
 * backgrounds, the item icon, the buttons, the cursors and panels, the
 * song overview, the stopped song preview, the tab's own list, and the
 * small background or scene picture on the assembly items' sprite. */
extern "C" void RefreshCreationModeScreen(MicrogameMaker *scene) {
  scene->lengthChoice = gSaveManagerHigh.game[MAKER_GAME_LENGTH];
  for (int i = 0; i < MAKER_TABS; i++) {
    u8 priority = i == gMakerTab ? 0 : 1;
    ((struct TabButtonView *)scene->tabButtons)[i].attributes.priority = priority;
  }
  UpdateMakerHelpText(scene);
  switch (scene->tabGroup.selected) {
  case MAKER_TAB_ART:
  case MAKER_TAB_ASSEMBLY:
    SUB_SCREEN_WORD(0x08) = 0;
    SUB_SCREEN_WORD(0x60) = 5;
    break;
  case MAKER_TAB_MUSIC:
    SUB_SCREEN_WORD(0x08) = 0;
    SUB_SCREEN_WORD(0x60) = 1;
    break;
  }
  LoadCreationObjectPreview(scene);
  switch (scene->tabGroup.selected) {
  case MAKER_TAB_ASSEMBLY:
    DrawCommandText(scene);
    break;
  case MAKER_TAB_INFO:
    DrawMakerGameTitle(scene);
    break;
  }
  DrawCreationModeBackgrounds(scene);
  ChooseMakerItemIcon(scene);
  RefreshMakerPartButtons(scene);
  ShowCreationModeEntryControl(scene, 1);
  PositionAssemblyCursor(scene, 1);
  LayoutMakerInfoTab(scene, 1);
  DrawSongOverviewNotes(scene);
  StopSongPreview(scene, 0);
  SetControlVisibility(&scene->artPanel, scene->tabGroup.selected == MAKER_TAB_ART);
  SetControlVisibility(&scene->musicPanel, scene->tabGroup.selected == MAKER_TAB_MUSIC);
  SetControlVisibility(&scene->assemblyList, scene->tabGroup.selected == MAKER_TAB_ASSEMBLY);
  SetControlVisibility(&scene->commandSprite,
                       scene->tabGroup.selected == MAKER_TAB_ASSEMBLY && gMakerAssemblyItem == ASSEMBLY_COMMAND);
  SetControlVisibility(&scene->infoList, scene->tabGroup.selected == MAKER_TAB_INFO);
  SetControlVisibility(&scene->lengthPicker, 0);
  switch (scene->tabGroup.selected) {
  case MAKER_TAB_ART:
    QueueCanvasToVram(&scene->smallBackgroundPicture, GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ,
                      GetSpriteTileNumber(scene->assemblyItems[ASSEMBLY_RULES].image) << 7);
    break;
  case MAKER_TAB_ASSEMBLY:
    QueueCanvasToVram(&scene->smallScenePicture, GRAPHICS_MAIN_ENGINE | GRAPHICS_OBJ,
                      GetSpriteTileNumber(scene->assemblyItems[ASSEMBLY_RULES].image) << 7);
    break;
  }
}
