/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define gSound target_020ca010
#define gNoCallback target_020bfc00
#define PlaySoundEffect target_02005ba4
#define PlayMusicOnce target_02005f30
#define LoadScreenSoundGroup target_0200604c
#define IsSaveFlag2ClearOrEditLocked target_02039dbc
#define GetMessageString target_0200c3cc
#define gMessageBank target_021a2760
#define SizePromptToText target_020388fc
#define ShowPromptSingleA target_02038514
/* NAMES END */
#include "generated/prompt_positions.h"
#include "wwdiy/comic_home.h"
extern "C" {
extern MemberCallbackRecord gComicHomeCallbacks[COMIC_HOME_CALLBACKS];
}
/* prompt_positions.h declares the scene and controls of these calls as
 * u8 pointers. */
#define SCENE(home) ((u8 *)(home))
extern "C" {
extern u8 gSound[];
void PlaySoundEffect(unsigned char *, int);
void PlayMusicOnce(u8 *, int);
int LoadScreenSoundGroup(u8 *, int);
int IsSaveFlag2ClearOrEditLocked();
}

/* The menu music (on data_020ca010): its sound archive group and
 * sequence, probably. */
#define MENU_MUSIC_GROUP 24
#define MENU_MUSIC_SEQUENCE 355

/* After the fade in that follows an import (COMIC_CB_SAY_IMPORTED,
 * proposed ShowPanelImportedMessage): clears the fade's `done`, shows "You
 * imported a panel!" in a window with one button, starts the menu music
 * again (probably) and plays the panel sound. */
extern "C" void ov014_021e102c_usa_UpdateControlCallbacks(ComicHome *home,
                                                          SceneFade *fade) {
  *(MemberCallbackRecord *)&fade->done = gNoCallback;
  int message = GetMessageString(gMessageBank, COMIC_MSG_PANEL_IMPORTED);
  SizePromptToText(SCENE(home), home->windowFrame, message, COMIC_PROMPT_ARGS);
  ShowPromptSingleA(SCENE(home), gNoCallback, gNoCallback);
  int loaded = LoadScreenSoundGroup(gSound, MENU_MUSIC_GROUP);
  int enabled = IsSaveFlag2ClearOrEditLocked();
  if (enabled != 0) {
    PlayMusicOnce(gSound, MENU_MUSIC_SEQUENCE);
  }
  PlaySoundEffect(home->base.sounds[0], COMIC_SOUND_PANEL_ADDED);
}
