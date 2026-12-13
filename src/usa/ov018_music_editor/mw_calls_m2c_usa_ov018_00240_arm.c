/* WarioWare D.I.Y., ARM946E-S. Types reflect observed access widths. */
/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ExitSceneAndClearFlag_021f3438 ov018_021f3438_usa_m2c
#define SetVisibleFalse_021f32ec ov018_021f32ec_usa_m2c
#define SetVisibleTrue_021f331c ov018_021f331c_usa_m2c
#define SetVisibleTrue_021f32fc ov018_021f32fc_usa_m2c
#define SetVisibleFalse_021f330c ov018_021f330c_usa_m2c
#define OpenPromptWithModeFlag_021f3378 ov018_021f3378_usa_m2c
#define SetSoundEditorPanelVisibilityNarrow_021f74d8 target_021f74d8
#define ReturnToPreviousScene target_020022b0
#define AnimatePromptTextFromTable target_02037cf8
/* NAMES END */
typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
#include "wwdiy/music_editor.h"

 ReturnToPreviousScene();
 AnimatePromptTextFromTable();
 SetSoundEditorPanelVisibilityNarrow_021f74d8();
extern u8 target_021a2b75;

/* Marks the scene dirty through the scene manager and clears
 * target_021a2b75. */
void ExitSceneAndClearFlag_021f3438(ArrangementScene *scene) {
    ReturnToPreviousScene(scene->sceneManager);
    if (target_021a2b75 != 0) {
        target_021a2b75 = 0;
    }
}

/* The next four show or hide the slot widgets of columns 3-8
 * (SetSoundEditorPanelVisibilityNarrow_021f74d8). This one hides them. */
void SetVisibleFalse_021f32ec(ArrangementScene *scene) {
    SetSoundEditorPanelVisibilityNarrow_021f74d8(scene, 0);
}

/* Shows them. */
void SetVisibleTrue_021f331c(ArrangementScene *scene) {
    SetSoundEditorPanelVisibilityNarrow_021f74d8(scene, 1);
}

/* Shows them. */
void SetVisibleTrue_021f32fc(ArrangementScene *scene) {
    SetSoundEditorPanelVisibilityNarrow_021f74d8(scene, 1);
}

/* Hides them. */
void SetVisibleFalse_021f330c(ArrangementScene *scene) {
    SetSoundEditorPanelVisibilityNarrow_021f74d8(scene, 0);
}

/* Animates the prompt text for `widget`, with entry 1 of the table when the
 * picker is on the rhythm track and entry 0 otherwise. */
void OpenPromptWithModeFlag_021f3378(ArrangementScene *scene, MusicWidget *widget) {
    s32 entry;

    if (scene->pickerTrack == MUSIC_RHYTHM_TRACK) {
        entry = 1;
    } else {
        entry = 0;
    }
    AnimatePromptTextFromTable(scene, widget, entry, 0);
}
