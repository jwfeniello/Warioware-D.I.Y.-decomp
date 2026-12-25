#include "generated/member_callback.h"
#include "wwdiy/microgame.h"
#include "wwdiy/microgame_editor.h"
#include "wwdiy/microgame_engine.h"
#include "wwdiy/save.h"
#include "wwdiy/save_access.h"
#include "wwdiy/scene.h"

typedef unsigned char u8;

extern "C" {
void AdvanceStepSequence(EditorStateMachine *, int);
void SetEditorPanelInputDisabled(MicrogameEditor *, bool disabled);
void SetControlVisibility(void *control, u8 visible);
void PlaceDisplayObject(EditorPanel *, short x, short y);
void StopSoundPlayer(void *sound, int fadeFrames);
void NNS_SndPlayerSetVolume(void *sound, int volume);
void PlaySoundIfEnabled(void *sound, int id);
void LoadScreenSoundGroup(void *, int group);
void SetMotionReverse(EditorControl *, int reverse);
void JumpObjectMotionToEnd(EditorControl *);
void JumpObjectMotionToForwardEnd(EditorControl *);
void JumpObjectMotionToMiddle(EditorControl *);
void ReturnMessageBar(MicrogameEditor *);
int IsSaveFlag2ClearOrEditLocked(void);
int GetObjectArtFrameCount(u8 *game, int object, int art);
int ReadRuleBits(const void *bits, int start, int width);
int ClampRuleValue(int value, int low, int high);
int CountRuleConditions(u8 *rule);
int CountRuleActions(u8 *rule);
int CountWinConditions(u8 *group);
void RefreshEditorObjectToolbar(MicrogameEditor *, int reset, int refresh, int mode);
void SelectEditorStageTab(MicrogameEditor *, void *button);
void ShowConditionKindIcon(MicrogameEditor *);
void ShowActionKindIcon(MicrogameEditor *);
void DrawMoveModeIconSprite(MicrogameEditor *);
void LoadEditorPanelTiles1180(MicrogameEditor *);
void LoadEditorPanelTiles3480(MicrogameEditor *);
/* These open a question. `back` is 1 when it is reached by going back. */
void LoadEditorRecordControls(MicrogameEditor *, int back);
void LoadEditorChoiceGrid(MicrogameEditor *, int back);
void LoadEditorObjectPosition(MicrogameEditor *, int back);
void LoadEditorRegionBounds(MicrogameEditor *, int back);
void OpenEditorListPanel(MicrogameEditor *, int back);
void OpenEditorRowChoice(MicrogameEditor *, int back);
void OpenEditorObjectChoice(MicrogameEditor *, int back);
void OpenEditorArtChoice(MicrogameEditor *, int back);
void OpenEditorArtPlaybackChoice(MicrogameEditor *, int back);
void OpenEditorTimeCondition(MicrogameEditor *, int back);
void OpenEditorDirectionChoice(MicrogameEditor *, int back);
void OpenEditorSpeedChoice(MicrogameEditor *, int back);
void OpenEditorSetupConfirmation(MicrogameEditor *, int back);
void OpenWinConditionGroupList(MicrogameEditor *, int back);
extern MemberCallbackRecord gNoCallback;
extern u8 gSound[];
}

#define NO_CALLBACK(field) (*(MemberCallbackRecord *)&(field) = gNoCallback)
#define EDITED_GAME gSaveManager.EditedGameSlot()
#define EDITED_RULE                                                              \
  (EDITED_GAME + GAME_RULES + editor->object * (int)sizeof(SavedObjectRules) + \
   editor->rule * (int)sizeof(SavedRule))
#define WINS_PER_GROUP 6

/* Goes to another state at once, and opens its question. */
#define SET_STATE(newState) (editor->state.next = (newState), AdvanceStepSequence(&editor->state, 0))
#define BACK_TO(newState, OpenQuestion) \
  SET_STATE(newState);                  \
  OpenQuestion(editor, 1)

/* The answers given so far, from the copy of the rule being edited. */
#define CONDITION_FIELD(bit, width, high) \
  ClampRuleValue(ReadRuleBits(&editor->editingRule.conditions[editor->conditionIndex], bit, width), 0, high)
#define ACTION_FIELD(bit, width, high) \
  ClampRuleValue(ReadRuleBits(&editor->editingRule.actions[editor->actionIndex], bit, width), 0, high)
#define CONDITION_KIND CONDITION_FIELD(RULE_KIND_BIT, RULE_KIND_WIDTH, CONDITION_OUTCOME)
#define CONTACT_TEST CONDITION_FIELD(4, 2, 1)   /* enum ContactTest */
#define CONTACT_SHAPE CONDITION_FIELD(CONTACT_CONDITION_SHAPE_BIT, CONTACT_CONDITION_SHAPE_WIDTH, 1)
#define ART_TEST CONDITION_FIELD(4, 8, 1)       /* enum AnimationTest */
#define ACTION_KIND ACTION_FIELD(RULE_KIND_BIT, RULE_KIND_WIDTH, ACTION_START_POSITION)
#define MOVE_MODE ACTION_FIELD(ACTION_MOVE_MODE_BIT, ACTION_MOVE_MODE_WIDTH, MOVE_FOLLOW)
#define START_PLACEMENT ACTION_FIELD(START_PLACEMENT_BIT, START_PLACEMENT_WIDTH, START_PLACEMENT_ATTACHED)
#define START_AREA_KIND ACTION_FIELD(7, 3, 1)   /* 0 a point, 1 an area */
#define GO_FROM_ELSEWHERE ACTION_FIELD(8, 2, 1) /* 0 where the object is */
#define GO_FROM_OBJECT ACTION_FIELD(10, 2, 1)   /* 0 a point, 1 another object */
#define GO_DIRECTION_KIND ACTION_FIELD(36, 2, 2) /* 0 a direction, 1 a random one, 2 to a point */
#define JUMP_TO_OBJECT ACTION_FIELD(8, 4, 1)    /* 0 a location, 1 another object */
#define JUMP_TO_AREA ACTION_FIELD(12, 3, 1)     /* 0 a point, 1 an area */
#define ART_ACTION_KIND ACTION_FIELD(4, 8, 1)   /* 0 change the art, 1 stop playing */
#define ART_ACTION_KIND_ANY ACTION_FIELD(4, 8, 2)
#define ART_ACTION_ART ACTION_FIELD(START_ART_BIT, START_ANIMATION_WIDTH, 3)

/* Sound group and music numbers (the editor's music plays on sound29E8). */
#define SOUND_GROUP_EDITOR 0x1e
#define MUSIC_EDITOR 0x168
#define MUSIC_CONDITION 0x16c
#define PLAY_MUSIC(id)                 \
  if (IsSaveFlag2ClearOrEditLocked()) \
  PlaySoundIfEnabled(editor->sound29E8, id)

/* Goes back a question, once the panel of the current one has slid away:
 * puts the timers and the music back to normal and opens the question
 * before, which may depend on the answers so far (an art of one frame has no
 * animation question, for instance). From the first one it returns to the
 * object or the rule view. AdvanceEditorRuleWizardState is the way forward. */
extern "C" void StepBackEditorRuleWizard(MicrogameEditor *editor, EditorPanel *panel) {
  if (editor->state.current == EDITOR_ASK_ACTION) {
    SetEditorPanelInputDisabled(editor, false);
  } else {
    NO_CALLBACK(panel->onUpdate);
    NO_CALLBACK(panel->onFinish);
    SetControlVisibility(panel, 0);
    PlaceDisplayObject(panel, 0, 0);
  }
  gScreens[SCREEN_SUB].bg3CharBase = 5;
  NO_CALLBACK(editor->panelF370.onUpdate);
  NO_CALLBACK(editor->panelF7E8.onUpdate);
  NO_CALLBACK(editor->examplePanel.onUpdate);
  SetControlVisibility(&editor->listPanelA, 0);
  StopSoundPlayer(editor->sound29E0, 0);
  NNS_SndPlayerSetVolume(editor->sound29E8, 0x7f);
  switch (editor->state.current) {
  case EDITOR_START_CONFIRM:
  case EDITOR_EDIT_CONDITION:
  case EDITOR_EDIT_ACTION:
  case EDITOR_EDIT_WIN_CONDITION:
    SetMotionReverse(&editor->controls2AC8[TOOLBAR_CONFIRM_BACK], 0);
    JumpObjectMotionToEnd(&editor->controls2AC8[TOOLBAR_CONFIRM_BACK]);
    break;
  }

  switch (editor->state.current) {
  case EDITOR_OBJECT_RULE:
  case EDITOR_WIN_GROUP:
    if (editor->state.current == EDITOR_WIN_GROUP)
      LoadScreenSoundGroup(gSound, SOUND_GROUP_EDITOR);
    SET_STATE(EDITOR_TOP);
    RefreshEditorObjectToolbar(editor, 1, 1, 0);
    PLAY_MUSIC(MUSIC_EDITOR);
    SelectEditorStageTab(editor, 0);
    ReturnMessageBar(editor);
    JumpObjectMotionToForwardEnd(&editor->controls2AC8[TOOLBAR_BACK]);
    JumpObjectMotionToForwardEnd(&editor->controls2AC8[TOOLBAR_EXIT]);
    SetMotionReverse(&editor->controls2AC8[TOOLBAR_EXIT], 1);
    JumpObjectMotionToMiddle(&editor->controls2AC8[TOOLBAR_EXIT]);
    JumpObjectMotionToForwardEnd(&editor->controls2AC8[TOOLBAR_LESSON_EXIT]);
    SetMotionReverse(&editor->controls2AC8[TOOLBAR_LESSON_EXIT], 1);
    JumpObjectMotionToMiddle(&editor->controls2AC8[TOOLBAR_LESSON_EXIT]);
    break;
  case EDITOR_START_ART:
    if (editor->newRule) {
      SET_STATE(EDITOR_TOP);
      RefreshEditorObjectToolbar(editor, 1, 1, 0);
      PLAY_MUSIC(MUSIC_EDITOR);
    } else {
      BACK_TO(EDITOR_OBJECT_RULE, LoadEditorRecordControls);
    }
    break;
  case EDITOR_START_ART_PLAYBACK:
    BACK_TO(EDITOR_START_ART, OpenEditorArtChoice);
    break;
  case EDITOR_START_PLACE_KIND:
    if (GetObjectArtFrameCount(EDITED_GAME, editor->object, editor->previewArt) != 1) {
      BACK_TO(EDITOR_START_ART_PLAYBACK, OpenEditorArtPlaybackChoice);
    } else {
      BACK_TO(EDITOR_START_ART, OpenEditorArtChoice);
    }
    LoadEditorPanelTiles3480(editor);
    break;
  case EDITOR_START_POINT_OR_AREA:
    BACK_TO(EDITOR_START_PLACE_KIND, OpenEditorRowChoice);
    break;
  case EDITOR_START_OVERLAP:
    BACK_TO(EDITOR_START_POINT_OR_AREA, OpenEditorRowChoice);
    break;
  case EDITOR_START_POINT:
    BACK_TO(EDITOR_START_POINT_OR_AREA, OpenEditorRowChoice);
    break;
  case EDITOR_START_AREA:
    BACK_TO(EDITOR_START_OVERLAP, OpenEditorRowChoice);
    break;
  case EDITOR_START_ATTACH_OBJECT:
    BACK_TO(EDITOR_START_PLACE_KIND, OpenEditorRowChoice);
    break;
  case EDITOR_START_ATTACH_POINT:
    BACK_TO(EDITOR_START_ATTACH_OBJECT, OpenEditorObjectChoice);
    break;
  case EDITOR_START_CONFIRM:
    switch (START_PLACEMENT) {
    case 0:
      switch (START_AREA_KIND) {
      case 0:
        BACK_TO(EDITOR_START_POINT, LoadEditorObjectPosition);
        break;
      case 1:
        BACK_TO(EDITOR_START_AREA, LoadEditorRegionBounds);
        break;
      }
      break;
    case 1:
      BACK_TO(EDITOR_START_ATTACH_POINT, LoadEditorObjectPosition);
      break;
    }
    break;
  case EDITOR_RULE_ITEM:
    BACK_TO(EDITOR_OBJECT_RULE, LoadEditorRecordControls);
    break;
  case EDITOR_PICK_CONDITION: {
    int count = CountRuleConditions(EDITED_RULE);
    if ((editor->newRule || editor->newItem) && editor->conditionIndex >= count) {
      BACK_TO(EDITOR_EDIT_CONDITION, OpenEditorSetupConfirmation);
      ShowConditionKindIcon(editor);
    } else if (editor->newRule || editor->rule == 0) {
      BACK_TO(EDITOR_OBJECT_RULE, LoadEditorRecordControls);
    } else {
      BACK_TO(EDITOR_RULE_ITEM, OpenEditorListPanel);
    }
    break;
  }
  case EDITOR_TAP_TARGET:
    BACK_TO(EDITOR_PICK_CONDITION, LoadEditorChoiceGrid);
    break;
  case EDITOR_TIME_KIND:
    BACK_TO(EDITOR_PICK_CONDITION, LoadEditorChoiceGrid);
    break;
  case EDITOR_TIME:
    BACK_TO(EDITOR_TIME_KIND, OpenEditorRowChoice);
    break;
  case EDITOR_CONTACT_KIND:
    BACK_TO(EDITOR_PICK_CONDITION, LoadEditorChoiceGrid);
    break;
  case EDITOR_TOUCH_SHAPE:
  case EDITOR_OVERLAP_SHAPE:
    BACK_TO(EDITOR_CONTACT_KIND, OpenEditorRowChoice);
    break;
  case EDITOR_CONTACT_OBJECT:
  case EDITOR_CONTACT_AREA:
    switch (CONTACT_TEST) {
    case 0:
      SET_STATE(EDITOR_TOUCH_SHAPE);
      break;
    case 1:
      SET_STATE(EDITOR_OVERLAP_SHAPE);
      break;
    }
    OpenEditorRowChoice(editor, 1);
    break;
  case EDITOR_SWITCH_OBJECT:
    BACK_TO(EDITOR_PICK_CONDITION, LoadEditorChoiceGrid);
    break;
  case EDITOR_SWITCH_TEST:
    BACK_TO(EDITOR_SWITCH_OBJECT, OpenEditorObjectChoice);
    break;
  case EDITOR_ART_TEST:
    BACK_TO(EDITOR_PICK_CONDITION, LoadEditorChoiceGrid);
    break;
  case EDITOR_ART_TEST_ART:
    BACK_TO(EDITOR_ART_TEST, OpenEditorRowChoice);
    break;
  case EDITOR_OUTCOME_TEST:
    BACK_TO(EDITOR_PICK_CONDITION, LoadEditorChoiceGrid);
    break;
  case EDITOR_EDIT_CONDITION:
    switch (CONDITION_KIND) {
    case CONDITION_TOUCH:
      BACK_TO(EDITOR_TAP_TARGET, OpenEditorRowChoice);
      break;
    case CONDITION_TIME:
      BACK_TO(EDITOR_TIME, OpenEditorTimeCondition);
      break;
    case CONDITION_CONTACT:
      switch (CONTACT_SHAPE) {
      case 0:
        BACK_TO(EDITOR_CONTACT_OBJECT, OpenEditorObjectChoice);
        break;
      case 1:
        BACK_TO(EDITOR_CONTACT_AREA, LoadEditorRegionBounds);
        break;
      }
      break;
    case CONDITION_SWITCH:
      BACK_TO(EDITOR_SWITCH_TEST, OpenEditorRowChoice);
      break;
    case CONDITION_ANIMATION:
      switch (ART_TEST) {
      case 0:
        BACK_TO(EDITOR_ART_TEST_ART, OpenEditorArtChoice);
        break;
      case 1:
        BACK_TO(EDITOR_ART_TEST, OpenEditorRowChoice);
        break;
      }
      break;
    case CONDITION_OUTCOME:
      BACK_TO(EDITOR_OUTCOME_TEST, LoadEditorChoiceGrid);
      break;
    }
    break;
  case EDITOR_ASK_ACTION:
    BACK_TO(EDITOR_EDIT_CONDITION, OpenEditorSetupConfirmation);
    PLAY_MUSIC(MUSIC_CONDITION);
    break;
  case EDITOR_PICK_ACTION: {
    int count = CountRuleActions(EDITED_RULE);
    if ((editor->newRule || editor->newItem) && editor->actionIndex >= count) {
      BACK_TO(EDITOR_EDIT_ACTION, OpenEditorSetupConfirmation);
      ShowActionKindIcon(editor);
      DrawMoveModeIconSprite(editor);
    } else if (editor->newRule) {
      editor->editingCondition = 1;
      BACK_TO(EDITOR_EDIT_CONDITION, OpenEditorSetupConfirmation);
      LoadEditorPanelTiles1180(editor);
      ShowConditionKindIcon(editor);
      PLAY_MUSIC(MUSIC_CONDITION);
    } else {
      BACK_TO(EDITOR_RULE_ITEM, OpenEditorListPanel);
    }
    break;
  }
  case EDITOR_TRAVEL_TYPE:
    BACK_TO(EDITOR_PICK_ACTION, LoadEditorChoiceGrid);
    break;
  case EDITOR_GO_START_KIND:
    BACK_TO(EDITOR_TRAVEL_TYPE, LoadEditorChoiceGrid);
    break;
  case EDITOR_GO_START_POINT_OR_OBJECT:
    BACK_TO(EDITOR_GO_START_KIND, OpenEditorRowChoice);
    break;
  case EDITOR_GO_START_POINT:
    BACK_TO(EDITOR_GO_START_POINT_OR_OBJECT, OpenEditorRowChoice);
    break;
  case EDITOR_GO_START_OBJECT:
    BACK_TO(EDITOR_GO_START_POINT_OR_OBJECT, OpenEditorRowChoice);
    break;
  case EDITOR_GO_START_OBJECT_POINT:
    BACK_TO(EDITOR_GO_START_OBJECT, OpenEditorObjectChoice);
    break;
  case EDITOR_GO_DIRECTION_KIND:
    switch (GO_FROM_ELSEWHERE) {
    case 0:
      BACK_TO(EDITOR_GO_START_KIND, OpenEditorRowChoice);
      break;
    case 1:
      switch (GO_FROM_OBJECT) {
      case 0:
        BACK_TO(EDITOR_GO_START_POINT, LoadEditorObjectPosition);
        break;
      case 1:
        BACK_TO(EDITOR_GO_START_OBJECT_POINT, LoadEditorObjectPosition);
        break;
      }
      break;
    }
    break;
  case EDITOR_GO_TARGET_POINT:
  case EDITOR_GO_DIRECTION:
    BACK_TO(EDITOR_GO_DIRECTION_KIND, OpenEditorRowChoice);
    break;
  case EDITOR_GO_SPEED:
    switch (GO_DIRECTION_KIND) {
    case 0:
      BACK_TO(EDITOR_GO_DIRECTION, OpenEditorDirectionChoice);
      break;
    case 1:
      BACK_TO(EDITOR_GO_DIRECTION_KIND, OpenEditorRowChoice);
      break;
    case 2:
      BACK_TO(EDITOR_GO_TARGET_POINT, LoadEditorObjectPosition);
      break;
    }
    break;
  case EDITOR_JUMP_KIND:
    BACK_TO(EDITOR_TRAVEL_TYPE, LoadEditorChoiceGrid);
    break;
  case EDITOR_JUMP_POINT_OR_AREA:
    BACK_TO(EDITOR_JUMP_KIND, OpenEditorRowChoice);
    break;
  case EDITOR_JUMP_OVERLAP:
  case EDITOR_JUMP_POINT:
    BACK_TO(EDITOR_JUMP_POINT_OR_AREA, OpenEditorRowChoice);
    break;
  case EDITOR_JUMP_AREA:
    BACK_TO(EDITOR_JUMP_OVERLAP, OpenEditorRowChoice);
    break;
  case EDITOR_JUMP_OBJECT:
    BACK_TO(EDITOR_JUMP_KIND, OpenEditorRowChoice);
    break;
  case EDITOR_JUMP_OBJECT_POINT:
    BACK_TO(EDITOR_JUMP_OBJECT, OpenEditorObjectChoice);
    break;
  case EDITOR_SWAP_OBJECT:
    BACK_TO(EDITOR_TRAVEL_TYPE, LoadEditorChoiceGrid);
    break;
  case EDITOR_ROAM_STYLE:
    BACK_TO(EDITOR_TRAVEL_TYPE, LoadEditorChoiceGrid);
    break;
  case EDITOR_ROAM_OVERLAP:
    BACK_TO(EDITOR_ROAM_STYLE, LoadEditorChoiceGrid);
    break;
  case EDITOR_ROAM_AREA:
    BACK_TO(EDITOR_ROAM_OVERLAP, OpenEditorRowChoice);
    break;
  case EDITOR_ROAM_SPEED:
    BACK_TO(EDITOR_ROAM_AREA, LoadEditorRegionBounds);
    break;
  case EDITOR_TARGET_OBJECT:
    BACK_TO(EDITOR_TRAVEL_TYPE, LoadEditorChoiceGrid);
    break;
  case EDITOR_TARGET_OBJECT_POINT:
    BACK_TO(EDITOR_TARGET_OBJECT, OpenEditorObjectChoice);
    break;
  case EDITOR_TARGET_SPEED:
    BACK_TO(EDITOR_TARGET_OBJECT_POINT, LoadEditorObjectPosition);
    break;
  case EDITOR_SWITCH_ACTION:
    BACK_TO(EDITOR_PICK_ACTION, LoadEditorChoiceGrid);
    break;
  case EDITOR_ART_ACTION:
    BACK_TO(EDITOR_PICK_ACTION, LoadEditorChoiceGrid);
    break;
  case EDITOR_ART_ACTION_ART:
    BACK_TO(EDITOR_ART_ACTION, OpenEditorRowChoice);
    break;
  case EDITOR_ART_ACTION_PLAYBACK:
    switch (ART_ACTION_KIND) {
    case 0:
      BACK_TO(EDITOR_ART_ACTION_ART, OpenEditorArtChoice);
      break;
    case 1:
      BACK_TO(EDITOR_ART_ACTION, OpenEditorRowChoice);
      break;
    }
    break;
  case EDITOR_SOUND_CATEGORY:
    BACK_TO(EDITOR_PICK_ACTION, LoadEditorChoiceGrid);
    break;
  case EDITOR_SOUND:
    BACK_TO(EDITOR_SOUND_CATEGORY, LoadEditorChoiceGrid);
    break;
  case EDITOR_STAGE_EFFECT:
    BACK_TO(EDITOR_PICK_ACTION, LoadEditorChoiceGrid);
    break;
  case EDITOR_EDIT_ACTION:
    switch (ACTION_KIND) {
    case ACTION_MOVE:
      switch (MOVE_MODE) {
      case MOVE_TRAVEL:
        BACK_TO(EDITOR_GO_SPEED, OpenEditorSpeedChoice);
        break;
      case MOVE_STOP:
        BACK_TO(EDITOR_TRAVEL_TYPE, LoadEditorChoiceGrid);
        break;
      case MOVE_PLACE:
        switch (JUMP_TO_OBJECT) {
        case 0:
          switch (JUMP_TO_AREA) {
          case 0:
            BACK_TO(EDITOR_JUMP_POINT, LoadEditorObjectPosition);
            break;
          case 1:
            BACK_TO(EDITOR_JUMP_AREA, LoadEditorRegionBounds);
            break;
          }
          break;
        case 1:
          BACK_TO(EDITOR_JUMP_OBJECT_POINT, LoadEditorObjectPosition);
          break;
        }
        break;
      case MOVE_SWAP:
        BACK_TO(EDITOR_SWAP_OBJECT, OpenEditorObjectChoice);
        break;
      case MOVE_IN_AREA:
        BACK_TO(EDITOR_ROAM_SPEED, OpenEditorSpeedChoice);
        break;
      case MOVE_FOLLOW:
        BACK_TO(EDITOR_TARGET_SPEED, OpenEditorSpeedChoice);
        break;
      }
      break;
    case ACTION_SWITCH:
      BACK_TO(EDITOR_SWITCH_ACTION, OpenEditorRowChoice);
      break;
    case ACTION_LOSE:
      BACK_TO(EDITOR_PICK_ACTION, LoadEditorChoiceGrid);
      break;
    case ACTION_ANIMATION:
      if (ART_ACTION_KIND_ANY == 0) {
        u8 *game = EDITED_GAME;
        int art = ART_ACTION_ART;
        if (GetObjectArtFrameCount(game, editor->object, art) == 1) {
          BACK_TO(EDITOR_ART_ACTION_ART, OpenEditorArtChoice);
        } else {
          BACK_TO(EDITOR_ART_ACTION_PLAYBACK, OpenEditorArtPlaybackChoice);
        }
      } else {
        BACK_TO(EDITOR_ART_ACTION, OpenEditorRowChoice);
      }
      break;
    case ACTION_SOUND:
      BACK_TO(EDITOR_SOUND, LoadEditorChoiceGrid);
      break;
    case ACTION_EFFECT:
      BACK_TO(EDITOR_STAGE_EFFECT, LoadEditorChoiceGrid);
      break;
    }
    break;
  case EDITOR_WIN_CONDITION:
    BACK_TO(EDITOR_WIN_GROUP, OpenWinConditionGroupList);
    break;
  case EDITOR_PICK_WIN_CONDITION: {
    int count = CountWinConditions(EDITED_GAME + GAME_WIN_CONDITIONS + editor->rule * WINS_PER_GROUP);
    if ((editor->newRule || editor->newItem) && editor->conditionIndex >= count) {
      BACK_TO(EDITOR_EDIT_WIN_CONDITION, OpenEditorSetupConfirmation);
    } else if (editor->newRule) {
      BACK_TO(EDITOR_WIN_GROUP, OpenWinConditionGroupList);
    } else {
      BACK_TO(EDITOR_WIN_CONDITION, OpenEditorListPanel);
    }
    break;
  }
  case EDITOR_WIN_SWITCH_TEST:
    BACK_TO(EDITOR_PICK_WIN_CONDITION, OpenEditorObjectChoice);
    break;
  case EDITOR_EDIT_WIN_CONDITION:
    BACK_TO(EDITOR_WIN_SWITCH_TEST, OpenEditorRowChoice);
    break;
  }
}
