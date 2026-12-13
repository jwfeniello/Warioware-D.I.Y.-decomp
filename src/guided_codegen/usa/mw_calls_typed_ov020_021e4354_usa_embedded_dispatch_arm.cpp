/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define TogglePlayPause ov020_021e4354_usa_embedded_dispatch
#define SetControlVisibility target_0200ea20
#define NNS_SndPlayerPause target_0208c2dc
#define PlaySoundEffect target_02005ba4
#define NNS_SndPlayerStopSeqByPlayerNo target_0208c240
#define WakeThreadIfNotDone target_020933e0
#define OS_IsThreadTerminated target_02093410
#define WakeThreadLocked target_020934dc
#define PlaySoundEffectAlt target_02005bb0
/* NAMES END */
#include "wwdiy/microgame_play.h"

/* data_021a2b3c, the object InitLidCallbacks gets at start-up. */
extern unsigned char target_021a2b3c[];
extern "C" int WakeThreadIfNotDone(void *thread);
extern "C" int OS_IsThreadTerminated(void *thread);
extern "C" int WakeThreadLocked(void *thread);
extern "C" void PlaySoundEffect(void *, int);
extern "C" void PlaySoundEffectAlt(void *, int);
extern "C" void SetControlVisibility(void *, int);
extern "C" void NNS_SndPlayerStopSeqByPlayerNo(int player, int frames);
extern "C" void NNS_SndPlayerPause(void *, int);

/* Byte 5 of data_021a2b3c, bit 6: cleared while paused (meaning unknown;
 * CommitSceneProgress sets it too). */
#define LID_STATE_BYTE 5
#define LID_STATE_PLAYING 0x40
/* Effect sounds of the pause and the resume. */
#define PAUSE_SOUND 0x20
#define RESUME_SOUND 0x1F
/* Sequence players stopped on pause: 11-14 and 15. */
#define PAUSE_STOP_PLAYER_FIRST 11
#define PAUSE_STOP_PLAYERS 4
#define PAUSE_STOP_PLAYER_LAST 15
/* Backdrop colours (BGR555): black while paused, white otherwise. */
#define BACKDROP_PAUSED 0
#define BACKDROP_PLAYING 0x7FFF

/* Toggles the pause (not in PLAY_MODE_UNTIL_WON). Pausing wakes the
 * scene's thread, hides the step list, list2C2C and the round buttons,
 * shows the pause menu, keeps the screens' layers and shows only sprites,
 * stops the display's sounds and sequence players 11-15, pauses both music
 * players, plays the pause sound, calls onPause, turns both backdrops
 * black and clears the lid flag. Resuming undoes it in the same order with
 * the resume sound and onResume. */
extern "C" void TogglePlayPause(MicrogamePlayScene *scene) {
    MicrogamePlay *play = PLAY(scene);
    int player;
    int paused;

    if (gPlayMode == PLAY_MODE_UNTIL_WON) {
        return;
    }
    paused = !play->paused;
    play->paused = paused;
    /* Tests the byte stored: a plain `if (paused)` compiles differently. */
    if (paused & 0xFF) {
        if (OS_IsThreadTerminated(play->thread) == 0) {
            WakeThreadLocked(play->thread);
        }
        WakeThreadIfNotDone(play->thread);
        SetControlVisibility(&play->list2C2C, 0);
        SetControlVisibility(&play->stepList, 0);
        SetControlVisibility(&play->list703C, 0);
        SetControlVisibility(&play->pauseMenu, 1);
        play->savedLayers[SCREEN_MAIN] = gScreens[SCREEN_MAIN].layers;
        play->savedLayers[SCREEN_SUB] = gScreens[SCREEN_SUB].layers;
        gScreens[SCREEN_MAIN].layers = SCREEN_LAYER_OBJ;
        gScreens[SCREEN_SUB].layers = SCREEN_LAYER_OBJ;
        PlaySoundEffectAlt(play->display + PLAY_DISPLAY_SOUND, 0);
        player = 0;
        do {
            NNS_SndPlayerStopSeqByPlayerNo(player + PAUSE_STOP_PLAYER_FIRST, 0);
            player += 1;
        } while (player < PAUSE_STOP_PLAYERS);
        NNS_SndPlayerStopSeqByPlayerNo(PAUSE_STOP_PLAYER_LAST, 0);
        NNS_SndPlayerPause(play->music, 1);
        NNS_SndPlayerPause(play->music2, 1);
        PlaySoundEffect(play->effectSounds, PAUSE_SOUND);
        scene->onPause();
        gPalettes[PALETTE_MAIN_BG].colors[PALETTE_BACKDROP] = BACKDROP_PAUSED;
        gPalettes[PALETTE_SUB_BG].colors[PALETTE_BACKDROP] = BACKDROP_PAUSED;
        target_021a2b3c[LID_STATE_BYTE] = (unsigned char) (target_021a2b3c[LID_STATE_BYTE] & ~LID_STATE_PLAYING);
        return;
    }
    SetControlVisibility(&play->list2C2C, 1);
    SetControlVisibility(&play->stepList, 1);
    SetControlVisibility(&play->list703C, 1);
    SetControlVisibility(&play->pauseMenu, 0);
    gScreens[SCREEN_MAIN].layers = play->savedLayers[SCREEN_MAIN];
    gScreens[SCREEN_SUB].layers = play->savedLayers[SCREEN_SUB];
    NNS_SndPlayerPause(play->music, 0);
    NNS_SndPlayerPause(play->music2, 0);
    PlaySoundEffect(play->effectSounds, RESUME_SOUND);
    scene->onResume();
    gPalettes[PALETTE_MAIN_BG].colors[PALETTE_BACKDROP] = BACKDROP_PLAYING;
    gPalettes[PALETTE_SUB_BG].colors[PALETTE_BACKDROP] = BACKDROP_PLAYING;
    target_021a2b3c[LID_STATE_BYTE] = (unsigned char) (target_021a2b3c[LID_STATE_BYTE] | LID_STATE_PLAYING);
}
