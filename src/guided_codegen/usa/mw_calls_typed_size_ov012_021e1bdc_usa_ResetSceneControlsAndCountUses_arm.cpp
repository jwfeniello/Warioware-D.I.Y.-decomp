/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define PressMakerTestPlayButton ov012_021e1bdc_usa_ResetSceneControlsAndCountUses
#define ShowControlWithParams target_02012198
#define ResetMenuSoundState target_02005f8c
#define gSaveManagerHigh target_021cad24
#define StopSongPreview target_021e2acc
#define PlaySoundEffectAlt target_02005bb0
#define ActivateButtonAndPlaySound target_02037bd4
/* NAMES END */
#include "src/guided_codegen/usa/prompt_positions.h"
#include "wwdiy/microgame_maker.h"
extern "C" {
void PlaySoundEffectAlt(u8 *, int);
void ShowControlWithParams(u8 *, int, int, int, int);
}

extern "C" {
extern u8 gMakerCallbacks[], target_020ca010[], gSaveManagerHigh[];
void StopSongPreview(u8 *, int), ResetMenuSoundState(void *, int);
}
/* The game's editing statistics (GAME_EDIT_STATS, 0xEA6C in
 * wwdiy/microgame.h): `plays` counts test plays, at most 800. */
struct Stats {
  unsigned a[3];
  unsigned short b, plays;
};
#define GAME_EDIT_STATS_OFFSET 0xea6c
#define MAX_COUNTED_PLAYS 800
/* Callback table entry run when the fade has closed (byte offset 0x2C0). */
#define CALLBACK_AFTER_FADE (88 * 8)
/* The fade: ShowControlWithParams(&fade, FADE_OUT, ...) closes the screen. */
#define FADE_OUT 2
/* data_020ca010: the sound system; ResetMenuSoundState fades it. */
#define SOUND_FADE_FRAMES 16

/* Test play button (gameButtons[GAME_BUTTON_TEST_PLAY]): fades the screen
 * out with callback 88 (RequestEditorSceneMode) at the end, stops the song
 * preview and the music, and counts one play in the game's statistics. */
extern "C" void PressMakerTestPlayButton(MicrogameMaker *scene,
                                                                  MakerWidget *control) {
  ActivateButtonAndPlaySound((u8 *)scene, (u8 *)control, 0, 1, 0);
  ShowControlWithParams((u8 *)&scene->fade, FADE_OUT, 16, 1, 1);
  {
    MemberCallbackRecord callback =
        *(MemberCallbackRecord *)(gMakerCallbacks + CALLBACK_AFTER_FADE);
    callback.encodedThisAdjustment -= SCENE_CALLBACK_ADJUST;
    *(MemberCallbackRecord *)&scene->fade.done = callback;
  }
  StopSongPreview((u8 *)scene, 0);
  ResetMenuSoundState(target_020ca010, SOUND_FADE_FRAMES);
  Stats *p = (Stats *)(*(u8 **)(gSaveManagerHigh + MAKER_GAME_OFFSET) + GAME_EDIT_STATS_OFFSET);
  if (p->plays < MAX_COUNTED_PLAYS)
    p->plays++;
}
