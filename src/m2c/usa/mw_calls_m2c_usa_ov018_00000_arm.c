/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ClampInt_021de4e0 ov018_021de4e0_usa_m2c
#define FadeInScreen_021e2604 ov018_021e2604_usa_m2c
#define ResetMusicSceneGlobalsAndInit ov018_021e145c_usa_m2c
#define CallReleaseSoundEditorResources_021e47a4 ov018_021e24d8_usa_m2c
#define ResetSpriteAt314C ov018_021e2754_usa_m2c
#define FadeOutScreen_021e25dc ov018_021e25dc_usa_m2c
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define SetEntryAnimation target_02011960
#define CallInitializeScenePromptControls target_0203566c
#define ReleaseSoundEditorResources_021e47a4 target_021e47a4
#define gMusicEditTrack target_021a2c48
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

 MoveWidgetToAbsolutePositionAlt();
 SetEntryAnimation();
 CallInitializeScenePromptControls();
 target_021e2770();
 ReleaseSoundEditorResources_021e47a4();
extern s32 target_021a2be4; /* pattern to copy a track from, or -1 */
extern s32 gMusicEditTrack;
extern u8 target_020c0b57;

/* Clamps *value to the range min..max. */
void ClampInt_021de4e0(s32 *value, s32 min, s32 max) {
    if (*value < min) {
        *value = min;
    }
    if (*value > max) {
        *value = max;
    }
}

/* Slides the widget list at 0x529C back to (0, 0). */
void FadeInScreen_021e2604(NoteEditor *editor) {
    MoveWidgetToAbsolutePositionAlt(&editor->list529C, 0, 0, 8, 4);
}

/* Initializes the prompt controls, resets some editor globals (track 0,
 * target_021a2be4 = -1, target_020c0b57 = 1) and calls target_021e2770. */
void ResetMusicSceneGlobalsAndInit(NoteEditor *editor) {
    CallInitializeScenePromptControls();
    gMusicEditTrack = 0;
    target_021a2be4 = -1;
    target_020c0b57 = 1;
    target_021e2770(editor);
}

/* Wrapper for ReleaseSoundEditorResources_021e47a4. */
void CallReleaseSoundEditorResources_021e47a4(void) {
    ReleaseSoundEditorResources_021e47a4();
}

/* Resets the entry animation of the first widget at 0x314C. */
void ResetSpriteAt314C(NoteEditor *editor) {
    SetEntryAnimation(&editor->widgets314C[0], 0, 0);
}

/* Slides the widget list at 0x529C up to (0, -32), off the top of the
 * screen. */
void FadeOutScreen_021e25dc(NoteEditor *editor) {
    MoveWidgetToAbsolutePositionAlt(&editor->list529C, 0, -32, 8, 4);
}
