typedef unsigned int u32;
typedef int s32;
#include "wwdiy/microgame_editor.h"

void PlaceDisplayObject();
void ShowEditorItemList();
void ShowRuleTextPage();
void ShowSetupStagePreview();
extern EditorCallback gNoCallback;   /* the empty callback */
extern s32 ShowRulePreviewPage();
extern s32 ShowSwitchPreviewPage();
extern s32 ShowFramePreviewPage();
extern s32 ShowExamplePage();
extern s32 ShowWinGroupTextPage();
extern s32 PositionEditorPanel_022041c0();
void RestoreEditorModeControls();

/* Places panel 0xEC00 at (0, 147), then lays out the panel of the current
 * state: the item list in the top state, the list and panel in states 1-2,
 * the cursor (ShowSetupStagePreview) in states 8, 9, 11, 22 and others, one
 * of four panel layouts or the list for most other states, and the
 * selection list for the win-condition groups. Ends with
 * RestoreEditorModeControls. */
void ActivateEditorPanelForMode(MicrogameEditor *editor) {
    PlaceDisplayObject(&editor->previewPanel, 0, 0x93);
    switch ((u32) editor->state.current) {
    default:
        break;
    case EDITOR_TOP:
        ShowEditorItemList(editor);
        break;
    case EDITOR_OBJECT_RULE:
    case EDITOR_LAYER_ORDER:
        ShowRuleTextPage(editor);
        PositionEditorPanel_022041c0(editor, gNoCallback);
        break;
    case EDITOR_START_POINT:
    case EDITOR_START_AREA:
    case EDITOR_START_ATTACH_POINT:
    case EDITOR_CONTACT_AREA:
    case EDITOR_GO_START_POINT:
    case EDITOR_GO_START_OBJECT_POINT:
    case EDITOR_GO_TARGET_POINT:
    case EDITOR_JUMP_POINT:
    case EDITOR_JUMP_AREA:
    case EDITOR_JUMP_OBJECT_POINT:
    case EDITOR_ROAM_AREA:
    case EDITOR_ROAM_SPEED:
    case EDITOR_TARGET_OBJECT_POINT:
        ShowSetupStagePreview(editor);
        break;
    case EDITOR_START_ART:
    case EDITOR_START_ART_PLAYBACK:
    case EDITOR_ART_TEST_ART:
    case EDITOR_ART_ACTION_ART:
    case EDITOR_ART_ACTION_PLAYBACK:
        ShowFramePreviewPage(editor);
        break;
    case EDITOR_START_PLACE_KIND:
    case EDITOR_START_POINT_OR_AREA:
    case EDITOR_START_OVERLAP:
    case EDITOR_PICK_CONDITION:
    case EDITOR_TAP_TARGET:
    case EDITOR_TIME_KIND:
    case EDITOR_TIME:
    case EDITOR_CONTACT_KIND:
    case EDITOR_TOUCH_SHAPE:
    case EDITOR_OVERLAP_SHAPE:
    case EDITOR_ART_TEST:
    case EDITOR_OUTCOME_TEST:
    case EDITOR_PICK_ACTION:
    case EDITOR_GO_START_KIND:
    case EDITOR_GO_START_POINT_OR_OBJECT:
    case EDITOR_JUMP_KIND:
    case EDITOR_JUMP_POINT_OR_AREA:
    case EDITOR_JUMP_OVERLAP:
    case EDITOR_ROAM_OVERLAP:
    case EDITOR_ART_ACTION:
    case EDITOR_SOUND_CATEGORY:
    case EDITOR_SOUND:
    case EDITOR_STAGE_EFFECT:
        ShowRuleTextPage(editor);
        break;
    case EDITOR_WIN_GROUP:
        ShowWinGroupTextPage(editor);
        break;
    case EDITOR_GO_DIRECTION:
    case EDITOR_GO_SPEED:
    case EDITOR_TARGET_SPEED:
        ShowRulePreviewPage(editor);
        break;
    case EDITOR_SWITCH_TEST:
    case EDITOR_SWITCH_ACTION:
    case EDITOR_WIN_SWITCH_TEST:
        ShowSwitchPreviewPage(editor);
        break;
    case EDITOR_TRAVEL_TYPE:
    case EDITOR_GO_DIRECTION_KIND:
    case EDITOR_ROAM_STYLE:
        ShowExamplePage(editor);
        break;
    }
    RestoreEditorModeControls(editor);
}

