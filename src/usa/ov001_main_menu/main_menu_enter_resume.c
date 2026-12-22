#include "wwdiy/main_menu.h"
#include "wwdiy/decls/main_data.h"
#include "wwdiy/decls/main_system.h"

/* The sound group the menu screens share and the menu's music, a sequence
 * number (PlayMusicOnce starts it unless it plays already, probably). */
#define MAIN_MENU_SOUND_GROUP 11
#define MAIN_MENU_MUSIC 0x14F
#define MAIN_MENU_MUSIC_FADE 16    /* frames */

extern unsigned char gSound[];
void StartSceneBase(MainMenu *menu);
void SetUpMainMenu(MainMenu *menu);
void target_02005f30(void *sound, int sequence);

/* Vtable slot 2: opens the main menu with the first building selected, and
 * starts its music. */
void EnterMainMenu(MainMenu *menu)
{
    gMainMenuSelection = 0;
    StartSceneBase(menu);
    SetUpMainMenu(menu);
    LoadScreenSoundGroup(gSound, MAIN_MENU_SOUND_GROUP);
    target_02005f30(gSound, MAIN_MENU_MUSIC);
}

/* Vtable slot 13: comes back to the menu from another screen; the building
 * chosen before stays selected. */
void ResumeMainMenu(MainMenu *menu)
{
    SetUpMainMenu(menu);
    LoadScreenSoundGroup(gSound, MAIN_MENU_SOUND_GROUP);
    target_02005f30(gSound, MAIN_MENU_MUSIC);
}

/* MAIN_MENU_CALLBACK_SCRIPT_MODE: when the tutorial script ends, fades the
 * music out and goes to the scene mode kept in the control's id. */
void RequestSceneModeOfButton(MainMenu *menu, MenuSprite *control)
{
    StopMusic(gSound, MAIN_MENU_MUSIC_FADE);
    RequestSceneMode(menu->base.manager, control->id);
}
