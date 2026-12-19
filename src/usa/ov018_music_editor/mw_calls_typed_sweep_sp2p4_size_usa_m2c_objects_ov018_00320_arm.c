/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ShowSongGeneratorIntro ov018_021f8ac0_usa_m2c_objects_sweep_sp2p4_args_s
#define SetControlVisibility target_0200ea20
#define ShowPromptPair target_0203812c
#define SetPromptLayout target_02038880
#define gNoCallback target_020bfc00
#define gTypeInfoCDisplayObject target_020c0544
#define gTypeInfoIMenuBase target_020c165c
#define gMessageBank target_021a2760
#define ShowSongGeneratorIntro_data_0220c4b4 target_0220c4b4
#define GetMessageString target_0200c3cc
#define __dynamic_cast target_020b6384
#define HideSongGeneratorPages target_021f99f8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"
#define NULL 0

void SetControlVisibility();
void ShowPromptPair();
void SetPromptLayout();
extern MusicCallback gNoCallback; /* empty callback */
extern u8 gTypeInfoCDisplayObject[];
extern u8 gTypeInfoIMenuBase[];
extern u8 gMessageBank[];
extern MusicCallback target_0220c3dc[]; /* callback table of the panel */
extern MusicCallback ShowSongGeneratorIntro_data_0220c4b4;
s32 GetMessageString();
void * __dynamic_cast();
void HideSongGeneratorPages();

/* Shows the first page of the song generator, "Allow me to compose a
 * phrase for you!" (messageBase = 0x120002, set by OpenSongGenerator):
 * hides the option controls, lays out the selection prompt, sets its
 * callbacks and
 * shows the widget list at 0x1DC. Does nothing past the hiding when the
 * parent is not of the class at 020c165c. */
void ShowSongGeneratorIntro(SongGeneratorPanel *panel) {
    void *window;

    window = panel->parent;
    if (window != NULL) {
        window = __dynamic_cast(window, gTypeInfoCDisplayObject, gTypeInfoIMenuBase, -1);
    }
    HideSongGeneratorPages(panel);
    if (window != NULL) {
        SetPromptLayout(window, 1, 0, 0x1E, 0x15, 4, 2, 0x18, 4, panel->promptE8, GetMessageString(gMessageBank, panel->messageBase), (s32) panel->promptE2, 6, 1, 6, 0xB, 0xC);
        ShowPromptPair(window, panel->prompt, ShowSongGeneratorIntro_data_0220c4b4, target_0220c3dc[0xB8 / 8], target_0220c3dc[0xE8 / 8], gNoCallback);
        SetControlVisibility(&panel->randomPrompt, 1);
    }
}
