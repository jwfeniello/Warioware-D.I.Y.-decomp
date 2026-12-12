/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define CallWithFlagTrue_021f3264 ov018_021f3264_usa_m2c
#define ApplyFirstSoundPatternAndPrompt ov018_021f305c_usa_m2c
#define ApplySecondSoundPatternAndPrompt ov018_021f31c8_usa_m2c
#define ShowSoundEditorControls ov018_021f02ac_usa_m2c
#define CallWithFlagTrue_021f32dc ov018_021f32dc_usa_m2c
#define RefreshSoundPatternPrompt ov018_021f2eb8_usa_m2c
#define SetPromptTextImmediate target_02039814
#define gMessageBank target_021a2760
#define GetMessageString target_0200c3cc
#define SetControlVisibility target_0200ea20
#define RestoreSoundControlGrid target_021f1d08
#define SetAnimationActive target_0200ee2c
#define SetSoundEditorPanelVisibilityWide_021f7428 target_021f7428
#define HideElementAtD4C target_0203984c
#define ApplySoundPatternFirstValues target_021f4d60
#define ApplySoundPatternSecondValues target_021f4dac
#define ApplySoundPatternThirdValues target_021f4df8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

 SetControlVisibility();
 SetAnimationActive();
 SetPromptTextImmediate();
 HideElementAtD4C();
 RestoreSoundControlGrid();
 ApplySoundPatternFirstValues();
 ApplySoundPatternSecondValues();
 ApplySoundPatternThirdValues();
 SetSoundEditorPanelVisibilityWide_021f7428();
extern s32 target_020c94f4[];
extern s32 gMessageBank;
extern u8 target_021a2b75;
s32 GetMessageString();

/* Shows the slot widgets of columns 2-9 again. */
void CallWithFlagTrue_021f3264(ArrangementScene *scene) {
    SetSoundEditorPanelVisibilityWide_021f7428(scene, 1);
}

/* Applies ApplySoundPatternFirstValues to the picker track, restores the
 * control grid and shows message 0x130053. */
void ApplyFirstSoundPatternAndPrompt(ArrangementScene *scene) {
    ApplySoundPatternFirstValues(scene, (u8) scene->pickerTrack);
    RestoreSoundControlGrid(scene);
    SetPromptTextImmediate(scene, GetMessageString(&gMessageBank, 0x130053));
}

/* The same with ApplySoundPatternSecondValues and message 0x130006. */
void ApplySecondSoundPatternAndPrompt(ArrangementScene *scene) {
    ApplySoundPatternSecondValues(scene, (u8) scene->pickerTrack);
    RestoreSoundControlGrid(scene);
    SetPromptTextImmediate(scene, GetMessageString(&gMessageBank, 0x130006));
}

/* Shows the main widget list and the two widgets at 0xC724, turns on the
 * animations of object0C84 and widgetsC724[1], and shows the list at 0xC124
 * when target_021a2b75 is set. Also stores 0x17 in word 4 (offset 0x10) of
 * the global at 020c94f4. */
void ShowSoundEditorControls(ArrangementScene *scene) {
    SetControlVisibility(&scene->widgetList, 1);
    target_020c94f4[4] = 0x17;
    SetAnimationActive(scene->object0C84, 1);
    SetControlVisibility(&scene->widgetsC724[0], 1);
    SetAnimationActive(&scene->widgetsC724[1], 1);
    if (target_021a2b75 == 0) {
        return;
    }
    SetControlVisibility(&scene->listC124, 1);
}

/* Shows the slot widgets of columns 2-9 again. */
void CallWithFlagTrue_021f32dc(ArrangementScene *scene) {
    SetSoundEditorPanelVisibilityWide_021f7428(scene, 1);
}

/* Turns off the scene's element at 0xD4C (the call passes no argument; r0
 * still holds `scene`), applies ApplySoundPatternThirdValues to the picker
 * track, restores the control grid and shows message 0x130041 for the rhythm
 * track or 0x130040 otherwise. */
void RefreshSoundPatternPrompt(ArrangementScene *scene) {
    HideElementAtD4C();
    ApplySoundPatternThirdValues(scene, (u8) scene->pickerTrack);
    RestoreSoundControlGrid(scene);
    if (scene->pickerTrack == MUSIC_RHYTHM_TRACK) {
        SetPromptTextImmediate(scene, GetMessageString(&gMessageBank, 0x130041));
        return;
    }
    SetPromptTextImmediate(scene, GetMessageString(&gMessageBank, 0x130040));
}
