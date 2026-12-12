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

 MoveWidgetToAbsolutePositionAlt();
 SetEntryAnimation();
 CallInitializeScenePromptControls();
 target_021e2770();
 ReleaseSoundEditorResources_021e47a4();
extern s32 target_021a2be4;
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

/* Moves the widget at editor + 0x529C to (0, 0). */
void FadeInScreen_021e2604(s32 editor) {
    MoveWidgetToAbsolutePositionAlt(editor + 0x529C, 0, 0, 8, 4);
}

/* Initializes the prompt controls, resets some editor globals (track 0,
 * target_021a2be4 = -1, target_020c0b57 = 1) and calls target_021e2770. */
void ResetMusicSceneGlobalsAndInit(void *editor) {
    CallInitializeScenePromptControls();
    gMusicEditTrack = 0;
    target_021a2be4 = -1;
    target_020c0b57 = 1;
    target_021e2770(editor);
}

void CallReleaseSoundEditorResources_021e47a4(void) {
    ReleaseSoundEditorResources_021e47a4();
}

/* Resets the entry animation of the widget at editor + 0x314C. */
void ResetSpriteAt314C(s32 editor) {
    SetEntryAnimation(editor + 0x314C, 0, 0);
}

/* Moves the widget at editor + 0x529C to (0, -32). */
void FadeOutScreen_021e25dc(s32 editor) {
    MoveWidgetToAbsolutePositionAlt(editor + 0x529C, 0, -0x20, 8, 4);
}
