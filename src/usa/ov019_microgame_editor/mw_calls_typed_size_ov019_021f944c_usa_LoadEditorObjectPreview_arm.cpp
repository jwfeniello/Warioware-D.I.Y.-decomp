/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define StartEditorSwitchPreview ov019_021f944c_usa_LoadEditorObjectPreview
#define ClampUnsigned_021e389c target_021e389c
#define SetControlVisibility target_0200ea20
#define SetEntryAnimation target_02011960
#define GetObjectSize target_02030fec
#define gSaveWriteRecord target_021cb850
#define gMicrogameEditorCallbacks target_0220b5e0
#define SetDisplaySpriteStartArt target_02032fd8
#define ReadRuleBits target_0202d690
#define RestartSpriteImageAnimation target_02011910
#define SetMotionOffset target_0200e560
#define IsObjectInFrontOf target_02031b7c
/* NAMES END */
#include "generated/member_callback.h"
typedef unsigned char u8;
typedef int s32;
typedef unsigned u32;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern u8 *gSaveWriteRecord;  /* CurrentGame: the game being edited */
extern MemberCallbackRecord gMicrogameEditorCallbacks[];  /* the editor's member callbacks */
void RestartSpriteImageAnimation(u8 *), SetDisplaySpriteStartArt(EditorSprite *, u8 *game, int object),
    SetMotionOffset(u8 *, short, short), SetControlVisibility(void *, int);
int IsObjectInFrontOf(u8 *, int, int), ClampUnsigned_021e389c(int, int, int),
    ReadRuleBits(const void *bits, int start, int width);
}
extern "C" {
void SetEntryAnimation(EditorControl *, int, int);
int GetObjectSize(u8 *game, int object);
}

/* Fields read here (bit start, width). */
#define SWITCH_CONDITION_OBJECT 0xC, 4   /* object of a switch condition */
#define WIN_CONDITION_OBJECT 4, 4        /* object of a win condition */
#define START_PLAYBACK 0x14, 8           /* rule 0 action 0: the art's playback (`option`) */
#define START_SPEED 0x1C, 8              /* rule 0 action 0: the art's speed (artSpeed) */
/* Field reads with the bit and width given by one of the macros above.
 * The port build counts call arguments in the source text, where such a
 * call shows two; through these wrappers it is not miscounted. */
#define READ_FIELD(bits, field) ReadRuleBits(bits, field)
#define READ_SIGNED_FIELD(bits, field) ReadSignedRuleBits(bits, field)
#define SWITCH_PREVIEW_CALLBACK 75

/* Sets up the switch preview on panelF7E8 for the switch settings: state
 * 24 (a switch condition: on for picked values 1 and 2), 56 (the selected
 * object: on for value 0) and 67 (a win condition: on for value 0). Shows
 * panelF7E8 and spriteFD10 with the object, its start art playback and
 * speed from its rule 0 and switchOn set as above; gives controlsF8C0[0]
 * the object's icon animation (GetObjectSize) and
 * controlsF8C0[2] animation 0 when on, 1 when off; clears
 * controlsF8C0[2].imageF4 and the panel's time, and sets the panel's
 * onUpdate to callback 75. Does nothing in other states. */
extern "C" void StartEditorSwitchPreview(MicrogameEditor *editor) {

  s32 value;
  s32 state;

  SavedRule *startRule;
  s32 offAnimation;
  u32 object;
  u8 on24;
  u8 on56;
  u8 on67;

  state = editor->state.current;
  object = -1U;
  switch (state) {
  case EDITOR_SWITCH_TEST:
    value = editor->pickedValue;
    on24 = 1;
    if ((value != 1) && (value != 2)) {
      on24 = 0;
    }
    editor->spriteFD10.switchOn = on24;
    object = ClampUnsigned_021e389c(
        READ_FIELD(&editor->editingRule.conditions[editor->conditionIndex], SWITCH_CONDITION_OBJECT),
        0U, 0xEU);
    break;
  case EDITOR_SWITCH_ACTION:
    if (editor->pickedValue == 0) {
      on56 = 1;
    } else {
      on56 = 0;
    }
    editor->spriteFD10.switchOn = on56;
    object = editor->object;
    break;
  case EDITOR_WIN_SWITCH_TEST:
    if (editor->pickedValue == 0) {
      on67 = 1;
    } else {
      on67 = 0;
    }
    editor->spriteFD10.switchOn = on67;
    object = READ_FIELD(&editor->editingWinGroup.conditions[editor->conditionIndex], WIN_CONDITION_OBJECT);
    break;
  }
  if (object != -1U) {
    SetControlVisibility(&editor->panelF7E8, 1);
    SetControlVisibility(&editor->spriteFD10, 1);
    u8 **const model = &gSaveWriteRecord;
    SetDisplaySpriteStartArt(&editor->spriteFD10, (*model), object);
    startRule = (SavedRule *)((object * GAME_RULES_PER_OBJECT) + (s32)((*model) + GAME_RULES));
    editor->spriteFD10.playback =
        ClampUnsigned_021e389c(READ_FIELD(&startRule->actions[0], START_PLAYBACK), 0U, 2U);
    editor->spriteFD10.speedOverride =
        ClampUnsigned_021e389c(READ_FIELD(&startRule->actions[0], START_SPEED), 0U, 4U);
    SetEntryAnimation(&editor->controlsF8C0[0], 0, GetObjectSize((*model), object));
    if (editor->spriteFD10.switchOn == 0) {
      offAnimation = 1;
    } else {
      offAnimation = 0;
    }
    SetEntryAnimation(&editor->controlsF8C0[2], 0, offAnimation);
    editor->controlsF8C0[2].imageF4 = 0;
    editor->panelF7E8.time = 0;
    MemberCallbackRecord c = gMicrogameEditorCallbacks[SWITCH_PREVIEW_CALLBACK];
    c.encodedThisAdjustment -= 112;
    *(MemberCallbackRecord *)&editor->panelF7E8.onUpdate = c;
  }
}
