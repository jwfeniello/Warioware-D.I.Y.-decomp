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

/* Takes the value of option widget widgetsABC[3] as choice350C and shows
 * the second option prompt. */
void ApplySongSettingAndRefresh_021f8fc0(SongGeneratorPanel *panel) {
    panel->choice350C = (u8) panel->widgetsABC[3].value;
    ShowSongGeneratorOptionPrompt2(panel);
}

/* Takes the value of option widget widgets1434[6] as choice350E and shows
 * the third option prompt. */
void ApplySongSettingAndRefresh_021f9294(SongGeneratorPanel *panel) {
    panel->choice350E = (u8) panel->widgets1434[6].value;
    ShowSongGeneratorOptionPrompt3(panel);
}
