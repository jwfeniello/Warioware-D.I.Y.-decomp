/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ArrangeRecordDjPadBank ov027_021e037c_usa_ArrangeSoundPreviewBank
#define SetEntryAnimation target_02011960
#define gNoCallback target_020bfc00
#define SetControlVisibility target_0200ea20
#define MoveWidgetToAbsolutePositionAlt target_0200f084
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
#include "wwdiy/record_dj.h"
extern "C" {
extern u8 gRecordDjPadLayout[];
extern SceneCallback gNoCallback;
void SetControlVisibility(void *, int), MoveWidgetToAbsolutePositionAlt(void *, int, int, int, int),
    SetEntryAnimation(void *, int, int);
}

/* `done` of the first bank label (RECORD_DJ_CB_BANK_ARRANGED), when the
 * labels have moved: shows the bank marker at the new bank's place, puts
 * the labels in order from the chosen bank's one at the places of layout
 * entries 10-14, unlocks the bank arrows and shows the pad faces of the
 * new bank. The layout entries are addressed as bytes (entry 10 + i at
 * i * 64 + 0x280, x at +2, y at +4), the first through the table's
 * address again; indexing RecordLayout compiles differently. */
extern "C" void ArrangeRecordDjPadBank(RecordDj *dj) {
  int bank = dj->padBank;
  if (!bank)
    dj->pads[RECORD_DJ_BANK_MARKER].y = RECORD_DJ_MARKER_Y0;
  else
    dj->pads[RECORD_DJ_BANK_MARKER].y = RECORD_DJ_MARKER_Y - RECORD_DJ_MARKER_STEP * bank;
  SetControlVisibility(&dj->pads[RECORD_DJ_BANK_MARKER], 1);
  int label = dj->padBank;
  for (int i = 0; i < RECORD_DJ_BANKS; i++) {
    RecordDjSprite *widget = &dj->pads[label + RECORD_DJ_BANK_LABEL];
    u8 *layout = gRecordDjPadLayout + i * 64;
    MoveWidgetToAbsolutePositionAlt(widget,
                    *(short *)(((u8 *)gRecordDjPadLayout + i * 64) + 0x282),
                    *(short *)(layout + 0x284), 0, 4);
    if (++label >= RECORD_DJ_BANKS)
      label = 0;
  }
  dj->pads[RECORD_DJ_BANK_LABEL].done = gNoCallback;
  dj->pads[RECORD_DJ_BANK_UP].flags &= ~SCENE_CONTROL_LOCKED;
  dj->pads[RECORD_DJ_BANK_DOWN].flags &= ~SCENE_CONTROL_LOCKED;
  SetEntryAnimation(&dj->pads[RECORD_DJ_PAD_FACE + RECORD_DJ_PAD_TOP], 0, dj->padBank * RECORD_DJ_BANK_ANIMATIONS);
  SetEntryAnimation(&dj->pads[RECORD_DJ_PAD_FACE + RECORD_DJ_PAD_LEFT], 0, dj->padBank * RECORD_DJ_BANK_ANIMATIONS);
  SetEntryAnimation(&dj->pads[RECORD_DJ_PAD_FACE + RECORD_DJ_PAD_RIGHT], 0, dj->padBank * RECORD_DJ_BANK_ANIMATIONS);
  SetEntryAnimation(&dj->pads[RECORD_DJ_PAD_FACE + RECORD_DJ_PAD_BOTTOM], 0, dj->padBank * RECORD_DJ_BANK_ANIMATIONS);
}
