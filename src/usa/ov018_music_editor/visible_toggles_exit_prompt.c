typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

 ReturnToPreviousScene();
 ShowTimedButtonHint();
 SetSoundEditorPanelVisibilityNarrow();
extern u8 target_021a2b75;

/* Marks the scene dirty through the scene manager and clears
 * target_021a2b75. */
void ExitSceneAndClearFlag(ArrangementScene *scene) {
    ReturnToPreviousScene(scene->sceneManager);
    if (target_021a2b75 != 0) {
        target_021a2b75 = 0;
    }
}

/* The next four show or hide the slot widgets of columns 3-8
 * (SetSoundEditorPanelVisibilityNarrow). This one hides them. */
void HideNarrowSlotWidgetsA(ArrangementScene *scene) {
    SetSoundEditorPanelVisibilityNarrow(scene, 0);
}

/* Shows them. */
void ShowNarrowSlotWidgetsB(ArrangementScene *scene) {
    SetSoundEditorPanelVisibilityNarrow(scene, 1);
}

/* Shows them. */
void ShowNarrowSlotWidgetsA(ArrangementScene *scene) {
    SetSoundEditorPanelVisibilityNarrow(scene, 1);
}

/* Hides them. */
void HideNarrowSlotWidgetsB(ArrangementScene *scene) {
    SetSoundEditorPanelVisibilityNarrow(scene, 0);
}

/* Animates the prompt text for `widget`, with entry 1 of the table when the
 * picker is on the rhythm track and entry 0 otherwise. */
void ShowArrangementButtonHint(ArrangementScene *scene, MusicWidget *widget) {
    s32 entry;

    if (scene->pickerTrack == MUSIC_RHYTHM_TRACK) {
        entry = 1;
    } else {
        entry = 0;
    }
    ShowTimedButtonHint(scene, widget, entry, 0);
}
