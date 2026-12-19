/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSongGeneratorMoodQuestion ov018_021f8d38_usa_m2c_stackargs_objects_sweep_sp2p4_args_s
#define ShowSongGeneratorStyleQuestion ov018_021f8fe4_usa_m2c_stackargs_objects_sweep_sp2p4_args_s
#define ShowSongGeneratorWorkPage ov018_021f92bc_usa_m2c_stackargs_objects_sweep_sp2p4_both_s
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoIMenuBase target_020c165c
#define gMessageBank target_021a2760
#define __dynamic_cast target_020b6384
#define GetMessageString target_0200c3cc
#define SetPromptLayout target_02038880
#define HideSongGeneratorPages target_021f99f8
#define gNoCallback target_020bfc00
#define ShowPromptPairAlt target_0203822c
#define ShowSongGeneratorWorkPage_data_0220c45c target_0220c45c
#define ShowSongGeneratorStyleQuestion_data_0220c474 target_0220c474
#define ShowSongGeneratorMoodQuestion_data_0220c4cc target_0220c4cc
#define JumpObjectMotionToStart target_0200e47c
#define StartMotionDelay target_0200f274
#define SetWidgetListVisibility target_020116a4
#define RestartSpriteImageAnimation target_02011910
#define ShowPromptPlain target_020386ec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef signed char s8;
#include "wwdiy/music_editor.h"
#define NULL 0

extern MusicCallback gNoCallback; /* empty callback */
extern MusicCallback target_0220c3dc[]; /* callback table of the panel */
extern MusicCallback ShowSongGeneratorWorkPage_data_0220c45c;
extern MusicCallback ShowSongGeneratorStyleQuestion_data_0220c474;
extern MusicCallback ShowSongGeneratorMoodQuestion_data_0220c4cc;
extern s32 gTypeInfoCDisplayObject;
extern s32 gTypeInfoIMenuBase;
extern s32 gMessageBank;
s32 __dynamic_cast();
s8 * GetMessageString();
void JumpObjectMotionToStart();
void SetControlVisibility();
void StartMotionDelay();
void SetWidgetListVisibility();
void RestartSpriteImageAnimation();
void SetEntryAnimation();
void ShowPromptPairAlt();
void ShowPromptPlain();
void SetPromptLayout();
void HideSongGeneratorPages();

/* Shows the generator's first question, "What kind of mood are you going
 * for?" (message messageBase + 1 = 0x120003):
 * hides the option controls, lays out the prompt in the parent window, shows
 * the list at 0x9E4 and the first four widgets at 0x2C4C with animations
 * from animBase. Does nothing past the hiding when the parent is not of the
 * class at 020c165c. */
void ShowSongGeneratorMoodQuestion(SongGeneratorPanel *panel) {
    s32 *window;
    s8 *message;

    window = panel->parent;
    if (window != NULL) {
        window = (s32 *) __dynamic_cast(window, &gTypeInfoCDisplayObject, &gTypeInfoIMenuBase, -1);
    }
    HideSongGeneratorPages(panel);
    if (window != NULL) {
        message = GetMessageString(&gMessageBank, panel->messageBase + 1);
        SetPromptLayout(window, 1, 0, 0x1EU, 0x15, 4, 2, 0x18, 4, panel->promptE8, message, (s32) panel->promptE2, 6, 1, 6, 0xB, 0xC);
        ShowPromptPairAlt(window, (s32) panel->prompt, ShowSongGeneratorMoodQuestion_data_0220c4cc, target_0220c3dc[0x60 / 8], target_0220c3dc[0xA0 / 8], gNoCallback);
        SetControlVisibility(&panel->levelPrompt, 1);
        SetControlVisibility(&panel->summaryList, 1);
        SetControlVisibility(&panel->summary[0], 1);
        SetControlVisibility(&panel->summary[1], 1);
        SetControlVisibility(&panel->summary[2], 1);
        SetControlVisibility(&panel->summary[3], 1);
        SetControlVisibility(&panel->summary[4], 0);
        SetControlVisibility(&panel->summary[5], 0);
        SetEntryAnimation(&panel->summary[0], 0, (s32) panel->animBase);
        SetEntryAnimation(&panel->summary[1], 1, (s32) panel->animBase);
        SetEntryAnimation(&panel->summary[2], 2, (s32) panel->animBase);
        SetEntryAnimation(&panel->summary[3], 0, panel->animBase + 1);
    }
}

/* The second question, "What style of music do you like?" (message
 * messageBase + 2): as the first, with
 * the list at 0x135C and five widgets at 0x2C4C, the fifth animated by
 * level. */
void ShowSongGeneratorStyleQuestion(SongGeneratorPanel *panel) {
    s32 *window;
    s8 *message;

    window = panel->parent;
    if (window != NULL) {
        window = (s32 *) __dynamic_cast(window, &gTypeInfoCDisplayObject, &gTypeInfoIMenuBase, -1);
    }
    HideSongGeneratorPages(panel);
    if (window != NULL) {
        message = GetMessageString(&gMessageBank, panel->messageBase + 2);
        SetPromptLayout(window, 1, 0, 0x1EU, 0x15, 4, 2, 0x18, 4, panel->promptE8, message, (s32) panel->promptE2, 6, 1, 6, 0xB, 0xC);
        ShowPromptPairAlt(window, (s32) panel->prompt, ShowSongGeneratorStyleQuestion_data_0220c474, target_0220c3dc[0x90 / 8], target_0220c3dc[0x88 / 8], gNoCallback);
        SetControlVisibility(&panel->stylePrompt, 1);
        SetControlVisibility(&panel->summaryList, 1);
        SetControlVisibility(&panel->summary[0], 1);
        SetControlVisibility(&panel->summary[1], 1);
        SetControlVisibility(&panel->summary[2], 1);
        SetControlVisibility(&panel->summary[3], 1);
        SetControlVisibility(&panel->summary[4], 1);
        SetControlVisibility(&panel->summary[5], 0);
        SetEntryAnimation(&panel->summary[0], 0, (s32) panel->animBase);
        SetEntryAnimation(&panel->summary[1], 0, (s32) panel->animBase);
        SetEntryAnimation(&panel->summary[2], 1, (s32) panel->animBase);
        SetEntryAnimation(&panel->summary[3], 0, panel->animBase + 1);
        SetEntryAnimation(&panel->summary[4], 1, panel->animBase + panel->level);
    }
}

/* The page shown while it works, "Shh! The maestro is composing!" (message
 * messageBase + 3), with the list at
 * 0x2124. When the step value is 0 (random choices) it also shows
 * widgets21FC[1] and [2], the latter animated by level, and sets the
 * callbacks; otherwise it shows widgets21FC[0] and restarts the list's
 * animation. */
void ShowSongGeneratorWorkPage(SongGeneratorPanel *panel) {
    s32 *window;
    s8 *message;

    window = panel->parent;
    if (window != NULL) {
        window = (s32 *) __dynamic_cast(window, &gTypeInfoCDisplayObject, &gTypeInfoIMenuBase, -1);
    }
    HideSongGeneratorPages(panel);
    if (window != NULL) {
        message = GetMessageString(&gMessageBank, panel->messageBase + 3);
        SetPromptLayout(window, 8, 6, 0x10U, 0xC, 0xA, 8, 0xC, 6, panel->promptE8, message, (s32) panel->promptE2, 0, 1, 2, 0xB, 0xC);
        ShowPromptPlain(window, panel->prompt, ShowSongGeneratorWorkPage_data_0220c45c);
        SetControlVisibility(&panel->list2124, 1);
        SetWidgetListVisibility(&panel->list2124, 0);
        if (panel->randomOptions[2].value == 0) {
            SetControlVisibility(&panel->widgets21FC[1], 1);
            RestartSpriteImageAnimation(&panel->widgets21FC[1]);
            panel->widgets21FC[1].imageF4 = 0;
            SetControlVisibility(&panel->widgets21FC[2], 1);
            SetEntryAnimation(&panel->widgets21FC[2], 0, panel->animBase + panel->level);
            JumpObjectMotionToStart(&panel->widgets21FC[2]);
            panel->widgets21FC[2].callback = target_0220c3dc[0x38 / 8];
            panel->list2124.callback5C = target_0220c3dc[0x70 / 8];
            return;
        }
        SetControlVisibility(&panel->widgets21FC[0], 1);
        StartMotionDelay(&panel->list2124, 0x78U);
        panel->list2124.callback = target_0220c3dc[0x48 / 8];
    }
}

