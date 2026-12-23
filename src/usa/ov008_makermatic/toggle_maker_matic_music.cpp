#include "wwdiy/save_access.h"
#include "wwdiy/makermatic.h"

extern "C" {
extern u8 gSound[];
void ShowButtonStateAndPlaySound(MakerMatic *, MakerMaticSprite *, int, int state, int),
    StopMusic(u8 *, int fadeFrames), StopSoundEffect(u8 *, int),
    PlayMusicOnce(u8 *, int sequence), PlaySoundEffect(u8 *, short);
}

/* The music button's states, by what the press does. */
#define BUTTON_TURNED_ON 2
#define BUTTON_TURNED_OFF 3
#define SOUND_MUSIC_ON 313

/* The music button of the category screen (MAKERMATIC_CATEGORY_MUSIC):
 * switches the MakerMatic's music on or off, keeps the choice in the save
 * record and marks the save as changed. */
extern "C" void ToggleMakerMaticMusic(MakerMatic *scene, MakerMaticSprite *button) {
    bool mute = !gSaveManager.HasFlag(SAVE_FLAG_MAKER_MUSIC_OFF);
    ShowButtonStateAndPlaySound(scene, button, 0, mute ? BUTTON_TURNED_OFF : BUTTON_TURNED_ON, 0);
    if (mute != gSaveManager.HasFlag(SAVE_FLAG_MAKER_MUSIC_OFF)) {
        gSaveManager.PutFlag(SAVE_FLAG_MAKER_MUSIC_OFF, mute << 1);
        gSaveManager.SetDirty(1);
    }
    if (gSaveManager.HasFlag(SAVE_FLAG_MAKER_MUSIC_OFF)) {
        StopMusic(gSound, MAKERMATIC_MUSIC_FADE_FRAMES);
        StopSoundEffect(scene->sounds[1], 0);
    } else {
        PlayMusicOnce(gSound, MAKERMATIC_MUSIC_CATEGORY);
        PlaySoundEffect(scene->sounds[1], SOUND_MUSIC_ON);
    }
}
