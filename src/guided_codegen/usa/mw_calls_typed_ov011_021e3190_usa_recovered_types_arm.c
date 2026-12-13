/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetStaffRollPaused ov011_021e3190_usa_recovered_types
#define SetControlVisibility target_0200ea20
#define gScreens target_020c94f4
#define gPalettes target_021a0a6c
#define gMusicHandle target_0219f0f0
#define PlaySoundEffect target_02005ba4
#define PlaySoundEffectAlt target_02005bb0
/* NAMES END */
#include "wwdiy/staff_roll.h"

/* data_0219f0f0: the music's sound handle, probably; target_0208c2dc
 * (0x0208c2dc) has the shape of NNS_SndPlayerPause(handle, pause).
 * data_021a2b3c: input state; bit 6 of byte 5 is cleared while paused
 * (meaning unknown). */
extern unsigned char gMusicHandle[];
extern unsigned char target_021a2b3c[];
#define INPUT_FLAGS_5 5
#define INPUT_FLAG_5_BIT6 0x40
extern void PlaySoundEffect();
extern void PlaySoundEffectAlt();
extern void SetControlVisibility();
extern void target_0208c2dc();

#define BACKDROP_BLACK 0
#define BACKDROP_WHITE 0x7FFF
/* ScreenSettings.layers values (SCREEN_LAYER_*; 0x02 is BG1). */
#define LAYERS_PAUSED SCREEN_LAYER_OBJ
#define MAIN_LAYERS_BG0 (SCREEN_LAYER_OBJ | SCREEN_LAYER_BG0)                     /* 0x11 */
#define MAIN_LAYERS_BG0_ENDING (SCREEN_LAYER_OBJ | 0x02 | SCREEN_LAYER_BG0)       /* 0x13 */
#define MAIN_LAYERS_BG2 (SCREEN_LAYER_OBJ | SCREEN_LAYER_BG2)                     /* 0x14 */
#define MAIN_LAYERS_BG2_ENDING (SCREEN_LAYER_OBJ | SCREEN_LAYER_BG2 | 0x02)       /* 0x16 */
#define SUB_LAYERS_BG0 (SCREEN_LAYER_OBJ | SCREEN_LAYER_BG3 | 0x02 | SCREEN_LAYER_BG0) /* 0x1B */
#define SUB_LAYERS_BG2 (SCREEN_LAYER_OBJ | SCREEN_LAYER_BG3 | SCREEN_LAYER_BG2 | 0x02) /* 0x1E */

/* Pauses (paused set) or resumes the staff roll. Paused: only sprites on
 * both screens, every sprite list hidden but the pause menu, black
 * backdrops, the music paused, STAFF_SOUND_PAUSE, and the pen sound
 * stopped. Resumed: the board's layers again (BG0 or BG2 by frontLayer,
 * with main BG1 for the closing steps), the lists and the shown captions
 * back, white backdrops, the music resumed and STAFF_SOUND_RESUME. */
void SetStaffRollPaused(StaffRoll *scene, unsigned char paused)
{
    if (paused != 0) {
        gScreens[SCREEN_MAIN].layers = LAYERS_PAUSED;
        gScreens[SCREEN_SUB].layers = LAYERS_PAUSED;
        SetControlVisibility(&scene->targetList, 0);
        SetControlVisibility(&scene->effectList, 0);
        SetControlVisibility(&scene->digitList, 0);
        SetControlVisibility(&scene->stageList, 0);
        SetControlVisibility(&scene->fallerList, 0);
        SetControlVisibility(&scene->trailList, 0);
        SetControlVisibility(&scene->boardObjectList, 0);
        SetControlVisibility(&scene->pauseList, 1);
        SetControlVisibility(&scene->captions[0], 0);
        SetControlVisibility(&scene->captions[1], 0);
        gPalettes[PALETTE_MAIN_BG].colors[PALETTE_BACKDROP] = BACKDROP_BLACK;
        gPalettes[PALETTE_SUB_BG].colors[PALETTE_BACKDROP] = BACKDROP_BLACK;
        target_0208c2dc(gMusicHandle, 1);
        PlaySoundEffect(scene->sounds[STAFF_SOUND_EFFECTS], STAFF_SOUND_PAUSE);
        if (scene->touchX != -1) {
            PlaySoundEffectAlt(scene->sounds[STAFF_SOUND_PEN_HANDLE], STAFF_SOUND_STOP);
            scene->touchX = -1;
            scene->touchY = -1;
        }
        target_021a2b3c[INPUT_FLAGS_5] = target_021a2b3c[INPUT_FLAGS_5] & ~INPUT_FLAG_5_BIT6;
        return;
    }
    if (scene->frontLayer == 0) {
        if (!(scene->sequence.step < STAFF_ROLL_THANKS)) {
            gScreens[SCREEN_MAIN].layers = MAIN_LAYERS_BG0_ENDING;
        }
        else {
            gScreens[SCREEN_MAIN].layers = MAIN_LAYERS_BG0;
        }
        gScreens[SCREEN_SUB].layers = SUB_LAYERS_BG0;
    }
    else {
        if (!(scene->sequence.step < STAFF_ROLL_THANKS)) {
            gScreens[SCREEN_MAIN].layers = MAIN_LAYERS_BG2_ENDING;
        }
        else {
            gScreens[SCREEN_MAIN].layers = MAIN_LAYERS_BG2;
        }
        gScreens[SCREEN_SUB].layers = SUB_LAYERS_BG2;
    }
    SetControlVisibility(&scene->targetList, 1);
    SetControlVisibility(&scene->effectList, 1);
    SetControlVisibility(&scene->digitList, 1);
    SetControlVisibility(&scene->stageList, 1);
    SetControlVisibility(&scene->fallerList, 1);
    SetControlVisibility(&scene->trailList, 1);
    SetControlVisibility(&scene->boardObjectList, 1);
    SetControlVisibility(&scene->pauseList, 0);
    SetControlVisibility(&scene->captions[0], (unsigned int)scene->captionShown[0]);
    {
        /* loaded here, before the call below, as in the retail code */
        unsigned char *music = gMusicHandle;
        SetControlVisibility(&scene->captions[1], (unsigned int)scene->captionShown[1]);
        gPalettes[PALETTE_MAIN_BG].colors[PALETTE_BACKDROP] = BACKDROP_WHITE;
        gPalettes[PALETTE_SUB_BG].colors[PALETTE_BACKDROP] = BACKDROP_WHITE;
        target_0208c2dc(music, 0);
    }
    PlaySoundEffect(scene->sounds[STAFF_SOUND_EFFECTS], STAFF_SOUND_RESUME);
    target_021a2b3c[INPUT_FLAGS_5] = target_021a2b3c[INPUT_FLAGS_5] | INPUT_FLAG_5_BIT6;
    return;
}
