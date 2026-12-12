/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ApplySongSettingAndRefresh_021f8fc0 ov018_021f8fc0_usa_context
#define ApplySongSettingAndRefresh_021f9294 ov018_021f9294_usa_context
#define ShowSongGeneratorOptionPrompt2 target_021f8fe4
#define ShowSongGeneratorOptionPrompt3 target_021f92bc
/* NAMES END */
typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

 ShowSongGeneratorOptionPrompt2();
 ShowSongGeneratorOptionPrompt3();

/* Takes the value of option widget levelOptions[3] as level and shows
 * the second option prompt. */
void ApplySongSettingAndRefresh_021f8fc0(SongGeneratorPanel *panel) {
    panel->level = (u8) panel->levelOptions[3].value;
    ShowSongGeneratorOptionPrompt2(panel);
}

/* Takes the value of option widget styleOptions[6] as style and shows
 * the third option prompt. */
void ApplySongSettingAndRefresh_021f9294(SongGeneratorPanel *panel) {
    panel->style = (u8) panel->styleOptions[6].value;
    ShowSongGeneratorOptionPrompt3(panel);
}
