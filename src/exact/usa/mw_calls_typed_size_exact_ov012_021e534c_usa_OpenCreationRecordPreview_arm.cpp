/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ImportMakerObject ov012_021e534c_usa_OpenCreationRecordPreview
#define gSaveManager target_021a2d24
#define gNoCallback target_020bfc00
#define SetAnimationCallback target_0200ee5c
#define ImportObjectAnimations target_0202f1a8
#define RestartControlAnimation target_0200f274
#define ShowControlWithParams target_02012198
#define ResetMenuSoundState target_02005f8c
/* NAMES END */
#include "wwdiy/save.h"
#include "wwdiy/microgame_maker.h"
extern "C" SaveManager gSaveManager;
extern "C" {
extern SceneCallback gMakerCallbacks[];
extern SceneCallback gNoCallback;
extern u8 gMakerImporting, target_020ca010[];
extern int gMakerArtItem, gMakerObject;
void ImportObjectAnimations(u8 *game, u8 *source, int sourceObject, int object, u8 *animations),
    SetAnimationCallback(void *control, int, SceneCallback callback),
    RestartControlAnimation(void *control, int animation),
    ShowControlWithParams(void *control, int direction, int frames, int, int),
    ResetMenuSoundState(u8 *sound, int frames);
}

/* The animation the scene's control plays before an imported part is
 * shown (MAKER_ANIMATION_CLOSE plays the usual closing one). */
#define MAKER_ANIMATION_IMPORT 32

/* First button of "Import <object> from <game>?": copies the animations
 * marked "Gimme" of the object chosen in the other game (workBuffers[0])
 * into object gMakerArtItem - 1 of the game being edited (workBuffers[1],
 * 0202f1a8), makes that game the one edited again and ends the import,
 * then fades the screen and the music out; MAKER_CB_OBJECT_IMPORTED shows
 * the result. gMakerArtItem is read as volatile: the plain read compiles
 * differently. */
extern "C" void ImportMakerObject(MicrogameMaker *scene) {
  u8 *game = gSaveManager.workBuffers[1];
  ImportObjectAnimations(game, gSaveManager.workBuffers[0], scene->importWidgets[IMPORT_CURSOR].id,
                  gMakerArtItem - 1, scene->importAnimations);
  gSaveManager.writeRecord = (CreationHeader *)game;
  gMakerImporting = 0;
  gMakerObject = *(volatile int *)(&gMakerArtItem) - 1;
  SetAnimationCallback(&scene->objectNameList, 0, gNoCallback);
  SetAnimationCallback(&scene->costList, 0, gNoCallback);
  RestartControlAnimation(&scene->base.control, MAKER_ANIMATION_IMPORT);
  SceneCallback done = gMakerCallbacks[MAKER_CB_OBJECT_IMPORTED];
  done.adjust -= SCENE_CALLBACK_ADJUST;
  scene->base.control.done = done;
  ShowControlWithParams(&scene->fade, MAKER_FADE_OUT, MAKER_FADE_FRAMES, 1, 1);
  ResetMenuSoundState(target_020ca010, MAKER_MUSIC_FADE_FRAMES);
}
