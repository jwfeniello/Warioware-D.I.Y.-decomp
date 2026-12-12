/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSoundSelectionPrompt_021f8ac0 ov018_021f8ac0_usa_m2c_objects_sweep_sp2p4_args_s
#define SetControlVisibility target_0200ea20
#define ConfigurePromptWindow_0203812c target_0203812c
#define SetSelectionPromptLayout target_02038880
#define gNoCallback target_020bfc00
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define DynamicCast target_020b6384
#define HideSoundOptionControls target_021f99f8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef s32 M2C_UNK;
#include "wwdiy/music_editor.h"
#define NULL 0

M2C_UNK SetControlVisibility();
M2C_UNK ConfigurePromptWindow_0203812c();
M2C_UNK SetSelectionPromptLayout();
extern MusicCallback gNoCallback; /* empty callback */
extern M2C_UNK target_020c0544;
extern M2C_UNK target_020c165c;
extern M2C_UNK gMessageBank;
extern MusicCallback target_0220c3dc[]; /* callback table of the panel */
extern MusicCallback target_0220c4b4;
s32 GetMessageString();
void * DynamicCast();
void HideSoundOptionControls();

/* Shows the generator's first prompt: hides the option controls, lays out
 * the selection prompt with message messageBase, sets its callbacks and
 * shows the widget list at 0x1DC. Does nothing past the hiding when the
 * parent is not of the class at 020c165c. */
void ShowSoundSelectionPrompt_021f8ac0(SongGeneratorPanel *panel) {
    void *window;

    window = panel->parent;
    if (window != NULL) {
        window = DynamicCast(window, &target_020c0544, &target_020c165c, -1);
    }
    HideSoundOptionControls(panel);
    if (window != NULL) {
        SetSelectionPromptLayout(window, 1, 0, 0x1E, 0x15, 4, 2, 0x18, 4, panel->promptE8, GetMessageString(&gMessageBank, panel->messageBase), (s32) panel->promptE2, 6, 1, 6, 0xB, 0xC);
        ConfigurePromptWindow_0203812c(window, panel->prompt, target_0220c4b4, target_0220c3dc[0xB8 / 8], target_0220c3dc[0xE8 / 8], gNoCallback);
        SetControlVisibility(&panel->randomPrompt, 1);
    }
}
