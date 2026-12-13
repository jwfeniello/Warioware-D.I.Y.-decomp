/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ChangeRecordDjPadBank ov027_021e0224_usa_ChangeSoundPreviewBank
#define MoveWidgetToAbsolutePosition target_0200efac
#define PlaySoundEffect target_02005ba4
#define ActivateButtonAndPlaySound target_02037bd4
#define SetControlVisibility target_0200ea20
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
#include "wwdiy/record_dj.h"
extern "C" {
void ActivateButtonAndPlaySound(void *, void *, int, int, int),
    MoveWidgetToAbsolutePosition(void *, int, int, int, int), PlaySoundEffect(void *, int),
    SetControlVisibility(void *, int);
}

/* Press handler of the two bank arrows: the five bank labels move one
 * place down (up arrow, next bank) or up (previous bank), the bank number
 * wraps around, and until the move ends (RECORD_DJ_CB_BANK_ARRANGED on the
 * first label) the marker is hidden and both arrows are locked. */
extern "C" void ChangeRecordDjPadBank(RecordDj *dj, RecordDjSprite *arrow) {
  ActivateButtonAndPlaySound(dj, arrow, 0, 1, 0);
  if (arrow->id == RECORD_DJ_BANK_UP) {
    for (int i = RECORD_DJ_BANK_LABEL; i <= RECORD_DJ_BANK_LABEL + RECORD_DJ_BANKS - 1; i++)
      MoveWidgetToAbsolutePosition(&dj->pads[i], 0, RECORD_DJ_BANK_STEP, RECORD_DJ_BANK_FRAMES, 4);
    if (++dj->padBank >= RECORD_DJ_BANKS)
      dj->padBank = 0;
    PlaySoundEffect(dj->sound, RECORD_DJ_SOUND_BANK_UP);
  } else {
    for (int i = RECORD_DJ_BANK_LABEL; i <= RECORD_DJ_BANK_LABEL + RECORD_DJ_BANKS - 1; i++)
      MoveWidgetToAbsolutePosition(&dj->pads[i], 0, -RECORD_DJ_BANK_STEP, RECORD_DJ_BANK_FRAMES, 4);
    if (--dj->padBank < 0)
      dj->padBank = RECORD_DJ_BANKS - 1;
    PlaySoundEffect(dj->sound, RECORD_DJ_SOUND_BANK_DOWN);
  }
  RECORD_DJ_SET_CALLBACK(dj->pads[RECORD_DJ_BANK_LABEL].done, RECORD_DJ_CB_BANK_ARRANGED);
  SetControlVisibility(&dj->pads[RECORD_DJ_BANK_MARKER], 0);
  dj->pads[RECORD_DJ_BANK_UP].flags |= SCENE_CONTROL_LOCKED;
  dj->pads[RECORD_DJ_BANK_DOWN].flags |= SCENE_CONTROL_LOCKED;
}
