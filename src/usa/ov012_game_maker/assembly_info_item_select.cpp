#include "wwdiy/microgame_maker.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_graphics.h"
#include "wwdiy/decls/main_lib_nitro.h"
#include "wwdiy/decls/main_system.h"
#include "wwdiy/decls/ov012_game_maker.h"

extern "C" {
void PositionAssemblyCursor(MicrogameMaker *scene, int immediately);
void LayoutMakerInfoTab(MicrogameMaker *scene, int immediately);
void ChooseMakerItemIcon(MicrogameMaker *scene);
void UpdateMakerHelpText(MicrogameMaker *scene);
void OpenMakerImportObjectPicker(MicrogameMaker *scene);
void ShowMakerItemIcon(MicrogameMaker *scene);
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
