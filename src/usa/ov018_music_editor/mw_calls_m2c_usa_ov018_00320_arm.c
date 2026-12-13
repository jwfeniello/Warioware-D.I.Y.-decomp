/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallShowSoundSelectionPrompt_021f8ac0 ov018_021f8fd8_usa_m2c
#define CallShowGeneratorOptionPrompt ov018_021f92b0_usa_m2c
#define ComposeSongWithCurrentSettings ov018_021f865c_usa_m2c
#define SetSongGeneratorParams ov018_021f7fc0_usa_m2c
#define LoadSceneResource ov018_021f8a9c_usa_m2c
#define CopyTilemap target_02008fe0
#define ComposeGeneratedSong target_021f8678
#define ShowSoundSelectionPrompt_021f8ac0 target_021f8ac0
#define ShowSongGeneratorOptionPrompt1 target_021f8d38
#define gMainBg1 target_021a0ae4
#define SetUpSongGeneratorControls target_021f7fec
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned short u16;
typedef short s16;
#include "wwdiy/music_editor.h"

 CopyTilemap();
 SetUpSongGeneratorControls();
 ComposeGeneratedSong();
 ShowSoundSelectionPrompt_021f8ac0();
 ShowSongGeneratorOptionPrompt1();
extern s32 gMainBg1;

/* Wrapper for ShowSoundSelectionPrompt_021f8ac0 (the panel stays in r0). */
void CallShowSoundSelectionPrompt_021f8ac0(void) {
    ShowSoundSelectionPrompt_021f8ac0();
}

/* Wrapper for ShowSongGeneratorOptionPrompt1 (the panel stays in r0). */
void CallShowGeneratorOptionPrompt(void) {
    ShowSongGeneratorOptionPrompt1();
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
