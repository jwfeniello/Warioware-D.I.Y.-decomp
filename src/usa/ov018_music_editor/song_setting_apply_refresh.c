typedef unsigned int u32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

 ShowSongGeneratorStyleQuestion();
 ShowSongGeneratorWorkPage();

/* Takes the value of option widget levelOptions[3] as level and shows
 * the second option prompt. */
void ApplySongSettingAndRefresh_021f8fc0(SongGeneratorPanel *panel) {
    panel->level = (u8) panel->levelOptions[3].value;
    ShowSongGeneratorStyleQuestion(panel);
}

/* Takes the value of option widget styleOptions[6] as style and shows
 * the third option prompt. */
void ApplySongSettingAndRefresh_021f9294(SongGeneratorPanel *panel) {
    panel->style = (u8) panel->styleOptions[6].value;
    ShowSongGeneratorWorkPage(panel);
}
