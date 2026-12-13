/* NAMES BEGIN: readable name -> link name (scripts/source_names.py) */
#define ResetRecordDjDiscLabel ov027_021e10dc_usa_ResetSelectionWidgetPositions
#define MoveWidgetToAbsolutePositionAlt target_0200f084
#define gNoCallback target_020bfc00
#define SetEntryAnimation target_02011960
/* NAMES END */
#include "src/guided_codegen/usa/member_callback.h"
#include "wwdiy/record_dj.h"
extern "C" {
extern SceneCallback gNoCallback;
/* gRecordDjControlLayout4 is entry RECORD_DJ_NEXT_LABEL of the table, which
 * the code loads through a symbol of its own. */
extern const RecordLayout gRecordDjControlLayout[], gRecordDjControlLayout4[];
void SetEntryAnimation(void *, int, int), MoveWidgetToAbsolutePositionAlt(void *, int, int, int, int);
}

/* `done` of the incoming disc label (RECORD_DJ_CB_LABEL_DONE): once it has
 * slid in, the first label takes the current pattern's number and both
 * labels jump back to their places (RECORD_DJ_LABEL on the disc,
 * RECORD_DJ_NEXT_LABEL beside it). */
extern "C" void ResetRecordDjDiscLabel(RecordDj *dj, RecordDjSprite *label) {
  label->done = gNoCallback;
  SetEntryAnimation(&dj->controls[RECORD_DJ_LABEL], 0, dj->pattern * 2);
  MoveWidgetToAbsolutePositionAlt(&dj->controls[RECORD_DJ_LABEL],
                                  gRecordDjControlLayout[RECORD_DJ_LABEL].x,
                                  gRecordDjControlLayout[RECORD_DJ_LABEL].y, 0, 4);
  MoveWidgetToAbsolutePositionAlt(&dj->controls[RECORD_DJ_NEXT_LABEL],
                                  gRecordDjControlLayout4[0].x, gRecordDjControlLayout4[0].y, 0, 4);
}
