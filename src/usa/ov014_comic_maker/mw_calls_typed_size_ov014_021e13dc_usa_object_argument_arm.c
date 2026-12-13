/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define GetScenePromptConfig target_0203a2dc
#define PlaySoundEffect target_02005ba4
#define SetSpriteAnimationIndex target_0200aa2c
#define ShowPromptPlain target_020386ec
#define SizePromptToText target_020388fc
#define gMessageBank target_021a2760
#define gEditLock target_021a2c24
#define GetMessageString target_0200c3cc
#define PickComicSavingMessage target_021e268c
#define gNoCallback target_020bfc00_a902
/* NAMES END */
#include "wwdiy/comic_home.h"
typedef unsigned int u32;
typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;

typedef struct { u32 word[2]; } Copy2;
M2C_UNK PlaySoundEffect();
M2C_UNK SetSpriteAnimationIndex();
M2C_UNK ShowPromptPlain();
M2C_UNK SizePromptToText();
M2C_UNK GetScenePromptConfig();
extern M2C_UNK target_0219f010;
extern M2C_UNK gMessageBank;
extern s32 gEditLock;
s32 GetMessageString();
s32 PickComicSavingMessage();

/* The saving window's style (GetScenePromptConfig) by edit lock;
 * meaning unknown. */
#define SAVING_STYLE 0x10
#define SAVING_STYLE_LOCK_2 0x12

/* "Save?" answered yes (COMIC_CB_SAVE, COMIC_CB_SAVE_BEFORE_QUIT; proposed
 * OpenComicSavingWindow): shows "Saving comic!" (or a break reminder) in a
 * window without buttons, with the saving animation and sound, and sets
 * the busy flag. The saving window's `done`, set by the caller, finishes. */
void ov014_021e13dc_usa_object_argument(ComicHome *home) {
    extern const Copy2 gNoCallback;
    SizePromptToText(home, home->windowFrame, GetMessageString(&gMessageBank, PickComicSavingMessage(home)), COMIC_PROMPT_ARGS);
    ShowPromptPlain(home, &home->savingWindow, gNoCallback);
    SetSpriteAnimationIndex(home->savingWindow.sprite.image, COMIC_SAVING_ANIMATION);
    switch (gEditLock) {
    case COMIC_EDIT_FREE:
    case COMIC_EDIT_4:
        GetScenePromptConfig(&home->savingWindow, SAVING_STYLE);
        break;
    case COMIC_EDIT_2:
        GetScenePromptConfig(&home->savingWindow, SAVING_STYLE_LOCK_2);
        break;
    }
    PlaySoundEffect(home->base.sounds[0], COMIC_SOUND_SAVING);
    *((s8 *)&target_0219f010 + COMIC_SYSTEM_BUSY) = 1;
}
