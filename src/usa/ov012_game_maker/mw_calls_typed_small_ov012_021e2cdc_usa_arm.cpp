/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectMakerAssemblyItem ov012_021e2cdc_usa_call
#define SelectMakerInfoItem ov012_021e2d40_usa_call
#define ReturnToMakerImportObjectPicker ov012_021e5190_usa_call
#define ShowMakerItemIconIfSet ov012_021e6ae4_usa_call
#define StopMakerSongPreview ov012_021e9d74_usa_call
#define PlaySoundEffect target_02005ba4
#define DrawCreationModeBackgrounds target_021e787c
#define RefreshMakerPartButtons target_021e7c8c
#define ChooseMakerItemIcon target_021e7b80
#define UpdateMakerHelpText target_021e9b10
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define PositionAssemblyCursor target_021e9280
#define LayoutMakerInfoTab target_021e9324
#define SetControlVisibility target_0200ea20
#define OpenMakerImportObjectPicker target_021e45a8
#define SetMotionReverse target_0200ee2c
#define ShowMakerItemIcon target_021e7c48
/* NAMES END */
#include "wwdiy/microgame_maker.h"

extern "C" {
extern int gMakerAssemblyItem;
extern int gMakerInfoItem;
extern int gMakerItemIcon;
void PlaySoundEffect(void *sound, int effect);
void DrawCreationModeBackgrounds(MicrogameMaker *scene);
void RefreshMakerPartButtons(MicrogameMaker *scene);
void PositionAssemblyCursor(MicrogameMaker *scene, int immediately);
void LayoutMakerInfoTab(MicrogameMaker *scene, int immediately);
void ChooseMakerItemIcon(MicrogameMaker *scene);
void UpdateMakerHelpText(MicrogameMaker *scene);
void SetControlVisibility(void *, int);
void OpenMakerImportObjectPicker(MicrogameMaker *scene);
void SetMotionReverse(void *control, int reverse);
void ShowMakerItemIcon(MicrogameMaker *scene);
void NNS_SndPlayerStopSeqByPlayerNo(int player, int fadeFrames);
}

#define FIRST_TRACK_PLAYER 11  /* sequence player of the song's track 0 */
#define TRACK_PLAYERS 4
#define DRUM_PLAYER 15

/* Press handler of the assembly tab's two items (the AI and the command
 * text): when the choice changes, redraws the tab for it and slides the
 * cursor there. */
extern "C" void SelectMakerAssemblyItem(MicrogameMaker *scene, MakerWidget *item) {
  int id = item->id;
  if (gMakerAssemblyItem != id) {
    gMakerAssemblyItem = id;
    PlaySoundEffect(scene->sound, MAKER_SOUND_SELECT);
    DrawCreationModeBackgrounds(scene);
    RefreshMakerPartButtons(scene);
    PositionAssemblyCursor(scene, 0);
    ChooseMakerItemIcon(scene);
    UpdateMakerHelpText(scene);
  }
}

/* The same for the info tab's two items, the title and the length. */
extern "C" void SelectMakerInfoItem(MicrogameMaker *scene, MakerWidget *item) {
  int id = item->id;
  if (gMakerInfoItem != id) {
    gMakerInfoItem = id;
    PlaySoundEffect(scene->sound, MAKER_SOUND_SELECT);
    DrawCreationModeBackgrounds(scene);
    RefreshMakerPartButtons(scene);
    LayoutMakerInfoTab(scene, 0);
    ChooseMakerItemIcon(scene);
    UpdateMakerHelpText(scene);
  }
}

/* Object import, from the animation chooser back to the object picker:
 * hides the chooser, opens the picker and plays the cost window's motion
 * forward, which probably slides it away. */
extern "C" void ReturnToMakerImportObjectPicker(MicrogameMaker *scene) {
  scene->base.control.flags &= ~SCENE_CONTROL_LOCKED;
  SetControlVisibility(&scene->importAnimationList, 0);
  OpenMakerImportObjectPicker(scene);
  SetMotionReverse(&scene->costList, 0);
}

/* Shows the icon of the chosen tab and item, if there is one. */
extern "C" void ShowMakerItemIconIfSet(MicrogameMaker *scene) {
  if (gMakerItemIcon != 0)
    ShowMakerItemIcon(scene);
}

/* Stops the preview of the game's song: fades out the sequence players of
 * its four tracks and of its drums. */
extern "C" void StopMakerSongPreview(MicrogameMaker *, int fadeFrames) {
  for (int track = 0; track < TRACK_PLAYERS; ++track)
    NNS_SndPlayerStopSeqByPlayerNo(track + FIRST_TRACK_PLAYER, fadeFrames);
  NNS_SndPlayerStopSeqByPlayerNo(DRUM_PLAYER, fadeFrames);
}
