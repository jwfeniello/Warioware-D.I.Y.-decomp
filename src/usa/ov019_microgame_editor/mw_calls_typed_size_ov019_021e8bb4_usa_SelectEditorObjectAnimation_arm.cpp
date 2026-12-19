/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define SelectEditorObjectAnimation ov019_021e8bb4_usa_SelectEditorObjectAnimation
#define IsRuleItemLocked target_02206510
#define gSaveWriteRecord target_021cb850
#define GetObjectArtFrameCount target_02031458
#define GetObjectArtRate target_020310a4
#define MoveDisplayObjectToObject target_0200f144
#define RefreshEditorFrameButtons target_022042d4
#define PlaySoundEffect target_02005ba4
#define ResetEditorIdleTimer target_02039d3c
/* NAMES END */
typedef unsigned char u8;
#include "wwdiy/microgame_editor.h"
extern "C" {
extern u8 *gSaveWriteRecord;  /* the game being edited (CurrentGame) */
int IsRuleItemLocked(MicrogameEditor *, int object, int rule, int item),
    GetObjectArtFrameCount(u8 *game, int object, int art), GetObjectArtRate(u8 *game, int object, int art);
void MoveDisplayObjectToObject(EditorControl *, EditorControl *, int, int),
    RefreshEditorFrameButtons(MicrogameEditor *, int), PlaySoundEffect(void *, int),
    ResetEditorIdleTimer(MicrogameEditor *);
}

/* Art buttons have ids 20 + art (artButtons[20 + art]); [32] is the cursor. */
#define ART_BUTTON_FIRST_ID 20
#define ART_CURSOR artButtons[32]

/* Touch handler of an art button while setting up a rule item: unless the
 * item is locked (IsRuleItemLocked returns 1), and only when the
 * selected object's art has byte 0x16 of its entry set (probably its frame
 * count), makes it chosenArt, sets artSpeed to byte 0x15 of the entry (its speed),
 * moves the art cursor to the button, clears CONTROL_ENABLED on
 * controlsFF00[2] and [3], refreshes the frame buttons, plays sound 14 and
 * resets the idle timer. */
extern "C" void SelectEditorObjectAnimation(MicrogameEditor *editor, EditorControl *button) {
  if (IsRuleItemLocked(editor, editor->object, editor->rule, editor->item))
    return;
  int art = button->id - ART_BUTTON_FIRST_ID;
  u8 **game = &gSaveWriteRecord;
  if (GetObjectArtFrameCount(*game, editor->object, art) <= 0)
    return;
  editor->chosenArt = art;
  editor->artSpeed = GetObjectArtRate(*game, editor->object, art);
  MoveDisplayObjectToObject(&editor->ART_CURSOR, button, 8, 4);
  editor->controlsFF00[2].inputFlags &= ~CONTROL_ENABLED;
  editor->controlsFF00[3].inputFlags &= ~CONTROL_ENABLED;
  RefreshEditorFrameButtons(editor, 0);
  PlaySoundEffect(editor->soundEffects, 14);
  ResetEditorIdleTimer(editor);
}
