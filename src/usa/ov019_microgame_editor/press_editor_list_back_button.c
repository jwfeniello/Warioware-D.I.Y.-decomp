typedef int s32;
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"

void PlaySoundEffect();
void SetMotionReverse();
void ShowButtonStateAndPlaySound();
void SlideEditorControl_022030bc();
void PositionEditorPanel_02204278();
void SetEditorWideMaps();
void SetEditorTallMaps();
extern EditorCallback gNoCallback;   /* the empty callback */
extern u8 gSaveManagerHigh[];
s32 CountActiveMicrogameObjects();

/* The game being edited: the pointer at data_021cad24 + 0xB2C (CurrentGame).
 * The relocation names data_021cad24, so it is addressed from there. */
#define EDITED_GAME (*(void **)((u8 *)gSaveManagerHigh + 0xB2C))

/* Leaves the rule list or the win-condition groups: plays `button`, clears
 * the object selection, starts the panel transition, switches the input
 * mode (2 from the rule list, 1 from the win-condition groups) and slides
 * the rule panel. Then sets the toolbar (controls2AC8) for the object view:
 * [4], [23]-[25] and panel 0x55E8 active, [5] when there are at least two
 * objects, the rule buttons [3], [6]-[8], [19]-[22] inactive. Plays sound
 * effect 6. */
void PressEditorListBackButton(MicrogameEditor *editor, EditorControl *button) {
    s32 state;
    s32 severalObjects;

    ShowButtonStateAndPlaySound(editor, button, 0, 1, 0);
    editor->object = -1;
    editor->chosenObject = -1;
    editor->control.flags = (u8) (editor->control.flags | CONTROL_BUSY);
    state = editor->state.current;
    switch (state) {
    case EDITOR_OBJECT_RULE:
        SetEditorTallMaps(editor);
        SlideEditorControl_022030bc(editor, &editor->rulePanel, 0);
        break;
    case EDITOR_WIN_GROUP:
        SetEditorWideMaps(editor);
        SlideEditorControl_022030bc(editor, &editor->rulePanel, 1);
        break;
    }
    SetMotionReverse(&editor->controls2AC8[TOOLBAR_WIN_CONDITIONS], 1);
    if (CountActiveMicrogameObjects(EDITED_GAME) >= 2) {
        severalObjects = 1;
    } else {
        severalObjects = 0;
    }
    SetMotionReverse(&editor->controls2AC8[TOOLBAR_LAYER_ORDER], severalObjects);
    SetMotionReverse(&editor->controls2AC8[TOOLBAR_VIEW_BACK], 0);
    SetMotionReverse(&editor->controls2AC8[TOOLBAR_ADD], 0);
    SetMotionReverse(&editor->controls2AC8[TOOLBAR_EDIT], 0);
    SetMotionReverse(&editor->controls2AC8[TOOLBAR_VIEW], 0);
    SetMotionReverse(&editor->controls2AC8[TOOLBAR_DELETE], 0);
    SetMotionReverse(&editor->controls2AC8[TOOLBAR_MOVE_UP], 0);
    SetMotionReverse(&editor->controls2AC8[TOOLBAR_MOVE_DOWN], 0);
    SetMotionReverse(&editor->controls2AC8[TOOLBAR_COPY], 0);
    SetMotionReverse(&editor->controls2AC8[TOOLBAR_LESSON_LEAVE], 1);
    SetMotionReverse(&editor->controls2AC8[TOOLBAR_LESSON_HINT_1], 1);
    SetMotionReverse(&editor->controls2AC8[TOOLBAR_LESSON_HINT_2], 1);
    SetMotionReverse(&editor->panel55E8, 1);
    PositionEditorPanel_02204278(editor, gNoCallback);
    PlaySoundEffect(editor->soundEffects, 6);
}
