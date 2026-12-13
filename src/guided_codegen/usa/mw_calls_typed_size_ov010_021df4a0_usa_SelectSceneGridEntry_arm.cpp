/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectMedal ov010_021df4a0_usa_SelectSceneGridEntry
#define SetControlVisibility target_0200ea20
#define StartWidgetMotionDefault target_0200d75c
#define gSaveManagerHigh target_021cad24
#define PlaySoundEffect target_02005ba4
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define UpdateAnimationTimer target_0200d814
#define IsMedalNew target_021dffe4
/* NAMES END */
#include "wwdiy/diy_data.h"
#include "wwdiy/save.h"
extern "C" {
extern SceneCallback gDiyDataHandlers[];
extern u8 gMedalStates[];
extern SaveManagerHigh gSaveManagerHigh;
void PlaySoundEffect(u8 *, int), MoveWidgetToAbsolutePositionAlt(MenuSprite *, short, short, int, int),
    SetControlVisibility(MenuSprite *, int), UpdateAnimationTimer(u8 *),
    StartWidgetMotionDefault(u8 *, unsigned short, short, short, short, int);
int IsMedalNew(DiyData *, int);
}

/* A medal is touched (DIY_DATA_HANDLER_MEDAL; the medal's number is the
 * sprite's id): unless it is already selected, moves the cursor to it,
 * hides the details and replays the details panel's motion, which then
 * draws the new details (ShowSceneGridEntryDetails). A new medal becomes
 * seen (its state goes up by one) and the save is marked dirty. */
extern "C" void SelectMedal(DiyData *data, MenuSprite *medal) {
  int index = medal->id;
  if (index == data->selectedMedal)
    return;
  data->selectedMedal = index;
  PlaySoundEffect(data->base.sounds[0], DIY_DATA_SOUND_SELECT);
  MoveWidgetToAbsolutePositionAlt(&data->cursor, medal->x, medal->y, 8, 4);
  SetControlVisibility(&data->detailTitle, 0);
  SetControlVisibility(&data->detailLines[0], 0);
  SetControlVisibility(&data->detailLines[1], 0);
  SetControlVisibility(&data->detailNumber[0], 0);
  SetControlVisibility(&data->detailNumber[1], 0);
  SetControlVisibility(&data->detailNumber[2], 0);
  SetControlVisibility(&data->rewardIcon, 0);
  UpdateAnimationTimer(data->detailPanel.motion);
  StartWidgetMotionDefault(data->detailPanel.motion, 0, DIY_DATA_ANIM_PANEL, 0, 0, 0);
  StartWidgetMotionDefault(data->detailPanel.motion, 14, -1, 0, 0, 0);
  data->detailPanel.motionFlags &= ~2;
  SceneCallback done = gDiyDataHandlers[DIY_DATA_HANDLER_SHOW_DETAILS];
  done.adjust -= SCENE_CALLBACK_ADJUST;
  data->detailPanel.done = done;
  if (IsMedalNew(data, data->selectedMedal)) {
    u8 *states = gMedalStates;
    if (states[data->selectedMedal] == MEDAL_EARNED_NEW)
      states[data->selectedMedal] = MEDAL_EARNED;
    if (states[data->selectedMedal] == MEDAL_CHECKED_NEW)
      states[data->selectedMedal] = MEDAL_CHECKED;
    if (states[data->selectedMedal] == MEDAL_REWARDED_NEW)
      states[data->selectedMedal] = MEDAL_REWARDED;
    gSaveManagerHigh.dirty = 1;
  }
}
