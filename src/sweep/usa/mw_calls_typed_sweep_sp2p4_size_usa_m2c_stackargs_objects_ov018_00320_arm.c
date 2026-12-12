/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSongGeneratorOptionPrompt1 ov018_021f8d38_usa_m2c_stackargs_objects_sweep_sp2p4_args_s
#define ShowSongGeneratorOptionPrompt2 ov018_021f8fe4_usa_m2c_stackargs_objects_sweep_sp2p4_args_s
#define ShowSongGeneratorOptionPrompt3 ov018_021f92bc_usa_m2c_stackargs_objects_sweep_sp2p4_both_s
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define gMessageBank target_021a2760
#define DynamicCast target_020b6384
#define GetMessageString target_0200c3cc
#define SetSelectionPromptLayout target_02038880
#define HideSoundOptionControls target_021f99f8
#define ConfigurePromptPositions_0203822c target_0203822c
#define EnableButtonAndRefresh target_0200e47c
#define RestartControlAnimation target_0200f274
#define SetWidgetListVisibility target_020116a4
#define UpdateEditorAnimationE8 target_02011910
#define ConfigurePromptWindow_020386ec target_020386ec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
typedef signed char s8;
typedef s32 M2C_UNK;
#include "wwdiy/music_editor.h"
#define NULL 0

extern MusicCallback target_020bfc00; /* empty callback */
extern MusicCallback target_0220c3dc[]; /* callback table of the panel */
extern MusicCallback target_0220c45c;
extern MusicCallback target_0220c474;
extern MusicCallback target_0220c4cc;
extern s32 target_020c0544;
extern s32 target_020c165c;
extern s32 gMessageBank;
s32 DynamicCast();
s8 * GetMessageString();
void EnableButtonAndRefresh();
void SetControlVisibility();
void RestartControlAnimation();
void SetWidgetListVisibility();
void UpdateEditorAnimationE8();
void SetEntryAnimation();
void ConfigurePromptPositions_0203822c();
void ConfigurePromptWindow_020386ec();
void SetSelectionPromptLayout();
void HideSoundOptionControls();

/* The three option prompts below pass SetSelectionPromptLayout's stack
 * arguments through the outgoing_N locals, named after their stack offsets,
 * and also store the 8-byte callbacks given to
 * ConfigurePromptPositions_0203822c into them one word at a time: that is
 * the shape the retail code compiles from. */

/* Shows the generator's first option prompt (message messageBase + 1):
 * hides the option controls, lays out the prompt in the parent window, shows
 * the list at 0x9E4 and the first four widgets at 0x2C4C with animations
 * from animBase. Does nothing past the hiding when the parent is not of the
 * class at 020c165c. */
void ShowSongGeneratorOptionPrompt1(SongGeneratorPanel *panel) {
    s16 outgoing_30;
    s32 outgoing_2c;
    s32 outgoing_28;
    s32 outgoing_24;
    s32 outgoing_20;
    s32 outgoing_1c;
    s32 outgoing_18;
    void *outgoing_14;
    u16 outgoing_10;
    u16 outgoing_c;
    s16 outgoing_8;
    s16 outgoing_4;
    u16 outgoing_0;
    s32 *window;
    s8 *message;

    window = panel->parent;
    if (window != NULL) {
        window = (s32 *) DynamicCast(window, &target_020c0544, &target_020c165c, -1);
    }
    HideSoundOptionControls(panel);
    if (window != NULL) {
        message = GetMessageString(&gMessageBank, panel->messageBase + 1);
        outgoing_0 = 0x15;
        outgoing_4 = 4;
        outgoing_8 = 2;
        outgoing_c = 0x18;
        outgoing_10 = 4;
        outgoing_14 = panel->promptE8;
        outgoing_18 = message;
        outgoing_1c = (s32) panel->promptE2;
        outgoing_20 = 6;
        outgoing_24 = 1;
        outgoing_28 = 6;
        outgoing_2c = 0xB;
        outgoing_30 = 0xC;
        SetSelectionPromptLayout(window, 1, 0, 0x1EU, outgoing_0, outgoing_4, outgoing_8, outgoing_c, outgoing_10, outgoing_14, outgoing_18, outgoing_1c, outgoing_20, outgoing_24, outgoing_28, outgoing_2c, outgoing_30);
        outgoing_0 = target_0220c3dc[0x60 / 8].word[0];
        outgoing_4 = target_0220c3dc[0x60 / 8].word[1];
        outgoing_8 = target_0220c3dc[0xA0 / 8].word[0];
        outgoing_c = target_0220c3dc[0xA0 / 8].word[1];
        outgoing_10 = target_020bfc00.word[0];
        outgoing_14 = target_020bfc00.word[1];
        ConfigurePromptPositions_0203822c(window, (s32) panel->prompt, target_0220c4cc, target_0220c3dc[0x60 / 8], target_0220c3dc[0xA0 / 8], target_020bfc00);
        SetControlVisibility(&panel->list9E4, 1);
        SetControlVisibility(&panel->list2B74, 1);
        SetControlVisibility(&panel->widgets2C4C[0], 1);
        SetControlVisibility(&panel->widgets2C4C[1], 1);
        SetControlVisibility(&panel->widgets2C4C[2], 1);
        SetControlVisibility(&panel->widgets2C4C[3], 1);
        SetControlVisibility(&panel->widgets2C4C[4], 0);
        SetControlVisibility(&panel->widgets2C4C[5], 0);
        SetEntryAnimation(&panel->widgets2C4C[0], 0, (s32) panel->animBase);
        SetEntryAnimation(&panel->widgets2C4C[1], 1, (s32) panel->animBase);
        SetEntryAnimation(&panel->widgets2C4C[2], 2, (s32) panel->animBase);
        SetEntryAnimation(&panel->widgets2C4C[3], 0, panel->animBase + 1);
    }
}

/* The second option prompt (message messageBase + 2): as the first, with
 * the list at 0x135C and five widgets at 0x2C4C, the fifth animated by
 * choice350C. */
void ShowSongGeneratorOptionPrompt2(SongGeneratorPanel *panel) {
    s16 outgoing_30;
    s32 outgoing_2c;
    s32 outgoing_28;
    s32 outgoing_24;
    s32 outgoing_20;
    s32 outgoing_1c;
    s32 outgoing_18;
    void *outgoing_14;
    u16 outgoing_10;
    u16 outgoing_c;
    s16 outgoing_8;
    s16 outgoing_4;
    u16 outgoing_0;
    s32 *window;
    s8 *message;

    window = panel->parent;
    if (window != NULL) {
        window = (s32 *) DynamicCast(window, &target_020c0544, &target_020c165c, -1);
    }
    HideSoundOptionControls(panel);
    if (window != NULL) {
        message = GetMessageString(&gMessageBank, panel->messageBase + 2);
        outgoing_0 = 0x15;
        outgoing_4 = 4;
        outgoing_8 = 2;
        outgoing_c = 0x18;
        outgoing_10 = 4;
        outgoing_14 = panel->promptE8;
        outgoing_18 = message;
        outgoing_1c = (s32) panel->promptE2;
        outgoing_20 = 6;
        outgoing_24 = 1;
        outgoing_28 = 6;
        outgoing_2c = 0xB;
        outgoing_30 = 0xC;
        SetSelectionPromptLayout(window, 1, 0, 0x1EU, outgoing_0, outgoing_4, outgoing_8, outgoing_c, outgoing_10, outgoing_14, outgoing_18, outgoing_1c, outgoing_20, outgoing_24, outgoing_28, outgoing_2c, outgoing_30);
        outgoing_0 = target_0220c3dc[0x90 / 8].word[0];
        outgoing_4 = target_0220c3dc[0x90 / 8].word[1];
        outgoing_8 = target_0220c3dc[0x88 / 8].word[0];
        outgoing_c = target_0220c3dc[0x88 / 8].word[1];
        outgoing_10 = target_020bfc00.word[0];
        outgoing_14 = target_020bfc00.word[1];
        ConfigurePromptPositions_0203822c(window, (s32) panel->prompt, target_0220c474, target_0220c3dc[0x90 / 8], target_0220c3dc[0x88 / 8], target_020bfc00);
        SetControlVisibility(&panel->list135C, 1);
        SetControlVisibility(&panel->list2B74, 1);
        SetControlVisibility(&panel->widgets2C4C[0], 1);
        SetControlVisibility(&panel->widgets2C4C[1], 1);
        SetControlVisibility(&panel->widgets2C4C[2], 1);
        SetControlVisibility(&panel->widgets2C4C[3], 1);
        SetControlVisibility(&panel->widgets2C4C[4], 1);
        SetControlVisibility(&panel->widgets2C4C[5], 0);
        SetEntryAnimation(&panel->widgets2C4C[0], 0, (s32) panel->animBase);
        SetEntryAnimation(&panel->widgets2C4C[1], 0, (s32) panel->animBase);
        SetEntryAnimation(&panel->widgets2C4C[2], 1, (s32) panel->animBase);
        SetEntryAnimation(&panel->widgets2C4C[3], 0, panel->animBase + 1);
        SetEntryAnimation(&panel->widgets2C4C[4], 1, panel->animBase + panel->choice350C);
    }
}

/* The third option prompt (message messageBase + 3), with the list at
 * 0x2124. When the step value is 0 (random choices) it also shows
 * widgets21FC[1] and [2], the latter animated by choice350C, and sets the
 * callbacks; otherwise it shows widgets21FC[0] and restarts the list's
 * animation. */
void ShowSongGeneratorOptionPrompt3(SongGeneratorPanel *panel) {
    s16 outgoing_30;
    s32 outgoing_2c;
    s32 outgoing_28;
    s32 outgoing_24;
    s32 outgoing_20;
    s32 outgoing_1c;
    s32 outgoing_18;
    void *outgoing_14;
    u16 outgoing_10;
    u16 outgoing_c;
    s16 outgoing_8;
    s16 outgoing_4;
    u16 outgoing_0;
    s32 *window;
    s8 *message;

    window = panel->parent;
    if (window != NULL) {
        window = (s32 *) DynamicCast(window, &target_020c0544, &target_020c165c, -1);
    }
    HideSoundOptionControls(panel);
    if (window != NULL) {
        message = GetMessageString(&gMessageBank, panel->messageBase + 3);
        outgoing_0 = 0xC;
        outgoing_4 = 0xA;
        outgoing_8 = 8;
        outgoing_c = 0xC;
        outgoing_10 = 6;
        outgoing_14 = panel->promptE8;
        outgoing_18 = message;
        outgoing_1c = (s32) panel->promptE2;
        outgoing_20 = 0;
        outgoing_24 = 1;
        outgoing_28 = 2;
        outgoing_2c = 0xB;
        outgoing_30 = 0xC;
        SetSelectionPromptLayout(window, 8, 6, 0x10U, outgoing_0, outgoing_4, outgoing_8, outgoing_c, outgoing_10, outgoing_14, outgoing_18, outgoing_1c, outgoing_20, outgoing_24, outgoing_28, outgoing_2c, outgoing_30);
        ConfigurePromptWindow_020386ec(window, panel->prompt, target_0220c45c);
        SetControlVisibility(&panel->list2124, 1);
        SetWidgetListVisibility(&panel->list2124, 0);
        if (panel->widgets2B4[2].value == 0) {
            SetControlVisibility(&panel->widgets21FC[1], 1);
            UpdateEditorAnimationE8(&panel->widgets21FC[1]);
            panel->widgets21FC[1].imageF4 = 0;
            SetControlVisibility(&panel->widgets21FC[2], 1);
            SetEntryAnimation(&panel->widgets21FC[2], 0, panel->animBase + panel->choice350C);
            EnableButtonAndRefresh(&panel->widgets21FC[2]);
            panel->widgets21FC[2].callback = target_0220c3dc[0x38 / 8];
            panel->list2124.callback5C = target_0220c3dc[0x70 / 8];
            return;
        }
        SetControlVisibility(&panel->widgets21FC[0], 1);
        RestartControlAnimation(&panel->list2124, 0x78U);
        panel->list2124.callback = target_0220c3dc[0x48 / 8];
    }
}

