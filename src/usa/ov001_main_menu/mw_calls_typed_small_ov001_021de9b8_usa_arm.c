/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define EnterMainMenu ov001_021de9b8_usa_call
#define ResumeMainMenu ov001_021dea78_usa_call
#define RequestSceneModeOfButton ov001_021e0120_usa_call
#define gSound target_020ca010
#define SetUpMainMenu target_021deaa4
#define LoadScreenSoundGroup target_0200604c
#define gMainMenuSelection target_021a2b88
#define StartSceneBase target_0203566c
#define StopMusic target_02005f8c
#define RequestSceneMode target_02002298
/* NAMES END */
#include "wwdiy/main_menu.h"

/* The sound group the menu screens share and the menu's music, a sequence
 * number (PlayMusicOnce starts it unless it plays already, probably). */
#define MAIN_MENU_SOUND_GROUP 11
#define MAIN_MENU_MUSIC 0x14F
#define MAIN_MENU_MUSIC_FADE 16    /* frames */

extern int gMainMenuSelection;
extern unsigned char gSound[];
void StartSceneBase(MainMenu *menu);
void SetUpMainMenu(MainMenu *menu);
void LoadScreenSoundGroup(void *sound, int group);
void target_02005f30(void *sound, int sequence);
void StopMusic(void *sound, int frames);
void RequestSceneMode(void *manager, int mode);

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
