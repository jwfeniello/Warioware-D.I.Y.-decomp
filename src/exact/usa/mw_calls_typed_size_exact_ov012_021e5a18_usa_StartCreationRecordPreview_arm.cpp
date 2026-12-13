/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ImportMakerBackground ov012_021e5a18_usa_StartCreationRecordPreview
#define gSaveManagerHigh target_021cad24
#define gSaveManager target_021a2d24
#define RestartControlAnimation target_0200f274
#define ShowControlWithParams target_02012198
#define ResetMenuSoundState target_02005f8c
#define CopyGameBackground target_0202efe4
/* NAMES END */
#include "wwdiy/save.h"
#include "wwdiy/microgame_maker.h"
extern "C" {
extern SaveManagerHigh gSaveManagerHigh;
extern SceneCallback gMakerCallbacks[];
extern u8 gSaveManager[], gMakerImportSource[], gMakerImporting, target_020ca010[];
extern int gMakerArtItem, gMakerObject;
void RestartControlAnimation(void *control, int animation),
    ShowControlWithParams(void *control, int direction, int frames, int, int),
    ResetMenuSoundState(u8 *sound, int frames);
/* Copies the background (0x3000 bytes at + 0x100) from `source` into
 * `game` and clears game byte 0x3101 (main 0x0202efe4). */
void CopyGameBackground(u8 *game, u8 *source);
}

/* The animation the scene's control plays before an imported part is
 * shown. */
#define MAKER_ANIMATION_IMPORT 32

/* First button of "Import the background from <game>?": copies the other
 * game's background (workBuffers[0]) into the game being edited
 * (workBuffers[1]), makes that game the one edited again and ends the
 * import, then fades the screen and the music out;
 * MAKER_CB_BACKGROUND_IMPORTED shows the result. */
extern "C" void ImportMakerBackground(MicrogameMaker *scene) {
  u8 *game = gSaveManager + 0x13000; /* workBuffers[1] */
  CopyGameBackground(game, gMakerImportSource);
  gSaveManagerHigh.writeRecord = (CreationHeader *)game;
  gMakerImporting = 0;
  gMakerObject = gMakerArtItem - 1;
  RestartControlAnimation(&scene->base.control, MAKER_ANIMATION_IMPORT);
  SceneCallback done = gMakerCallbacks[MAKER_CB_BACKGROUND_IMPORTED];
  done.adjust -= SCENE_CALLBACK_ADJUST;
  scene->base.control.done = done;
  ShowControlWithParams(&scene->fade, MAKER_FADE_OUT, MAKER_FADE_FRAMES, 1, 1);
  ResetMenuSoundState(target_020ca010, MAKER_MUSIC_FADE_FRAMES);
}
