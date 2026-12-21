typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern u8 *gSaveWriteRecord;  /* CurrentGame: the game being edited */
int ReadRuleBits(const void *bits, int start, int width), ClampRuleValue(int, int, int),
    ReadSignedRuleBits(const void *bits, int start, int width), GetDisplayObjectX(EditorPanel *),
    IsObjectRuleSlotUsed(u8 *game, int object, int rule), IsSaveFlag2ClearOrEditLocked();
void SetEditorBgMode1(MicrogameEditor *), SetControlVisibility(EditorControl *, int),
    PlaceDisplayObjectAt(EditorControl *, EditorControl *),
    ShowSlidingEditorControl_02203498(MicrogameEditor *, EditorPanel *, int reverse, int horizontal),
    ShowObjectInfoPanel(MicrogameEditor *), SetMotionReverse(EditorControl *, int),
    JumpObjectMotionToEnd(EditorControl *), LoadEditorBackgrounds(MicrogameEditor *, int),
    PlaySoundIfEnabled(u8 *sound, int),
    DrawObjectRuleList(MicrogameEditor *), LoadObjectViewCornerIcon(MicrogameEditor *),
    LoadRuleCornerIcon(MicrogameEditor *), LoadEditorModePanelTilemapA(MicrogameEditor *),
    RefreshObjectSlotEditButtons(MicrogameEditor *), RefreshObjectAnimationSlotPreviews(MicrogameEditor *);
}

/* Fields of rule 0 read here (bit start, width). */
#define START_ART 12, 8        /* action 0: the start art (previewArt) */
#define START_PLAYBACK 20, 8   /* action 0: the art's playback (`option`) */
#define START_SPEED 28, 8      /* action 0: the art's speed (artSpeed) */
#define START_X 17, 10         /* action 1: start position, signed */
#define START_Y 27, 10
/* Field reads with the bit and width given by one of the macros above.
 * The port build counts call arguments in the source text, where such a
 * call shows two; through these wrappers it is not miscounted. */
#define READ_FIELD(bits, field) ReadRuleBits(bits, field)
#define READ_SIGNED_FIELD(bits, field) ReadSignedRuleBits(bits, field)
#define TOOLBAR(i) controls2AC8[i]
#define RULE_CURSOR ruleButtons[6]
#define RULE_LIST_SOUND 362

/* Stores a clamped value. The plain assignment compiles differently. */
template <class Out, class A0, class A1, class A2>
inline void storeClampedValue(Out &output, A0 value, A1 min, A2 max) {
  output = ClampRuleValue(value, min, max);
}

/* Opens the rule list of the selected object. Reads the object's start
 * settings from its rule 0: previewArt (0-3), option (0-2), artSpeed
 * (0-4) from action 0 and the start position into savedArea[0], [1] from
 * action 1. Clears item and savedListScroll, sets chosenObject to the
 * object and the scene control's CONTROL_BUSY, sets input mode 1, puts
 * the rule cursor on the selected rule's button and slides rulePanel in
 * (`refresh` reverses the direction). Shows the object info panel if it
 * is off screen (x 256). Toolbar: [2] active, [3] when the rule's slot is
 * used, [9], [11], [15]-[18], [28], [29] inactive. Redraws the rule rows
 * and tiles and the edit buttons; with `refresh`, also the art previews
 * of chosenObject. Plays sound 362 on sound29E8 when the scene is
 * enabled. */
extern "C" void LoadEditorRecordControls(MicrogameEditor *editor, int refresh) {
  SavedRule *startRule;
  u8 **const game = &gSaveWriteRecord;
  int *object = &editor->object;
  startRule = (SavedRule *)(*game + GAME_RULES + *object * GAME_RULES_PER_OBJECT);
  editor->previewArt = ClampRuleValue(READ_FIELD(&startRule->actions[0], START_ART), 0, 3);
  editor->option = ClampRuleValue(READ_FIELD(&startRule->actions[0], START_PLAYBACK), 0, 2);
  storeClampedValue(editor->artSpeed, READ_FIELD(&startRule->actions[0], START_SPEED), 0, 4);
  editor->savedArea[0] = READ_SIGNED_FIELD(&startRule->actions[1], START_X);
  editor->savedArea[1] = READ_SIGNED_FIELD(&startRule->actions[1], START_Y);
  editor->item = 0;
  editor->savedListScroll = 0;
  editor->chosenObject = *object;
  editor->control.flags |= CONTROL_BUSY;
  SetEditorBgMode1(editor);
  SetControlVisibility(&editor->RULE_CURSOR, 1);
  PlaceDisplayObjectAt(&editor->RULE_CURSOR, &editor->ruleButtons[editor->rule]);
  ShowSlidingEditorControl_02203498(editor, &editor->rulePanel, refresh, 1);
  if (GetDisplayObjectX(&editor->objectInfoPanel) == 256)
    ShowObjectInfoPanel(editor);
  SetMotionReverse(&editor->TOOLBAR(2), 1);
  SetMotionReverse(&editor->TOOLBAR(3), IsObjectRuleSlotUsed(*game, editor->object, editor->rule));
  SetMotionReverse(&editor->TOOLBAR(9), 0);
  SetMotionReverse(&editor->TOOLBAR(11), 0);
  SetMotionReverse(&editor->TOOLBAR(15), 0);
  SetMotionReverse(&editor->TOOLBAR(16), 0);
  SetMotionReverse(&editor->TOOLBAR(17), 0);
  SetMotionReverse(&editor->TOOLBAR(18), 0);
  SetMotionReverse(&editor->TOOLBAR(28), 0);
  SetMotionReverse(&editor->TOOLBAR(29), 0);
  JumpObjectMotionToEnd(&editor->TOOLBAR(15));
  LoadEditorBackgrounds(editor, 0);
  DrawObjectRuleList(editor);
  LoadObjectViewCornerIcon(editor);
  LoadRuleCornerIcon(editor);
  LoadEditorModePanelTilemapA(editor);
  RefreshObjectSlotEditButtons(editor);
  if (refresh)
    RefreshObjectAnimationSlotPreviews(editor);
  if (IsSaveFlag2ClearOrEditLocked())
    PlaySoundIfEnabled(editor->sound29E8, RULE_LIST_SOUND);
}
