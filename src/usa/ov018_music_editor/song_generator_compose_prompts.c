typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
#include "wwdiy/music_editor.h"

 CopyTilemap();
 SetUpSongGeneratorControls();
 ComposeGeneratedSong();
 ShowSongGeneratorIntro();
 ShowSongGeneratorMoodQuestion();
extern s32 gMainBg1;

/* Wrapper for ShowSongGeneratorIntro (the panel stays in r0). */
void CallShowSoundSelectionPrompt_021f8ac0(void) {
    ShowSongGeneratorIntro();
}

/* Wrapper for ShowSongGeneratorMoodQuestion (the panel stays in r0). */
void CallShowGeneratorOptionPrompt(void) {
    ShowSongGeneratorMoodQuestion();
}

/* Composes `count` patterns into `patterns` with ComposeGeneratedSong,
 * using the style and level chosen on the panel. */
void ComposeSongWithCurrentSettings(SongGeneratorPanel *panel, s32 patterns, s32 count) {
    ComposeGeneratedSong(panel, patterns, count, panel->style, (s32) panel->level);
}

/* Stores the generator parameters, with animBase = last - 318, and sets up
 * the controls. */
void SetSongGeneratorParams(SongGeneratorPanel *panel, s32 paramD8, s32 animationFile, s16 paramE0, u16 animation) {
    panel->paramD8 = paramD8;
    panel->animationFile = animationFile;
    panel->paramE0 = paramE0;
    panel->animBase = (s16) (animation - 318);
    SetUpSongGeneratorControls();
}

/* Copies the panel's tilemap (CopyTilemap(gMainBg1, 2, 1, ...)). */
void LoadSceneResource(SongGeneratorPanel *panel) {
    CopyTilemap(&gMainBg1, 2, 1, panel->tilemap);
}
