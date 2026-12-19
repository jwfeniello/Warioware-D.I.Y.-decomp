/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define OpenWfcMenuAfterSettings ov005_021ea204_usa_OpenTransferSelectionPanel
#define gCenterStepShowWfcMenu_5 target_02205490
#define HighlightWfcCard target_021ea6ac
#define StartDisplayFade target_02012198
#define gNoCallback target_020bfc00
#define SetPage target_021fbcd8
/* NAMES END */
#include "wwdiy/center_calls.h"

/* The entries of gCenterSteps used here, with the routine's address. */
extern "C" SceneCallback gCenterStepShowWfcMenu_5;
#define kShowWfcMenu gCenterStepShowWfcMenu_5  /* 021ea2b8 */
extern "C" void HighlightWfcCard(CenterScene *, MenuSprite *card);
/* Three cards in one record: element 1 is cards[CENTER_CARD_WFC_SETTINGS]. */
struct CardGroup {
  unsigned char body[9 * 0x170];
};

/* Back from the connection settings (scene mode 8): the Wi-Fi menu with the
 * card "WFC Settings" chosen. */
extern "C" void OpenWfcMenuAfterSettings(CenterScene *scene) {
  scene->connection = CENTER_CONNECTION_WFC;
  scene->wfcChoice = CENTER_WFC_SETTINGS;
  scene->fade.engines = GRAPHICS_MAIN_ENGINE | GRAPHICS_SUB_ENGINE;
  StartDisplayFade(&scene->fade, SCENE_FADE_IN, CENTER_FADE_FRAMES, 1, 0);
  scene->fade.done = gNoCallback;
  scene->topLayout = 3;
  scene->layout = 25;
  SetPage(scene, kShowWfcMenu, 0);
  scene->wfcChoice = CENTER_WFC_SETTINGS;
  CardGroup *groups = (CardGroup *)scene->cards;
  HighlightWfcCard(scene, (MenuSprite *)&groups[1]);
}
