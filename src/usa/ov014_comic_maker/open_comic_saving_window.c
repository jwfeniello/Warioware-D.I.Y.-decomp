#include "wwdiy/comic_home.h"
#include "wwdiy/decls/main_system.h"
typedef int s32;
typedef signed char s8;

s32 SetSpriteAnimationIndex();
s32 ShowPromptPlain();
s32 SizePromptToText();
s32 StartSaveJob();
extern s32 target_0219f010;
extern s32 gMessageBank;
extern s32 gEditLock;
s32 GetMessageString();
s32 PickComicSavingMessage();

/* The saving window's style (StartSaveJob) by edit lock;
 * meaning unknown. */
#define SAVING_STYLE 0x10
#define SAVING_STYLE_LOCK_2 0x12

/* "Save?" answered yes (COMIC_CB_SAVE, COMIC_CB_SAVE_BEFORE_QUIT): shows
 * "Saving comic!" (or a break reminder) in a window without buttons, with
 * the saving animation and sound, and sets the busy flag. The saving window's `done`, set by the caller, finishes. */
void OpenComicSavingWindow(ComicHome *home) {
    extern const SceneCallback gNoCallback;
    SizePromptToText(home, home->windowFrame, GetMessageString(&gMessageBank, PickComicSavingMessage(home)), COMIC_PROMPT_ARGS);
    ShowPromptPlain(home, &home->savingWindow, gNoCallback);
    SetSpriteAnimationIndex(home->savingWindow.sprite.image, COMIC_SAVING_ANIMATION);
    switch (gEditLock) {
    case COMIC_EDIT_FREE:
    case COMIC_EDIT_4:
        StartSaveJob(&home->savingWindow, SAVING_STYLE);
        break;
    case COMIC_EDIT_2:
        StartSaveJob(&home->savingWindow, SAVING_STYLE_LOCK_2);
        break;
    }
    PlaySoundEffect(home->base.sounds[0], COMIC_SOUND_SAVING);
    *((s8 *)&target_0219f010 + COMIC_SYSTEM_BUSY) = 1;
}
