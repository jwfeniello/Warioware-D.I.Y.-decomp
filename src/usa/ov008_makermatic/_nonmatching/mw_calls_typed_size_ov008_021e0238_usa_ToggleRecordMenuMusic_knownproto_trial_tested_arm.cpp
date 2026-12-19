/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ToggleMakerMaticMusic ov008_021e0238_usa_ToggleRecordMenuMusic_v0
#define gSaveFlags target_021a5850
#define gSound target_020ca010
#define gSaveManagerHigh target_021cad24
#define ShowButtonStateAndPlaySound target_02037bd4
#define ResetMenuSoundState target_02005f8c
#define StopSoundEffect target_02005bb0
#define PlayMusicOnce target_02005f30
#define PlaySoundEffect target_02005ba4
/* NAMES END */
#include "wwdiy/save.h"
#include "wwdiy/makermatic.h"

extern "C" {
extern u8 gSaveManagerHigh[], gSound[];
extern unsigned gSaveFlags; /* SaveRecord.flags */
void ShowButtonStateAndPlaySound(MakerMatic *, MakerMaticSprite *, int, int state, int),
    ResetMenuSoundState(u8 *, int fadeFrames), StopSoundEffect(u8 *, int),
    PlayMusicOnce(u8 *, int sequence), PlaySoundEffect(u8 *, short);
}

/* SaveManagerHigh.dirty; written through the struct the compiler orders the
 * loads around it differently. */
#define SAVE_DIRTY gSaveManagerHigh[0xb08]
/* SaveRecord.flags bit 1: the MakerMatic's music is off. */
#define SAVE_FLAG_MAKER_MUSIC_OFF 2
/* The music button's states, by what the press does. */
#define BUTTON_TURNED_ON 2
#define BUTTON_TURNED_OFF 3
#define SOUND_MUSIC_ON 313

/* The music button of the category screen (MAKERMATIC_CATEGORY_MUSIC):
 * switches the MakerMatic's music on or off, keeps the choice in the save
 * record and marks the save as changed. */
extern "C" void ToggleMakerMaticMusic(MakerMatic *scene, MakerMaticSprite *button) {
    unsigned *flags = &gSaveFlags;
    bool mute = !(*flags & SAVE_FLAG_MAKER_MUSIC_OFF);
    ShowButtonStateAndPlaySound(scene, button, 0, mute ? BUTTON_TURNED_OFF : BUTTON_TURNED_ON, 0);
    if (mute != ((*flags & SAVE_FLAG_MAKER_MUSIC_OFF) != 0)) {
        SAVE_DIRTY = 1;
        unsigned changed = gSaveFlags;
        changed &= ~SAVE_FLAG_MAKER_MUSIC_OFF;
        changed |= mute << 1;
        gSaveFlags = changed;
    }
    if (*flags & SAVE_FLAG_MAKER_MUSIC_OFF) {
        ResetMenuSoundState(gSound, MAKERMATIC_MUSIC_FADE_FRAMES);
        StopSoundEffect(scene->sounds[1], 0);
    } else {
        PlayMusicOnce(gSound, MAKERMATIC_MUSIC_CATEGORY);
        PlaySoundEffect(scene->sounds[1], SOUND_MUSIC_ON);
    }
}
