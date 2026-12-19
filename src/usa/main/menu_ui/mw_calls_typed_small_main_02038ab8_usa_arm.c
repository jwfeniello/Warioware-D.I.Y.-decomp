/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SetLargePromptLayoutMessage main_02038ab8_usa_call
#define SetLargePromptLayoutText main_02038b48_usa_call
#define MapTitleTextToMainBg2 main_02038c68_usa_call
#define UpdateSceneHelpText main_02038d58_usa_call
#define HideHelpTextLayer main_02038dd0_usa_call
#define StartSceneHelpText main_02038de4_usa_call
#define ShowDefaultBarText main_02039548_usa_call
#define ShowBarTextThenDefault main_02039814_usa_call
#define ResetEditorIdleTimer main_02039d3c_usa_body
#define ConstructSavingWindow main_02039e10_usa_call
#define DoNothing_0203a400 main_0203a400_usa_call
#define DoNothing_0203a404 main_0203a404_usa_call
#define DoNothing_0203a408 main_0203a408_usa_call
#define DoNothing_0203a40c main_0203a40c_usa_call
#define DoNothing_0203a410 main_0203a410_usa_call
#define DoNothing_0203a414 main_0203a414_usa_call
#define DoNothing_0203a418 main_0203a418_usa_call
#define DoNothing_0203a41c main_0203a41c_usa_call
#define ResetKeyboardResult main_0203b330_usa_body
#define SetKeyboardText main_0203b350_usa_call
#define SetKeyboardOriginalText main_0203b390_usa_call
#define SetPromptLayout target_02038880
#define DrawKeyboardText target_0203c5c4
#define ClearKeyboardCells target_0203c69c
#define ClearKeyboardText target_0203ca04
#define LoadKeyboardText target_0203caa0
#define gFont target_021a0a38
#define gMessageBank target_021a2760
#define gSavingWindowVtable target_020c1844
#define ClearStepSequence target_02001c34
#define FillTilemapSequence target_02009770
#define GetMessageString target_0200c3cc
#define ConstructSprite target_02011718
#define SetupHelpTextLayer target_02016fe4
#define ScrollHelpText target_02017100
#define RestartHelpText target_02017330
#define ShowMessageBarText target_02039324
#define ShowTimedBarText target_0203956c
#define UpdateKeyboardOkButton target_0203c970
#define ClearKeyboardTypedText target_0203ca54
#define gScreens target_020c94f4
/* NAMES END */
#include "wwdiy/menu_ui.h"
#include "wwdiy/system.h"
typedef unsigned int u32;
typedef unsigned short u16;

extern unsigned char gMessageBank[];
extern int gSavingWindowVtable;                /* vtable of MenuPromptSprite */

void ClearStepSequence(int *sequence);
void FillTilemapSequence(BgLayer *map, u32 x, u32 y, u32 tile, u32 width, u32 height);
int GetMessageString(void *banks, int message);
void ConstructSprite(MenuSprite *sprite);
void SetupHelpTextLayer(SceneHelpText *help, int target, int firstTile, const void *font,
                        int heightTiles, int topRow);
void ScrollHelpText(SceneHelpText *help, int steps);
void RestartHelpText(SceneHelpText *help);
void SetPromptLayout(SceneBase *scene, int x, int y, int width, int height, int textX, int textY,
                     int textWidth, int textHeight, void *tiles, int text, int textFirstTile,
                     int textTop, int unknown198, int textBackground, int openSound, int closeSound);
void ShowMessageBarText(SceneBase *scene, const char *text);
void ShowTimedBarText(SceneBase *scene, const char *text, int hold);
void DrawKeyboardText(Keyboard *keyboard, const void *font);
void ClearKeyboardCells(Keyboard *keyboard);
void UpdateKeyboardOkButton(Keyboard *keyboard);
void ClearKeyboardText(Keyboard *keyboard);
void ClearKeyboardTypedText(Keyboard *keyboard);
void LoadKeyboardText(Keyboard *keyboard, const char *text);

#define PROMPT_TEXT_BACKGROUND 2

/* Lays out the large prompt window, which nearly fills the main screen
 * (28 x 16 tiles, text area 26 x 6), for a message id, and for a text. `tiles`
 * is the window's frame and `firstTile` the BG1 character the text is drawn
 * from. The caller opens the window. */
void SetLargePromptLayoutMessage(SceneBase *scene, int message, void *tiles, u16 firstTile) {
    SetPromptLayout(scene, 2, 4, 28, 16, 3, 12, 26, 6, tiles, GetMessageString(gMessageBank, message),
                    firstTile, 0, 1, PROMPT_TEXT_BACKGROUND, MENU_PROMPT_OPEN_SOUND,
                    MENU_PROMPT_CLOSE_SOUND);
}

void SetLargePromptLayoutText(SceneBase *scene, int text, void *tiles, u16 firstTile) {
    SetPromptLayout(scene, 2, 4, 28, 16, 3, 12, 26, 6, tiles, text, firstTile, 0, 1,
                    PROMPT_TEXT_BACKGROUND, MENU_PROMPT_OPEN_SOUND, MENU_PROMPT_CLOSE_SOUND);
}

/* Maps the title line that DrawPromptText draws (32 x 3 tiles from
 * character 816) into the top three rows of main BG2. */
void MapTitleTextToMainBg2(void) {
    FillTilemapSequence(&gMainBg2, 0, 0, 816, 32, 3);
}

/* Scrolls the scene's help text by this frame's time, at normal speed. */
void UpdateSceneHelpText(SceneBase *scene) {
    ScrollHelpText(SCENE_HELP_TEXT(scene), TASK_OF(scene)->frameTime);
    SCENE_HELP_TEXT(scene)->speed = 1;
}

/* Scrolls sub BG1, which holds the help text (or the message bar's text) at
 * the bottom of the screen, down by 32 pixels: out of view. Scenes call it
 * at the end of their setup. The return value is only what is left in the
 * register. */
ScreenSettings *HideHelpTextLayer(void) {
    gScreens[SCREEN_SUB].bgScroll[1][1] = -32;
    return gScreens;
}

/* Sets up the scene's help text on sub BG1, two rows high from row 21, and
 * starts it with `text`, which it then repeats. */
void StartSceneHelpText(SceneBase *scene, const char *text) {
    SetupHelpTextLayer(SCENE_HELP_TEXT(scene), GRAPHICS_SUB_ENGINE | GRAPHICS_BG | 1, 1, gFont, 2, 21);
    SCENE_HELP_TEXT(scene)->text = text;
    RestartHelpText(SCENE_HELP_TEXT(scene));
    SCENE_HELP_TEXT(scene)->changed = 1;
    SCENE_HELP_TEXT(scene)->nextText = SCENE_HELP_TEXT(scene)->text;
    scene->unknown2338 = 0;
}

/* Puts the default text back into the message bar, with nothing waiting
 * after it. */
void ShowDefaultBarText(SceneBase *scene) {
    ShowMessageBarText(scene, scene->barDefaultMessage);
    scene->barPendingMessage = 0;
}

/* Shows a text in the message bar for as long as it takes to read; after
 * that the default text comes back. */
void ShowBarTextThenDefault(SceneBase *scene, const char *text) {
    ShowTimedBarText(scene, text, 0);
    scene->barPendingMessage = scene->barDefaultMessage;
}

#define EDITOR_IDLE_FRAMES 600             /* 10 seconds */

/* Starts the editors' idle timer again, after the player did something. */
void ResetEditorIdleTimer(SceneBase *scene) {
    scene->editorIdleTimer = EDITOR_IDLE_FRAMES;
}

/* The constructor of the sprite shown while a creation is saved: idle. */
MenuPromptSprite *ConstructSavingWindow(MenuPromptSprite *prompt) {
    ConstructSprite(&prompt->sprite);
    prompt->sprite.vtable = &gSavingWindowVtable;
    ClearStepSequence(prompt->sequence);
    prompt->state = 0;
    prompt->finished = 0;
    prompt->unknown18C = 0;
    return prompt;
}

/* The scene base's virtual functions 21 down to 14: empty here, probably
 * for scenes to override. */
void DoNothing_0203a400(void) {
}

void DoNothing_0203a404(void) {
}

void DoNothing_0203a408(void) {
}

void DoNothing_0203a40c(void) {
}

void DoNothing_0203a410(void) {
}

void DoNothing_0203a414(void) {
}

void DoNothing_0203a418(void) {
}

void DoNothing_0203a41c(void) {
}

/* Makes the keyboard ready for another answer: it takes touches again and
 * is neither confirmed nor cancelled. */
void ResetKeyboardResult(Keyboard *keyboard) {
    keyboard->list.flags &= ~SCENE_CONTROL_LOCKED;
    keyboard->confirmed = 0;
    keyboard->cancelled = 0;
}

/* Loads the text the keyboard starts with and draws it. */
void SetKeyboardText(Keyboard *keyboard, const char *text) {
    ClearKeyboardText(keyboard);
    LoadKeyboardText(keyboard, text);
    ClearKeyboardCells(keyboard);
    DrawKeyboardText(keyboard, gFont);
    UpdateKeyboardOkButton(keyboard);
}

/* Opens the keyboard empty, but remembers `text` as the text it had: OK on
 * an empty keyboard puts it back. */
void SetKeyboardOriginalText(Keyboard *keyboard, const char *text) {
    ClearKeyboardText(keyboard);
    LoadKeyboardText(keyboard, text);
    ClearKeyboardTypedText(keyboard);
    ClearKeyboardCells(keyboard);
    DrawKeyboardText(keyboard, gFont);
}
