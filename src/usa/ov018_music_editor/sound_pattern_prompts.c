typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

 SetControlVisibility();
 SetMotionReverse();
 ShowBarTextThenDefault();
 SlideHelpTextOut();
 RestoreSoundControlGrid();
 RestoreSavedTrackVolumes();
 RestoreSavedTrackPans();
 RestoreSavedTrackInstruments();
 SetSoundEditorPanelVisibilityWide_021f7428();
extern s32 gScreens[];
extern s32 gMessageBank;
extern u8 target_021a2b75;
s32 GetMessageString();

/* Shows the slot widgets of columns 2-9 again. */
void CallWithFlagTrue_021f3264(ArrangementScene *scene) {
    SetSoundEditorPanelVisibilityWide_021f7428(scene, 1);
}

/* Applies RestoreSavedTrackVolumes to the picker track, restores the
 * control grid and shows message 0x130053. */
void ApplyFirstSoundPatternAndPrompt(ArrangementScene *scene) {
    RestoreSavedTrackVolumes(scene, (u8) scene->pickerTrack);
    RestoreSoundControlGrid(scene);
    ShowBarTextThenDefault(scene, GetMessageString(&gMessageBank, 0x130053));
}

/* The same with RestoreSavedTrackPans and message 0x130006. */
void ApplySecondSoundPatternAndPrompt(ArrangementScene *scene) {
    RestoreSavedTrackPans(scene, (u8) scene->pickerTrack);
    RestoreSoundControlGrid(scene);
    ShowBarTextThenDefault(scene, GetMessageString(&gMessageBank, 0x130006));
}

/* Shows the main widget list and the two widgets at 0xC724, turns on the
 * animations of object0C84 and widgetsC724[1], and shows the list at 0xC124
 * when target_021a2b75 is set. Also stores 0x17 in word 4 (offset 0x10) of
 * the global at 020c94f4. */
void ShowSoundEditorControls(ArrangementScene *scene) {
    SetControlVisibility(&scene->widgetList, 1);
    gScreens[4] = 0x17;
    SetMotionReverse(scene->object0C84, 1);
    SetControlVisibility(&scene->widgetsC724[0], 1);
    SetMotionReverse(&scene->widgetsC724[1], 1);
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
 * still holds `scene`), applies RestoreSavedTrackInstruments to the picker
 * track, restores the control grid and shows message 0x130041 for the rhythm
 * track or 0x130040 otherwise. */
void RefreshSoundPatternPrompt(ArrangementScene *scene) {
    SlideHelpTextOut();
    RestoreSavedTrackInstruments(scene, (u8) scene->pickerTrack);
    RestoreSoundControlGrid(scene);
    if (scene->pickerTrack == MUSIC_RHYTHM_TRACK) {
        ShowBarTextThenDefault(scene, GetMessageString(&gMessageBank, 0x130041));
        return;
    }
    ShowBarTextThenDefault(scene, GetMessageString(&gMessageBank, 0x130040));
}
